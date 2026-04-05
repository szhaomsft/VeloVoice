#ifdef _WIN32

#include "sapi_token.h"
#include "sapi_engine.h"
#include <windows.h>
#include <sapi.h>
#include <cstdio>

namespace velovoice {

static const wchar_t* VOICE_TOKEN_PATH =
    L"SOFTWARE\\Microsoft\\Speech\\Voices\\Tokens\\VeloVoiceTTS";

HRESULT CSapiToken::RegisterVoice() {
    HKEY hKey;
    LONG result;

    // Create the voice token key
    result = RegCreateKeyExW(HKEY_LOCAL_MACHINE, VOICE_TOKEN_PATH,
                              0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr);
    if (result != ERROR_SUCCESS) {
        // Try current user if local machine fails (no admin)
        result = RegCreateKeyExW(HKEY_CURRENT_USER, VOICE_TOKEN_PATH,
                                  0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr);
        if (result != ERROR_SUCCESS) return E_FAIL;
    }

    // Set default value (voice name)
    const wchar_t* voice_name = L"VeloVoice TTS";
    RegSetValueExW(hKey, nullptr, 0, REG_SZ,
                    reinterpret_cast<const BYTE*>(voice_name),
                    static_cast<DWORD>((wcslen(voice_name) + 1) * sizeof(wchar_t)));

    // Set CLSID
    wchar_t clsid_str[64];
    StringFromGUID2(CLSID_VeloVoiceTTS, clsid_str, 64);
    RegSetValueExW(hKey, L"CLSID", 0, REG_SZ,
                    reinterpret_cast<const BYTE*>(clsid_str),
                    static_cast<DWORD>((wcslen(clsid_str) + 1) * sizeof(wchar_t)));

    // Create Attributes subkey
    HKEY hAttrKey;
    result = RegCreateKeyExW(hKey, L"Attributes", 0, nullptr, 0,
                              KEY_WRITE, nullptr, &hAttrKey, nullptr);
    if (result == ERROR_SUCCESS) {
        const wchar_t* lang = L"409";  // English US
        const wchar_t* gender = L"Male";
        const wchar_t* age = L"Adult";
        const wchar_t* vendor = L"VeloVoiceTTS";

        RegSetValueExW(hAttrKey, L"Language", 0, REG_SZ,
                        reinterpret_cast<const BYTE*>(lang),
                        static_cast<DWORD>((wcslen(lang) + 1) * sizeof(wchar_t)));
        RegSetValueExW(hAttrKey, L"Gender", 0, REG_SZ,
                        reinterpret_cast<const BYTE*>(gender),
                        static_cast<DWORD>((wcslen(gender) + 1) * sizeof(wchar_t)));
        RegSetValueExW(hAttrKey, L"Age", 0, REG_SZ,
                        reinterpret_cast<const BYTE*>(age),
                        static_cast<DWORD>((wcslen(age) + 1) * sizeof(wchar_t)));
        RegSetValueExW(hAttrKey, L"Vendor", 0, REG_SZ,
                        reinterpret_cast<const BYTE*>(vendor),
                        static_cast<DWORD>((wcslen(vendor) + 1) * sizeof(wchar_t)));

        RegCloseKey(hAttrKey);
    }

    RegCloseKey(hKey);
    return S_OK;
}

HRESULT CSapiToken::UnregisterVoice() {
    // Delete the Attributes subkey first
    HKEY hKey;
    LONG result = RegOpenKeyExW(HKEY_LOCAL_MACHINE, VOICE_TOKEN_PATH,
                                  0, KEY_WRITE, &hKey);
    if (result == ERROR_SUCCESS) {
        RegDeleteKeyW(hKey, L"Attributes");
        RegCloseKey(hKey);
    }

    // Delete the voice token key
    RegDeleteKeyW(HKEY_LOCAL_MACHINE, VOICE_TOKEN_PATH);

    // Try current user too
    result = RegOpenKeyExW(HKEY_CURRENT_USER, VOICE_TOKEN_PATH,
                            0, KEY_WRITE, &hKey);
    if (result == ERROR_SUCCESS) {
        RegDeleteKeyW(hKey, L"Attributes");
        RegCloseKey(hKey);
    }
    RegDeleteKeyW(HKEY_CURRENT_USER, VOICE_TOKEN_PATH);

    return S_OK;
}

} // namespace velovoice

#endif // _WIN32
