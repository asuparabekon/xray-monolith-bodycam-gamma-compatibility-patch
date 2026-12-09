"""Builds this mod's release zip, an MO2 installer (FOMOD), and an MO2 mod folder from the repo.

    python tools/package.py                 # dist/<name> <version>.zip
    python tools/package.py --stage DIR     # also write the default install into DIR (used by deploy)

installer.ini says which gamedata files each installer option installs; every other file is the core.
The zip holds fomod/info.xml and fomod/ModuleConfig.xml, core/ (meta.ini, README.md, PROVENANCE.md and
the core gamedata/), and options/<id>/gamedata/ per option. MO2 runs the installer from fomod/: the core
always installs, each option when ticked, all into the mod folder's root. Entries are sorted and carry a
fixed timestamp, so the same tree gives the same zip. Name and version come from meta.ini ([General]
modName, version).

--stage writes what the installer installs with its pre-ticked (default=on) options: the core and those
options' files at the mod folder root. It must be a new or empty directory outside this checkout, not an
ancestor of it and not overlapping the archive output; anything else is refused before a file is
written. A manifest naming a missing file, or one file in two options, is refused too."""
import argparse
import configparser
import hashlib
import os
import shutil
import sys
import tempfile
import zipfile
from xml.sax.saxutils import escape, quoteattr

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SKIP_EXT = ('.bak', '.tmp', '.orig', '.rej')
DOCS = ('meta.ini', 'README.md', 'PROVENANCE.md')
ZIP_TIME = (1980, 1, 1, 0, 0, 0)


def gamedata_files():
    """Every shipped gamedata file, as a path relative to gamedata/ with forward slashes."""
    files = []
    base = os.path.join(ROOT, 'gamedata')
    for dp, dn, fn in os.walk(base):
        dn.sort()
        for f in sorted(fn):
            if not f.lower().endswith(SKIP_EXT):
                files.append(os.path.relpath(os.path.join(dp, f), base).replace(os.sep, '/'))
    return files


def read_installer(files):
    """(steps, options): steps as [(id, name, description)], options as [(id, step, name, description,
    default, [files])] in installer.ini order. Refuses a missing or doubly claimed file."""
    cp = configparser.ConfigParser(interpolation=None, comment_prefixes=(';',))
    cp.optionxform = str
    with open(os.path.join(ROOT, 'installer.ini'), encoding='utf-8') as f:
        cp.read_file(f)
    steps, options, owner = [], [], {}
    known = {p.lower(): p for p in files}
    for section in cp.sections():
        kind, _, ident = section.partition('.')
        s = cp[section]
        if kind == 'step':
            steps.append((ident, s['name'], s.get('description', '')))
        elif kind == 'option':
            listed = []
            for p in s['files'].split():
                real = known.get(p.lower())
                if real is None:
                    raise SystemExit(f'installer.ini [{section}]: gamedata/{p} does not exist')
                if real in owner:
                    raise SystemExit(f'installer.ini: gamedata/{real} is in both [{owner[real]}] and [{section}]')
                owner[real] = section
                listed.append(real)
            options.append((ident, s['step'], s['name'], s.get('description', ''), s.getboolean('default'), listed))
        else:
            raise SystemExit(f'installer.ini: unknown section [{section}]')
    step_ids = {i for i, _, _ in steps}
    for ident, step, *_ in options:
        if step not in step_ids:
            raise SystemExit(f'installer.ini [option.{ident}]: no [step.{step}]')
    return steps, options, set(owner)


def module_config(name, steps, options):
    out = [
        '<?xml version="1.0" encoding="UTF-8"?>',
        '<config xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" '
        'xsi:noNamespaceSchemaLocation="http://qconsulting.ca/fo3/ModConfig5.0.xsd">',
        f'\t<moduleName>{escape(name)}</moduleName>',
        '\t<requiredInstallFiles>',
        '\t\t<folder source="core" destination="" />',
        '\t</requiredInstallFiles>',
        '\t<installSteps order="Explicit">',
    ]
    for step, title, description in steps:
        out += [
            f'\t\t<installStep name={quoteattr(title)}>',
            '\t\t\t<optionalFileGroups order="Explicit">',
            f'\t\t\t\t<group name={quoteattr(description)} type="SelectAny">',
            '\t\t\t\t\t<plugins order="Explicit">',
        ]
        for ident, opt_step, opt_name, opt_description, default, _ in options:
            if opt_step != step:
                continue
            out += [
                f'\t\t\t\t\t\t<plugin name={quoteattr(opt_name)}>',
                f'\t\t\t\t\t\t\t<description>{escape(opt_description)}</description>',
                '\t\t\t\t\t\t\t<files>',
                f'\t\t\t\t\t\t\t\t<folder source="options/{ident}" destination="" />',
                '\t\t\t\t\t\t\t</files>',
                f'\t\t\t\t\t\t\t<typeDescriptor><type name="{"Recommended" if default else "Optional"}" /></typeDescriptor>',
                '\t\t\t\t\t\t</plugin>',
            ]
        out += ['\t\t\t\t\t</plugins>', '\t\t\t\t</group>', '\t\t\t</optionalFileGroups>', '\t\t</installStep>']
    out += ['\t</installSteps>', '</config>', '']
    return '\n'.join(out).encode('utf-8')


