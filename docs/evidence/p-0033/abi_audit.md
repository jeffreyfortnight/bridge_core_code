# P-0033 ABI audit — every place we hand a structure to the title

Method: read our code, compare each field offset against the local trusted header
(`GDKX .../xmem.h`, `d3d12.h`) or the documented console request, and lock the result with a
compile-time `offset_of!` assert. A `SHIFT` here would be a W1 candidate; the table records the
verdict for each site. MEASURED = the assert compiles and the tests pass; the values are read
from our source, not from a run.

| site | struct / param | our offset | contract offset | source of truth | verdict |
|---|---|---|---|---|---|
| `typed_cred.rs` ConsoleRequest.options | u64 | 0x00 | 0x00 | documented console request (0x48) | OK |
| `typed_cred.rs` ConsoleRequest.dest | union {ptr, page} | 0x08 | 0x08 | same | OK |
| `typed_cred.rs` ConsoleRequest.dest.page_offset | u16 | 0x10 | 0x10 (low 16 bits) | same | OK |
| `typed_cred.rs` ConsoleRequest.dest_size | u32 | 0x18 | 0x18 | same | OK |
| `typed_cred.rs` ConsoleRequest.file | usize | 0x20 | 0x20 | same | OK |
| `typed_cred.rs` ConsoleRequest.file_offset | u64 | 0x28 | 0x28 | same | OK |
| `typed_cred.rs` ConsoleRequest.source_size | u32 | 0x30 | 0x30 | same | OK |
| `typed_cred.rs` ConsoleRequest.intermediate | u32 | 0x34 | 0x34 | same | OK |
| `typed_cred.rs` ConsoleRequest.tag | u64 | 0x38 | 0x38 | same | OK |
| `typed_cred.rs` ConsoleRequest.name | usize | 0x40 | 0x40 | same | OK |
| `alloc_info.rs` ResourceDesc.dimension | u32 | 0x00 | 0x00 | PC `D3D12_RESOURCE_DESC` | OK |
| `alloc_info.rs` ResourceDesc.alignment | u64 | 0x08 | 0x08 | same (UINT64, hence 56 bytes) | OK |
| `alloc_info.rs` ResourceDesc.width | u64 | 0x10 | 0x10 | same | OK |
| `alloc_info.rs` ResourceDesc.height | u32 | 0x18 | 0x18 | same | OK |
| `alloc_info.rs` ResourceDesc.depth_or_array_size | u16 | 0x1c | 0x1c | same | OK |
| `alloc_info.rs` ResourceDesc.mip_levels | u16 | 0x1e | 0x1e | same | OK |
| `alloc_info.rs` ResourceDesc.format | u32 | 0x20 | 0x20 | same | OK |
| `alloc_info.rs` ResourceDesc.sample_count | u32 | 0x24 | 0x24 | same | OK |
| `alloc_info.rs` ResourceDesc.sample_quality | u32 | 0x28 | 0x28 | same | OK |
| `alloc_info.rs` ResourceDesc.layout | u32 | 0x2c | 0x2c | same | OK |
| `alloc_info.rs` ResourceDesc.flags | u32 | 0x30 | 0x30 | same (devwrap writes here) | OK |
| `devwrap.rs` desc_copy[6] (flags) | raw u64 word | byte 0x30 | 0x30 | same | OK |
| `typed_xapu.rs` XApuResult | 80 bytes | 0..0x50 | 80 bytes (mf_x__xapu.h) | header + layout test | OK |
| `page_pool.rs` page array (out) | `n` x usize | element i | `n` numbers, 64 KiB pages | `xmem.h` + REPORTED console pager | OK (numbers are 16-frame multiples, below the 21-bit field; `abi_pages` tests) |
| `typed_cred.rs` FileInstance | COM object (vtbl, refs, handle, closed) | n/a | the title must call methods, never read fields | our own ABI | OK (no title-side layout) |

## Consequences for W1 (`0x217800` used as a pointer)

- **H1.1 (struct shift) — REFUTED by reading** for the two structures that carry a size field the
  title could confuse with a pointer: the DStorage request (0x48) and the resource desc (56).
  Both match field-for-field, and the offsets are now compile-time asserts, so a future edit that
  shifts them fails the build.
- **H1.3 (page-destination confusion) — still open but narrowed.** The option bits we test are
  `dest = bit21`, `source = bit23`, and `source_type() = bit22`; the reference reports
  `destination = bit21`, `source = bit22`. Bit22/23 disagree between our code and the reference,
  so a request whose source is an address could be treated as a file object. That affects the
  SOURCE side; it cannot by itself write a size into a destination pointer. Recorded as a real
  discrepancy to settle with a request dump, not as the W1 cause.
- **H1.2 (successful call with a zero base) — the leading candidate.** Nothing in the audited
  layouts can turn a size into a pointer; a `base + cursor` where `base == 0` and `cursor == size`
  produces exactly `dst == size`, which is what the crash shows (`0x217800` written, size
  `0x2173a0`). `RTC_DIAG_FAULT_CTX` scans the stack and every readable register for the faulting
  value and dumps the page ledger, so one run names the holder.
- **H1.4 (title reads our file object) — REFUTED by shape.** `FileInstance` is a COM object; the
  title gets an interface pointer and calls slots.

## What is NOT audited here

- Console-only structures we never materialise (PSO cache packets, ACP command blocks): out of
  scope for this wall and already characterised in STATUS.
- `typed_alloc_xmem::Region` and other structures that live only in our own memory: no title ABI.
