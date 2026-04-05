#include "text_normalizer.h"
#include <cctype>
#include <cwctype>
#include <algorithm>

namespace velovoice {

TextNormalizer::TextNormalizer()
    : m_verbosity(SymbolVerbosity::MOST), m_high_speed(false) {}

// Number word tables
static const wchar_t* g_ones[] = {
    L"zero", L"one", L"two", L"three", L"four", L"five",
    L"six", L"seven", L"eight", L"nine", L"ten",
    L"eleven", L"twelve", L"thirteen", L"fourteen", L"fifteen",
    L"sixteen", L"seventeen", L"eighteen", L"nineteen"
};

static const wchar_t* g_tens[] = {
    L"", L"", L"twenty", L"thirty", L"forty", L"fifty",
    L"sixty", L"seventy", L"eighty", L"ninety"
};

static const wchar_t* g_magnitudes[] = {
    L"", L"thousand", L"million", L"billion", L"trillion"
};

std::wstring TextNormalizer::ExpandNumber(int64_t n) {
    if (n < 0) {
        return L"negative " + ExpandNumber(-n);
    }
    if (n < 20) {
        return g_ones[n];
    }
    if (n < 100) {
        std::wstring result = g_tens[n / 10];
        if (n % 10 != 0) {
            result += L" ";
            result += g_ones[n % 10];
        }
        return result;
    }
    if (n < 1000) {
        std::wstring result = g_ones[n / 100];
        result += L" hundred";
        if (n % 100 != 0) {
            result += L" ";
            result += ExpandNumber(n % 100);
        }
        return result;
    }

    // Handle thousands, millions, billions, trillions
    std::wstring result;
    int magnitude = 0;
    int64_t remaining = n;

    // Build groups of 3 digits from right to left
    struct Group { int64_t value; int mag; };
    std::vector<Group> groups;

    while (remaining > 0) {
        int64_t group_val = remaining % 1000;
        if (group_val > 0) {
            groups.push_back({group_val, magnitude});
        }
        remaining /= 1000;
        magnitude++;
    }

    // Output from largest to smallest
    for (int i = static_cast<int>(groups.size()) - 1; i >= 0; i--) {
        if (!result.empty()) result += L" ";
        result += ExpandNumber(groups[i].value);
        if (groups[i].mag > 0 && groups[i].mag < 5) {
            result += L" ";
            result += g_magnitudes[groups[i].mag];
        }
    }

    return result;
}

std::wstring TextNormalizer::ExpandOrdinal(int64_t n) {
    // Special cases
    if (n == 1) return L"first";
    if (n == 2) return L"second";
    if (n == 3) return L"third";
    if (n == 5) return L"fifth";
    if (n == 8) return L"eighth";
    if (n == 9) return L"ninth";
    if (n == 12) return L"twelfth";

    std::wstring base = ExpandNumber(n);

    // Determine suffix
    int last_digit = static_cast<int>(n % 10);
    int last_two = static_cast<int>(n % 100);

    // Remove trailing 'y' for tens (twenty -> twentieth)
    if (n >= 20 && n % 10 == 0) {
        if (!base.empty() && base.back() == L'y') {
            base.pop_back();
            base += L"ieth";
            return base;
        }
    }

    // Default: append "th"
    base += L"th";
    return base;
}

bool TextNormalizer::TryExpandNumber(const wchar_t* text, size_t len, size_t pos,
                                      size_t& consumed, std::vector<NormalizedToken>& out) {
    // Check if we have a digit sequence
    size_t start = pos;
    bool negative = false;

    if (pos < len && text[pos] == L'-') {
        negative = true;
        pos++;
    }

    if (pos >= len || !iswdigit(text[pos])) {
        return false;
    }

    // Collect digits
    int64_t number = 0;
    size_t digit_count = 0;
    while (pos < len && iswdigit(text[pos])) {
        number = number * 10 + (text[pos] - L'0');
        pos++;
        digit_count++;
    }

    if (negative) number = -number;

    // Check for ordinal suffix (1st, 2nd, 3rd, 4th, etc.)
    bool ordinal = false;
    if (pos + 1 < len) {
        wchar_t c1 = towlower(text[pos]);
        wchar_t c2 = towlower(text[pos + 1]);
        if ((c1 == L's' && c2 == L't') ||
            (c1 == L'n' && c2 == L'd') ||
            (c1 == L'r' && c2 == L'd') ||
            (c1 == L't' && c2 == L'h')) {
            ordinal = true;
            pos += 2;
        }
    }

    // Check for decimal point
    if (pos < len && text[pos] == L'.' && pos + 1 < len && iswdigit(text[pos + 1])) {
        // Decimal number
        std::wstring result = ExpandNumber(number < 0 ? -number : number);
        if (negative) result = L"negative " + result;
        result += L" point";
        pos++; // skip the dot

        while (pos < len && iswdigit(text[pos])) {
            result += L" ";
            result += g_ones[text[pos] - L'0'];
            pos++;
        }

        NormalizedToken tok;
        tok.type = TokenType::NUMBER_WORD;
        tok.text = result;
        tok.pause_ms = 0;
        tok.source_offset = start;
        tok.source_length = pos - start;
        tok.prosody = ProsodyType::NONE;
        out.push_back(tok);
        consumed = pos - start;
        return true;
    }

    // Regular integer or ordinal
    std::wstring expanded = ordinal ? ExpandOrdinal(number < 0 ? -number : number)
                                     : ExpandNumber(number < 0 ? -number : number);
    if (negative && !ordinal) expanded = L"negative " + expanded;

    NormalizedToken tok;
    tok.type = TokenType::NUMBER_WORD;
    tok.text = expanded;
    tok.pause_ms = 0;
    tok.source_offset = start;
    tok.source_length = pos - start;
    tok.prosody = ProsodyType::NONE;
    out.push_back(tok);
    consumed = pos - start;
    return true;
}

void TextNormalizer::ProcessWord(const wchar_t* start, size_t len, size_t offset,
                                  std::vector<NormalizedToken>& out) {
    if (len == 0) return;

    // Check casing
    bool all_upper = true;
    bool has_upper = false;
    bool first_upper = iswupper(start[0]) != 0;

    for (size_t i = 0; i < len; i++) {
        if (iswalpha(start[i])) {
            if (iswupper(start[i])) has_upper = true;
            else all_upper = false;
        }
    }

    // Announce casing if needed
    if (m_verbosity >= SymbolVerbosity::ALL) {
        if (all_upper && has_upper && len > 1) {
            NormalizedToken cap_tok;
            cap_tok.type = TokenType::CASING_PREFIX;
            cap_tok.text = L"all caps";
            cap_tok.pause_ms = 0;
            cap_tok.source_offset = offset;
            cap_tok.source_length = 0;
            cap_tok.prosody = ProsodyType::NONE;
            out.push_back(cap_tok);
        } else if (first_upper && len > 0) {
            NormalizedToken cap_tok;
            cap_tok.type = TokenType::CASING_PREFIX;
            cap_tok.text = L"cap";
            cap_tok.pause_ms = 0;
            cap_tok.source_offset = offset;
            cap_tok.source_length = 0;
            cap_tok.prosody = ProsodyType::NONE;
            out.push_back(cap_tok);
        }
    }

    // Convert to lowercase word
    std::wstring word(start, len);
    for (auto& c : word) c = towlower(c);

    NormalizedToken tok;
    tok.type = TokenType::WORD;
    tok.text = word;
    tok.pause_ms = 0;
    tok.source_offset = offset;
    tok.source_length = len;
    tok.prosody = ProsodyType::NONE;
    out.push_back(tok);
}

void TextNormalizer::ProcessSymbol(wchar_t ch, size_t offset,
                                    std::vector<NormalizedToken>& out) {
    const SymbolEntry* sym = LookupSymbol(ch);
    if (!sym) return;

    // Check verbosity level
    if (m_verbosity < sym->min_level) {
        // Still produce a pause for sentence-ending punctuation
        if (ch == L'.' || ch == L'!' || ch == L'?') {
            NormalizedToken pause_tok;
            pause_tok.type = TokenType::SILENCE;
            pause_tok.pause_ms = sym->post_pause_ms;
            pause_tok.source_offset = offset;
            pause_tok.source_length = 1;
            pause_tok.prosody = ProsodyType::NONE;

            if (ch == L'?') pause_tok.prosody = ProsodyType::QUESTION;
            else if (ch == L'!') pause_tok.prosody = ProsodyType::EXCLAMATION;
            else pause_tok.prosody = ProsodyType::SENTENCE_END;

            out.push_back(pause_tok);
        } else if (ch == L',') {
            NormalizedToken pause_tok;
            pause_tok.type = TokenType::SILENCE;
            pause_tok.pause_ms = sym->post_pause_ms;
            pause_tok.source_offset = offset;
            pause_tok.source_length = 1;
            pause_tok.prosody = ProsodyType::COMMA_PAUSE;
            out.push_back(pause_tok);
        }
        return;
    }

    // Speak the symbol name
    NormalizedToken tok;
    tok.type = TokenType::SYMBOL_NAME;
    tok.text = m_high_speed ? sym->short_name : sym->name;
    tok.pause_ms = 0;
    tok.source_offset = offset;
    tok.source_length = 1;
    tok.prosody = ProsodyType::NONE;
    out.push_back(tok);

    // Add post-pause
    if (sym->post_pause_ms > 0) {
        NormalizedToken pause_tok;
        pause_tok.type = TokenType::SILENCE;
        pause_tok.pause_ms = sym->post_pause_ms;
        pause_tok.source_offset = offset;
        pause_tok.source_length = 0;
        pause_tok.prosody = ProsodyType::NONE;

        if (ch == L'?') pause_tok.prosody = ProsodyType::QUESTION;
        else if (ch == L'!') pause_tok.prosody = ProsodyType::EXCLAMATION;
        else if (ch == L'.') pause_tok.prosody = ProsodyType::SENTENCE_END;
        else if (ch == L',') pause_tok.prosody = ProsodyType::COMMA_PAUSE;

        out.push_back(pause_tok);
    }
}

std::vector<NormalizedToken> TextNormalizer::Normalize(const wchar_t* text, size_t len) {
    std::vector<NormalizedToken> tokens;
    size_t pos = 0;

    while (pos < len) {
        wchar_t ch = text[pos];

        // Skip whitespace (produce word boundaries)
        if (iswspace(ch)) {
            pos++;
            continue;
        }

        // Try number expansion
        size_t consumed = 0;
        if (iswdigit(ch) || (ch == L'-' && pos + 1 < len && iswdigit(text[pos + 1]))) {
            if (TryExpandNumber(text, len, pos, consumed, tokens)) {
                pos += consumed;
                continue;
            }
        }

        // Collect alphabetic word
        if (iswalpha(ch)) {
            size_t word_start = pos;
            while (pos < len && (iswalpha(text[pos]) || text[pos] == L'\'')) {
                pos++;
            }
            ProcessWord(text + word_start, pos - word_start, word_start, tokens);
            continue;
        }

        // Handle symbols/punctuation
        ProcessSymbol(ch, pos, tokens);
        pos++;
    }

    return tokens;
}

} // namespace velovoice
