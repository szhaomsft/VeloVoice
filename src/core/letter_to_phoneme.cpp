#include "letter_to_phoneme.h"
#include <algorithm>
#include <cctype>
#include <cstring>

namespace velovoice {

// External rule tables defined in lts_rules_en.cpp
extern const LTSRule g_rules_a[];  extern const int g_rules_a_count;
extern const LTSRule g_rules_b[];  extern const int g_rules_b_count;
extern const LTSRule g_rules_c[];  extern const int g_rules_c_count;
extern const LTSRule g_rules_d[];  extern const int g_rules_d_count;
extern const LTSRule g_rules_e[];  extern const int g_rules_e_count;
extern const LTSRule g_rules_f[];  extern const int g_rules_f_count;
extern const LTSRule g_rules_g[];  extern const int g_rules_g_count;
extern const LTSRule g_rules_h[];  extern const int g_rules_h_count;
extern const LTSRule g_rules_i[];  extern const int g_rules_i_count;
extern const LTSRule g_rules_j[];  extern const int g_rules_j_count;
extern const LTSRule g_rules_k[];  extern const int g_rules_k_count;
extern const LTSRule g_rules_l[];  extern const int g_rules_l_count;
extern const LTSRule g_rules_m[];  extern const int g_rules_m_count;
extern const LTSRule g_rules_n[];  extern const int g_rules_n_count;
extern const LTSRule g_rules_o[];  extern const int g_rules_o_count;
extern const LTSRule g_rules_p[];  extern const int g_rules_p_count;
extern const LTSRule g_rules_q[];  extern const int g_rules_q_count;
extern const LTSRule g_rules_r[];  extern const int g_rules_r_count;
extern const LTSRule g_rules_s[];  extern const int g_rules_s_count;
extern const LTSRule g_rules_t[];  extern const int g_rules_t_count;
extern const LTSRule g_rules_u[];  extern const int g_rules_u_count;
extern const LTSRule g_rules_v[];  extern const int g_rules_v_count;
extern const LTSRule g_rules_w[];  extern const int g_rules_w_count;
extern const LTSRule g_rules_x[];  extern const int g_rules_x_count;
extern const LTSRule g_rules_y[];  extern const int g_rules_y_count;
extern const LTSRule g_rules_z[];  extern const int g_rules_z_count;

static bool is_vowel_letter(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

static bool is_consonant_letter(char c) {
    return c >= 'a' && c <= 'z' && !is_vowel_letter(c);
}

LetterToPhoneme::LetterToPhoneme() {
    InitRules();
    InitExceptions();
}

void LetterToPhoneme::InitRules() {
    m_rules[0] = g_rules_a;  m_rule_counts[0] = g_rules_a_count;
    m_rules[1] = g_rules_b;  m_rule_counts[1] = g_rules_b_count;
    m_rules[2] = g_rules_c;  m_rule_counts[2] = g_rules_c_count;
    m_rules[3] = g_rules_d;  m_rule_counts[3] = g_rules_d_count;
    m_rules[4] = g_rules_e;  m_rule_counts[4] = g_rules_e_count;
    m_rules[5] = g_rules_f;  m_rule_counts[5] = g_rules_f_count;
    m_rules[6] = g_rules_g;  m_rule_counts[6] = g_rules_g_count;
    m_rules[7] = g_rules_h;  m_rule_counts[7] = g_rules_h_count;
    m_rules[8] = g_rules_i;  m_rule_counts[8] = g_rules_i_count;
    m_rules[9] = g_rules_j;  m_rule_counts[9] = g_rules_j_count;
    m_rules[10] = g_rules_k; m_rule_counts[10] = g_rules_k_count;
    m_rules[11] = g_rules_l; m_rule_counts[11] = g_rules_l_count;
    m_rules[12] = g_rules_m; m_rule_counts[12] = g_rules_m_count;
    m_rules[13] = g_rules_n; m_rule_counts[13] = g_rules_n_count;
    m_rules[14] = g_rules_o; m_rule_counts[14] = g_rules_o_count;
    m_rules[15] = g_rules_p; m_rule_counts[15] = g_rules_p_count;
    m_rules[16] = g_rules_q; m_rule_counts[16] = g_rules_q_count;
    m_rules[17] = g_rules_r; m_rule_counts[17] = g_rules_r_count;
    m_rules[18] = g_rules_s; m_rule_counts[18] = g_rules_s_count;
    m_rules[19] = g_rules_t; m_rule_counts[19] = g_rules_t_count;
    m_rules[20] = g_rules_u; m_rule_counts[20] = g_rules_u_count;
    m_rules[21] = g_rules_v; m_rule_counts[21] = g_rules_v_count;
    m_rules[22] = g_rules_w; m_rule_counts[22] = g_rules_w_count;
    m_rules[23] = g_rules_x; m_rule_counts[23] = g_rules_x_count;
    m_rules[24] = g_rules_y; m_rule_counts[24] = g_rules_y_count;
    m_rules[25] = g_rules_z; m_rule_counts[25] = g_rules_z_count;
}

void LetterToPhoneme::InitExceptions() {
    // Common irregular words
    AddException(L"the", {Phoneme::DH, Phoneme::AX});
    AddException(L"a", {Phoneme::AX});
    AddException(L"an", {Phoneme::AE, Phoneme::N});
    AddException(L"of", {Phoneme::AH, Phoneme::V});
    AddException(L"to", {Phoneme::T, Phoneme::UW});
    AddException(L"is", {Phoneme::IH, Phoneme::Z});
    AddException(L"are", {Phoneme::AA, Phoneme::R});
    AddException(L"was", {Phoneme::W, Phoneme::AH, Phoneme::Z});
    AddException(L"were", {Phoneme::W, Phoneme::ER});
    AddException(L"do", {Phoneme::D, Phoneme::UW});
    AddException(L"does", {Phoneme::D, Phoneme::AH, Phoneme::Z});
    AddException(L"done", {Phoneme::D, Phoneme::AH, Phoneme::N});
    AddException(L"one", {Phoneme::W, Phoneme::AH, Phoneme::N});
    AddException(L"two", {Phoneme::T, Phoneme::UW});
    AddException(L"who", {Phoneme::HH, Phoneme::UW});
    AddException(L"what", {Phoneme::W, Phoneme::AH, Phoneme::T});
    AddException(L"where", {Phoneme::W, Phoneme::EH, Phoneme::R});
    AddException(L"when", {Phoneme::W, Phoneme::EH, Phoneme::N});
    AddException(L"why", {Phoneme::W, Phoneme::AY});
    AddException(L"how", {Phoneme::HH, Phoneme::AW});
    AddException(L"have", {Phoneme::HH, Phoneme::AE, Phoneme::V});
    AddException(L"has", {Phoneme::HH, Phoneme::AE, Phoneme::Z});
    AddException(L"had", {Phoneme::HH, Phoneme::AE, Phoneme::D});
    AddException(L"been", {Phoneme::B, Phoneme::IH, Phoneme::N});
    AddException(L"would", {Phoneme::W, Phoneme::UH, Phoneme::D});
    AddException(L"could", {Phoneme::K, Phoneme::UH, Phoneme::D});
    AddException(L"should", {Phoneme::SH, Phoneme::UH, Phoneme::D});
    AddException(L"there", {Phoneme::DH, Phoneme::EH, Phoneme::R});
    AddException(L"their", {Phoneme::DH, Phoneme::EH, Phoneme::R});
    AddException(L"they", {Phoneme::DH, Phoneme::EY});
    AddException(L"said", {Phoneme::S, Phoneme::EH, Phoneme::D});
    AddException(L"says", {Phoneme::S, Phoneme::EH, Phoneme::Z});
    AddException(L"give", {Phoneme::G, Phoneme::IH, Phoneme::V});
    AddException(L"live", {Phoneme::L, Phoneme::IH, Phoneme::V});
    AddException(L"come", {Phoneme::K, Phoneme::AH, Phoneme::M});
    AddException(L"some", {Phoneme::S, Phoneme::AH, Phoneme::M});
    AddException(L"none", {Phoneme::N, Phoneme::AH, Phoneme::N});
    AddException(L"gone", {Phoneme::G, Phoneme::AO, Phoneme::N});
    AddException(L"love", {Phoneme::L, Phoneme::AH, Phoneme::V});
    AddException(L"move", {Phoneme::M, Phoneme::UW, Phoneme::V});
    AddException(L"prove", {Phoneme::P, Phoneme::R, Phoneme::UW, Phoneme::V});
    AddException(L"sure", {Phoneme::SH, Phoneme::UH, Phoneme::R});
    AddException(L"were", {Phoneme::W, Phoneme::ER});
    AddException(L"eye", {Phoneme::AY});
    AddException(L"i", {Phoneme::AY});
    AddException(L"people", {Phoneme::P, Phoneme::IY, Phoneme::P, Phoneme::AX, Phoneme::L});
    AddException(L"women", {Phoneme::W, Phoneme::IH, Phoneme::M, Phoneme::IH, Phoneme::N});
    AddException(L"know", {Phoneme::N, Phoneme::OW});
    AddException(L"known", {Phoneme::N, Phoneme::OW, Phoneme::N});
    AddException(L"knowledge", {Phoneme::N, Phoneme::AA, Phoneme::L, Phoneme::IH, Phoneme::JH});
    AddException(L"though", {Phoneme::DH, Phoneme::OW});
    AddException(L"through", {Phoneme::TH, Phoneme::R, Phoneme::UW});
    AddException(L"thought", {Phoneme::TH, Phoneme::AO, Phoneme::T});
    AddException(L"enough", {Phoneme::IH, Phoneme::N, Phoneme::AH, Phoneme::F});
    AddException(L"cough", {Phoneme::K, Phoneme::AO, Phoneme::F});
    AddException(L"rough", {Phoneme::R, Phoneme::AH, Phoneme::F});
    AddException(L"tough", {Phoneme::T, Phoneme::AH, Phoneme::F});
    AddException(L"right", {Phoneme::R, Phoneme::AY, Phoneme::T});
    AddException(L"night", {Phoneme::N, Phoneme::AY, Phoneme::T});
    AddException(L"light", {Phoneme::L, Phoneme::AY, Phoneme::T});
    AddException(L"eight", {Phoneme::EY, Phoneme::T});
    AddException(L"weight", {Phoneme::W, Phoneme::EY, Phoneme::T});
    AddException(L"height", {Phoneme::HH, Phoneme::AY, Phoneme::T});
    AddException(L"beautiful", {Phoneme::B, Phoneme::Y, Phoneme::UW, Phoneme::T, Phoneme::AX, Phoneme::F, Phoneme::AX, Phoneme::L});
    AddException(L"because", {Phoneme::B, Phoneme::IH, Phoneme::K, Phoneme::AH, Phoneme::Z});
    AddException(L"colonel", {Phoneme::K, Phoneme::ER, Phoneme::N, Phoneme::AX, Phoneme::L});
    AddException(L"wednesday", {Phoneme::W, Phoneme::EH, Phoneme::N, Phoneme::Z, Phoneme::D, Phoneme::EY});
}

void LetterToPhoneme::AddException(const std::wstring& word, const std::vector<Phoneme>& phonemes) {
    m_exceptions[word] = phonemes;
}

bool LetterToPhoneme::MatchLeftContext(const std::string& word, int pos, const char* pattern) {
    if (!pattern || !pattern[0]) return true;

    int plen = static_cast<int>(strlen(pattern));
    int wpos = pos - 1;

    // Match from right to left in pattern
    for (int pi = plen - 1; pi >= 0; pi--) {
        char pc = pattern[pi];

        if (pc == ' ') {
            // Word boundary: position must be at or before start
            if (wpos >= 0) return false;
        } else if (pc == '#') {
            // One or more vowel letters
            if (wpos < 0 || !is_vowel_letter(word[wpos])) return false;
            wpos--;
            while (wpos >= 0 && is_vowel_letter(word[wpos])) wpos--;
        } else if (pc == '^') {
            // One consonant
            if (wpos < 0 || !is_consonant_letter(word[wpos])) return false;
            wpos--;
        } else if (pc == ':') {
            // Zero or more consonants
            while (wpos >= 0 && is_consonant_letter(word[wpos])) wpos--;
        } else {
            // Literal character match
            if (wpos < 0 || word[wpos] != pc) return false;
            wpos--;
        }
    }
    return true;
}

bool LetterToPhoneme::MatchRightContext(const std::string& word, int pos, const char* pattern) {
    if (!pattern || !pattern[0]) return true;

    int wlen = static_cast<int>(word.size());
    int wpos = pos;
    int plen = static_cast<int>(strlen(pattern));

    for (int pi = 0; pi < plen; pi++) {
        char pc = pattern[pi];

        if (pc == ' ') {
            // Word boundary
            if (wpos < wlen) return false;
        } else if (pc == '#') {
            // One or more vowel letters
            if (wpos >= wlen || !is_vowel_letter(word[wpos])) return false;
            wpos++;
            while (wpos < wlen && is_vowel_letter(word[wpos])) wpos++;
        } else if (pc == '^') {
            // One consonant
            if (wpos >= wlen || !is_consonant_letter(word[wpos])) return false;
            wpos++;
        } else if (pc == ':') {
            // Zero or more consonants
            while (wpos < wlen && is_consonant_letter(word[wpos])) wpos++;
        } else if (pc == '+') {
            // Front vowel (e, i, y)
            if (wpos >= wlen) return false;
            char c = word[wpos];
            if (c != 'e' && c != 'i' && c != 'y') return false;
            wpos++;
        } else {
            // Literal
            if (wpos >= wlen || word[wpos] != pc) return false;
            wpos++;
        }
    }
    return true;
}

std::vector<Phoneme> LetterToPhoneme::WordToPhonemes(const std::wstring& word) {
    // Check exception dictionary first
    std::wstring lower_word = word;
    for (auto& c : lower_word) c = towlower(c);

    auto it = m_exceptions.find(lower_word);
    if (it != m_exceptions.end()) {
        return it->second;
    }

    // Convert to narrow string for rule matching
    std::string narrow;
    narrow.reserve(lower_word.size());
    for (wchar_t wc : lower_word) {
        if (wc < 128) narrow += static_cast<char>(wc);
        else narrow += '?';
    }

    std::vector<Phoneme> result;
    int pos = 0;
    int len = static_cast<int>(narrow.size());

    while (pos < len) {
        char ch = narrow[pos];

        // Skip non-alphabetic
        if (ch < 'a' || ch > 'z') {
            pos++;
            continue;
        }

        int letter_idx = ch - 'a';
        const LTSRule* rules = m_rules[letter_idx];
        int rule_count = m_rule_counts[letter_idx];

        bool matched = false;
        for (int ri = 0; ri < rule_count; ri++) {
            const LTSRule& rule = rules[ri];

            // Check if grapheme matches at current position
            int glen = rule.grapheme_len;
            if (pos + glen > len) continue;

            bool grapheme_match = true;
            for (int gi = 0; gi < glen; gi++) {
                if (narrow[pos + gi] != rule.grapheme[gi]) {
                    grapheme_match = false;
                    break;
                }
            }
            if (!grapheme_match) continue;

            // Check contexts
            if (!MatchLeftContext(narrow, pos, rule.left_context)) continue;
            if (!MatchRightContext(narrow, pos + glen, rule.right_context)) continue;

            // Rule matched - emit phonemes
            for (int pi = 0; pi < rule.num_phonemes; pi++) {
                if (rule.phonemes[pi] != Phoneme::SIL) {
                    result.push_back(rule.phonemes[pi]);
                }
            }
            pos += glen;
            matched = true;
            break;
        }

        if (!matched) {
            // No rule matched - skip this letter
            pos++;
        }
    }

    return result;
}

} // namespace velovoice
