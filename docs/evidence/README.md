# docs/evidence — what is committed, and what is not

Policy (AGENTS.md §5a). Evidence exists to prove a verdict, not to archive build output.

## Committed per step

`summary.md` / `summary.txt`, `mode.txt`, `launcher.out.txt`, `launcher.err.txt`, and the small
dumps or traces a verdict actually cites (`typed-extract.txt` when it is the cited artifact, ring
dumps, `hang-*.log` thread dumps). One live gate log: `gate/verify.log`, overwritten by every gate
run — its history is `git log`.

## Not committed

- Full `verify*.log` of every session (95% identical build output). 125 of them were deleted on
  2026-12-10; they remain recoverable from git history.
- Per-call `typed-extract.txt` larger than 1 MB: these are near-duplicates of a series and the
  verdict counts live in `summary.txt`. 71 of them (182 MB) were deleted on 2026-12-10.
- Raw `typed.log` (28-58 MB/run) — stays in `%TEMP%`.
- Raw ETW captures (`.etl`, exported `game.csv`) — `.gitignore` keeps them local; the analysed
  verdict is the committed artifact.
- Duplicate sanity runs: one final directory per sanity series (`a1-sanity2`, `a4-sanity3` kept;
  `a1-sanity`, `a2-sanity`, `a4-sanity` deleted).

## Recovering a retired file

    git log --diff-filter=D --oneline -- <path>     # find the commit that removed it
    git show <commit>^:<path> > <path>              # bring it back

Nothing was lost: the S3 diet removed 188 MB from the working tree and 0 bytes from history.

## Numbers (2026-12-10)

| | before | after |
|---|---|---|
| tracked evidence files | 2717 | 2518 |
| tracked evidence size | 225 MB | 37 MB |
