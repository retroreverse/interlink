# InterLink 3.31 (The Major BBS 6 DOS) / interlink-dos: HANDOFF (2026-12-23)

**Status: byte-identical.** `LOGIL.DLL` is TLINK's own output, 87,701 bytes, `cmp -s` exit 0. No post-link step.
SHA-256, built and released: `400b6a1eeaf7d63072ef2c87017d005f312cfe5aabb9520002e1a7d338923194`.

    python3 build.py        # deletes obj/, ref/ and the DLL, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then segment by segment

- Archive (only read): `2 Modules/Internet & Networking/InterLink/InterLink 3.31 DOS.zip`. The module's files are in
  `LOGICOM.ZIP` inside it.

## Files

- `SRC/ILINK.C`, `ILINK.H`: the module. `SRC/ACTWRD.C`: action words. `SRC/LOGUTL.C`, `.H`: the author's general
  routines, with the activation check. `SRC/DATIME.C`, `.H`: dates and times. `SRC/LOGIL.DEF`: export and description.
- `SRC/LICENSE.H`: constants of the activation check, read once from the released DLL. **Do not publish or commit it.**
  The same goes for `LOGIL.DLL`, `ref/` and `obj/` (vendor files).
- `prepare.py` (staging), `dos.py` (DOSBox runner), `ne.py` (NE reader). `obj/` holds the last build and the link map.

The message numbers (`LOGIL.H`) come from the release's `LOGIL.MSG`, through the SDK's `BBSMSX`.

## Toolchain

All vendor tools, run in DOSBox Staging from the read-only kit `research/point-patches-fromtag/work/td/build/drive`.

| | |
|---|---|
| Compiler | Borland C++ 3.1 `BCC.EXE` (`87c6dfbad817`), options of the SDK's `MAKDLL.CFG` (`prepare.py`, `CFG`) |
| Librarian | `TLIB.EXE` 3.02 of the same Borland C++ (`619d266dd612`) |
| Linker | TLINK 5.1 (`ab8b8b96c1bd`), `/Twd /s /n` |
| Start-up object | Phar Lap 286 `C0PHDLL.OBJ` (`6a22aed8ab93`) |
| Libraries | Phar Lap `PHAPI.LIB` (`9a3858381611`); Major BBS 6.2 `GALIMP.LIB` (`f2dbdf67b221`), `GSBLIMP.LIB` (`b2d1d7eba42b`); then the module's own `LOGICOM.LIB` |
| SDK | The Major BBS 6.2 headers and `BBSMSX.EXE` (`dec916da1c16`) |

Flags: `-2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -Ob -Oe -Os -k- -Ol -Op`, plus warning switches and `-g255`.
Other Borland versions were not tried.

## Things that matter for the match

- **`LOGUTL` and `DATIME` are linked from a library, listed last.** Segment 1 of the release starts with 16 zero bytes.
  With all four objects linked by name they are missing. The library's name, and that it held exactly these two objects,
  are guesses.
- **No `FPDMY`.** With it on the line, conversion code from `MATHH.LIB` is linked in that the release does not have.
- The order of the `extern` lines in `ILINK.H` matters: variables without an initialiser are laid out in its reverse.
- Strings are pooled in the order they first appear, after the tables, so tables and routines must stay where they are.
- Some spellings only follow the compiler, for example `switch` with one case, and the last case without `break` in
  `ilkick()`.

## What is certain and what is not

The match proves code and data, not names, comments, layout or the names of the source files.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed. Nothing committed.
