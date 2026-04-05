#include "phoneme.h"

namespace velovoice {

// Static phoneme info table
static const PhonemeInfo g_phoneme_info[] = {
    // id,        arpabet, ipa,    flags,                                           default_dur, min_dur
    { Phoneme::SIL,   "SIL",  "",     0,                                                0,          0 },
    { Phoneme::PAUSE, "PAU",  "",     0,                                                50,         5 },

    // Vowels
    { Phoneme::IY,  "IY", "i:",  PH_VOICED|PH_VOWEL|PH_SONORANT,                     160, 20 },
    { Phoneme::IH,  "IH", "\xC9\xAA",  PH_VOICED|PH_VOWEL|PH_SONORANT,              130, 18 },
    { Phoneme::EY,  "EY", "e\xC9\xAA", PH_VOICED|PH_VOWEL|PH_SONORANT|PH_DIPHTHONG, 170, 25 },
    { Phoneme::EH,  "EH", "\xC9\x9B",  PH_VOICED|PH_VOWEL|PH_SONORANT,              130, 18 },
    { Phoneme::AE,  "AE", "\xC3\xA6",  PH_VOICED|PH_VOWEL|PH_SONORANT,              150, 20 },
    { Phoneme::AA,  "AA", "\xC9\x91:",  PH_VOICED|PH_VOWEL|PH_SONORANT,              160, 20 },
    { Phoneme::AO,  "AO", "\xC9\x94:",  PH_VOICED|PH_VOWEL|PH_SONORANT,              160, 20 },
    { Phoneme::OW,  "OW", "o\xCA\x8A",  PH_VOICED|PH_VOWEL|PH_SONORANT|PH_DIPHTHONG, 170, 25 },
    { Phoneme::UH,  "UH", "\xCA\x8A",   PH_VOICED|PH_VOWEL|PH_SONORANT,              130, 18 },
    { Phoneme::UW,  "UW", "u:",   PH_VOICED|PH_VOWEL|PH_SONORANT,                    160, 20 },
    { Phoneme::AH,  "AH", "\xCA\x8C",   PH_VOICED|PH_VOWEL|PH_SONORANT,              130, 18 },
    { Phoneme::AX,  "AX", "\xC9\x99",   PH_VOICED|PH_VOWEL|PH_SONORANT,              100, 15 },
    { Phoneme::ER,  "ER", "\xC9\x9D:",  PH_VOICED|PH_VOWEL|PH_SONORANT,              150, 20 },

    // Diphthongs
    { Phoneme::AY,  "AY", "a\xC9\xAA",  PH_VOICED|PH_VOWEL|PH_SONORANT|PH_DIPHTHONG, 180, 28 },
    { Phoneme::AW,  "AW", "a\xCA\x8A",  PH_VOICED|PH_VOWEL|PH_SONORANT|PH_DIPHTHONG, 180, 28 },
    { Phoneme::OY,  "OY", "\xC9\x94\xC9\xAA", PH_VOICED|PH_VOWEL|PH_SONORANT|PH_DIPHTHONG, 180, 28 },

    // Stops
    { Phoneme::P,   "P",  "p",    PH_CONSONANT|PH_STOP,                               80, 12 },
    { Phoneme::B,   "B",  "b",    PH_VOICED|PH_CONSONANT|PH_STOP,                     80, 12 },
    { Phoneme::T,   "T",  "t",    PH_CONSONANT|PH_STOP,                               75, 10 },
    { Phoneme::D,   "D",  "d",    PH_VOICED|PH_CONSONANT|PH_STOP,                     75, 10 },
    { Phoneme::K,   "K",  "k",    PH_CONSONANT|PH_STOP,                               80, 12 },
    { Phoneme::G,   "G",  "g",    PH_VOICED|PH_CONSONANT|PH_STOP,                     80, 12 },

    // Fricatives
    { Phoneme::F,   "F",  "f",    PH_CONSONANT|PH_FRICATIVE,                          100, 15 },
    { Phoneme::V,   "V",  "v",    PH_VOICED|PH_CONSONANT|PH_FRICATIVE,                90, 15 },
    { Phoneme::TH,  "TH", "\xCE\xB8",  PH_CONSONANT|PH_FRICATIVE,                    100, 15 },
    { Phoneme::DH,  "DH", "\xC3\xB0",  PH_VOICED|PH_CONSONANT|PH_FRICATIVE,          80, 12 },
    { Phoneme::S,   "S",  "s",    PH_CONSONANT|PH_FRICATIVE|PH_SIBILANT,              110, 18 },
    { Phoneme::Z,   "Z",  "z",    PH_VOICED|PH_CONSONANT|PH_FRICATIVE|PH_SIBILANT,   100, 15 },
    { Phoneme::SH,  "SH", "\xCA\x83",  PH_CONSONANT|PH_FRICATIVE|PH_SIBILANT,        120, 18 },
    { Phoneme::ZH,  "ZH", "\xCA\x92",  PH_VOICED|PH_CONSONANT|PH_FRICATIVE|PH_SIBILANT, 100, 15 },
    { Phoneme::HH,  "HH", "h",    PH_CONSONANT|PH_FRICATIVE,                          80, 10 },

    // Affricates
    { Phoneme::CH,  "CH", "t\xCA\x83",  PH_CONSONANT|PH_AFFRICATE|PH_SIBILANT,       120, 18 },
    { Phoneme::JH,  "JH", "d\xCA\x92",  PH_VOICED|PH_CONSONANT|PH_AFFRICATE|PH_SIBILANT, 120, 18 },

    // Nasals
    { Phoneme::M,   "M",  "m",    PH_VOICED|PH_CONSONANT|PH_NASAL|PH_SONORANT,       80, 15 },
    { Phoneme::N,   "N",  "n",    PH_VOICED|PH_CONSONANT|PH_NASAL|PH_SONORANT,       75, 15 },
    { Phoneme::NG,  "NG", "\xC5\x8B",  PH_VOICED|PH_CONSONANT|PH_NASAL|PH_SONORANT,  80, 15 },

    // Liquids and glides
    { Phoneme::L,   "L",  "l",    PH_VOICED|PH_CONSONANT|PH_LIQUID|PH_SONORANT,       70, 12 },
    { Phoneme::R,   "R",  "\xC9\xB9",  PH_VOICED|PH_CONSONANT|PH_LIQUID|PH_SONORANT,  70, 12 },
    { Phoneme::W,   "W",  "w",    PH_VOICED|PH_CONSONANT|PH_GLIDE|PH_SONORANT,        60, 10 },
    { Phoneme::Y,   "Y",  "j",    PH_VOICED|PH_CONSONANT|PH_GLIDE|PH_SONORANT,        60, 10 },

    // Flap
    { Phoneme::DX,  "DX", "\xC9\xBE",  PH_VOICED|PH_CONSONANT|PH_SONORANT,           30, 8 },

    // Glottal stop
    { Phoneme::Q,   "Q",  "\xCA\x94",  PH_CONSONANT|PH_STOP,                          30, 8 },
};

const PhonemeInfo& GetPhonemeInfo(Phoneme ph) {
    int idx = static_cast<int>(ph);
    if (idx < 0 || idx >= static_cast<int>(Phoneme::NUM_PHONEMES)) {
        return g_phoneme_info[0]; // return SIL for invalid
    }
    return g_phoneme_info[idx];
}

bool IsVoiced(Phoneme ph)    { return (GetPhonemeInfo(ph).flags & PH_VOICED) != 0; }
bool IsVowel(Phoneme ph)     { return (GetPhonemeInfo(ph).flags & PH_VOWEL) != 0; }
bool IsConsonant(Phoneme ph) { return (GetPhonemeInfo(ph).flags & PH_CONSONANT) != 0; }
bool IsStop(Phoneme ph)      { return (GetPhonemeInfo(ph).flags & PH_STOP) != 0; }
bool IsFricative(Phoneme ph) { return (GetPhonemeInfo(ph).flags & PH_FRICATIVE) != 0; }
bool IsNasal(Phoneme ph)     { return (GetPhonemeInfo(ph).flags & PH_NASAL) != 0; }
bool IsSonorant(Phoneme ph)  { return (GetPhonemeInfo(ph).flags & PH_SONORANT) != 0; }
bool IsSilence(Phoneme ph)   { return ph == Phoneme::SIL || ph == Phoneme::PAUSE; }

} // namespace velovoice
