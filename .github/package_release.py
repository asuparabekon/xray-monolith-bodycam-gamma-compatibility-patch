"""Validate the build output and prepare release assets."""
import argparse
import hashlib
import importlib.util
import os
from pathlib import Path
import re
import shutil
import zipfile

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('mod_package', ROOT / 'tools/package.py')
package = importlib.util.module_from_spec(spec)
spec.loader.exec_module(package)
mod_name, version, _ = package.read_meta()
parser = argparse.ArgumentParser()
parser.add_argument('--check-version', action='store_true')
args = parser.parse_args()
if not re.fullmatch(r'\d+\.\d+(\.\d+)?', version):
    raise SystemExit('Version must be major.minor or major.minor.patch')
if os.environ.get('GITHUB_REF_TYPE') == 'tag' and os.environ.get('GITHUB_REF_NAME') != 'v' + version:
    raise SystemExit('Tag must match the source version: v' + version)
if args.check_version:
    print('Version:', version)
    raise SystemExit(0)
output = ROOT / 'release'
output.mkdir(exist_ok=True)
source = ROOT / 'dist' / f'{mod_name} {version}.zip'
archive = output / f'{mod_name.replace(" ", "-")}-{version}.zip'
shutil.copy2(source, archive)
files, _, _, _ = package.layout()
if 'fomod/ModuleConfig.xml' not in files or not any(rel.startswith('core/gamedata/') for rel in files):
    raise SystemExit('MO2 installer has no fomod/ModuleConfig.xml or core gamedata')
with zipfile.ZipFile(archive) as z:
    if z.testzip() is not None or set(z.namelist()) != set(files) or len(z.namelist()) != len(files):
        raise SystemExit('Archive contents differ from the build')
    for rel, source in files.items():
        if z.read(rel) != (source if isinstance(source, bytes) else Path(source).read_bytes()):
            raise SystemExit('Archive bytes differ: ' + rel)
digest = hashlib.sha256(archive.read_bytes()).hexdigest()
(output / 'SHA256SUMS.txt').write_text(f'{digest}  {archive.name}\n', encoding='utf-8')
print(archive.name, digest)
