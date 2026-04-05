// =============================================================================
// lts_rules_en.cpp - English Letter-to-Sound Rules
// =============================================================================
// Comprehensive rule tables for converting English graphemes to phonemes.
// Rules are ordered most-specific first within each letter group.
// The last rule in each group is the default (empty-context) fallback.
//
// Context pattern special characters:
//   '#' = one or more vowel letters
//   ':' = zero or more consonants
//   '^' = one consonant
//   '+' = front vowel (e, i, y)
//   ' ' = word boundary
// =============================================================================

#include "letter_to_phoneme.h"

namespace velovoice {

// ========================================================================== //
//  A rules  (36 rules)
// ========================================================================== //
extern const LTSRule g_rules_a[] = {
    // Long multi-letter sequences first
    { "",   "ation", "",    {Phoneme::EY, Phoneme::SH, Phoneme::AX, Phoneme::N}, 4, 5 },
    { "",   "augh",  "",    {Phoneme::AO},                         1, 4 },
    { "",   "ause",  " ",   {Phoneme::AO, Phoneme::Z},             2, 4 },
    { "",   "able",  "",    {Phoneme::EY, Phoneme::B, Phoneme::AX, Phoneme::L}, 4, 4 },
    { "",   "ange",  "",    {Phoneme::EY, Phoneme::N, Phoneme::JH},3, 4 },
    { "",   "ance",  " ",   {Phoneme::AX, Phoneme::N, Phoneme::S}, 3, 4 },
    { "",   "ance",  "",    {Phoneme::AX, Phoneme::N, Phoneme::S}, 3, 4 },
    { "",   "ange",  " ",   {Phoneme::EY, Phoneme::N, Phoneme::JH},3, 4 },
    // Trigraphs / three-letter combos
    { "",   "all",   "",    {Phoneme::AO, Phoneme::L},             2, 3 },
    { "",   "aul",   "",    {Phoneme::AO, Phoneme::L},             2, 3 },
    { "",   "air",   "",    {Phoneme::EH, Phoneme::R},             2, 3 },
    { " ",  "are",   " ",   {Phoneme::AA, Phoneme::R},             2, 3 },
    { "",   "ate",   " ",   {Phoneme::EY, Phoneme::T},             2, 3 },
    { "",   "ace",   " ",   {Phoneme::EY, Phoneme::S},             2, 3 },
    { "",   "ake",   " ",   {Phoneme::EY, Phoneme::K},             2, 3 },
    { "",   "ame",   " ",   {Phoneme::EY, Phoneme::M},             2, 3 },
    { "",   "ane",   " ",   {Phoneme::EY, Phoneme::N},             2, 3 },
    { "",   "ape",   " ",   {Phoneme::EY, Phoneme::P},             2, 3 },
    { "",   "ase",   " ",   {Phoneme::EY, Phoneme::S},             2, 3 },
    { "",   "ave",   " ",   {Phoneme::EY, Phoneme::V},             2, 3 },
    { "",   "aze",   " ",   {Phoneme::EY, Phoneme::Z},             2, 3 },
    { "",   "age",   " ",   {Phoneme::IH, Phoneme::JH},            2, 3 },
    { "",   "aut",   "",    {Phoneme::AO, Phoneme::T},             2, 3 },
    // Digraphs
    { "",   "aw",    "",    {Phoneme::AO},                         1, 2 },
    { "",   "au",    "",    {Phoneme::AO},                         1, 2 },
    { "",   "ay",    "",    {Phoneme::EY},                         1, 2 },
    { "",   "ai",    "",    {Phoneme::EY},                         1, 2 },
    { "",   "ar",    "",    {Phoneme::AA, Phoneme::R},             2, 2 },
    { "",   "al",    "k",   {Phoneme::AO},                         1, 2 },
    { "",   "al",    "l",   {Phoneme::AO},                         1, 2 },
    // "a" before two consonants -> AE (short)
    { "",   "a",     "^^",  {Phoneme::AE},                         1, 1 },
    // Magic-e: a_Ce -> EY
    { "",   "a",     "^e ", {Phoneme::EY},                         1, 1 },
    // "a" before r -> AA
    { "",   "a",     "r",   {Phoneme::AA},                         1, 1 },
    // "a" before l + consonant -> AO
    { "",   "a",     "l^",  {Phoneme::AO},                         1, 1 },
    // "a" in open syllable -> EY  (before single consonant + vowel)
    { "",   "a",     "^#",  {Phoneme::EY},                         1, 1 },
    // Default a
    { "",   "a",     "",    {Phoneme::AE},                         1, 1 },
};
extern const int g_rules_a_count = sizeof(g_rules_a) / sizeof(g_rules_a[0]);

// ========================================================================== //
//  B rules  (5 rules)
// ========================================================================== //
extern const LTSRule g_rules_b[] = {
    // Silent b after m at end of word: "lamb", "climb", "bomb"
    { "m",  "b",    " ",   {Phoneme::SIL},                        1, 1 },
    // Silent b before t: "debt", "doubt"
    { "",   "bt",   "",    {Phoneme::T},                           1, 2 },
    // Double b
    { "",   "bb",   "",    {Phoneme::B},                           1, 2 },
    // "b" before another b -> skip (handled above)
    // Default b
    { "",   "b",    "",    {Phoneme::B},                           1, 1 },
};
extern const int g_rules_b_count = sizeof(g_rules_b) / sizeof(g_rules_b[0]);

// ========================================================================== //
//  C rules  (14 rules)
// ========================================================================== //
extern const LTSRule g_rules_c[] = {
    // Four-letter patterns
    { "",   "cion", "",    {Phoneme::SH, Phoneme::AX, Phoneme::N},  3, 4 },
    { "",   "cial", "",    {Phoneme::SH, Phoneme::AX, Phoneme::L},  3, 4 },
    { "",   "cian", "",    {Phoneme::SH, Phoneme::AX, Phoneme::N},  3, 4 },
    { "",   "ciou", "",    {Phoneme::SH, Phoneme::AX},              2, 4 },
    { "",   "cien", "",    {Phoneme::SH, Phoneme::AX, Phoneme::N},  3, 4 },
    // Two-letter patterns
    { "",   "ck",   "",    {Phoneme::K},                            1, 2 },
    { "",   "ch",   "",    {Phoneme::CH},                           1, 2 },
    { "",   "ce",   " ",   {Phoneme::S},                            1, 2 },
    // Double c before front vowel -> K+S ("accept", "accident")
    { "",   "cc",   "+",   {Phoneme::K, Phoneme::S},                2, 2 },
    { "",   "cc",   "",    {Phoneme::K},                            1, 2 },
    // "sci" -> S ("science")
    { "s",  "c",    "+",   {Phoneme::SIL},                         1, 1 },
    // c before front vowels -> S ("city", "cell", "cycle")
    { "",   "c",    "+",   {Phoneme::S},                            1, 1 },
    // Default c -> K
    { "",   "c",    "",    {Phoneme::K},                            1, 1 },
};
extern const int g_rules_c_count = sizeof(g_rules_c) / sizeof(g_rules_c[0]);

// ========================================================================== //
//  D rules  (8 rules)
// ========================================================================== //
extern const LTSRule g_rules_d[] = {
    // "dge" -> JH ("bridge", "judge", "edge")
    { "",   "dge",  "",    {Phoneme::JH},                          1, 3 },
    // Double d
    { "",   "dd",   "",    {Phoneme::D},                           1, 2 },
    // -ed after voiceless consonant (not t) -> T ("walked", "kissed")
    { "k",  "ed",   " ",   {Phoneme::T},                           1, 2 },
    { "s",  "ed",   " ",   {Phoneme::T},                           1, 2 },
    { "p",  "ed",   " ",   {Phoneme::T},                           1, 2 },
    // -ed after t or d -> IH+D ("wanted", "needed")
    { "t",  "ed",   " ",   {Phoneme::IH, Phoneme::D},              2, 2 },
    { "d",  "ed",   " ",   {Phoneme::IH, Phoneme::D},              2, 2 },
    // Default d
    { "",   "d",    "",    {Phoneme::D},                           1, 1 },
};
extern const int g_rules_d_count = sizeof(g_rules_d) / sizeof(g_rules_d[0]);

// ========================================================================== //
//  E rules  (30 rules)
// ========================================================================== //
extern const LTSRule g_rules_e[] = {
    // Four-letter sequences
    { "",   "eigh", "",    {Phoneme::EY},                          1, 4 },
    { "",   "ence", " ",   {Phoneme::AX, Phoneme::N, Phoneme::S},  3, 4 },
    { "",   "eous", "",    {Phoneme::IY, Phoneme::AX, Phoneme::S}, 3, 4 },
    // Three-letter sequences
    { "",   "ere",  " ",   {Phoneme::IH, Phoneme::R},              2, 3 },
    { "",   "ear",  "",    {Phoneme::IH, Phoneme::R},              2, 3 },
    { "",   "ead",  " ",   {Phoneme::EH, Phoneme::D},              2, 3 },
    { "",   "ess",  " ",   {Phoneme::EH, Phoneme::S},              2, 3 },
    { "",   "est",  " ",   {Phoneme::EH, Phoneme::S, Phoneme::T},  3, 3 },
    { "",   "ent",  " ",   {Phoneme::AX, Phoneme::N, Phoneme::T},  3, 3 },
    { "",   "eir",  "",    {Phoneme::EH, Phoneme::R},              2, 3 },
    // Two-letter sequences
    { "",   "ea",   "",    {Phoneme::IY},                          1, 2 },
    { "",   "ee",   "",    {Phoneme::IY},                          1, 2 },
    { "",   "ei",   "",    {Phoneme::IY},                          1, 2 },
    { "",   "ew",   "",    {Phoneme::UW},                          1, 2 },
    { "",   "ey",   " ",   {Phoneme::IY},                          1, 2 },
    { "",   "ey",   "",    {Phoneme::EY},                          1, 2 },
    { "",   "er",   " ",   {Phoneme::ER},                          1, 2 },
    { "",   "er",   "^",   {Phoneme::ER},                          1, 2 },
    { "",   "en",   " ",   {Phoneme::AX, Phoneme::N},              2, 2 },
    { "",   "ed",   " ",   {Phoneme::D},                           1, 2 },
    // Silent final -e after consonant (most common: makes preceding vowel long)
    { "^",  "e",    " ",   {Phoneme::SIL},                        1, 1 },
    // "e" at end after vowel -> SIL ("shoe", "canoe" - not always right)
    { "#",  "e",    " ",   {Phoneme::SIL},                        1, 1 },
    // Magic-e: e_Ce -> IY ("here" handled above; this is for "eve", etc.)
    { "",   "e",    "^e ", {Phoneme::IY},                          1, 1 },
    // e before r + consonant -> ER
    { "",   "e",    "r^",  {Phoneme::ER},                          1, 1 },
    // e before r + vowel -> EH
    { "",   "e",    "r#",  {Phoneme::EH},                          1, 1 },
    // e before two consonants -> EH (short, closed syllable)
    { "",   "e",    "^^",  {Phoneme::EH},                          1, 1 },
    // e in open syllable -> IY (before single consonant + vowel)
    { "",   "e",    "^#",  {Phoneme::IY},                          1, 1 },
    // " e" at word start -> IH (unstressed prefix: "enough", "elect")
    { " ",  "e",    "",    {Phoneme::IH},                          1, 1 },
    // Default e
    { "",   "e",    "",    {Phoneme::EH},                          1, 1 },
};
extern const int g_rules_e_count = sizeof(g_rules_e) / sizeof(g_rules_e[0]);

// ========================================================================== //
//  F rules  (4 rules)
// ========================================================================== //
extern const LTSRule g_rules_f[] = {
    // "ful" suffix
    { "",   "ful",  " ",   {Phoneme::F, Phoneme::AX, Phoneme::L},  3, 3 },
    // Double f
    { "",   "ff",   "",    {Phoneme::F},                           1, 2 },
    // "f" before silent e at end -> F
    { "",   "fe",   " ",   {Phoneme::F},                           1, 2 },
    // Default f
    { "",   "f",    "",    {Phoneme::F},                           1, 1 },
};
extern const int g_rules_f_count = sizeof(g_rules_f) / sizeof(g_rules_f[0]);

// ========================================================================== //
//  G rules  (13 rules)
// ========================================================================== //
extern const LTSRule g_rules_g[] = {
    // Four-letter
    { "",   "gion", "",    {Phoneme::JH, Phoneme::AX, Phoneme::N}, 3, 4 },
    { "",   "giou", "",    {Phoneme::JH, Phoneme::AX},             2, 4 },
    // "ght" -> T (the "gh" is silent; "night", "right", "light")
    { "",   "ght",  "",    {Phoneme::T},                           1, 3 },
    // "gh" after vowel -> silent ("through", "weigh", "high")
    { "#",  "gh",   "",    {Phoneme::SIL},                        1, 2 },
    // "gh" at word start -> G ("ghost", "ghetto")
    { " ",  "gh",   "",    {Phoneme::G},                           1, 2 },
    // "gn" at word start -> N ("gnaw", "gnat")
    { " ",  "gn",   "",    {Phoneme::N},                           1, 2 },
    // "gn" at word end -> N ("sign", "design")
    { "",   "gn",   " ",   {Phoneme::N},                           1, 2 },
    // Double g
    { "",   "gg",   "",    {Phoneme::G},                           1, 2 },
    // "ge" at end -> JH ("page", "cage")
    { "#",  "ge",   " ",   {Phoneme::JH},                          1, 2 },
    // "g" before front vowels -> JH (soft g: "gem", "giant")
    // Note: many exceptions ("get", "give", "girl") - use exception dict
    { "",   "g",    "+",   {Phoneme::JH},                          1, 1 },
    // "gu" before vowel -> G ("guess", "guard", "guide")
    { "",   "gu",   "#",   {Phoneme::G},                           1, 2 },
    // "ng" is handled under N rules
    // Default g -> G (hard g)
    { "",   "g",    "",    {Phoneme::G},                           1, 1 },
};
extern const int g_rules_g_count = sizeof(g_rules_g) / sizeof(g_rules_g[0]);

// ========================================================================== //
//  H rules  (5 rules)
// ========================================================================== //
extern const LTSRule g_rules_h[] = {
    // Silent h after vowel ("oh", "ah") - vowel already consumed
    // Silent h after ex ("exhaust", "exhibit")
    { "x",  "h",    "",    {Phoneme::SIL},                        1, 1 },
    // Silent h in "rh" ("rhythm", "rhyme")
    { "r",  "h",    "",    {Phoneme::SIL},                        1, 1 },
    // Silent h after g (gh handled under G rules, but if h reached alone)
    { "g",  "h",    "",    {Phoneme::SIL},                        1, 1 },
    // "h" before vowel -> HH
    { "",   "h",    "#",   {Phoneme::HH},                          1, 1 },
    // Default h
    { "",   "h",    "",    {Phoneme::HH},                          1, 1 },
};
extern const int g_rules_h_count = sizeof(g_rules_h) / sizeof(g_rules_h[0]);

// ========================================================================== //
//  I rules  (28 rules)
// ========================================================================== //
extern const LTSRule g_rules_i[] = {
    // Four-letter sequences
    { "",   "ious", "",    {Phoneme::IY, Phoneme::AX, Phoneme::S}, 3, 4 },
    { "",   "ible", "",    {Phoneme::AX, Phoneme::B, Phoneme::AX, Phoneme::L}, 4, 4 },
    // Three-letter sequences
    { "",   "igh",  "",    {Phoneme::AY},                          1, 3 },
    { "",   "ild",  " ",   {Phoneme::AY, Phoneme::L, Phoneme::D},  3, 3 },
    { "",   "ind",  " ",   {Phoneme::AY, Phoneme::N, Phoneme::D},  3, 3 },
    { "",   "ign",  " ",   {Phoneme::AY, Phoneme::N},              2, 3 },
    { "",   "ire",  " ",   {Phoneme::AY, Phoneme::R},              2, 3 },
    { "",   "ire",  "",    {Phoneme::AY, Phoneme::ER},             2, 3 },
    { "",   "ine",  " ",   {Phoneme::AY, Phoneme::N},              2, 3 },
    { "",   "ite",  " ",   {Phoneme::AY, Phoneme::T},              2, 3 },
    { "",   "ive",  " ",   {Phoneme::IH, Phoneme::V},              2, 3 },
    { "",   "ize",  " ",   {Phoneme::AY, Phoneme::Z},              2, 3 },
    { "",   "ice",  " ",   {Phoneme::AY, Phoneme::S},              2, 3 },
    { "",   "ide",  " ",   {Phoneme::AY, Phoneme::D},              2, 3 },
    { "",   "ile",  " ",   {Phoneme::AY, Phoneme::L},              2, 3 },
    { "",   "ief",  "",    {Phoneme::IY, Phoneme::F},              2, 3 },
    { "",   "ied",  " ",   {Phoneme::AY, Phoneme::D},              2, 3 },
    { "",   "ies",  " ",   {Phoneme::IY, Phoneme::Z},              2, 3 },
    // Two-letter sequences
    { "",   "ir",   "^",   {Phoneme::ER},                          1, 2 },
    { "",   "ir",   " ",   {Phoneme::ER},                          1, 2 },
    { "",   "ie",   " ",   {Phoneme::IY},                          1, 2 },
    // Magic-e: i_Ce -> AY ("time", "like", "mile")
    { "",   "i",    "^e ", {Phoneme::AY},                          1, 1 },
    // "i" before nd -> AY ("find", "kind", "mind")
    { "",   "i",    "nd",  {Phoneme::AY},                          1, 1 },
    // "i" before ld -> AY ("wild", "child")
    { "",   "i",    "ld",  {Phoneme::AY},                          1, 1 },
    // "i" before r + consonant -> ER
    { "",   "i",    "r^",  {Phoneme::ER},                          1, 1 },
    // "i" before two consonants -> IH (closed syllable)
    { "",   "i",    "^^",  {Phoneme::IH},                          1, 1 },
    // "i" in open syllable -> AY (before single consonant + vowel)
    { "",   "i",    "^#",  {Phoneme::AY},                          1, 1 },
    // Default i
    { "",   "i",    "",    {Phoneme::IH},                          1, 1 },
};
extern const int g_rules_i_count = sizeof(g_rules_i) / sizeof(g_rules_i[0]);

// ========================================================================== //
//  J rules  (1 rule)
// ========================================================================== //
extern const LTSRule g_rules_j[] = {
    // Default j -> JH
    { "",   "j",    "",    {Phoneme::JH},                          1, 1 },
};
extern const int g_rules_j_count = sizeof(g_rules_j) / sizeof(g_rules_j[0]);

// ========================================================================== //
//  K rules  (3 rules)
// ========================================================================== //
extern const LTSRule g_rules_k[] = {
    // "kn" at word start -> N ("know", "knee", "knife", "knight")
    { " ",  "kn",   "",    {Phoneme::N},                           1, 2 },
    // "kk" -> K
    { "",   "kk",   "",    {Phoneme::K},                           1, 2 },
    // Default k
    { "",   "k",    "",    {Phoneme::K},                           1, 1 },
};
extern const int g_rules_k_count = sizeof(g_rules_k) / sizeof(g_rules_k[0]);

// ========================================================================== //
//  L rules  (10 rules)
// ========================================================================== //
extern const LTSRule g_rules_l[] = {
    // Silent l contexts
    { "ou", "ld",   " ",   {Phoneme::D},                           1, 2 },  // "would", "could", "should"
    { "a",  "lk",   "",    {Phoneme::K},                           1, 2 },  // "walk", "talk", "chalk"
    { "a",  "lm",   " ",   {Phoneme::M},                           1, 2 },  // "calm", "palm", "balm"
    { "a",  "lf",   " ",   {Phoneme::F},                           1, 2 },  // "half", "calf"
    { "a",  "lf",   "",    {Phoneme::F},                           1, 2 },
    // Double l
    { "",   "ll",   "",    {Phoneme::L},                           1, 2 },
    // "-ly" suffix
    { "",   "ly",   " ",   {Phoneme::L, Phoneme::IY},              2, 2 },
    // "-le" at word end -> AX+L ("table", "little", "people")
    { "^",  "le",   " ",   {Phoneme::AX, Phoneme::L},              2, 2 },
    // "-less" suffix
    { "",   "less", " ",   {Phoneme::L, Phoneme::AX, Phoneme::S},  3, 4 },
    // Default l
    { "",   "l",    "",    {Phoneme::L},                           1, 1 },
};
extern const int g_rules_l_count = sizeof(g_rules_l) / sizeof(g_rules_l[0]);

// ========================================================================== //
//  M rules  (5 rules)
// ========================================================================== //
extern const LTSRule g_rules_m[] = {
    // "mb" at end -> M ("lamb", "climb", "bomb", "thumb")
    { "",   "mb",   " ",   {Phoneme::M},                           1, 2 },
    // "mn" at end -> M ("autumn", "hymn", "column")
    { "",   "mn",   " ",   {Phoneme::M},                           1, 2 },
    // Double m
    { "",   "mm",   "",    {Phoneme::M},                           1, 2 },
    // "-ment" suffix
    { "",   "ment", " ",   {Phoneme::M, Phoneme::AX, Phoneme::N, Phoneme::T}, 4, 4 },
    // Default m
    { "",   "m",    "",    {Phoneme::M},                           1, 1 },
};
extern const int g_rules_m_count = sizeof(g_rules_m) / sizeof(g_rules_m[0]);

// ========================================================================== //
//  N rules  (9 rules)
// ========================================================================== //
extern const LTSRule g_rules_n[] = {
    // Three-letter
    { "",   "nge",  " ",   {Phoneme::N, Phoneme::JH},              2, 3 },
    { "",   "nce",  " ",   {Phoneme::N, Phoneme::S},               2, 3 },
    // "nk" -> NG+K ("think", "bank", "drink")
    { "",   "nk",   "",    {Phoneme::NG, Phoneme::K},              2, 2 },
    // "ng" at word end -> NG ("sing", "long", "ring")
    { "",   "ng",   " ",   {Phoneme::NG},                          1, 2 },
    // "ng" before another consonant -> NG ("length", "strength")
    { "",   "ng",   "^",   {Phoneme::NG},                          1, 2 },
    // "ng" before vowel -> NG+G ("finger", "anger")
    { "",   "ng",   "#",   {Phoneme::NG, Phoneme::G},              2, 2 },
    // Double n
    { "",   "nn",   "",    {Phoneme::N},                           1, 2 },
    // "-ness" suffix
    { "",   "ness", " ",   {Phoneme::N, Phoneme::AX, Phoneme::S},  3, 4 },
    // Default n
    { "",   "n",    "",    {Phoneme::N},                           1, 1 },
};
extern const int g_rules_n_count = sizeof(g_rules_n) / sizeof(g_rules_n[0]);

// ========================================================================== //
//  O rules  (40 rules)
// ========================================================================== //
extern const LTSRule g_rules_o[] = {
    // Five-letter
    { "",   "other", "",   {Phoneme::AH, Phoneme::DH, Phoneme::ER}, 3, 5 },
    // Four-letter sequences
    { "",   "ough", "t",   {Phoneme::AO},                          1, 4 },  // "thought", "bought"
    { "",   "ough", "",    {Phoneme::AH, Phoneme::F},              2, 4 },  // "rough", "tough"
    { "",   "ould", " ",   {Phoneme::UH, Phoneme::D},              2, 4 },  // "would", "could"
    // Three-letter sequences
    { "",   "oor",  " ",   {Phoneme::AO, Phoneme::R},              2, 3 },  // "door", "floor"
    { "",   "our",  " ",   {Phoneme::AO, Phoneme::R},              2, 3 },
    { "",   "ous",  " ",   {Phoneme::AX, Phoneme::S},              2, 3 },
    { "",   "ous",  "",    {Phoneme::AX, Phoneme::S},              2, 3 },
    { "",   "ore",  " ",   {Phoneme::AO, Phoneme::R},              2, 3 },
    { "",   "ose",  " ",   {Phoneme::OW, Phoneme::Z},              2, 3 },
    { "",   "ote",  " ",   {Phoneme::OW, Phoneme::T},              2, 3 },
    { "",   "ove",  " ",   {Phoneme::AH, Phoneme::V},              2, 3 },
    { "",   "oke",  " ",   {Phoneme::OW, Phoneme::K},              2, 3 },
    { "",   "ole",  " ",   {Phoneme::OW, Phoneme::L},              2, 3 },
    { "",   "ome",  " ",   {Phoneme::AH, Phoneme::M},              2, 3 },
    { "",   "ope",  " ",   {Phoneme::OW, Phoneme::P},              2, 3 },
    { "",   "one",  " ",   {Phoneme::AH, Phoneme::N},              2, 3 },
    // "oo" + specific consonants
    { "",   "ood",  " ",   {Phoneme::UH, Phoneme::D},              2, 3 },  // "good", "wood"
    { "",   "ook",  " ",   {Phoneme::UH, Phoneme::K},              2, 3 },  // "book", "cook"
    { "",   "oof",  " ",   {Phoneme::UW, Phoneme::F},              2, 3 },  // "roof", "proof"
    { "",   "ool",  " ",   {Phoneme::UW, Phoneme::L},              2, 3 },  // "pool", "cool"
    { "",   "oom",  " ",   {Phoneme::UW, Phoneme::M},              2, 3 },  // "room", "doom"
    { "",   "oon",  " ",   {Phoneme::UW, Phoneme::N},              2, 3 },  // "moon", "noon"
    { "",   "oo",   "",    {Phoneme::UW},                          1, 2 },
    // Digraphs
    { "",   "ou",   "",    {Phoneme::AW},                          1, 2 },
    { "",   "ow",   "n",   {Phoneme::AW},                          1, 2 },
    { "",   "ow",   "l",   {Phoneme::AW},                          1, 2 },
    { "",   "ow",   "er",  {Phoneme::AW},                          1, 2 },
    { "",   "ow",   "d",   {Phoneme::AW},                          1, 2 },
    { "",   "ow",   " ",   {Phoneme::OW},                          1, 2 },
    { "",   "ow",   "",    {Phoneme::OW},                          1, 2 },
    { "",   "oy",   "",    {Phoneme::OY},                          1, 2 },
    { "",   "oi",   "",    {Phoneme::OY},                          1, 2 },
    { "",   "oa",   "",    {Phoneme::OW},                          1, 2 },
    { "",   "or",   "",    {Phoneme::AO, Phoneme::R},              2, 2 },
    // Magic-e: o_Ce -> OW ("home", "bone", "note")
    { "",   "o",    "^e ", {Phoneme::OW},                          1, 1 },
    // "o" before r -> AO
    { "",   "o",    "r",   {Phoneme::AO},                          1, 1 },
    // "o" in open syllable -> OW (before single consonant + vowel)
    { "",   "o",    "^#",  {Phoneme::OW},                          1, 1 },
    // "o" before two consonants -> AA
    { "",   "o",    "^^",  {Phoneme::AA},                          1, 1 },
    // Default o
    { "",   "o",    "",    {Phoneme::AA},                          1, 1 },
};
extern const int g_rules_o_count = sizeof(g_rules_o) / sizeof(g_rules_o[0]);

// ========================================================================== //
//  P rules  (7 rules)
// ========================================================================== //
extern const LTSRule g_rules_p[] = {
    // "ph" -> F ("phone", "photo", "graph")
    { "",   "ph",   "",    {Phoneme::F},                           1, 2 },
    // "pp" -> P
    { "",   "pp",   "",    {Phoneme::P},                           1, 2 },
    // "pn" at word start -> N ("pneumonia", "pneumatic")
    { " ",  "pn",   "",    {Phoneme::N},                           1, 2 },
    // "ps" at word start -> S ("psychology", "psalm", "pseudo")
    { " ",  "ps",   "",    {Phoneme::S},                           1, 2 },
    // "pt" at word start -> T ("pterodactyl", "ptolemy")
    { " ",  "pt",   "",    {Phoneme::T},                           1, 2 },
    // Silent p before final consonant in some borrowed words
    { "",   "pt",   " ",   {Phoneme::T},                           1, 2 },
    // Default p
    { "",   "p",    "",    {Phoneme::P},                           1, 1 },
};
extern const int g_rules_p_count = sizeof(g_rules_p) / sizeof(g_rules_p[0]);

// ========================================================================== //
//  Q rules  (3 rules)
// ========================================================================== //
extern const LTSRule g_rules_q[] = {
    // "que" at end -> K ("technique", "unique", "antique")
    { "",   "que",  " ",   {Phoneme::K},                           1, 3 },
    // "qu" -> K+W ("queen", "question", "quick")
    { "",   "qu",   "",    {Phoneme::K, Phoneme::W},               2, 2 },
    // Default q -> K (rare without u)
    { "",   "q",    "",    {Phoneme::K},                           1, 1 },
};
extern const int g_rules_q_count = sizeof(g_rules_q) / sizeof(g_rules_q[0]);

// ========================================================================== //
//  R rules  (3 rules)
// ========================================================================== //
extern const LTSRule g_rules_r[] = {
    // Double r
    { "",   "rr",   "",    {Phoneme::R},                           1, 2 },
    // "re" at word end -> ER ("fire", "desire" - but careful with silent e)
    { "#",  "re",   " ",   {Phoneme::R},                           1, 2 },
    // Default r
    { "",   "r",    "",    {Phoneme::R},                           1, 1 },
};
extern const int g_rules_r_count = sizeof(g_rules_r) / sizeof(g_rules_r[0]);

// ========================================================================== //
//  S rules  (16 rules)
// ========================================================================== //
extern const LTSRule g_rules_s[] = {
    // Four-letter
    { "#",  "sion", "",    {Phoneme::ZH, Phoneme::AX, Phoneme::N}, 3, 4 },
    { "^",  "sion", "",    {Phoneme::SH, Phoneme::AX, Phoneme::N}, 3, 4 },
    { "",   "sion", "",    {Phoneme::SH, Phoneme::AX, Phoneme::N}, 3, 4 },
    { "",   "sure", " ",   {Phoneme::SH, Phoneme::ER},             2, 4 },
    { "",   "sure", "",    {Phoneme::SH, Phoneme::ER},             2, 4 },
    { "",   "sual", "",    {Phoneme::ZH, Phoneme::UW, Phoneme::AX, Phoneme::L}, 4, 4 },
    // "sch" -> SK ("school", "scheme")
    { "",   "sch",  "",    {Phoneme::S, Phoneme::K},               2, 3 },
    // Two-letter
    { "",   "sh",   "",    {Phoneme::SH},                          1, 2 },
    { "",   "ss",   "",    {Phoneme::S},                           1, 2 },
    // "-sm" at end -> Z+AX+M ("organism", "mechanism")
    { "",   "sm",   " ",   {Phoneme::Z, Phoneme::AX, Phoneme::M},  3, 2 },
    // "s" between vowels -> Z ("rose", "music", "reason")
    { "#",  "s",    "#",   {Phoneme::Z},                           1, 1 },
    // "s" at end after vowel -> Z ("is", "was", "has")
    { "#",  "s",    " ",   {Phoneme::Z},                           1, 1 },
    // "s" at end after voiced consonant -> Z
    { "n",  "s",    " ",   {Phoneme::Z},                           1, 1 },
    { "l",  "s",    " ",   {Phoneme::Z},                           1, 1 },
    { "r",  "s",    " ",   {Phoneme::Z},                           1, 1 },
    // Default s
    { "",   "s",    "",    {Phoneme::S},                           1, 1 },
};
extern const int g_rules_s_count = sizeof(g_rules_s) / sizeof(g_rules_s[0]);

// ========================================================================== //
//  T rules  (17 rules)
// ========================================================================== //
extern const LTSRule g_rules_t[] = {
    // Four-letter
    { "",   "tion", "",    {Phoneme::SH, Phoneme::AX, Phoneme::N}, 3, 4 },
    { "",   "tial", "",    {Phoneme::SH, Phoneme::AX, Phoneme::L}, 3, 4 },
    { "",   "tian", "",    {Phoneme::SH, Phoneme::AX, Phoneme::N}, 3, 4 },
    { "",   "tiou", "",    {Phoneme::SH, Phoneme::AX},             2, 4 },
    { "",   "ture", "",    {Phoneme::CH, Phoneme::ER},             2, 4 },
    { "",   "that", " ",   {Phoneme::DH, Phoneme::AE, Phoneme::T}, 3, 4 },
    // Three-letter
    { "",   "tch",  "",    {Phoneme::CH},                          1, 3 },
    { " ",  "the",  " ",   {Phoneme::DH, Phoneme::AX},             2, 3 },
    { "",   "the",  "",    {Phoneme::DH, Phoneme::AX},             2, 3 },
    // Two-letter: "th" rules
    { "",   "th",   "+",   {Phoneme::TH},                          1, 2 },
    { "",   "th",   "#",   {Phoneme::DH},                          1, 2 },
    { "#",  "th",   " ",   {Phoneme::TH},                          1, 2 },  // "bath", "math"
    { "",   "th",   "",    {Phoneme::TH},                          1, 2 },
    // Double t
    { "",   "tt",   "",    {Phoneme::T},                           1, 2 },
    // Flap: t between vowels (American English: "water", "butter")
    { "#",  "t",    "#",   {Phoneme::DX},                          1, 1 },
    // "t" at end after s -> T (already default)
    // Default t
    { "",   "t",    "",    {Phoneme::T},                           1, 1 },
};
extern const int g_rules_t_count = sizeof(g_rules_t) / sizeof(g_rules_t[0]);

// ========================================================================== //
//  U rules  (19 rules)
// ========================================================================== //
extern const LTSRule g_rules_u[] = {
    // Three-letter sequences
    { "",   "ure",  " ",   {Phoneme::ER},                          1, 3 },
    { "",   "ute",  " ",   {Phoneme::UW, Phoneme::T},              2, 3 },
    { "",   "use",  " ",   {Phoneme::UW, Phoneme::Z},              2, 3 },
    { "",   "uge",  " ",   {Phoneme::UW, Phoneme::JH},             2, 3 },
    { "",   "ule",  " ",   {Phoneme::UW, Phoneme::L},              2, 3 },
    { "",   "ube",  " ",   {Phoneme::UW, Phoneme::B},              2, 3 },
    { "",   "uck",  "",    {Phoneme::AH, Phoneme::K},              2, 3 },
    { "",   "ung",  "",    {Phoneme::AH, Phoneme::NG},             2, 3 },
    { "",   "unk",  "",    {Phoneme::AH, Phoneme::NG, Phoneme::K}, 3, 3 },
    { "",   "ush",  "",    {Phoneme::AH, Phoneme::SH},             2, 3 },
    // Two-letter sequences
    { "",   "ur",   "^",   {Phoneme::ER},                          1, 2 },
    { "",   "ur",   " ",   {Phoneme::ER},                          1, 2 },
    { "",   "ue",   " ",   {Phoneme::UW},                          1, 2 },
    { "",   "ue",   "",    {Phoneme::UW},                          1, 2 },
    { "",   "ui",   "",    {Phoneme::UW, Phoneme::IY},             2, 2 },
    // Magic-e: u_Ce -> UW ("mute", "cute", "tube")
    { "",   "u",    "^e ", {Phoneme::UW},                          1, 1 },
    // "u" before r + consonant -> ER
    { "",   "u",    "r^",  {Phoneme::ER},                          1, 1 },
    // "u" in open syllable -> UW (before single consonant + vowel)
    { "",   "u",    "^#",  {Phoneme::UW},                          1, 1 },
    // Default u
    { "",   "u",    "",    {Phoneme::AH},                          1, 1 },
};
extern const int g_rules_u_count = sizeof(g_rules_u) / sizeof(g_rules_u[0]);

// ========================================================================== //
//  V rules  (3 rules)
// ========================================================================== //
extern const LTSRule g_rules_v[] = {
    // Double v (rare in English)
    { "",   "vv",   "",    {Phoneme::V},                           1, 2 },
    // "ve" at end of word ("have", "give" - v is sounded, e is silent)
    { "",   "ve",   " ",   {Phoneme::V},                           1, 2 },
    // Default v
    { "",   "v",    "",    {Phoneme::V},                           1, 1 },
};
extern const int g_rules_v_count = sizeof(g_rules_v) / sizeof(g_rules_v[0]);

// ========================================================================== //
//  W rules  (7 rules)
// ========================================================================== //
extern const LTSRule g_rules_w[] = {
    // "wr" at word start -> R ("write", "wrong", "wrap", "wrist")
    { " ",  "wr",   "",    {Phoneme::R},                           1, 2 },
    // "wh" at word start -> W ("what", "when", "where", "why", "which")
    { " ",  "wh",   "",    {Phoneme::W},                           1, 2 },
    // "w" before r (not at start) -> silent
    { "",   "w",    "r",   {Phoneme::SIL},                        1, 1 },
    // "w" at end of word after vowel -> silent (part of vowel digraph: "aw", "ow", "ew")
    { "#",  "w",    " ",   {Phoneme::SIL},                        1, 1 },
    // "w" before another consonant -> silent (e.g., "two", "sword" sometimes)
    { "",   "w",    "^",   {Phoneme::W},                           1, 1 },
    // "w" before vowel -> W
    { "",   "w",    "#",   {Phoneme::W},                           1, 1 },
    // Default w
    { "",   "w",    "",    {Phoneme::W},                           1, 1 },
};
extern const int g_rules_w_count = sizeof(g_rules_w) / sizeof(g_rules_w[0]);

// ========================================================================== //
//  X rules  (4 rules)
// ========================================================================== //
extern const LTSRule g_rules_x[] = {
    // "x" at start of word -> Z ("xylophone", "xenon")
    { " ",  "x",    "",    {Phoneme::Z},                           1, 1 },
    // "x" between vowels -> G+Z ("exam", "exist", "exact")
    { "#",  "x",    "#",   {Phoneme::G, Phoneme::Z},               2, 1 },
    // "x" after e at word start -> G+Z ("example", "examine")
    { " e", "x",    "",    {Phoneme::G, Phoneme::Z},               2, 1 },
    // Default x -> K+S ("box", "fox", "mix", "tax")
    { "",   "x",    "",    {Phoneme::K, Phoneme::S},               2, 1 },
};
extern const int g_rules_x_count = sizeof(g_rules_x) / sizeof(g_rules_x[0]);

// ========================================================================== //
//  Y rules  (7 rules)
// ========================================================================== //
extern const LTSRule g_rules_y[] = {
    // "y" at word start before vowel -> Y consonant ("yes", "you", "year")
    { " ",  "y",    "#",   {Phoneme::Y},                           1, 1 },
    // "-ying" -> AY+IH+NG ("dying", "lying")
    { "",   "ying", " ",   {Phoneme::AY, Phoneme::IH, Phoneme::NG}, 3, 4 },
    // "-yer" -> ER
    { "",   "yer",  " ",   {Phoneme::Y, Phoneme::ER},              2, 3 },
    // "-y" at end of word after consonant -> IY ("happy", "city", "baby")
    { "^",  "y",    " ",   {Phoneme::IY},                          1, 1 },
    // "-y" at end of single-syllable word -> AY ("my", "by", "try", "fly")
    { " ^", "y",    " ",   {Phoneme::AY},                          1, 1 },
    // "y" as vowel between consonants -> IH ("gym", "myth", "symbol")
    { "^",  "y",    "^",   {Phoneme::IH},                          1, 1 },
    // Default y -> IH (acts as vowel in unknown contexts)
    { "",   "y",    "",    {Phoneme::IH},                          1, 1 },
};
extern const int g_rules_y_count = sizeof(g_rules_y) / sizeof(g_rules_y[0]);

// ========================================================================== //
//  Z rules  (4 rules)
// ========================================================================== //
extern const LTSRule g_rules_z[] = {
    // "zz" -> Z ("buzz", "jazz", "fizz")
    { "",   "zz",   "",    {Phoneme::Z},                           1, 2 },
    // "ze" at end -> Z ("freeze", "breeze")
    { "",   "ze",   " ",   {Phoneme::Z},                           1, 2 },
    // "z" between vowels -> Z
    { "#",  "z",    "#",   {Phoneme::Z},                           1, 1 },
    // Default z
    { "",   "z",    "",    {Phoneme::Z},                           1, 1 },
};
extern const int g_rules_z_count = sizeof(g_rules_z) / sizeof(g_rules_z[0]);

} // namespace velovoice