def info_xml(name, version, meta):
    return (
        '<?xml version="1.0" encoding="UTF-8"?>\n<fomod>\n'
        f'\t<Name>{escape(name)}</Name>\n\t<Version>{escape(version)}</Version>\n'
        f'\t<Description>{escape(meta.get("comments", "").strip(chr(34)))}</Description>\n</fomod>\n'
    ).encode('utf-8')


def read_meta():
    cp = configparser.ConfigParser(interpolation=None)
    cp.read(os.path.join(ROOT, 'meta.ini'), encoding='utf-8')
    g = cp['General']
    return g.get('modName', os.path.basename(ROOT)).strip('"'), g.get('version', '0').strip('"'), g


def layout():
    """(archive entries {zip path: source path or bytes}, staged files {mod folder path: source path},
    name, version)."""
    for doc in DOCS:
        if not os.path.isfile(os.path.join(ROOT, doc)):
            raise SystemExit(f'missing {doc}')
    name, version, meta = read_meta()
    files = gamedata_files()
    steps, options, optional = read_installer(files)
    archive = {f'core/{doc}': os.path.join(ROOT, doc) for doc in DOCS}
    staged = {doc: os.path.join(ROOT, doc) for doc in DOCS}
    for rel in files:
        if rel not in optional:
            archive[f'core/gamedata/{rel}'] = os.path.join(ROOT, 'gamedata', rel)
            staged[f'gamedata/{rel}'] = os.path.join(ROOT, 'gamedata', rel)
    for ident, _, _, _, default, listed in options:
        for rel in listed:
            archive[f'options/{ident}/gamedata/{rel}'] = os.path.join(ROOT, 'gamedata', rel)
            if default:
                staged[f'gamedata/{rel}'] = os.path.join(ROOT, 'gamedata', rel)
    archive['fomod/info.xml'] = info_xml(name, version, meta)
    archive['fomod/ModuleConfig.xml'] = module_config(name, steps, options)
    return archive, staged, name, version


def real(p):
    return os.path.normcase(os.path.realpath(os.path.abspath(p)))


def inside(child, parent):
    return child == parent or child.startswith(parent.rstrip(os.sep) + os.sep)


def check_stage(stage, dist):
    s, root, d = real(stage), real(ROOT), real(dist)
    if os.path.dirname(s) == s:
        return 'is a filesystem root'
    if inside(s, root) or inside(root, s):
        return 'overlaps the checkout'
    if inside(s, d) or inside(d, s):
        return 'overlaps the archive output'
    if os.path.lexists(stage) and (not os.path.isdir(stage) or os.listdir(stage)):
        return 'exists and is not an empty directory'
    return None


def write_zip(zpath, archive):
    fd, temporary = tempfile.mkstemp(prefix='.package-', suffix='.zip', dir=os.path.dirname(zpath))
    os.close(fd)
    try:
        with zipfile.ZipFile(temporary, 'w', zipfile.ZIP_DEFLATED) as z:
            for rel in sorted(archive):
                info = zipfile.ZipInfo(rel, ZIP_TIME)
                info.compress_type = zipfile.ZIP_DEFLATED
                info.external_attr = 0o644 << 16
                source = archive[rel]
                if isinstance(source, bytes):
                    z.writestr(info, source)
                else:
                    with open(source, 'rb') as f:
                        z.writestr(info, f.read())
        os.replace(temporary, zpath)
    finally:
        if os.path.exists(temporary):
            os.remove(temporary)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--stage', help='write the default install into this new or empty directory')
    ap.add_argument('--dist', default=os.path.join(ROOT, 'dist'))
    a = ap.parse_args()
    if a.stage:
        why = check_stage(a.stage, a.dist)
        if why:
            raise SystemExit(f'refusing --stage {a.stage}: {why}')
    archive, staged, name, version = layout()
    os.makedirs(a.dist, exist_ok=True)
    zpath = os.path.join(a.dist, f'{name} {version}.zip')
    write_zip(zpath, archive)
    with open(zpath, 'rb') as f:
        h = hashlib.file_digest(f, 'sha256').hexdigest()
    print(f'{zpath}  {len(archive)} entries  sha256 {h}')
    if a.stage:
        for rel, source in sorted(staged.items()):
            dst = os.path.join(a.stage, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copy2(source, dst)
        print(f'staged {a.stage}  {len(staged)} files')
    return 0


if __name__ == '__main__':
    sys.exit(main())
