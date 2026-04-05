#pragma once

#ifdef _WIN32
#include <windows.h>
#include <sapi.h>
#include <sphelper.h>
#include "../core/tts_engine.h"

namespace velovoice {

// {A7B2E1F3-4C5D-6E7F-8A9B-0C1D2E3F4A5B}
static const CLSID CLSID_VeloVoiceTTS = {
    0xA7B2E1F3, 0x4C5D, 0x6E7F,
    { 0x8A, 0x9B, 0x0C, 0x1D, 0x2E, 0x3F, 0x4A, 0x5B }
};

class CSapiEngine : public ISpTTSEngine, public ISpObjectWithToken {
public:
    CSapiEngine();
    virtual ~CSapiEngine();

    // IUnknown
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override;
    STDMETHODIMP_(ULONG) AddRef() override;
    STDMETHODIMP_(ULONG) Release() override;

    // ISpObjectWithToken
    STDMETHODIMP SetObjectToken(ISpObjectToken* pToken) override;
    STDMETHODIMP GetObjectToken(ISpObjectToken** ppToken) override;

    // ISpTTSEngine
    STDMETHODIMP Speak(
        DWORD dwSpeakFlags,
        REFGUID rguidFormatId,
        const WAVEFORMATEX* pWaveFormatEx,
        const SPVTEXTFRAG* pTextFragList,
        ISpTTSEngineSite* pOutputSite
    ) override;

    STDMETHODIMP GetOutputFormat(
        const GUID* pTargetFmtId,
        const WAVEFORMATEX* pTargetWaveFormatEx,
        GUID* pOutputFormatId,
        WAVEFORMATEX** ppCoMemOutputWaveFormatEx
    ) override;

private:
    LONG m_refCount;
    ISpObjectToken* m_pToken;
    TTSEngine m_engine;

    void SpeakTextFrag(const SPVTEXTFRAG* pFrag, ISpTTSEngineSite* pSite);
    void WriteSilence(int ms, ISpTTSEngineSite* pSite);
};

} // namespace velovoice

#endif // _WIN32
