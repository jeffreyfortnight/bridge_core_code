---
title: "Validating XSTS token signatures in your service"
description: "Guidance for validating XSTS token signatures at runtime and handling frequent signing certificate rotation in Microsoft Game Development Kit (GDK) titles."
kindex:
- Validating XSTS token signatures in your service
- XSTS, token, signature validation, certificate rotation
- authentication, security
- XBOX services, Validating XSTS token signatures in your service
- XBOX services, XSTS
- XBOX services, token
- XBOX services, signature validation
- XBOX services, certificate rotation
- XBOX services, authentication
- XBOX services, security
ms.topic: article
ms.localizationpriority: high
author: vkannepalli
ms.author: vkannepalli
edited: 09/10/2026
ms.date: 9/10/2026
permissioned-type: private
---

# Validating XSTS token signatures in your service

## Summary

XSTS is moving the signing certificates used for XSTS tokens (X-tokens) from manual rotation (every 6â€“12 months) to automated rotation â€” initially about every 3 days, targeting daily.

If your service resolves the signing key from each token's header and caches it, you do not need to do anything. If your service uses a pinned, hard-coded, or manually installed signing certificate, it will break.

- Affected: any service that cannot resolve a signing key it has never seen before without a deployment, restart, manual step, or waiting for its next scheduled poll.
- Not affected: services that already resolve the key named in each token at runtime and cache it â€” whichever endpoint they fetch from.
- What breaks: hard-coded or manually installed certificates, thumbprint allow-lists, code assuming the published set will remain small, and scheduled polling with no fetch-on-miss. Infrequent polling can leave your service unable to validate newly signed tokens until the poller refreshes its key set.
- What to do: retrieve the signing key at runtime, cache it, and fetch again when a token presents a key you do not recognize.
- Legacy mitigation: if runtime fetch-on-miss cannot currently be implemented, poll the full key set at least hourly. This reduces exposure during normal rotations but is not equivalent to runtime resolution and cannot guarantee coverage of emergency rotations.
- Key dates: additional public signing certificates will be published beginning September 28, 2026, without changing how partner tokens are signed at that stage. Phased onboarding to the new signing flow begins October 12, 2026. The manually rotated path is retired December 31, 2026.
- Need more time? Email askxsts@microsoft.com before September 28 to stay on the current signing path until December 31, 2026.

