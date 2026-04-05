#ifdef _WIN32

#include "class_factory.h"
#include "sapi_engine.h"
#include "sapi_token.h"
#include <windows.h>
#include <new>

namespace velovoice {
    extern LONG g_serverLocks;
    extern HMODULE g_hModule;
}

using namespace velovoice;

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
        case DLL_PROCESS_ATTACH:
            g_hModule = hModule;
            DisableThreadLibraryCalls(hModule);
            break;
        case DLL_PROCESS_DETACH:
            break;
    }
    return TRUE;
}

// COM exports

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, void** ppv) {
    if (!ppv) return E_POINTER;

    if (rclsid != CLSID_VeloVoiceTTS) {
        *ppv = nullptr;
        return CLASS_E_CLASSNOTAVAILABLE;
    }

    CClassFactory* pFactory = new (std::nothrow) CClassFactory();
    if (!pFactory) return E_OUTOFMEMORY;

    HRESULT hr = pFactory->QueryInterface(riid, ppv);
    pFactory->Release();
    return hr;
}

STDAPI DllCanUnloadNow() {
    return (g_serverLocks == 0) ? S_OK : S_FALSE;
}

STDAPI DllRegisterServer() {
    // Register COM class
    wchar_t modulePath[MAX_PATH];
    GetModuleFileNameW(g_hModule, modulePath, MAX_PATH);

    // Create CLSID key
    wchar_t clsid_str[64];
    StringFromGUID2(CLSID_VeloVoiceTTS, clsid_str, 64);

    wchar_t keyPath[256];
    swprintf_s(keyPath, 256, L"CLSID\\%s", clsid_str);

    HKEY hKey;
    LONG result = RegCreateKeyExW(HKEY_CLASSES_ROOT, keyPath,
                                    0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr);
    if (result == ERROR_SUCCESS) {
        const wchar_t* desc = L"VeloVoice TTS Engine";
        RegSetValueExW(hKey, nullptr, 0, REG_SZ,
                        reinterpret_cast<const BYTE*>(desc),
                        static_cast<DWORD>((wcslen(desc) + 1) * sizeof(wchar_t)));

        // InprocServer32
        HKEY hSubKey;
        result = RegCreateKeyExW(hKey, L"InprocServer32", 0, nullptr, 0,
                                  KEY_WRITE, nullptr, &hSubKey, nullptr);
        if (result == ERROR_SUCCESS) {
            RegSetValueExW(hSubKey, nullptr, 0, REG_SZ,
                            reinterpret_cast<const BYTE*>(modulePath),
                            static_cast<DWORD>((wcslen(modulePath) + 1) * sizeof(wchar_t)));

            const wchar_t* model = L"Both";
            RegSetValueExW(hSubKey, L"ThreadingModel", 0, REG_SZ,
                            reinterpret_cast<const BYTE*>(model),
                            static_cast<DWORD>((wcslen(model) + 1) * sizeof(wchar_t)));
            RegCloseKey(hSubKey);
        }
        RegCloseKey(hKey);
    }

    // Register SAPI voice token
    CSapiToken::RegisterVoice();

    return S_OK;
}

STDAPI DllUnregisterServer() {
    // Unregister SAPI voice token
    CSapiToken::UnregisterVoice();

    // Unregister COM class
    wchar_t clsid_str[64];
    StringFromGUID2(CLSID_VeloVoiceTTS, clsid_str, 64);

    wchar_t keyPath[256];
    swprintf_s(keyPath, 256, L"CLSID\\%s\\InprocServer32", clsid_str);
    RegDeleteKeyW(HKEY_CLASSES_ROOT, keyPath);

    swprintf_s(keyPath, 256, L"CLSID\\%s", clsid_str);
    RegDeleteKeyW(HKEY_CLASSES_ROOT, keyPath);

    return S_OK;
}

#endif // _WIN32
