#ifdef _WIN32

#include "sapi_engine.h"
#include "../core/klatt_params.h"
#include <cstring>

namespace velovoice {

CSapiEngine::CSapiEngine() : m_refCount(1), m_pToken(nullptr) {
}

CSapiEngine::~CSapiEngine() {
    if (m_pToken) {
        m_pToken->Release();
        m_pToken = nullptr;
    }
}

// IUnknown

STDMETHODIMP CSapiEngine::QueryInterface(REFIID riid, void** ppv) {
    if (!ppv) return E_POINTER;

    if (riid == IID_IUnknown) {
        *ppv = static_cast<ISpTTSEngine*>(this);
    } else if (riid == IID_ISpTTSEngine) {
        *ppv = static_cast<ISpTTSEngine*>(this);
    } else if (riid == IID_ISpObjectWithToken) {
        *ppv = static_cast<ISpObjectWithToken*>(this);
    } else {
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    AddRef();
    return S_OK;
}

STDMETHODIMP_(ULONG) CSapiEngine::AddRef() {
    return InterlockedIncrement(&m_refCount);
}

STDMETHODIMP_(ULONG) CSapiEngine::Release() {
    LONG count = InterlockedDecrement(&m_refCount);
    if (count == 0) {
        delete this;
    }
    return count;
}

// ISpObjectWithToken

STDMETHODIMP CSapiEngine::SetObjectToken(ISpObjectToken* pToken) {
    if (m_pToken) m_pToken->Release();
    m_pToken = pToken;
    if (m_pToken) m_pToken->AddRef();

    // Read voice configuration from token attributes if desired
    // (rate, pitch, etc.)

    return S_OK;
}

STDMETHODIMP CSapiEngine::GetObjectToken(ISpObjectToken** ppToken) {
    if (!ppToken) return E_POINTER;
    *ppToken = m_pToken;
    if (m_pToken) m_pToken->AddRef();
    return S_OK;
}

// ISpTTSEngine

STDMETHODIMP CSapiEngine::GetOutputFormat(
    const GUID* pTargetFmtId,
    const WAVEFORMATEX* pTargetWaveFormatEx,
    GUID* pOutputFormatId,
    WAVEFORMATEX** ppCoMemOutputWaveFormatEx) {

    if (!pOutputFormatId || !ppCoMemOutputWaveFormatEx) return E_POINTER;

    *pOutputFormatId = SPDFID_WaveFormatEx;

    WAVEFORMATEX* pwfx = static_cast<WAVEFORMATEX*>(
        CoTaskMemAlloc(sizeof(WAVEFORMATEX)));
    if (!pwfx) return E_OUTOFMEMORY;

    pwfx->wFormatTag = WAVE_FORMAT_PCM;
    pwfx->nChannels = 1;
    pwfx->nSamplesPerSec = SAMPLE_RATE;
    pwfx->wBitsPerSample = 16;
    pwfx->nBlockAlign = pwfx->nChannels * pwfx->wBitsPerSample / 8;
    pwfx->nAvgBytesPerSec = pwfx->nSamplesPerSec * pwfx->nBlockAlign;
    pwfx->cbSize = 0;

    *ppCoMemOutputWaveFormatEx = pwfx;
    return S_OK;
}

STDMETHODIMP CSapiEngine::Speak(
    DWORD dwSpeakFlags,
    REFGUID rguidFormatId,
    const WAVEFORMATEX* pWaveFormatEx,
    const SPVTEXTFRAG* pTextFragList,
    ISpTTSEngineSite* pOutputSite) {

    if (!pOutputSite) return E_POINTER;

    for (const SPVTEXTFRAG* pFrag = pTextFragList; pFrag; pFrag = pFrag->pNext) {
        // Check for abort
        DWORD actions = pOutputSite->GetActions();
        if (actions & SPVES_ABORT) {
            m_engine.Stop();
            return S_OK;
        }

        // Handle rate changes from SAPI
        if (actions & SPVES_RATE) {
            long rate;
            pOutputSite->GetRate(&rate);
            // SAPI rate: -10 to +10, map to 0.5x to 8.0x
            float multiplier = static_cast<float>(pow(2.0, rate / 3.0));
            m_engine.SetRate(multiplier);
        }

        // Handle volume changes
        if (actions & SPVES_VOLUME) {
            USHORT volume;
            pOutputSite->GetVolume(&volume);
            m_engine.SetVolume(volume / 100.0f);
        }

        switch (pFrag->State.eAction) {
            case SPVA_Speak:
                SpeakTextFrag(pFrag, pOutputSite);
                break;

            case SPVA_SpellOut:
                // For spell-out, we process each character
                SpeakTextFrag(pFrag, pOutputSite);
                break;

            case SPVA_Silence:
                WriteSilence(pFrag->State.SilenceMSecs, pOutputSite);
                break;

            default:
                break;
        }
    }

    return S_OK;
}

void CSapiEngine::SpeakTextFrag(const SPVTEXTFRAG* pFrag, ISpTTSEngineSite* pSite) {
    if (!pFrag->pTextStart || pFrag->ulTextLen == 0) return;

    m_engine.Synthesize(
        pFrag->pTextStart,
        pFrag->ulTextLen,
        [pSite](const int16_t* samples, size_t count, size_t text_offset) -> bool {
            // Check for abort
            DWORD actions = pSite->GetActions();
            if (actions & SPVES_ABORT) return false;

            // Write audio to SAPI site
            ULONG written = 0;
            HRESULT hr = pSite->Write(
                samples,
                static_cast<ULONG>(count * sizeof(int16_t)),
                &written);

            return SUCCEEDED(hr);
        }
    );
}

void CSapiEngine::WriteSilence(int ms, ISpTTSEngineSite* pSite) {
    int num_samples = (SAMPLE_RATE * ms) / 1000;
    std::vector<int16_t> silence(num_samples, 0);

    ULONG written = 0;
    pSite->Write(silence.data(),
                  static_cast<ULONG>(silence.size() * sizeof(int16_t)),
                  &written);
}

} // namespace velovoice

#endif // _WIN32