Reference: [XBOX services security tokens (XSTS tokens) for GDK title use](live-security-tokens.md#inner-token-header-and-signature-validation)

## What is changing

### Frequent, automated rotation

Certificate lifetimes are shrinking industry-wide, and short-lived signing material is materially better for security. Manual rotation cannot keep up, so we automated it.

Beginning September 28, 2026, additional public signing certificates will be published at the existing endpoints, but partner tokens will continue to be signed through the current flow at that stage. Publishing public certificates is security-safe, but the larger set can expose implementation assumptions â€” such as fixed-size buffers, low cache limits, or code expecting only one or two certificates â€” before your relying party is onboarded.

Beginning October 12, 2026, a small number of relying parties will be onboarded to the new signing flow, with additional relying parties added in phases over the following days. Once onboarded, the signing certificates used for your tokens rotate approximately every 3 days, with daily rotation as the target.

### More certificates published at once

Each certificate is short-lived, but a new one is issued long before the previous one expires, so their validity periods overlap. Many short-lived certificates are therefore valid at the same time, and the published set grows: from at most 2 today to a count expected to be in the tens. Although there is no fixed upper bound, we do not expect the published set to exceed 180.

Publishing a certificate does not mean it is currently signing your tokens. The published set is always larger than the set in use, because it includes certificates not yet in use and certificates no longer in use but not yet expired.

A bigger published set of certificates only affects services that assume something about the size or contents of the published set â€” code that expects one or two entries, allocates a buffer sized only for today's small set, or requires a key it already holds to still be present. If you resolve the key named by the kid/x5t in each token, none of this matters to you.

The expanded set begins appearing on September 28, before phased onboarding starts. Affected services can therefore fail while retrieving or processing the public set even though their tokens are still being signed through the current flow.

> [!IMPORTANT]
> Do not build validation logic around a specific certificate count, and do not assume a fixed relationship between published and signing certificates. Both vary and will change again as the system evolves. As mentioned before, the actual number of public certificates is expected to be in the tens, and we do not expect the published set to exceed 180. If a bespoke implementation absolutely requires a hard upper bound for its public-certificate cache, use 180 entries as a defensive ceiling.

### No guaranteed lead time

A new key is always published before it is used to sign. In normal operation it is published hours ahead, which is enough for most services to pick it up through ordinary refresh. Even in an urgent rotation, our first move is to sign with a key that is already published rather than introduce a new one â€” so a key that has been public for only minutes should be rare. But we do not commit to a minimum lead time. In an extraordinary case â€” a key compromise where no already-published key can be trusted â€” we may have to publish a key and begin signing with it immediately, with no usable lead time at all.

Scheduled polling is useful for preloading keys, but it cannot guarantee that a service has every key before use. The required design is still to fetch on demand when an unrecognized kid/x5t arrives. If a constrained legacy service cannot implement fetch-on-miss, polling the full key set at least hourly is an acceptable short-term mitigation: it is faster than the target daily rotation cadence and should cover normal operation, but it can still miss an emergency rotation with no lead time.

### What is not changing

- Relying parties already on the signing JWK option (kid/jku only in their tokens' header) â€” that system already rotates frequently.
- The documented validation guidance. Resolve from the header, cache, fetch on miss. Already doing this? Rotation is invisible to you.
- Your relying party (encryption) certificate and decryption flow. This notice concerns only the signing certificate of the inner token.
- Token format, claims, and endpoints.

## Are you affected?

There is one question, and it is about your code rather than your configuration:

> When a token arrives signed with a key your service has never seen before, can your service resolve that key and validate the token â€” with no deployment, restart, human action, or waiting for its next scheduled poll?

If yes, you are not affected and there is nothing to do. This holds whichever endpoint you fetch from, including x5u, and whether your relying party is on the signing certificate or the signing JWK option.

If no, or you are not sure, find your pattern below.

| Your current pattern | Impact | Action |
| --- | --- | --- |
| Resolve key by kid/x5t from the header, cache, fetch on miss | None | None |
| Certificate embedded in binary, config, or container image | Breaks at the first rotation past your pinned certificate | Move to runtime retrieval |
| Certificate installed manually by an operator | Breaks â€” unsustainable at a 3-day (soon daily) cadence | Move to runtime retrieval |
| Thumbprint allow-list, or pinned issuer/serial | Breaks â€” thumbprints change every rotation | Remove; validate the URI host instead |
| Scheduled batch download with no fetch-on-miss | Breaks - fails intermittently â€” tokens signed with keys newer than your last poll fail | Add fetch-on-unknown-kid. If that change is not currently feasible, poll the full key set at least hourly as a short-term mitigation |
| Assumes the published set will remain small, or that a key you hold stays in the set | Breaks | Remove the small-set assumption. If a bespoke cache requires a ceiling, use 180 entries with expiry or least-recently-used eviction |
| No signature validation at all | Not broken by this change, but the service is vulnerable | Signature validation is required â€” see [Why signature validation matters](#why-signature-validation-matters) |

On `https://xsts.auth.xboxlive.com/xsts/signingkeys`: this returns the full set of active signing certificates and continues to be supported. If your code already retrieves keys from it at runtime and looks them up by thumbprint, you are fine and do not need to change. It is the endpoint most affected by the growing set, and it returns a format specific to us that no JWT library consumes â€” so if you are making changes anyway, jwks is the better target.

For reference, everything your service needs to resolve the key is in the inner token header. Decoded, it looks like this:

```json
{
  "alg": "RS256",
  "x5t": "yTBPEaiFOBDysPD-foxHbqPofmI",
  "kid": "yTBPEaiFOBDysPD-foxHbqPofmI",
  "x5u": "https://xsts.auth.xboxlive.com/xsts/certificates/yTBPEaiFOBDysPD-foxHbqPofmI",
  "jku": "https://xsts.auth.xboxlive.com/xsts/jwks"
}
```

kid and x5t name the key that signed the token; jku and x5u say where to get it. Tokens issued under the signing JWK option carry alg, kid, and jku only â€” the resolution pattern is the same either way.

## What to do

The requirement is one behavior: a signing key your service has never seen must be resolvable at runtime. When a token arrives carrying a key you do not hold, your service fetches it, caches it, and continues â€” with no deployment, restart, or human action.

Which case applies to your service today?

- You already fetch keys at runtime and look them up by kid/x5t, fetching when the key is unknown. You are compliant. This holds whichever endpoint you use. No change is needed.
- You fetch on a schedule but never on demand. Add a fetch for the unknown-key case to the code you already have. You do not need to change endpoints. Continue scheduled polling as a prefetch optimization, and configure it to run at least hourly.
- You are writing new code, or the change is not a small one. Configure `https://xsts.auth.xboxlive.com/xsts/jwks` as your key set URL and let your JWT library handle retrieval, caching, and refresh. This is the least code to own and the pattern the JWT specifications favor.
- You cannot implement runtime resolution â€” for example, the service is frozen or nobody still owns the source. If the polling interval is configurable, poll the full key set at least hourly. Treat this only as a short-term mitigation: it should cover normal rotation but cannot guarantee coverage of an emergency rotation with no lead time. Email askxsts@microsoft.com before September 28, and tell us what you know about how the service retrieves keys, even if that is only "it polls on a timer." We will keep your relying party on the current signing path while we work through your case individually. We can also exercise your title against the faster cadence and tell you whether it breaks, and, if you know which assumptions your service makes, check those specifically. December 31, 2026 is the end of the line â€” no configuration after that date supports manual certificate installation.

All three endpoints that publish signing keys continue to be supported, including x5u and signingkeys. We recommend jwks for new work because every mainstream JWT library consumes it directly, so there is no retrieval code for you to maintain.

Appendix A covers the implementation detail â€” caching, efficient thumbprint lookup, response formats, and the security requirements that apply when you retrieve keys yourself. Appendix B is a worked example.

## Test your changes on a console

You do not have to wait until your relying party is onboarded to know whether your code works. If you have a development kit, you can validate against it today: third-party tokens issued to development kits are signed with the same production keys and published at the same endpoints as retail, so the code path you are changing is the one you will run in production. If you do not have a development kit, email askxsts@microsoft.com and we will work out an alternative with you.

In previous years this required Fiddler or a manual DNS change on the console. It no longer does. Follow these steps instead.

> [!NOTE]
> We strongly recommend testing in retail, so that customers are not affected. Enabling your development kit to validate the new XSTS signing certificate does also work in sandboxes, so if you are confident that testing in your development sandbox is equivalent to production, or you want a test deployment ahead of production, that is supported.

1. **Enable the development kit in Partner Center.**

   - Sign in to [Partner Center](https://partner.microsoft.com).
   - Use **Toggle filter options** to find the console you want to use. Filtering by serial number is usually quickest.

     ![Partner Center console management page, with the filter options open for locating a console by serial number.](xsts-development-kit-console-filter.jpg)

   - Select the edit icon for the device, then select the **Validate XSTS Signing key renewal** check box. This is also a good moment to give the console a name and some keywords, so you can find it later with the keyword search box.

     ![Device edit pane in Partner Center, showing the Validate XSTS Signing key renewal check box selected.](xsts-validate-signing-key-renewal.jpg)

1. **Wait 15 minutes** for the setting to take effect.

1. **Turn off Developer Mode on the console.** Go to **Settings** > **System** > **Console info** > **Developer settings** and clear the developer mode check box. The console reboots.

1. **Clear the cache and restart in retail mode** by performing a full shutdown. Either use **Settings** > **General** > **Power mode and startup** > **Full shutdown**, or press and hold the power button for seven seconds.

1. **Launch your title and verify it works** â€” sign-in, service connections, and anything else that depends on an XSTS token.

1. **Send a validation email to askxsts@microsoft.com** to confirm readiness. Include:

   - Title name
   - Title ID
   - Service name
   - Primary owners
   - Email address for future updates

## Why signature validation matters

Validating the signature of the inner token is required, not optional. RFC 7519 Â§7.2 sets out the steps for validating a JWT: step 7 requires that a signed token be validated as a JWS, and step 8 says that when a token is nested â€” as ours is, a signed JWT carried inside an encrypted JWE â€” you return to the start and validate the inner token as well. Decrypting is one step of that algorithm, not the whole of it.

This section addresses a question we are asked often: if the token arrives encrypted to a key only I hold, what does verifying the signature add?

### "It is already encrypted to my private key â€” why validate?"

> Encryption protects the token from everyone in the path. The signature protects you from whoever sent it.

The outer token is a JWE encrypted to the public key of your relying party certificate. That gives you confidentiality: as the token crosses the internet, load balancers, reverse proxies, CDNs, API gateways, and any request logging or packet capture along the way, none of those intermediaries can see who the user is, what privileges they hold, or which device and title they are on. Only the holder of your private key sees the claims.

What it does not give you is authenticity.

- The encryption key is a public key, and public keys are not designed to be secret. We do not publish or distribute your relying party certificate. But its security model does not depend on secrecy, and in practice public keys circulate â€” into a source repository, config file, build artifact, internal wiki, support ticket, or the hands of a vendor or contractor who once worked on your integration. Anyone who obtains it can craft a well-formed JWE with claims of their choosing, encrypted to you â€” impersonating XBOX to your service. Your service will decrypt it perfectly. Treating "it decrypted" as proof of origin turns an ordinary key-handling slip into a full authentication bypass.
- "It decrypted" only proves the sender knew your public key. The JWE authentication tag shows the ciphertext was not altered relative to the content encryption key. It says nothing about who chose the claims inside.
- Only the inner signature ties the token to XBOX. It is produced with a private key held by XSTS and never distributed â€” the sole cryptographic evidence that the identity claims came from XBOX rather than from the caller.

Bottom line: decrypt without verifying, and your authorization decisions rest on data any caller could have written.

### What validation protects you from

- Identity spoofing and account takeover. Unverified, a caller can assert any XUID or user hash and act as any player â€” reading their data, spending their currency.
- Privilege and entitlement escalation. Privileges, age group, and enforcement state are claims. Unverified, a caller grants themselves privileges, entitlements, or DLC they never had.
- Bypass of bans and age/parental controls. A banned user simply asserts they are not banned; a child account asserts an adult age group. Beyond abuse, this undermines your youth-safety compliance posture.
- Cross-context confusion. Title, sandbox, and device claims scope a token. Unverified, a caller presents it as if from another title, sandbox, or environment.
- Replay of expired or leaked tokens. Validation enforces exp/nbf. Without it, a token captured once works indefinitely and short lifetimes buy you nothing.
- Abuse and denial-of-service resistance. Once the key is cached, verification is a fast local check that rejects forged and expired traffic before it reaches your databases, partner services, or paid downstream APIs. Without it, attacker traffic is indistinguishable from legitimate traffic, and per-user rate limits are trivially evaded by rotating the asserted identity. This is not a substitute for a DDoS mitigation service, but it is what makes your rate limiting and abuse controls trustworthy.
- Reliable auditing. Logs and fraud investigations only mean something if the identity in them is authenticated.
- Cryptographic agility. Resolve-by-kid with fetch-on-miss means key rotation, algorithm changes, and emergency revocation need no work from you â€” which is exactly what this change relies on.

## FAQ

**Do I need to change how I decrypt the token?**
No. Your relying party certificate and decryption flow are unchanged.

**My header has jku and kid â€” am I on the JWK option and unaffected?**
Certificate-option tokens carry both as well, so this does not tell you which option you are on. More to the point, it does not decide whether you are affected either way: what matters is whether your service can resolve a key it has never seen at runtime (see [Are you affected?](#are-you-affected)).

**Should I change the JKU checkbox on my relying party?**
No change is being requested, and changing it would not remove the need to resolve keys at runtime. The work here is in how your service retrieves keys. (The endpoint guidance in [A.3](#a3-the-endpoints-and-what-they-return) is about where your code fetches keys from â€” not this setting.)

**How much warning do I get before a new key is used?**
Keys are always published before use, normally hours in advance â€” but no minimum lead time is guaranteed, and an emergency rotation may leave none at all. Design for fetch-on-unknown-kid, not for a schedule.

**What happens on September 28, 2026?**
Additional public signing certificates begin appearing at the existing endpoints, but partner tokens continue to be signed through the current flow at this stage. Publishing the certificates is security-safe, but the larger set can expose fixed-size buffers, low cache limits, or assumptions that only one or two certificates will be returned. An affected service can therefore fail before its relying party is onboarded to the new signing flow.

**When does onboarding to the new signing flow begin?**
Phased onboarding begins October 12, 2026, starting with a small number of relying parties. Additional relying parties will be added over the following days. Once your relying party is onboarded, its tokens are signed with the frequently rotated keys.

**What if my service can only poll for keys?**
Fetch-on-unknown-kid is the required long-term design. If changing to runtime resolution is not currently feasible, poll the full key set at least hourly as a short-term mitigation. This is faster than the target daily certificate-rotation cadence and should cover normal operation, but it is not equivalent to runtime resolution: an emergency rotation may have no usable lead time. Contact askxsts@microsoft.com so we can test your relying party and work through its constraints.

**How many keys should I expect?**
There is no fixed upper bound on the published set. The actual number of public certificates is expected to be in the tens, and we do not expect the published set to exceed 180 certificates. The published set is always larger than the set actively signing. Select by the kid/x5t in the token rather than reasoning about the set size. If your bespoke implementation absolutely requires a hard upper bound for its public-certificate cache, use 180 entries as a defensive ceiling.

**Can I test before my relying party is onboarded?**
Yes. If you have a development kit you can exercise your new code path against it today. See [Test your changes on a console](#test-your-changes-on-a-console) for the full procedure. If you do not have one, email askxsts@microsoft.com and we will work out an alternative. We can also enable the faster cadence for your relying party ahead of time so you can validate against real rotating keys.

**Something looks wrong after my relying party is onboarded. What happens?**
We monitor issued tokens, but you know your traffic best. Contact us as soon as you see a problem and we will deactivate the new rotation for your relying party as quickly as possible, returning you to the previous behavior while we investigate.

**What if I cannot be ready for onboarding beginning October 12, 2026?**
Contact us before September 28 and we will keep you on the current signing path until December 31, 2026.

**What if I cannot be ready by December 31, 2026?**
Contact us as early as possible â€” no configuration after that date supports manual certificate installation, so we need to work through your case individually.

## Contact

For anything in this notice â€” questions, a request to defer, a problem after onboarding, or arranging early testing â€” email askxsts@microsoft.com.


## Appendix A: Implementation guidance

### A.1 The pattern

1. Decrypt the outer token with your relying party private key to get the inner JWT (unchanged).
2. Read kid (or x5t) from the inner header.
3. Look it up in a local cache.
4. If you do not hold that key, fetch it at runtime and cache the result.
5. Verify the signature, then validate the claims your service relies on.
6. Reject if the key cannot be resolved or the signature fails.

Also recommended:

- Warm the cache at startup and refresh the full set on an hourly schedule so early requests avoid a fetch â€” but never as a substitute for fetch-on-miss. This works with any endpoint that returns the whole set (jku, or the all-certificates endpoint). There is no equivalent for x5u, which is addressed by individual thumbprint, so you cannot know which certificates to fetch until a token names one.
- Coalesce concurrent fetches. One unknown key should result in one fetch, not one fetch per request in flight. A burst of traffic carrying a newly rotated key can otherwise turn into a burst of identical requests to our endpoint.
- Keep your cache tidy. Evict on expiry, or cap the size and evict least-recently-used. There is no fixed upper bound on the published set, although the actual number of public certificates is expected to be in the tens and we do not expect the published set to exceed 180. If your bespoke implementation absolutely requires a hard upper bound for its public-certificate cache, use 180 entries as a defensive ceiling.
- Set a sensible HTTP timeout and retry policy, and emit telemetry on cache-miss rate and fetch failures.

If your JWT library does this for you, you mostly need to confirm its defaults suit a frequently rotating issuer. Four questions to ask of whichever library you use:

1. When a token arrives with a key the library has never seen, does it resolve that key on the request that needs it, or only in the background? Background-only refresh means the request that first sees a new key is rejected. This is the one that matters most, it is often not the default, and it is worth testing rather than assuming.
2. How often does it refresh on a schedule? Configure an hourly refresh; defaults may be much longer.
3. Does it rate-limit forced refreshes, and do concurrent misses share a single fetch? Both are desirable: the first bounds what a flood of unrecognized key IDs can cost you, the second stops a burst of legitimate traffic turning into a burst of identical requests to us.
4. Where does it take the key set address from â€” your configuration, or the token? If from the token, you must validate the host (A.4).

### A.2 Efficient lookup when you retrieve the whole set

If you fetch the all-certificates endpoint, you do not need to compare an incoming token against every certificate in the list. The x5t/kid in the token header is the base64url-encoded SHA-1 thumbprint of the certificate's DER encoding â€” the standard x5t definition from RFC 7515 Â§4.1.7. Every mainstream cryptography library can compute it from a certificate you already hold.

Compute the thumbprint once per certificate as you load it, store the set in a dictionary keyed by that value, and look the token's kid/x5t up directly. The lookup then stays constant-time however large the published set grows, and it is the same cache shape the other endpoints use.

### A.3 The endpoints and what they return

Three endpoints publish signing keys. All three are supported, and none of them requires anything in Partner Center.

| Purpose | URL | Returns |
| --- | --- | --- |
| Key set â€” what jku points at | `https://xsts.auth.xboxlive.com/xsts/jwks` | A JWKS: {"keys":[â€¦]} with kid, kty, alg, use |
| All active signing certificates | `https://xsts.auth.xboxlive.com/xsts/signingkeys` | A JSON array of base64-encoded certificates |
| One certificate â€” what x5u points at | `https://xsts.auth.xboxlive.com/xsts/certificates/{x5t}` | A JSON object keyed by thumbprint, whose value is the PEM certificate |

The key set endpoint returns a format any JWKS client consumes directly. Individual keys may carry members beyond the ones listed above; RFC 7517 Â§5 requires that members you do not understand be ignored, so a compliant client is unaffected by them. If you parse the set yourself, do not reject a key for carrying an unrecognized member.

The other two endpoints return formats specific to us. In particular, the x5u endpoint does not follow the RFC 7515 Â§4.1.5 response format â€” instead of returning the PEM certificate as the body, it returns:

```json
{ "yTBPEaiFOBDysPD-foxHbqPofmI": "-----BEGIN CERTIFICATE-----\nMIIJ..." }
```

We are not currently changing these formats â€” services have consumed them for years, and they remain supported. But no JWT library consumes them out of the box, so code reading them is code you maintain yourself. That is the practical argument for moving to jwks when you are making changes anyway.

Staying on x5u? The flow is the same as any other: validate the host, fetch, read the PEM certificate for the x5t you were given, and cache it keyed by that thumbprint.

### A.4 Security requirements

- Validate the URI host before fetching. If you take the key set address from the token's jku/x5u rather than from your own configuration, only fetch when the URI is within the expected domain. Otherwise reject the token and do not fetch. Without this, an attacker who forges a token can point your service at a key they control. This is RFC 8725 Â§3.10.

| Signing certificate option | Signing JWK option |
| --- | --- |
| xsts.auth.xboxlive.com | xsts-keys.auth.xboxlive.com |

- Use HTTPS with full certificate and hostname validation.
- Do not let the token dictate its own verification algorithm. Reject alg: none, and take the algorithm from the published key material (the JWK's alg/kty) rather than the token header. This blocks algorithm-substitution attacks â€” such as a forged token asking to be verified as HMAC using a public key as the shared secret â€” and lets us introduce new algorithms without breaking you. If you keep a list of accepted algorithms, keep it in configuration, not code.
- Validate the token's claims once the signature verifies, according to what your service requires.

## Appendix B: .NET reference implementation

Examples use Microsoft's first-party Microsoft.IdentityModel. libraries â€” the same ones the ASP.NET Core JWT bearer authentication handler uses. The sample below was compiled, and its rotation behavior measured against a key server that publishes new keys on demand.

### B.1 Recommended: let the library manage the cache

You do not need to write a key cache â€” the library implements caching, refresh, and re-fetch on an unknown kid for you.

ConfigurationManager is normally used with an OpenID Connect provider, which publishes a metadata document at /.well-known/openid-configuration describing its endpoints and pointing at its key set. XSTS does not publish that metadata document â€” /xsts/jwks is the key set. So the one custom piece is a retriever that reads the address as a JWKS directly:

```csharp
using Microsoft.IdentityModel.Protocols;
using Microsoft.IdentityModel.Protocols.OpenIdConnect;
using Microsoft.IdentityModel.Tokens;

public sealed class XstsJwksRetriever : IConfigurationRetriever<OpenIdConnectConfiguration>
{
    public async Task<OpenIdConnectConfiguration> GetConfigurationAsync(
        string address, IDocumentRetriever retriever, CancellationToken cancel)
    {
        string json = await retriever.GetDocumentAsync(address, cancel);
        var config = new OpenIdConnectConfiguration();
        foreach (SecurityKey key in new JsonWebKeySet(json).GetSigningKeys())
        {
            config.SigningKeys.Add(key);
        }

        return config;
    }
}
```

Create the manager once for the lifetime of your service â€” it holds the cache:

```csharp
// Set once at startup, before the first validation. See point 1 below.
AppContext.SetSwitch("Switch.Microsoft.IdentityModel.UpdateConfigAsBlocking", true);

private static readonly ConfigurationManager<OpenIdConnectConfiguration> KeyManager =
    new("https://xsts.auth.xboxlive.com/xsts/jwks",
        new XstsJwksRetriever(),
        new HttpDocumentRetriever { RequireHttps = true })
    {
        AutomaticRefreshInterval = TimeSpan.FromHours(1),
    };

private static readonly TokenValidationParameters Parameters = new()
{
    ValidIssuer = "xsts.auth.xboxlive.com",
    ValidAudience = "<your relying party URI>",
    ConfigurationManager = KeyManager,   // the library owns key retrieval and caching
    RequireSignedTokens = true,
    ValidateIssuerSigningKey = true,
    ValidateLifetime = true,
    // No ValidAlgorithms: the algorithm comes from the published key material.
};
```

Validation is then ordinary:

```csharp
string innerJwt = DecryptOuterToken(outerToken);   // your existing relying party decryption
var handler = new JsonWebTokenHandler();

TokenValidationResult result = await handler.ValidateTokenAsync(innerJwt, Parameters);

if (!result.IsValid)
{
    throw new SecurityTokenValidationException("XSTS token validation failed.", result.Exception);
}

ClaimsIdentity identity = result.ClaimsIdentity;   // safe to read claims only past this point
```

How this library answers the four questions in A.1:

1. Resolving a new key on the request that needs it â€” only with the UpdateConfigAsBlocking switch shown above. Without it the refresh runs on a background thread and the request that first sees the new key is rejected; we measured the following request being rejected as well. The switch is process-wide, and concurrent requests for the same new key share one fetch.
2. Scheduled refresh â€” AutomaticRefreshInterval, 12 hours by default, lowered to 1 hour above.
3. Forced-refresh rate limit â€” RefreshInterval, 5 minutes by default, left as is. At most one on-demand fetch per interval; anything else is rejected from cache without a network call.
4. Key set address â€” taken from configuration above, which is safe: the address is stable and will not change.

### B.2 Other ecosystems

The mainstream JWT libraries for Java, Node.js, Python, and Go all ship JWKS clients with equivalent caching and refresh-on-unknown-key behavior, so the same "configure the key set address once and let the library handle rotation" approach applies.

## See also

[XBOX services security tokens (XSTS tokens) for GDK title use](../services\fundamentals\s2s-auth-calls\service-authentication\security-tokens/live-security-tokens.md)

[Best Practices for Secure Web Requests and WebSockets for Microsoft Game Development Kit Titles](./gc-secure-webrequest-impl.md)



