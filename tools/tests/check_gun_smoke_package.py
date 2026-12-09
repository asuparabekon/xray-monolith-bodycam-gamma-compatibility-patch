"""Check optional smoke packaging without launching the game."""
import importlib.util
from pathlib import Path
import xml.etree.ElementTree as ET

source = Path(__file__).resolve().parents[1] / 'package.py'
spec = importlib.util.spec_from_file_location('patch_package', source)
package = importlib.util.module_from_spec(spec)
spec.loader.exec_module(package)
files = package.gamedata_files()
steps, options, owned = package.read_installer(files)
smoke = next(o for o in options if o[0] == 'realistic_gun_smokes')
assert smoke[2] == 'Realistic gun smokes' and smoke[4] and len(smoke[5]) == 8
archive, staged, _, _ = package.layout()
assert 'scripts/bodycam_gun_smoke.script' in smoke[5]
assert all('grot_smoke' not in path for path in archive), 'Obsolete smoke files would ship alongside the renamed effect'
for file in smoke[5]:
    assert f'options/realistic_gun_smokes/gamedata/{file}' in archive
    assert f'core/gamedata/{file}' not in archive
    assert f'gamedata/{file}' in staged
xml = ET.fromstring(archive['fomod/ModuleConfig.xml'])
assert len(xml.findall(".//plugin[@name='Realistic gun smokes']")) == 1
original = package.read_installer
package.read_installer = lambda files: (steps, [(*o[:4], False, o[5]) if o[0] == smoke[0] else o for o in options], owned)
try:
    _, disabled, _, _ = package.layout()
    assert all(f'gamedata/{file}' not in disabled for file in smoke[5])
finally:
    package.read_installer = original
print('PASS: all eight smoke files install together, default on, and are omitted when disabled.')
