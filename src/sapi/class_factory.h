#pragma once

#ifdef _WIN32
#include <windows.h>
#include <unknwn.h>

namespace velovoice {

class CClassFactory : public IClassFactory {
public:
    CClassFactory();
    virtual ~CClassFactory();

    // IUnknown
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override;
    STDMETHODIMP_(ULONG) AddRef() override;
    STDMETHODIMP_(ULONG) Release() override;

    // IClassFactory
    STDMETHODIMP CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppv) override;
    STDMETHODIMP LockServer(BOOL fLock) override;

private:
    LONG m_refCount;
};

// Module-level lock count
extern LONG g_serverLocks;
extern HMODULE g_hModule;

} // namespace velovoice

#endif // _WIN32
