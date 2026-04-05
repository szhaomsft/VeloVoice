#pragma once
#include <cstdint>

namespace velovoice {

// Phoneme inventory for American English (ARPABET-based)
enum class Phoneme : uint8_t {
    // Silence and boundaries
    SIL = 0,
    PAUSE,

    // Vowels (monophthongs)
    IY,   // "feel"
    IH,   // "fill"
    EY,   // "ate"
    EH,   // "pet"
    AE,   // "cat"
    AA,   // "father"
    AO,   // "dog"
    OW,   // "go"
    UH,   // "book"
    UW,   // "too"
    AH,   // "cut"
    AX,   // "ago" (schwa)
    ER,   // "fur"

    // Diphthongs
    AY,   // "bite"
    AW,   // "foul"
    OY,   // "toy"

    // Stops
    P,    // "put"
    B,    // "big"
    T,    // "talk"
    D,    // "dig"
    K,    // "cut"
    G,    // "gut"

    // Fricatives
    F,    // "fork"
    V,    // "vat"
    TH,   // "thin"
    DH,   // "then"
    S,    // "sit"
    Z,    // "zap"
    SH,   // "she"
    ZH,   // "pleasure"
    HH,   // "help"

    // Affricates
    CH,   // "chin"
    JH,   // "joy"

    // Nasals
    M,    // "mat"
    N,    // "no"
    NG,   // "sing"

    // Liquids and glides
    L,    // "lid"
    R,    // "red"
    W,    // "with"
    Y,    // "yard"

    // Flap
    DX,   // "butter" (American flap)

    // Glottal stop
    Q,    // glottal stop

    NUM_PHONEMES
};

// Phoneme classification flags
enum PhonemeFlags : uint16_t {
    PH_VOICED     = 0x0001,
    PH_VOWEL      = 0x0002,
    PH_CONSONANT  = 0x0004,
    PH_STOP       = 0x0008,
    PH_FRICATIVE  = 0x0010,
    PH_NASAL      = 0x0020,
    PH_LIQUID     = 0x0040,
    PH_GLIDE      = 0x0080,
    PH_AFFRICATE  = 0x0100,
    PH_DIPHTHONG  = 0x0200,
    PH_SONORANT   = 0x0400,
    PH_SIBILANT   = 0x0800,
};

struct PhonemeInfo {
    Phoneme id;
    const char* arpabet;
    const char* ipa;
    uint16_t flags;
    uint16_t default_dur_ms;  // at 1x speed
    uint16_t min_dur_ms;      // absolute minimum (for max speed)
};

// Get info for a phoneme
const PhonemeInfo& GetPhonemeInfo(Phoneme ph);

// Query helpers
bool IsVoiced(Phoneme ph);
bool IsVowel(Phoneme ph);
bool IsConsonant(Phoneme ph);
bool IsStop(Phoneme ph);
bool IsFricative(Phoneme ph);
bool IsNasal(Phoneme ph);
bool IsSonorant(Phoneme ph);
bool IsSilence(Phoneme ph);

} // namespace velovoice
