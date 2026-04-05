#pragma once
#include "phoneme.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace velovoice {

struct LTSRule {
    const char* left_context;
    const char* grapheme;
    const char* right_context;
    Phoneme phonemes[4];
    uint8_t num_phonemes;
    uint8_t grapheme_len;
};

class LetterToPhoneme {
public:
    LetterToPhoneme();

    // Convert a word to phoneme sequence
    std::vector<Phoneme> WordToPhonemes(const std::wstring& word);

    // Add exception dictionary entry
    void AddException(const std::wstring& word, const std::vector<Phoneme>& phonemes);

private:
    // Exception dictionary (word -> phoneme list)
    std::unordered_map<std::wstring, std::vector<Phoneme>> m_exceptions;

    // Rule tables indexed by first letter (a-z)
    const LTSRule* m_rules[26];
    int m_rule_counts[26];

    void InitRules();
    void InitExceptions();

    bool MatchLeftContext(const std::string& word, int pos, const char* pattern);
    bool MatchRightContext(const std::string& word, int pos, const char* pattern);
};

} // namespace velovoice
