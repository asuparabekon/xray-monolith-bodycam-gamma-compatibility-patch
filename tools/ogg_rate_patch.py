#!/usr/bin/env python3
"""Generate a local MO2 mod that re-encodes winning OGG sounds to 44.1 kHz.

The engine plays only 44.1 kHz OGG sounds (xrSound SoundRender_Source_loader.cpp: "Invalid source rate");
any other rate stays silent. This reads the profile's modlist, finds the copy of each gamedata/sounds/**/*.ogg
that wins at runtime (MO2 overwrite, then enabled mods from the top of modlist.txt, then loose
Anomaly/gamedata; paths compare without case), and re-encodes every winner whose Vorbis header is not 44.1 kHz
to the same relative path in --out, with the same channel count and a quality close to the source bitrate.

- Base db archives are not read; their sounds are stock Anomaly files.
- Names ending in .ogg.ogg are listed and left alone (the engine strips one .ogg and adds it back, so they
  are probably never loaded); so are files that are not Ogg Vorbis.
- Mods holding this tool's manifest, and mods named with --exclude, are not read as sources.
- Only --out is written. A rerun keeps outputs whose source is unchanged and removes outputs that are no
  longer needed. The output is a local mod, never part of the mod zip.
See README.md "Audio sample rates".
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import sys

RATE = 44100
MANIFEST = 'ogg_rate_manifest.json'
# libvorbis -q:a and its approximate bitrate for 44.1 kHz stereo (kbit/s)
QUALITY = [(64, 0), (80, 1), (96, 2), (112, 3), (128, 4), (160, 5), (192, 6), (224, 7), (256, 8), (320, 9)]


def vorbis_info(head):
    """(channels, rate, nominal bit/s) from the Vorbis identification header on the first Ogg page, else None."""
    if len(head) < 27 or head[:4] != b'OggS':
        return None
    packet = head[27 + head[26]:][:30]
    if len(packet) < 30 or packet[:7] != b'\x01vorbis':
        return None
    channels, rate, _, nominal = struct.unpack_from('<BIii', packet, 11)
    return channels, rate, nominal


def average_bps(path, rate):
    """Average bit/s from file size and the last page's granule position, else None."""
    size = os.path.getsize(path)
    with open(path, 'rb') as f:
        f.seek(max(0, size - 65536))
        tail = f.read()
    i = tail.rfind(b'OggS')
    granule = struct.unpack_from('<q', tail, i + 6)[0] if 0 <= i <= len(tail) - 14 else 0
    return size * 8 * rate / granule if granule > 0 else None


def quality(channels, nominal, measured):
    """libvorbis quality whose stereo-equivalent bitrate first reaches the source's, kept within q3..q8:
    lower adds audible loss to a second lossy encode, higher only grows the file."""
    bps = nominal if nominal > 0 else measured
    if not bps:
        return 6
    kbps = bps / 1000 * 2 / max(1, channels)
    return max(3, min(8, next((q for limit, q in QUALITY if kbps <= limit), 10)))


def sounds(root):
    """{lowercase 'sounds/...' path: file} for every file under root/gamedata/sounds, any case."""
    found = {}
    tops = [s for g in root.glob('*') if g.name.lower() == 'gamedata' for s in g.glob('*') if s.name.lower() == 'sounds']
    for top in sorted(tops):
        for dirpath, _, files in os.walk(top):
            for name in files:
                path = os.path.join(dirpath, name)
                found.setdefault('sounds/' + os.path.relpath(path, top).replace(os.sep, '/').lower(), path)
    return found


def sources(gamma, exclude, out, profile):
    """(label, modlist line or None, root) in runtime priority order."""
    yield 'overwrite', None, gamma / 'overwrite'
    lines = (gamma / 'profiles' / profile / 'modlist.txt').read_text(encoding='utf-8', errors='replace').splitlines()
    for number, line in enumerate(lines, 1):
        root = gamma / 'mods' / line[1:]
        if line.startswith('+') and line[1:] not in exclude and not (root / MANIFEST).exists() and root.resolve() != out:
            yield line[1:], number, root
    yield 'Anomaly/gamedata (loose)', None, gamma.parent / 'Anomaly'


def winners(gamma, exclude, out, profile):
    """{key: (label, line, path)} for every winning .ogg."""
    win = {}
    for label, number, root in sources(gamma, exclude, out, profile):
        for key, path in sounds(root).items():
            if key.endswith('.ogg'):
                win.setdefault(key, (label, number, path))
    return win


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            h.update(block)
    return h.hexdigest()


def read_head(path):
    with open(path, 'rb') as f:
        return f.read(512)


