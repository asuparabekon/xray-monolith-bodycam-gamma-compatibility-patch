# Bodycam GAMMA Patch

Compatibility shaders, scripts and reticles for the [Bodycam engine](https://github.com/asuparabekon/xray-monolith-bodycam)
on G.A.M.M.A. and with 3D Shader Scopes (3DSS). The engine's own files run on plain Anomaly; the files
that patch other G.A.M.M.A. mods are in this mod.

You need it on G.A.M.M.A. and on any setup with 3DSS. Without it, 3DSS scopes use 3DSS's own shaders,
which have no PiP hooks, and the physical scope glass is off.

Built for **3D Shader Scopes for GAMMA 5.06** (also compatible with 5.03+) and **Atmospherics 2.69 hotfix 1 SSS24** (also compatible with RC8.2; grass optimisation option). 3DSS's see-through sights, night vision generations and gain,
fusion outlines, thermal battery and off screen, thermal reflex passthrough and Mark Switch dot offset all
keep working under PiP.

## What's new in 2.3

- **Screen Space Shaders 24.** Rebuilt for the engine's SSS 24 support, with its DLSS and FSR 3 upscalers.
- **3DSS for GAMMA 5.06.** The shared files carry 5.06's changes. Lower Weapon Sprint lowers the gun as soon
  as the sprint keys are pressed, unless Bodycam's Sprint Transition times the lowering.
- **Atmospherics 2.69 hotfix 1 SSS24.** Grass and depth of field are rebuilt on its files.

Needs the Bodycam core with Screen Space Shaders 24 support.

## What's new in 2.2

- **GAMMA 0.9.5.1.** Footstep sounds, Camera Reanimation, Lower Weapon Sprint, Doom-like weapon inspection
  and actor effects are rebuilt on the 0.9.5.1 files, with every upstream change and our changes kept.
- **3DSS 5.05 flatten colours.** The Mark Switch key now changes the colour of PiP bitmap reticles too.
- **Stealth Overhaul v2.31.** A new, default-off installer option brings its night vision script back with
  fixes: a delayed NVG assignment finds the right NPC after it dies, despawns or its id is reused. Tick it
  only if you use v2.31; stock G.A.M.M.A.'s Stealth Overhaul has no such script.
- **DLSS preset.** The options menu has the engine's DLSS preset selector.
- **Gun smoke fixes.**
  - Puffs no longer fade out at arm's length far from the map centre.
  - In third-person cameras the muzzle puff comes from the world model, not the hidden first-person pose.
  - A surface between the puff's front and its centre no longer cuts it off.
- **Reference lens.** The lens tint reacts to the scene's exposure, and the Boomsticks particle shader
  copy is gone: the engine now takes every later scope draw into the Reference image itself.

Update together with the Bodycam v0.4.1 core.

## What's new in 2.1.1

- **Magnifier dot fix.** A magnifier with no hybrid entry (for example the AR15 Viper's EXPS3 + FTC) showed the
  PiP image without its sight's dot. The lens now stays hidden at ADS as in 3DSS, so the dot is back.

## What's new in 2.1

- **Realistic gun smokes.** Optional volumetric muzzle puffs and ejection-port wisps, with separate suppressed muzzle smoke. Enabled by default in the installer.

- **Landing animations.** With Bodycam's Movement Physics on in Classic, the landing from Weapon Inertia
  Expanded and Camera Reanimation grows with how hard you land, so stepping off a ledge plays nothing.
- **ADS lock.** Aimed weapons stay on the sight: no strafe tilt, no drift while firing, no turn lag for mid
  and low inertia weapons, and no walk bob. Hip fire is unchanged.
- **3DSS for GAMMA 5.05 (5.03+ compatible).** Scope shaders read 3DSS's shader bus, with its exposure fix, vivid lit
  reticle colours and thermal palette. Mark Switch, Lower Weapon Sprint and the weapon kits are rebuilt from
  5.03/5.05 with our changes kept. 3DSS 5.05 no longer loads first-person models of weapons nobody holds, so this
  mod's copy of its camouflage script is gone.
- **Scope glass.** The PiP lens is shaded with each surface's own coating, sun glints, inner reflections
  traced through the real ocular, eye focus while aiming and a matte black edge. Reflections are
  mirror-sharp where the glass is clean. Lens dirt comes from authored dirt maps: it softens the
  reflection where it lies and shows on the scope image as haze against bright light and small specks.
  The Dirt slider on the PiP page scales it, from clean glass (0) to four times the shipped amount.
- **Faster scripts.** 3DSS's weapon-kit lookup and Artefacts Reinvention's start-up do less work at load.
  See [Performance](#performance).
- **Movement sounds in the world.** Footstep, cloth, gear and ladder sounds play at the feet, body and
  hands instead of 2D. See [Movement sounds](#movement-sounds).
- **Audio sample rates.** `tools/ogg_rate_patch.py` re-encodes GAMMA sounds that are not 44.1 kHz, which
  the engine plays silently. See [Audio sample rates](#audio-sample-rates).
- **Weapon feel.**
  - An idle weapon lowers on the frame you start sprinting instead of playing the sprint entry clip first.
  - Entering ADS fades Weapon Inertia Expanded's look-up, crouch, breathing and noise layers instead of
    snapping them to zero.
  - Classic lean carries through ADS.
  - The Grot, MP5, MP7, XM4 and SVD variants play a short sprint rattle, so it no longer lingers after an
    interrupted sprint.
- **Reticles.**
  - Reticle atlases are rebuilt as format 14 for the v0.4 engine, with separate opacity and glow, and sit
    where 3DSS's own bitmap reticle sits.
  - The Reticle Editor sizes a reticle with Scale and moves it with Move right and Move up.
  - The EOTech's holographic speckle is a linear `.dds`, and the editor loads it.
  - A canted sight no longer keeps the main scope's colour, mark count and dot offset.
- **Fixes.**
  - With PiP off, lens reticles no longer smear or shimmer under Screen Space Shaders' TAA.
  - Doom-like weapon inspection waits for the draw to finish, so draws longer than 0.8 s are no longer cut,
    and Fast Pistol Swap keeps pistol draws with scripted sounds in time.
  - Right-clicking cancels only the SVU and VSSK inspect, not the ammo check of every weapon.
  - Free Zoom and its HUD-FOV patch are switched off; native weapon zoom and Adjustable Scope View still
    work.
  - The patch carries the core `axr_main.script`, which wins over Tactical Compass's older copy and keeps
    its map location callback.

Update together with the Bodycam v0.4 core. Reticle atlases from 2.0.x do not load in v0.4.

## Install (Mod Organizer 2)

1. Install the Bodycam engine: `bin\` into `Anomaly\bin`, `db\mods\00_modded_exes_gamedata.db0` into
   `Anomaly\db\mods`.
2. Install this zip as a mod named **Bodycam GAMMA Patch**. MO2 runs its installer:
   - **Mods you use:** untick every listed mod you have disabled. Those options are our modified copies
     of that mod's files, and installing one without the mod brings its script back on its own. All but
     Stealth Overhaul v2.31 are ticked for a stock G.A.M.M.A. setup.
   - **Features:** Realistic gun smokes, grass optimisation, and Bodycam's ADS zoom, which turns the free zoom mods off.
     Untick the zoom option to keep GAMMA Free Zoom v3, Kute's Free Zoom Rewrite or the ADS Reload Fix.
   - Rerun the installer (Reinstall in MO2) after enabling or disabling one of the listed mods.
3. Let it win file conflicts against: 3DSS for GAMMA 5.06 (or 5.03+), Mark Switch, Authentic Reticle for 3DSS,
   (01) EFT 3DSS And PRS Module, Screen Space Shaders 24, Beef's NVG, Enhanced Shaders (KennShade),
   FDDA Redone, GAMMA 3D PDA and Headlamp Animations, Boomsticks and Sharpsticks, Weapon Inertia Expanded,
   Camera Reanimation INERTIA and G.A.M.M.A. Camera reanimation fixes, G.A.M.M.A. Artefacts Reinvention,
   xcvb's Guards Spawner, Tactical Compass, Oleh's Extended MovementSFX, Audio Expansion, Doom-like weapon
   inspection, Fast Pistol Swap, SVU Reanimation & Remodel, VSSK Reanimation and Remodel / Winchester 1892,
   Lower Weapon Sprint, GAMMA script performance overrides, Atmospherics 2.69 and Grass Tweaks, and,
   with the ADS zoom option, G.A.M.M.A. Free Zoom v3, Kute's Free Zoom Rewrite and the ADS Reload Fix.
4. Disable "3DSS PiP Compat Patch", "Better Beef NVG PiP Compat Patch" and "Bodycam Grass Optimisation"
   (or "PiP Grass Optimization"). This mod replaces all three.
5. Clear `appdata\shaders_cache`.

If you already have a mod called **GAMMA Patch** (the old name), replace it instead of enabling both.

"PiP MAS Pizza Compatibility" (TheLostInPlace) works on top of this mod. If you use "3DSS Lens Hider",
turn its lens hiding off: PiP draws on that lens.

## Realistic gun smokes

Enable **Realistic gun smokes** in the installer's Features page. It adds muzzle smoke,
a separate suppressed muzzle puff, and ejection-port wisps: one at the weapon's casing
point (its HUD `shell_bone` and `shell_point`) when that lies beside the receiver, and
one where animated brass (a `casing` bone, or an animated shell bone) clears the
receiver, on whichever side it leaves. These effects use the Bodycam engine's particle lighting and
scope-reference shader support.

When upgrading from a build with the Grot-named smoke script, choose **Replace** in MO2 to remove the old firing callback.
Reinstall with this option unticked to omit all eight smoke-specific runtime files.
This does not change the weapon's existing muzzle flash or other mods' particle effects.

## Contents

| Area | Files | Patches |
| --- | --- | --- |
| 3DSS lenses and reticles | `models_scope_reticle*`, `models_reflex_reticle*`, `scope_3dss_common.h`, `scope_common.h`, `scope_custom_*.h`, `scope_color_write.ps`, the `_pip_3dss_contract.ltx` | 3D Shader Scopes for GAMMA 5.06 (5.03+), Authentic Reticle for 3DSS, ARC and Pizza when enabled |
| Depth of field and scope glass | `depth_of_field.ps`, `models_scope_glass*`, `scope_glass_pbr_material.h`, `mod_system_scope_glass.ltx`, `textures/scope_glass/` | Screen Space Shaders 23, Enhanced Shaders (KennShade) |
| Night vision in the scope | `night_vision.h` | Beef's NVG, BetterBeefsNVGs (indiesunpraiser), Better Beef NVG PiP Compat Patch |
| Grass optimisation (installer option) | `deffer_grass*.vs`, `deffer_detail_*_flat*.vs`, `deffer_tree_branch_*.vs`, `details_blend.s`, `dt_*` | Screen Space Shaders 24, Atmospherics 2.69 (blade lighting, PBR grass), Enhanced Shaders (KennShade), Grass Tweaks |
| HUD animation scripts | `actor_effects.script`, `lam2.script`, `z_beefs_nvgs.script` | GAMMA 3D PDA and headlamp animations, FDDA Redone, Beef's NVG, GAMMA script performance overrides |
| Inspect cancel | `svu_custom_inspects.script`, `vks_custom.script` | SVU Reanimation, VSSK Reanimation (Winchester 1892 copy): right-click cancels only their own guns' inspect, not the ammo check of every weapon |
| Sprint lowering | `lower_weapon_sprint.script` | Lower Weapon Sprint (3DSS for GAMMA copy): an idle weapon lowers in the sprint notification itself, so Bodycam's sprint start holds the lowering on that frame instead of playing the sprint entry clip first. A busy weapon still lowers when its animation ends |
| Landing animations | `liz_inertia_expanded.script`, `liz_inertia_expanded_mcm.script`, `camera_reanim_project.script`, `bodycam_landing.script` | Weapon Inertia Expanded, Camera Reanimation INERTIA (G.A.M.M.A. fixes copy): with Bodycam Movement Physics on in Classic, the hands and camera landing grow with the impact speed (none at 2 m/s, full at 8 m/s), so a stepped-down ledge plays none. Off, they play as before |
| PiP scope glass | `pip_physical_glass.script` | 3D Shader Scopes for GAMMA 5.06 (5.03+) lens hider: with PiP scope effects on (`g_svp_scope_effects`, `r__svpscope`, `r__scope_glass`, no thermal), the scope and flipped-in magnifier glass it hides stays visible and is drawn as PiP glass instead |
| Stealth Overhaul v2.31 NVG (optional, off) | `stealth_nvg.script` | v2.31's night vision script with a storage check and a by-id reacquire, so a delayed NVG assignment never lands on a dead, despawned or reused NPC |
| Magnifier HUD | `bodycam_magnifier_hud.script` | Releases 3DSS's magnifier HUD override once its weapon is put away, without touching other owners |
| ADS lock | `mod_system_zzzzzzzzzz_gamma_patch_ads_lock.ltx` | Aimed weapons stay on the sight: no strafe tilt, no drift while firing, no turn lag for mid and low inertia weapons, no walk bob. Hip fire and weapons that set these values themselves are unchanged |
| Weapon sprint sounds | `mod_system_zzzzzzzzzz_gamma_patch_sprint_sound_fixes.ltx`, `sounds/gamma_patch/sprint/` | Short sprint rattles for the Grot, MP5, MP7, XM4 and SVD variants whose long rattle lingers after an interrupted sprint; no sprint-start sound on the Grot; Grot and MP5A3 walk animations at 0.8 speed |
| Core script copies | `callbacks_gameobject.script`, `_g_patches.script`, `options_*` and the other core scripts and texts it carries as exact copies | G.A.M.M.A. keeps older Monolith copies of these loose in `Anomaly\gamedata`, which win over the core package; Tactical Compass also ships an older `axr_main.script`, so the patch carries the core copy, which includes Tactical Compass's `actor_map_location_added` callback |
| Vector reticles | `reticle_atlas_reflex.h`, the reticle textures, `z_3d_scopes_reticle_glow_mcm.script`, `z_3d_scopes_reticle_editor.script`, `ui_st_3d_scopes_reticle_glow.xml`; the atlas decoder headers `reticle_atlas.h` and `reticle_vector.h` come from the Bodycam engine core gamedata | See below |
| PiP data for GAMMA weapons | `mod_pip_objective_offsets_gamma_patch.ltx`, `mod_pip_optic_physical_specs_gamma_patch.ltx` | Objective offsets and optic records for the FM Garand scopes |

[PROVENANCE.md](PROVENANCE.md) lists every file with its upstream and whether it was changed.

## Free Zoom

With the installer's Bodycam ADS zoom option (on by default), Free Zoom is disabled by script
overrides, including its companion HUD-FOV patch.
It no longer registers input, ADS, reload or update callbacks, queues delayed FOV
changes, changes sensitivity or movement speed, or exposes inactive MCM controls.
Native weapon zoom and Adjustable Scope View remain available. Restart the game
after installing; replacing script files does not remove callbacks in a running session.
Saved Free Zoom preferences are retained but have no effect while this patch is active.

## Performance

This mod ships faster copies of the 3DSS weapon-kit script, Artefacts Reinvention's
start-up, Guards Spawner, Tactical Compass, Catspaw HUD markers and Dynamic Anomalies.
[Script performance](docs/PERFORMANCE.md) lists what each one saves.

Engine changes are documented in the Bodycam engine repository.

## Movement sounds

Oleh's Extended MovementSFX and Audio Expansion play the player's footstep, cloth, gear and ladder sounds
2D, inside the head. This mod ships both scripts patched to play them where the body makes them: steps at
the feet, cloth, gear and servos at the body, ladder hands at the hands. Under Steam Audio they are then
placed and reflected from there. Stereo files cannot be placed and play as before.

## Audio sample rates

The engine plays only 44.1 kHz OGG sounds. A sound at any other rate stays silent, and the log says
"Invalid source rate". Several GAMMA audio mods ship 24, 32, 48 or 96 kHz files.

`tools/ogg_rate_patch.py --gamma <GAMMA folder> [--profile G.A.M.M.A] --out DIR` writes a local MO2 mod that re-encodes them. It needs Python 3 and
`ffmpeg`, and the game must be closed.

- It reads the profile's modlist and finds the copy of each `gamedata/sounds/**/*.ogg` that wins: MO2
  overwrite, then enabled mods from the top of `modlist.txt`, then loose `Anomaly/gamedata`. The base db
  archives are not read.
- Every winner whose Vorbis header is not 44.1 kHz is re-encoded to the same path in DIR. The channel count
  stays the same, and the quality follows the source bitrate within libvorbis q3 to q8.
- `ogg_rate_manifest.json` lists each file's source mod, modlist line, rate and sha256 of input and output.
- Names ending in `.ogg.ogg` and files that are not Ogg Vorbis are listed and left alone.
- `--exclude MOD` skips a mod as a source, for example an older re-encode mod that the output replaces.
- DIR must be new, empty or an earlier output. A rerun keeps unchanged files and removes files that are no
  longer needed. Nothing else is written.

Install DIR as a mod and put it above the highest source mod; the tool prints that line and writes it in
`meta.ini`. Rerun it after an audio mod update. The output is not part of the mod zip.
`python3 -B tools/tests/check_ogg_rate_patch.py` checks the tool on synthetic files; without `ffmpeg` it exits 2 (round trip not tested).

## Reticles

These sights get vector reticles drawn from SVG in place of their bitmaps:

- Razor (cortex): EBR-9 MOA
- March (shorty and cortex): DR-1F, in MIL. The ranging scale grows with zoom; the crosshair and fibre dot keep their size.
- 3DSS EOTech (eot, e0t2, exps3 and their magnifier combos): all six Mark Switch marks
- 1P59: the magnification dial turns with the zoom
- GIMP ACOG 2x: the Trijicon TA47 9.2 MOA triangle, lit by daylight through the fibre and by tritium at night

Each `.dds` ships at the path of the bitmap it replaces, built and self-contained. The drawings and settings
they were built from are in `reticle_sources/` in this repository, not in the mod. They work in
stock 3DSS and under PiP. The glow settings are on the Reticle Glow tab of the 3D Shader Scopes MCM menu.
The Reticle Editor (ImGui overlay, Mods > Reticle Editor) changes a held sight's reticle live and saves it
as your own copy in `appdata\reticles`; it can also load any SVG or grain image, and reset to the original.

To draw your own, follow [docs/RETICLE_AUTHORING.md](docs/RETICLE_AUTHORING.md). For how reticles work, see
[docs/RETICLE_ATLASES.md](docs/RETICLE_ATLASES.md) and the engine's
`src/Layers/xrRender/reticle_vector/README.md`. The engine builds a reticle from its SVG when it loads the
texture. For other engines, its command-line tool writes the `.dds`:
`<engine>/tools/reticle_vector/svg_to_vector --all reticle_sources gamedata/textures` rebuilds
this mod's atlases.

## Known issues

The reticle glow is untested on HDR10.

## Build

`python tools/package.py` writes a FOMOD archive, `dist/Bodycam GAMMA Patch <version>.zip`, released as
`Bodycam-GAMMA-Patch-<version>.zip`. It holds `fomod/info.xml`, `fomod/ModuleConfig.xml`, `core/` with
`meta.ini`, `README.md`, `PROVENANCE.md` and `gamedata/`, plus `options/<id>/gamedata/`. `--stage DIR` also writes a staged mod folder into a new or empty DIR.

GitHub Actions builds only from a version tag; pushes to `main` build nothing. To release,
bump the version in `meta.ini`, push, then push the matching tag (`v` and the version, e.g. `v2.1`). The workflow checks the
archive against the source, then publishes it with `SHA256SUMS.txt`. Existing releases are never
overwritten.

## Credits

- 3D Shader Scopes: LVutner, party_50. 3DSS for GAMMA: Redotix99, Andtheherois, party50, MsPizza727.
- Mark Switch: party50 and meowie. Authentic Reticle for 3DSS: Napolemon.
- PiP and the PiP 3DSS, Better Beef NVG and grass patches: TheLostInPlace and m22.
- Screen Space Shaders: Ascii1457. Enhanced Shaders: KennShade. Beef's NVG: theRealBeef. BetterBeefsNVGs, including the GPNVG-18 stadium mask: indiesunpraiser.
- FDDA Redone and Weapon Inertia Expanded: lizzardman. Camera Reanimation INERTIA: IENCE. Boomsticks and Sharpsticks: Mich and team. G.A.M.M.A.: Grok and the GAMMA team.
- Guards Spawner: xcvb. Tactical Compass: explorerbee. HUD markers: Catspaw. Dynamic Anomalies: DoctorX.
- Bodycam integration: asuparabekon.

The original shaders and scripts belong to their authors. This repository carries modified copies so they
work with the Bodycam engine.
