# Root-signature no-forward A/B — REFUTED as an instrument (not as a lead)

MEASURED 2026-12-10. New opt-in runner switch `-NoRootSigFwd` set
`RTC_PROXY_FWD_GFX_X_D3D12SERIALIZEVERSIONEDROOTSIGNATURE=0` (production default stays `1`).
The switch existed only for this verdict and is deleted in the verdict commit (AGENTS §6a).

| run | firsttick | wall | exit | guards |
|---|---:|---|---|---|
| `rootsig-nofwd1` | 0 | `IMG+0x247af2d` | `0xe06d7363` (MSVC C++ throw) | all 0 |
| `rootsig-nofwd2` | 0 | `IMG+0x247af2d` | `0xe06d7363` | all 0 |
| `rootsig-nofwd3` | 0 | `IMG+0x247af2d` | `0xe06d7363` | all 0 |

3/3 die at ~13 s **before `E1K firsttick`**, with `survival_ms=0` and no device-use window. The title
needs a serialized root signature at init; refusing the forward removes the workload, exactly like
E3's command-signature skip. This is a confound, not evidence about the device-loss trigger.

The underlying root-sig **lead stays open** on separate evidence: `docs/evidence/w1-stack2/
typed-extract.txt` shows an AV at `NTDLL+0xdbbde` with `last_typed_call=
D3D12SerializeVersionedRootSignature` and nvspcap64 frames, reading `0xffffffffffffffff`. A future
test must translate the console flags/nested structures correctly, not merely drop the call.
No fix is claimed here; do not resurrect the no-forward switch without a new measurement.
