#pragma once
#include <string>
#include <cstdint>

namespace velovoice {

// UTF-16 to narrow ASCII (lossy - for LTS rule matching)
std::string WideToNarrow(const std::wstring& wide);

// Narrow to wide
std::wstring NarrowToWide(const std::string& narrow);

// Check if character is an English letter
bool IsAlphaASCII(wchar_t ch);

// Check if character is a digit
bool IsDigitASCII(wchar_t ch);

} // namespace velovoice
