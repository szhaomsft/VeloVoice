#pragma once

#ifdef _WIN32
#include <windows.h>
#include <sapi.h>

namespace velovoice {

// ISpObjectWithToken stub for voice token management
class CSapiToken {
public:
    static HRESULT RegisterVoice();
    static HRESULT UnregisterVoice();
};

} // namespace velovoice

#endif // _WIN32
