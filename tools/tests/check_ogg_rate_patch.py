#!/usr/bin/env python3
"""Portable checks for ogg_rate_patch.py: Vorbis header parsing on synthetic pages, quality choice, and, when
ffmpeg is installed, a round trip on a synthetic MO2 tree (winner order, case, .ogg.ogg, --exclude, rerun,
stale output, refusal of a foreign folder). Writes only temporary files."""
from pathlib import Path
import json
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ogg_rate_patch as tool  # noqa: E402


def page(packet):
    """First Ogg page carrying one packet (CRC not checked by the tool)."""
    return b'OggS\x00\x02' + bytes(20) + bytes([1, len(packet)]) + packet


def ident(channels, rate, nominal):
    return b'\x01vorbis' + struct.pack('<IBIiiiBB', 0, channels, rate, 0, nominal, 0, 0xb8, 1)


def check_parsing():
    assert tool.vorbis_info(page(ident(2, 48000, 160000))) == (2, 48000, 160000)
    assert tool.vorbis_info(page(ident(1, 44100, -1))) == (1, 44100, -1)
    assert tool.vorbis_info(page(b'OpusHead' + bytes(22))) is None
    assert tool.vorbis_info(page(ident(2, 48000, 1))[:40]) is None
    assert tool.vorbis_info(b'RIFF' + bytes(60)) is None
    assert tool.quality(2, 160000, None) == 5
    assert tool.quality(1, 96000, None) == 6
    assert tool.quality(2, 499821, None) == 8 and tool.quality(1, 24000, None) == 3
    assert tool.quality(2, -2, 190000) == 6 and tool.quality(2, 0, None) == 6


def tone(path, rate, channels=1):
    path.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(['ffmpeg', '-nostdin', '-loglevel', 'error', '-f', 'lavfi', '-i', f'sine=f=440:r={rate}:d=0.3',
                    '-ac', str(channels), '-c:a', 'libvorbis', '-q:a', '4', str(path)], check=True)


def check_round_trip(root):
    gamma, mods = root / 'GAMMA', root / 'GAMMA/mods'
    tone(mods / 'High/gamedata/sounds/a/hi.ogg', 48000, 2)  # wins over Low's 44.1 kHz copy
    tone(mods / 'Low/gamedata/sounds/a/hi.ogg', 44100)
    tone(mods / 'High/gamedata/sounds/a/ok.ogg', 44100)  # wins at 44.1 kHz over Low's 48 kHz copy
    tone(mods / 'Low/gamedata/sounds/a/ok.ogg', 48000)
    tone(mods / 'Low/Gamedata/Sounds/B/Case.OGG', 32000)
    tone(mods / 'Low/gamedata/sounds/a/odd.ogg.ogg', 48000)
    tone(mods / 'Old/gamedata/sounds/a/old.ogg', 44100)  # an older re-encode mod, excluded below
    tone(mods / 'Src/gamedata/sounds/a/old.ogg', 96000)
    tone(mods / 'Off/gamedata/sounds/a/off.ogg', 48000)
    tone(root / 'Anomaly/gamedata/sounds/loose.ogg', 22050)
    (gamma / 'profiles/G.A.M.M.A').mkdir(parents=True)
    (gamma / 'profiles/G.A.M.M.A/modlist.txt').write_bytes(b'# header\r\n+High\r\n-Off\r\n+Old\r\n+Low\r\n+Src\r\n')
    out = root / 'out'
    entries, odd, errors, mods_used = tool.build(gamma, out, ['Old'])
    got = {e['path']: (e['source_mod'], e['modlist_line'], e['source_rate'], e['channels']) for e in entries}
    assert not errors, errors
    assert got == {'gamedata/sounds/a/hi.ogg': ('High', 2, 48000, 2), 'gamedata/sounds/b/case.ogg': ('Low', 5, 32000, 1),
                   'gamedata/sounds/a/old.ogg': ('Src', 6, 96000, 1),
                   'gamedata/sounds/loose.ogg': ('Anomaly/gamedata (loose)', None, 22050, 1)}, got
    assert [o[0] for o in odd] == ["sounds/a/odd.ogg.ogg"] and mods_used[0] == (2, "High"), (odd, mods_used)
    for e in entries:
        assert tool.vorbis_info(tool.read_head(out / e['path']))[:2] == (e['channels'], 44100)
        assert tool.sha256(out / e['path']) == e['output_sha256']
    assert 'above line 2 (High)' in (out / 'meta.ini').read_text()
    before = {p: p.stat().st_mtime_ns for p in out.rglob('*')}
    tool.build(gamma, out, ['Old'])
    assert {p: p.stat().st_mtime_ns for p in out.rglob('*')} == before, 'rerun rewrote files'
    shutil.rmtree(mods / 'Src')
    entries, *_ = tool.build(gamma, out, ['Old'])
    assert not (out / 'gamedata/sounds/a/old.ogg').exists() and len(entries) == 3
    assert len(json.loads((out / tool.MANIFEST).read_text())['files']) == 3
    try:
        tool.build(gamma, mods / 'Low')
    except SystemExit:
        pass
    else:
        raise AssertionError('wrote into a folder without a manifest')


def main():
    check_parsing()
    if not shutil.which('ffmpeg'):
        print('ogg_rate_patch: header parsing passed; ffmpeg not found, round trip NOT tested', file=sys.stderr)
        sys.exit(2)  # not a pass: the re-encode was never exercised
    with tempfile.TemporaryDirectory(prefix='ogg-rate-test-') as directory:
        check_round_trip(Path(directory))
    print('ogg_rate_patch: header parsing, winner order, rerun and stale output passed')


if __name__ == '__main__':
    main()
