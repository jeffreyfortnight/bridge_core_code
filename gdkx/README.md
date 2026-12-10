# gdkx — vendored Microsoft GDK (Xbox) reference

Trusted local reference. **Read-only: nothing here is built, linked or shipped.** It exists so that
console ABI questions (slot order, struct layout, argument order, format codes) are answered from the
vendor's own headers inside the repository instead of from memory or from the internet.

## Origin

| | |
|---|---|
| Archive | `Xbox-DEV-2026-10-Microsoft-GDKX-10.0.26100.9661.zip` (21.9 GB, held outside the repo at `C:\unreal_project\GDKX\`) |
| Product | Microsoft GDKX 2026.10, build `10.0.26100.9661` |
| Extracted | 2026-12-10, from the nested archives `2026.10-GDKX-ExtractedforBuildSystems.ZIP` and `2026.10-GDKX-MarkdownDocsOnly.ZIP` |

## What is committed

| Path | Content | Size |
|---|---|---|
| `headers/` | the complete include tree of `ExtractedforBuildSystems` — 1016 files, all platforms and toolkits (`xbox/include`, `windows/include`, `GXDK/gameKit/Include`, `GXDK/toolKit/include`, `GRDK/ExtensionLibraries/*/Include`) | 56 MB |
| `docs/` | the GDK documentation in Markdown — 5885 `.md`/`.yml`/`.txt` files from `MarkdownDocsOnly` | 39 MB |

Primary header for this project: `headers/Microsoft GDK/261000/xbox/include/gen9/d3d12_xs.h`
(the console D3D12 device function tables; `tools/table_map.py` parses it and asserts 139 slots with
slot `0x85 = CreatePlacedResourceX1`). `xg_xs.h`, `xmem.h`, `apu.h`, `mf_x/xapu.h`,
`mf_x/xdspaudio.h` sit next to it.

## What is excluded, and why

- `*.lib`, `*.dll`, `*.exe`, installers, redistributables, samples, tools, build systems: proprietary
  binaries, forbidden by AGENTS §1. Only headers and text documentation are vendored.
- Documentation images (3065 `.png`, 36 `.gif`, 53 `.jpg`, 570 MB) and `GDK.chm` (674 MB): binary
  assets. The Markdown text carries the contract knowledge; the images do not, and they would add
  ~1.2 GB of binaries to the repository.

Both exclusions are deliberate and recorded here so that nobody re-adds them by accident. If a
question truly needs an image or the CHM, open the archive outside the repo.

## Rules

- Never modify a file here. Cite it by path in code comments and in `SKILL.md`.
- Never build against it: the target title is a console image; the PC runtime has no GDKX.
- The 6 flat files that used to sit in this directory (`Microsoft GDK__261000__xbox__include__*.h`)
  were byte-identical to their tree counterparts (sha256 compared before deletion) and were removed
  so that a header has exactly one path in the repository.