def encode(source, target, channels, q):
    """Re-encode to 44.1 kHz Vorbis next to target, check the result, then move it into place."""
    target.parent.mkdir(parents=True, exist_ok=True)
    tmp = target.with_name(target.name + '.tmp')
    try:
        subprocess.run(['ffmpeg', '-nostdin', '-hide_banner', '-loglevel', 'error', '-y', '-i', source, '-map', '0:a:0',
                        '-ar', str(RATE), '-ac', str(channels), '-c:a', 'libvorbis', '-q:a', str(q),
                        '-fflags', '+bitexact', '-flags:a', '+bitexact', '-f', 'ogg', str(tmp)],
                       check=True, capture_output=True)
        info = vorbis_info(read_head(tmp))
        if not info or info[:2] != (channels, RATE):
            raise RuntimeError(f'ffmpeg wrote {info} for {source}')
    except BaseException:
        tmp.unlink(missing_ok=True)
        raise
    os.replace(tmp, target)


def write_if_changed(path, text):
    if not path.exists() or path.read_text(encoding='utf-8') != text:
        path.write_text(text, encoding='utf-8', newline='\n')


def build(gamma, out, exclude=(), profile='G.A.M.M.A'):
    out = out.resolve()
    if out.exists() and any(out.iterdir()) and not (out / MANIFEST).exists():
        raise SystemExit(f'{out} is not empty and holds no {MANIFEST}; refusing to write there')
    old = {e['path']: e for e in json.loads((out / MANIFEST).read_text(encoding='utf-8'))['files']} if (out / MANIFEST).exists() else {}
    entries, odd, errors = [], [], []
    for key, (label, number, path) in sorted(winners(gamma, set(exclude), out, profile).items()):
        info = vorbis_info(read_head(path))
        if key.endswith('.ogg.ogg') or not info:
            if not info or info[1] != RATE:
                odd.append((key, label, info))
            continue
        channels, rate, nominal = info
        if rate == RATE:
            continue
        rel = 'gamedata/' + key  # lower case; MO2 and the engine compare paths without case
        entry = {'path': rel, 'source_mod': label, 'modlist_line': number, 'source_rate': rate, 'channels': channels,
                 'quality': quality(channels, nominal, average_bps(path, rate)), 'source_sha256': sha256(path)}
        target = out / rel
        prev = old.get(rel)
        try:
            if not (prev and all(prev[k] == entry[k] for k in ('source_sha256', 'channels', 'quality'))
                    and target.is_file() and sha256(target) == prev['output_sha256']):
                encode(path, target, channels, entry['quality'])
            entry['output_sha256'] = sha256(target)
            entries.append(entry)
        except (subprocess.CalledProcessError, RuntimeError, OSError) as e:
            errors.append((rel, label, getattr(e, 'stderr', b'') or str(e)))
    keep = {e['path'] for e in entries}
    for rel in set(old) - keep:  # only files this tool wrote
        if '..' not in Path(rel).parts:
            (out / rel).unlink(missing_ok=True)
    for dirpath, _, _ in sorted(os.walk(out / 'gamedata'), reverse=True):
        if not os.listdir(dirpath):
            os.rmdir(dirpath)
    out.mkdir(parents=True, exist_ok=True)
    mods = sorted({(e['modlist_line'], e['source_mod']) for e in entries if e['modlist_line']})
    above = f'above line {mods[0][0]} ({mods[0][1]})' if mods else 'anywhere'
    write_if_changed(out / 'meta.ini', '[General]\ngameName=stalkeranomaly\nmodid=0\nversion=1\ncategory="-1,"\n'
                     'comments=OGG sounds re-encoded to 44.1 kHz by Bodycam GAMMA Patch tools/ogg_rate_patch.py. '
                     'The engine does not play other rates.\n'
                     f'notes=MO2 priority: {above}, so it wins against every source mod in {MANIFEST}.\n')
    write_if_changed(out / MANIFEST, json.dumps({'files': entries}, indent=1) + '\n')
    return entries, odd, errors, mods


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--gamma', type=Path, required=True, help='the GAMMA folder (holds mods/, profiles/ and overwrite/)')
    p.add_argument('--profile', default='G.A.M.M.A', help='MO2 profile whose modlist decides the winners')
    p.add_argument('--out', type=Path, required=True, help='MO2 mod folder (new, empty, or an earlier output)')
    p.add_argument('--exclude', action='append', default=[], metavar='MOD',
                   help='MO2 mod name not to read as a source (for example an older re-encode mod being replaced)')
    a = p.parse_args()
    entries, odd, errors, mods = build(a.gamma, a.out, a.exclude, a.profile)
    for e in entries:
        print(f"{e['path']}: {e['source_mod']} line {e['modlist_line']}, {e['source_rate']} Hz, {e['channels']} ch, q{e['quality']}")
    for key, label, info in odd:
        print(f'left alone: {key} from {label}: ' + (f'{info[1]} Hz, double .ogg extension' if info else 'not Ogg Vorbis'))
    for rel, label, message in errors:
        print(f'failed: {rel} from {label}: {message}', file=sys.stderr)
    print(f'{len(entries)} files in {a.out}; MO2 priority: ' +
          (f'above line {mods[0][0]} ({mods[0][1]}); sources: ' + ', '.join(f'{n} ({m})' for n, m in mods) if mods else 'anywhere'))
    sys.exit(1 if errors else 0)


if __name__ == '__main__':
    main()
