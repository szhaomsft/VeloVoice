#pragma once
#include <string>
#include <cstdint>

namespace velovoice {

// Verbosity levels for symbol announcement
enum class SymbolVerbosity {
    NONE = 0,       // skip most punctuation
    SOME = 1,       // sentence-ending punctuation only
    MOST = 2,       // common punctuation
    ALL = 3,        // every symbol (for code reading)
    CHARACTER = 4,  // spell out everything
};

struct SymbolEntry {
    wchar_t character;
    const wchar_t* name;        // full spoken name
    const wchar_t* short_name;  // short form for high speed
    SymbolVerbosity min_level;
    int pre_pause_ms;
    int post_pause_ms;
};

// Look up a symbol's spoken name
const SymbolEntry* LookupSymbol(wchar_t ch);

// Get all symbol entries
const SymbolEntry* GetSymbolTable(int* out_count);

} // namespace velovoice
