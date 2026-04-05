#include "symbol_table.h"

namespace velovoice {

static const SymbolEntry g_symbol_table[] = {
    // Punctuation
    { L'.', L"period",          L"dot",       SymbolVerbosity::SOME,  0, 200 },
    { L',', L"comma",           L"comma",     SymbolVerbosity::MOST,  0, 150 },
    { L'!', L"exclamation mark",L"bang",      SymbolVerbosity::SOME,  0, 200 },
    { L'?', L"question mark",   L"question",  SymbolVerbosity::SOME,  0, 200 },
    { L';', L"semicolon",       L"semi",      SymbolVerbosity::MOST,  0, 150 },
    { L':', L"colon",           L"colon",     SymbolVerbosity::MOST,  0, 100 },
    { L'\'',L"apostrophe",      L"tick",      SymbolVerbosity::ALL,   0,  50 },
    { L'"', L"quote",           L"quote",     SymbolVerbosity::ALL,   0,  50 },
    { L'-', L"dash",            L"dash",      SymbolVerbosity::ALL,   0,  50 },
    { L'_', L"underscore",      L"under",     SymbolVerbosity::ALL,   0,  50 },

    // Brackets
    { L'(', L"left paren",      L"left paren",  SymbolVerbosity::ALL, 0,  50 },
    { L')', L"right paren",     L"right paren", SymbolVerbosity::ALL, 0,  50 },
    { L'[', L"left bracket",    L"left bracket",SymbolVerbosity::ALL, 0,  50 },
    { L']', L"right bracket",   L"right bracket",SymbolVerbosity::ALL,0,  50 },
    { L'{', L"left brace",      L"left brace",  SymbolVerbosity::ALL, 0,  50 },
    { L'}', L"right brace",     L"right brace", SymbolVerbosity::ALL, 0,  50 },
    { L'<', L"less than",       L"less",       SymbolVerbosity::ALL,  0,  50 },
    { L'>', L"greater than",    L"greater",    SymbolVerbosity::ALL,  0,  50 },

    // Math and operators
    { L'+', L"plus",            L"plus",      SymbolVerbosity::ALL,   0,  50 },
    { L'=', L"equals",          L"equals",    SymbolVerbosity::ALL,   0,  50 },
    { L'*', L"asterisk",        L"star",      SymbolVerbosity::ALL,   0,  50 },
    { L'/', L"slash",           L"slash",     SymbolVerbosity::ALL,   0,  50 },
    { L'\\',L"backslash",       L"backslash", SymbolVerbosity::ALL,   0,  50 },
    { L'%', L"percent",         L"percent",   SymbolVerbosity::ALL,   0,  50 },
    { L'^', L"caret",           L"caret",     SymbolVerbosity::ALL,   0,  50 },
    { L'~', L"tilde",           L"tilde",     SymbolVerbosity::ALL,   0,  50 },
    { L'|', L"pipe",            L"pipe",      SymbolVerbosity::ALL,   0,  50 },

    // Special characters
    { L'@', L"at sign",         L"at",        SymbolVerbosity::ALL,   0,  50 },
    { L'#', L"number sign",     L"hash",      SymbolVerbosity::ALL,   0,  50 },
    { L'$', L"dollar sign",     L"dollar",    SymbolVerbosity::ALL,   0,  50 },
    { L'&', L"ampersand",       L"and",       SymbolVerbosity::ALL,   0,  50 },
    { L'`', L"backtick",        L"backtick",  SymbolVerbosity::ALL,   0,  50 },

    // Whitespace/control (spoken as pauses usually)
    { L'\n', L"new line",       L"newline",   SymbolVerbosity::ALL,   0, 100 },
    { L'\t', L"tab",            L"tab",       SymbolVerbosity::ALL,   0,  50 },
};

static const int g_symbol_table_size = sizeof(g_symbol_table) / sizeof(g_symbol_table[0]);

const SymbolEntry* LookupSymbol(wchar_t ch) {
    for (int i = 0; i < g_symbol_table_size; i++) {
        if (g_symbol_table[i].character == ch) {
            return &g_symbol_table[i];
        }
    }
    return nullptr;
}

const SymbolEntry* GetSymbolTable(int* out_count) {
    if (out_count) *out_count = g_symbol_table_size;
    return g_symbol_table;
}

} // namespace velovoice
