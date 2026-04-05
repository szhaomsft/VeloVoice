#include "string_util.h"

namespace velovoice {

std::string WideToNarrow(const std::wstring& wide) {
    std::string result;
    result.reserve(wide.size());
    for (wchar_t wc : wide) {
        if (wc < 128) result += static_cast<char>(wc);
        else result += '?';
    }
    return result;
}

std::wstring NarrowToWide(const std::string& narrow) {
    std::wstring result;
    result.reserve(narrow.size());
    for (char c : narrow) {
        result += static_cast<wchar_t>(static_cast<unsigned char>(c));
    }
    return result;
}

bool IsAlphaASCII(wchar_t ch) {
    return (ch >= L'A' && ch <= L'Z') || (ch >= L'a' && ch <= L'z');
}

bool IsDigitASCII(wchar_t ch) {
    return ch >= L'0' && ch <= L'9';
}

} // namespace velovoice
