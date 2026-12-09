# Script performance

This mod ships faster copies of a few GAMMA scripts. Each copy does the same work as the original, only
less often or with fewer lookups. Engine changes are in the engine's
[performance notes](https://github.com/asuparabekon/xray-monolith-bodycam/blob/bodycam-mt/docs/PERFORMANCE.md).

Every copy replaces the whole original file, so it works only while this mod wins against the original mod
in MO2. The versions they were made from are listed in [PROVENANCE.md](../PROVENANCE.md). When GAMMA updates
one of those mods, compare the new original with the copy before keeping the copy.

## At load

| Script | Original mod | What changed | Saving |
| --- | --- | --- | --- |
| `z_3dss_weapon_kits.script` | 3DSS for GAMMA 5.03 | The weapon-kit section is looked up when needed instead of scanning the whole configuration. | 199–263 ms to 0.01 ms |
| `perk_based_artefacts.script` | G.A.M.M.A. Artefacts Reinvention | Start-up reads each configuration value once and drops the cache afterwards. | 1.07 s to 0.28 s |

**Weapon kits.** The lookup matched the original in all 91,395 configuration checks across three maps. The
explicit rebuild function works as before.

**Artefacts.** Nothing is kept during gameplay.

## During play

These run every frame or on every AI decision.

- **Guards Spawner** (`guards_spawner.script`). Every NPC enemy check walked every guard squad on every level
  to find out whether either NPC was a guard. It now checks the two NPCs' own squads, with the same rules: a
  guard is not hostile to anyone its smart terrain's faction is friendly with, nor to a guard of the same
  smart. It matched the original in 137,806 random cases, and a call went from 21.5 µs to 0.02 µs.
- **Tactical Compass** (`markers.script`, `markers_utils.script`). The marker window read five MCM settings
  per marker per frame. It now reads them once per frame, and again when you change them. A disabled marker
  type skips its position lookups, and the arrow texture is set only when it changes. On an Agroprom walk the
  window went from 2.31 to 1.55 ms per frame.
- **Catspaw HUD markers** (`zz_hitch_catspaw_markers.script`). Each marker was updated twice per frame, once
  by the engine and once by its own callback, with the same inputs. The second update is gone. On an Escape
  route, marker updates fell from 100,951 to 39,243 and the callback time from 409 to 105 ms.
- **Dynamic Anomalies** (`zz_hitch_drx_da_anomaly_updates.script`). Each anomaly had its own per-frame
  callback (700+ on Jupiter) that only checked whether it was due. One callback now checks them all and runs
  the ones that are due, on the same frames. On an Escape route, anomaly updates went from 0.20 to 0.07 ms
  per frame.
