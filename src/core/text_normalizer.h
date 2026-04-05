#pragma once
#include "symbol_table.h"
#include <string>
#include <vector>
#include <cstdint>

namespace velovoice {

enum class TokenType {
    WORD,
    SPELLED_WORD,
    NUMBER_WORD,
    SYMBOL_NAME,
    SILENCE,
    PROSODY_MARK,
    CASING_PREFIX,
};

// Prosody mark types
enum class ProsodyType {
    NONE = 0,
    SENTENCE_END,
    QUESTION,
    EXCLAMATION,
    COMMA_PAUSE,
};

struct NormalizedToken {
    TokenType type;
    std::wstring text;
    int pause_ms;
    size_t source_offset;
    size_t source_length;
    ProsodyType prosody;
};

class TextNormalizer {
public:
    TextNormalizer();

    void SetVerbosity(SymbolVerbosity v) { m_verbosity = v; }
    void SetHighSpeedMode(bool hs) { m_high_speed = hs; }

    std::vector<NormalizedToken> Normalize(const wchar_t* text, size_t len);

private:
    SymbolVerbosity m_verbosity;
    bool m_high_speed;

    // Sub-normalizers
    std::wstring ExpandNumber(int64_t n);
    std::wstring ExpandOrdinal(int64_t n);
    void ProcessWord(const wchar_t* start, size_t len, size_t offset,
                     std::vector<NormalizedToken>& out);
    void ProcessSymbol(wchar_t ch, size_t offset, std::vector<NormalizedToken>& out);
    bool TryExpandNumber(const wchar_t* text, size_t len, size_t pos,
                         size_t& consumed, std::vector<NormalizedToken>& out);
};

} // namespace velovoice
