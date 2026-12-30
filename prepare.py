"""Stage the inputs of the LOGIL.DLL (InterLink 3.31, The Major BBS 6 DOS) build in obj/ and ref/.

The sources come from SRC/.  Compiler options are those of the Major BBS 6.2 SDK's MAKDLL.CFG, link options those of
its link step.  Every other input is a genuine vendor file that DOS reads from the build kit (K:, see dos.py).
"""
import io, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC, OBJ, REF = HERE / 'SRC', HERE / 'obj', HERE / 'ref'
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Internet & Networking/InterLink/'
               'InterLink 3.31 DOS.zip')
INNER = 'LOGICOM.ZIP'                                    # the module's files are in a ZIP file inside the archive
DLL, MSGFILE = 'LOGIL.DLL', 'LOGIL.MSG'
SHA = '400b6a1eeaf7d63072ef2c87017d005f312cfe5aabb9520002e1a7d338923194'
LINKED = ['ILINK', 'ACTWRD']                             # linked by name, in this order
LIBRARY = ['LOGUTL', 'DATIME']                           # the author's general routines, linked from LOGICOM.LIB
OBJECTS = LINKED + LIBRARY
CFG = ['-2 -P-c -d -mh! -h -Tt', '-O -DTSC_C -DPHARLAP -K -c', '-O -Ob -Oe -Os -k- -Ol -Op',
       '-weas -wpin -wamb -wamp -wdef -wnod -w-pro', '-wstv -wuse -wcln -wsig -wucp -g255',
       r'-I.;K:\BBSV6\SRC;K:\BC31\INCLUDE;K:\RUN286\INC']
START = r'K:\RUN286\BC3\LIB\C0PHDLL'
LIBS = [r'K:\RUN286\BC3\LIB\PHAPI', r'K:\BBSV6\DLIB\GALIMP', r'K:\BBSV6\DLIB\GSBLIMP',
        # last: with a library of ordinary objects behind the others TLINK 5.1 starts segment 1 with 16 zero bytes, as in
        # the original; with all four objects linked by name it does not
        'LOGICOM']


def member(name):
    """One file straight from the release archive (read only)."""
    with zipfile.ZipFile(ARCHIVE) as outer, zipfile.ZipFile(io.BytesIO(outer.read(INNER))) as inner:
        return inner.read(name)


def put(name, lines):
    (OBJ / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))


def main():
    """Fill ref/ and obj/: the original, sources with DOS line ends, the release's message file, batch files."""
    REF.mkdir(exist_ok=True)
    original = member(DLL)
    assert sha256(original).hexdigest() == SHA, 'not the 3.31 DLL'
    (REF / DLL).write_bytes(original)
    (OBJ / MSGFILE).write_bytes(member(MSGFILE))         # BBSMSX makes the message numbers, LOGIL.H, of it
    for f in SRC.iterdir(): (OBJ / f.name).write_bytes(f.read_bytes().replace(b'\n', b'\r\n'))
    put('CC.CFG', CFG)
    put('BUILD.LNK', [START + ' +'] + [o + ' +' for o in LINKED[:-1]] + [
        LINKED[-1], DLL, 'LOGIL.MAP', ' '.join(LIBS) + ' /Twd /s /n', 'LOGIL.DEF'])
    put('RUN.BAT', ['@echo off', r'path k:\bc31\bin', r'k:\bbsv6\bbsmsx LOGIL > MSX.LOG'] +
        [f'bcc +CC.CFG {o}.C > {o}.LOG' for o in OBJECTS] +
        ['tlib LOGICOM.LIB ' + ' '.join('+' + o for o in LIBRARY) + ' > LIB.LOG',
         'tlink @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto done', 'echo ok > LINK.OK', ':done', 'exit'])
