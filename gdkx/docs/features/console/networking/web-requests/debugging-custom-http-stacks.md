---
author: jameslen
title: "Debugging custom HTTP stacks"
description: "Guidance for debugging custom HTTP stack integrations on XBOX consoles, including proxy settings, XMAT workflows, and certificates."
kindex:
- custom HTTP stacks
- proxy debugging
- XBOX Multiplayer Analysis Tool
- XMAT
- Fiddler
- WinHttpGetProxySettingsEx
- OpenSSL
ms.author: jameslen
ms.topic: how-to
edited: 08/11/2026
ms.date: '08/11/2026'
permissioned-type: private
---

# Debugging custom HTTP stacks

Use this article when your title uses a custom HTTP stack directly instead of xCurl and you need to debug traffic through a proxy such as [XBOX Multiplayer Analysis Tool (XMAT)](../tools\tools-services/live-xbox-multiplayer-analysis-tool.md). For the upstream instructions and downloads, see the [XMAT project documentation](https://github.com/microsoft/xbox-multiplayer-analysis-tool/blob/main/README.md) and [XMAT releases](https://github.com/microsoft/xbox-multiplayer-analysis-tool/releases). Fiddler is also supported.

## When to use this guidance

This guidance is most useful when one or more of the following apply:

- Your title needs to inspect or apply proxy settings directly.
- Your debugging workflow depends on XMAT, Fiddler, or another development proxy.
- Your HTTP stack doesn't use Schannel as a security provider and must load proxy certificates explicitly.

For general security guidance, see [Best Practices for Secure Web Requests and WebSockets for Microsoft Game Development Kit Titles](../gdk-dev\game-principles\security\communication-security\communication-security-impl/gc-secure-webrequest-impl.md).

## Proxy settings on XBOX and PC

When handling proxy settings on XBOX, prefer `WinHttpGetProxySettingsEx` with `WinHttpProxySettingsTypeXBox` when that path is available in your build and target environment. On XBOX, this API is the forward-looking API for reading proxy settings starting with the April 2026 Microsoft Game Development Kit (GDK).

If your title targets an earlier GDK on XBOX, the XBOX-specific proxy-settings path isn't available. In that case, manually set the proxy address and port in your HTTP stack. The certificate-loading path described later in this article still applies on those older GDKs even though the XBOX-specific proxy-address API is unavailable.

PC titles can also query proxy settings through WinHTTP, but don't copy the XBOX flow directly. On PC, `WinHttpGetProxySettingsEx` is asynchronous, so wait for the operation to complete before calling `WinHttpGetProxySettingsResultEx` and copying the returned proxy values into your HTTP stack.

An example using libcurl is to resolve the proxy address with the XBOX proxy-settings API and then pass it into the stack directly. The session is opened with `WINHTTP_FLAG_ASYNC` and a status callback is registered so the code handles both synchronous completion and an `ERROR_IO_PENDING` return. The following example shows the call flow:

```cpp
// WinHttpCreateProxyResolver is not declared in WinHttp.h when using the GDK.
WINHTTPAPI DWORD WINAPI WinHttpCreateProxyResolver(HINTERNET hSession, HINTERNET* phResolver);

std::string ResolveXboxProxy()
{
    HINTERNET session = WinHttpOpen(
        L"CustomHttp/1.0",
        WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS,
        WINHTTP_FLAG_ASYNC);
    if (!session)
        return {};

    struct ProxyContext
    {
        HANDLE event;
        DWORD  error;
    };

    ProxyContext ctx{ CreateEventW(nullptr, TRUE, FALSE, nullptr), ERROR_SUCCESS };

    WinHttpSetStatusCallback(session,
        [](HINTERNET, DWORD_PTR context, DWORD status, LPVOID info, DWORD)
        {
            auto* c = reinterpret_cast<ProxyContext*>(context);
            if (status == WINHTTP_CALLBACK_STATUS_GETPROXYFORURL_COMPLETE)
            {
                c->error = ERROR_SUCCESS;
                SetEvent(c->event);
            }
            else if (status == WINHTTP_CALLBACK_STATUS_REQUEST_ERROR)
            {
                c->error = reinterpret_cast<WINHTTP_ASYNC_RESULT*>(info)->dwError;
                SetEvent(c->event);
            }
        },
        WINHTTP_CALLBACK_FLAG_ALL_COMPLETIONS,
        0);

    HINTERNET resolver = nullptr;
    if (WinHttpCreateProxyResolver(session, &resolver) != ERROR_SUCCESS)
    {
        CloseHandle(ctx.event);
        WinHttpCloseHandle(session);
        return {};
    }

    DWORD result = WinHttpGetProxySettingsEx(
        resolver,
        WinHttpProxySettingsTypeXBox,
        nullptr,
        reinterpret_cast<DWORD_PTR>(&ctx));

    if (result == ERROR_IO_PENDING)
    {
        // Wait for the async callback to fire (5-second timeout).
        WaitForSingleObject(ctx.event, 5000);
        result = ctx.error;
    }

    std::string proxyAddress;
    if (result == ERROR_SUCCESS)
    {
        WINHTTP_PROXY_SETTINGS_EX proxySettings{};
        if (WinHttpGetProxySettingsResultEx(resolver, &proxySettings) == ERROR_SUCCESS)
        {
            PCWSTR proxy =
                proxySettings.pcwszSecureProxy != nullptr
                    ? proxySettings.pcwszSecureProxy
                    : proxySettings.pcwszProxy;

            if (proxy != nullptr)
            {
                // Example function for conversion.
                proxyAddress = Utf16ToUtf8(std::wstring(proxy));
            }

            WinHttpFreeProxySettingsEx(WinHttpProxySettingsTypeXBox, &proxySettings);
        }
    }

    CloseHandle(ctx.event);
    WinHttpCloseHandle(resolver);
    WinHttpCloseHandle(session);
    return proxyAddress;
}

std::string proxyAddress = ResolveXboxProxy();
if (!proxyAddress.empty())
{
    curl_easy_setopt(curlHandle, CURLOPT_PROXY, proxyAddress.c_str());
}
```

## TLS provider behavior

### Schannel-based stacks

If your stack relies on Schannel-backed TLS behavior, the console automatically applies the proxy certificate that you configure. This behavior also applies to libcurl builds that use Schannel as the TLS provider.

### Non-Schannel stacks

If your stack relies on OpenSSL or another non-Schannel TLS provider, your title is responsible for explicitly loading the certificate required by the active debugging tool. Keep this certificate-loading path in your release code. On console, titles should also keep the related proxy-debugging path available in `RETAIL` builds so you can still diagnose proxied traffic when needed.

For trust, proxy, and secure-default guidance, see [Best Practices for Secure Web Requests and WebSockets for Microsoft Game Development Kit Titles](../gdk-dev\game-principles\security\communication-security\communication-security-impl/gc-secure-webrequest-impl.md).

## Finding the proxy root certificate

For non-Schannel stacks, explicitly load the certificate that corresponds to the debugging tool and keep this path in your release code. The certificate location and subject depend on the tool. For example, [XBOX Multiplayer Analysis Tool (XMAT)](../tools\tools-services/live-xbox-multiplayer-analysis-tool.md) uses the certificate `Xbox Multiplayer Analysis Tool Root Cert Authority` in `CurrentUser\Root`. This example looks up that certificate and copies the DER-encoded certificate bytes into a title-owned buffer.

```cpp
#include <wincrypt.h>
#include <vector>

HRESULT ExtractXmatRootCertificateDer(_Out_ std::vector<uint8_t>& encodedCertificate)
{
    encodedCertificate.clear();

    constexpr DWORD certificateStoreLocation = CERT_SYSTEM_STORE_CURRENT_USER;
    constexpr wchar_t certificateStoreName[] = L"Root";
    constexpr wchar_t certificateSubjectName[] =
        L"Xbox Multiplayer Analysis Tool Root Cert Authority";

    HCERTSTORE certificateStore = CertOpenStore(
        CERT_STORE_PROV_SYSTEM_W,
        0,
        0,
        certificateStoreLocation |
            CERT_STORE_OPEN_EXISTING_FLAG |
            CERT_STORE_READONLY_FLAG,
        certificateStoreName);
    if (certificateStore == nullptr)
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    PCCERT_CONTEXT certificate = CertFindCertificateInStore(
        certificateStore,
        X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
        0,
        CERT_FIND_SUBJECT_STR_W,
        certificateSubjectName,
        nullptr);
    if (certificate == nullptr)
    {
        HRESULT hr = HRESULT_FROM_WIN32(GetLastError());
        CertCloseStore(certificateStore, 0);
        return hr;
    }

    encodedCertificate.assign(
        certificate->pbCertEncoded,
        certificate->pbCertEncoded + certificate->cbCertEncoded);

    CertFreeCertificateContext(certificate);
    CertCloseStore(certificateStore, 0);
    return S_OK;
}
```

After this step, pass `encodedCertificate` into whatever certificate-loading path your TLS provider uses.

## Suggested debugging workflow

1. Configure the console for the debugging proxy:
   * For XMAT, add a **Web Proxy** capture for the console, and then select **Enable XBOX Proxy**. For more information, see [Use XBOX Multiplayer Analysis Tool to inspect and modify network traffic](../tools\tools-services/live-xbox-multiplayer-analysis-tool.md).
   * For Fiddler, configure the console proxy settings in XBOX Device Portal as described in [Fiddler on XBOX devkits](../tools/fiddler-setup-networking.md).
1. If you target XBOX with the April 2026 GDK or later and your title needs to inspect proxy settings directly, use `WinHttpGetProxySettingsEx` with `WinHttpProxySettingsTypeXBox`.
1. If your PC code path queries proxy settings through WinHTTP, wait for the asynchronous result before calling `WinHttpGetProxySettingsResultEx` and applying the returned proxy values.
1. If you target an earlier GDK on XBOX or use a stack that doesn't consume the XBOX-specific proxy settings path, set the proxy address and port manually within your title.
1. If you use Schannel, rely on the console-applied certificate. If you use OpenSSL or another stack, retrieve the certificate for the debugging tool you're using from the certificate store and load it explicitly.

## Related pages

- [Use XBOX Multiplayer Analysis Tool to inspect and modify network traffic](../tools\tools-services/live-xbox-multiplayer-analysis-tool.md)
- [Fiddler on XBOX devkits](../tools/fiddler-setup-networking.md)
- [Best Practices for Secure Web Requests and WebSockets for Microsoft Game Development Kit Titles](../gdk-dev\game-principles\security\communication-security\communication-security-impl/gc-secure-webrequest-impl.md)


