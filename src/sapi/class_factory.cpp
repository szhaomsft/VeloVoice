#ifdef _WIN32

#include "class_factory.h"
#include "sapi_engine.h"

namespace velovoice {

LONG g_serverLocks = 0;
HMODULE g_hModule = nullptr;

CClassFactory::CClassFactory() : m_refCount(1) {}
CClassFactory::~CClassFactory() {}

STDMETHODIMP CClassFactory::QueryInterface(REFIID riid, void** ppv) {
    if (!ppv) return E_POINTER;

    if (riid == IID_IUnknown || riid == IID_IClassFactory) {
        *ppv = static_cast<IClassFactory*>(this);
        AddRef();
        return S_OK;
    }

    *ppv = nullptr;
    return E_NOINTERFACE;
}

STDMETHODIMP_(ULONG) CClassFactory::AddRef() {
    return InterlockedIncrement(&m_refCount);
}

STDMETHODIMP_(ULONG) CClassFactory::Release() {
    LONG count = InterlockedDecrement(&m_refCount);
    if (count == 0) delete this;
    return count;
}

STDMETHODIMP CClassFactory::CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppv) {
    if (pUnkOuter) return CLASS_E_NOAGGREGATION;
    if (!ppv) return E_POINTER;

    CSapiEngine* pEngine = new (std::nothrow) CSapiEngine();
    if (!pEngine) return E_OUTOFMEMORY;

    HRESULT hr = pEngine->QueryInterface(riid, ppv);
    pEngine->Release(); // QI added a ref, release our initial ref
    return hr;
}

STDMETHODIMP CClassFactory::LockServer(BOOL fLock) {
    if (fLock) InterlockedIncrement(&g_serverLocks);
    else InterlockedDecrement(&g_serverLocks);
    return S_OK;
}

} // namespace velovoice

#endif // _WIN32
