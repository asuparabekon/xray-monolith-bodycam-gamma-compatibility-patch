# How reticles work

The scope and holographic reticles in this mod are vector drawings, not bitmaps. Edges stay sharp at any
zoom, and lines thinner than a pixel keep their real darkness instead of turning grey or vanishing. A built
reticle (an "atlas", format 14) is a few to a few hundred KB.

Lit lines glow like real emitted light: a hot core with a coloured halo that is small by day and large at
night. Printed lines are lit by the scene. A reticle follows its sight's focal plane, and a reticle can mix
parts that grow with zoom and parts that keep their size.

The built reticles are in this mod's `gamedata/`, and the drawings they were built from are in
`reticle_sources/` in this repository. Atlases from older engines draw nothing; the log says so once per
texture, and `r__reticle_debug 1` shows them magenta. Rebuild them from their drawing.

To make your own, follow [RETICLE_AUTHORING.md](RETICLE_AUTHORING.md).

## Where a reticle applies

A reticle ships at the path of the bitmap it replaces, like any texture mod, and the shaders recognise it by
its header. So it shows wherever the bitmap did: the sight's own model, 3DSS reticle profiles, weapons with a
built-in sight, canted and reflex sights. No script or config is involved.

## The Reticle Editor

Hold a sight and open **Mods > Reticle Editor** in the ImGui overlay (F11). Pick the reticle profile (or, for a
reflex sight, its reticle material). The sight updates as you change settings.

| Control | What it does |
| --- | --- |
| **Scale** | Resizes the drawing on the sight (1 = the page as drawn). |
| **Move right**, **Move up** | Shifts the drawing, in % of the page width, to centre a crosshair drawn off the page centre. |
| **Mark** | Switches between the sight's Mark Switch marks. |
| **Scope zoom** | Sets the magnification (detents or a slider). Aim, or turn on Hold aim, to use it. |
| **Inspect** | Brings the HUD closer (1x to 8x) so you can see detail. Never saved. |
| **Hold aim** | Keeps the sight raised while the window is open. |
| **Save** | Writes your settings and rebuilds the reticle. |
| **Revert** | Goes back to the settings as loaded or last saved. |
| **Load SVG** | Puts any drawing on the held sight, so a bitmap sight can get a vector reticle. |
| **Load image** | Adds a grain image (uncompressed `.dds`) for a holographic sight. |
| **Reset to original** | Deletes your drawing and settings; the shipped reticle comes back. Grain images stay, since another reticle may use them. |
| **Your drawing** | Shows the path of your copy, empty while the original shows. |

Mark and Scope zoom change the sight itself, like the in-game controls; they are not saved into the reticle.

### Where your files go

Everything goes to `appdata/reticles/`, under the sight's texture path, for example
`appdata/reticles/wpn/scope_reticles/1p59.svg`, `.reticle.ini` and `.dds`. Your copy there wins over the
shipped one, and installed mod files are never changed.

| Action | Writes |
| --- | --- |
| Moving a setting | nothing; the sight shows the change from memory |
| **Save** | the `.reticle.ini` (and copies of the shipped drawing and grain image, the first time), then the built `.dds` |
| **Load SVG** | a copy of the chosen drawing and the current settings, then the built `.dds` |
| **Load image** | a copy of the grain image, used from the next Save |

The file you load is only read. If you keep editing `D:\reticles\mine.svg`, load it again; or edit the copy in
`appdata/reticles` and run `r__reticle_reload <texture>`. The `.dds` always matches the saved files. If a build
fails, for example because a scale pushes shapes off the page, no `.dds` is written and the sight keeps its
previous reticle.

## Settings

These act on top of each reticle's own values. Most are also in MCM under 3D Shader Scopes > Reticle Glow,
where glow size (0.25 to 1.5) and strength scale all three glow layers together.

| Console | Default | MCM | What it does |
| --- | --- | --- | --- |
| `r__reticle_brightness` | 1 | Brightness | Brightness of lit lines |
| `r__reticle_glow_size` | 3, 12, 40 | Glow size | Size of the tight, mid and wide glow, in pixels at 1080p |
| `r__reticle_glow_weight` | 1, 0.35, 0.15 | Glow strength | Strength of each glow layer (0 = off) |
| `r__reticle_glow_exposure` | 1 | Night bloom | Above 1, the glow stays small by day and grows at night |
| `r__reticle_glow_lowlum` | 0.2 | Night adaptation | Lower lets the glow keep growing in the dark after the scene stops brightening |
| `r__reticle_glow_halo` | 0.55 | Glow ceiling | How bright the halo can get, kept below white so the lines stay readable |
| `r__reticle_glow_shoulder` | 1 | White-hot core | How quickly a very bright core turns white |
| `r__reticle_glow_tint` | 0.5 | Glow tint | How much the glow covers the image behind it instead of adding to it |
| `r__reticle_holo_level` | 1 | Holographic brightness | Brightness of holographic reticles |
| `r__reticle_grain` | 1 | Holographic grain | Depth of holographic grain |
| `r__reticle_line_weight` | 0 | Thin line weight | 0 draws thin lines at their true thinness, 1 draws them bold |
| `r__reticle_bloom_exclusion` | 1 | | 1 keeps the glow out of the game's bloom; 0 turns the glow off |
| `r__reticle_debug` | 0 | | 1 shows an old or broken reticle magenta |
| `r__reticle_svg` | 0 | | 1 builds `<texture>.svg` from `gamedata/textures` ahead of the `.dds` there |
| `r__reticle_reload` | | | `<texture>`: reload a reticle from its files |
| `r__reticle_edit` | | | `<texture> <settings file>`: rebuild a reticle with these settings, live (used by the editor) |
| `r__reticle_edit_status` | | | Result of the last edit or reload: `pending`, `ok: ...` or `error: ...` |

## Focal planes and the dial

A reticle sits where 3DSS draws the bitmap. Parts that grow with zoom follow the zoomed image; `sfp` parts keep
their size; `dial` parts keep their size and turn with the zoom, like the 1P59's dial. A reflex sight doesn't
zoom, so all parts sit together and the dial doesn't turn.

## Glow

The glow belongs to the engine's 3DSS support and works with stock 3DSS; PiP feeds its own images into it.

Lit lines are drawn into a separate light buffer instead of the frame. After the game's bloom and tone mapping,
the engine blurs that light into three glow layers and adds them over the image. The glow follows your eye's
adaptation, with its own lower limit (`r__reticle_glow_lowlum`), so it keeps brightening at night after the
scene has stopped. The core turns white when very bright; the halo keeps its colour and stays below white.
Lens dirt dims the reticle's light before its glow is made. On HDR10 the core goes in unclipped and is tone
mapped with the scene.

One blur serves the frame, so the glow size follows the sight you are using.

- **Stock 3DSS (PiP off).** Reflex and holographic sights are drawn first, then the scope lenses. A lens shows
  the glow behind it through its own image, so a red dot seen through a magnifier glows magnified, like the dot.
- **PiP.** The lens draws the reticle itself and adds its light to the glow. A red dot seen through a PiP
  magnifier keeps its glow inside the magnified image (`r__svp_reflex_capture 1`); with that off, the dot and
  its glow are drawn over the lens.
- **No glow.** On an engine without this feature, or with `r__reticle_bloom_exclusion 0`, lit lines go straight
  into the image with a soft-clipped bright core and no glow. Shapes, marks and colours still work.

## Holographic sights

A holographic reticle (a `[holo]` section) is softer and dimmer than an LED dot, with an optional ghost image.
Its grain comes from the author's mask image. The grain stays fixed to the reticle and shifts as your eye moves
relative to the sight, like laser speckle; it doesn't change the average brightness, and grain finer than a
pixel fades out. With `animate` it changes that many times a second; by default it is still. The shipped EOTech
uses 1.8 MOA grains.

## Mark Switch

Mark Switch picks the pattern: shapes in a `mark N` layer show with those marks, everything else with every
mark. Colours and the off state come from the sight's LTX (`ms_count`, `ms_colors`). How `colour`, `illum` and
`fibre` shapes work is in [RETICLE_AUTHORING.md](RETICLE_AUTHORING.md#2-draw-it).

## For shader and script modders

**Bitmap calibration.** Old bitmap reticles keep their own size reference, `s3ds_bitmap_field_tangent` in
`pip_optic_profiles.ltx` (0.16 for profiles without a calibration), so changing a scope's optical
specifications doesn't resize them. A vector reticle takes its bitmap's place and follows the same reference.
Both stay fixed to the lens through FOV changes, Inspect, weapon position and ADS distance.

**Zoom and marks from Lua.**

- `item:cast_Weapon():GetScopeZoomControls()` returns the active sight's zoom: `available`, `active` (aiming),
  `adjustable`, `minimum`, `maximum`, `current`, `count` and `stop(index)` (zero-based). An adjustable sight
  with `count == 0` zooms smoothly; otherwise `stop` lists its detents.
- `SetScopeMagnification(value)` sets it the way the mouse wheel does, clamped and snapped to detents. It
  refuses hip fire, fixed sights and invalid values.
- `z_mark_switch.select_mark(item, index)` selects a Mark Switch mark (zero-based), as the in-game control does.

**Files.** The decoder is in the engine's core gamedata, `gamedata/shaders/r3/`: `reticle_atlas.h` (settings,
placement per focal plane, lighting and glow output) and `reticle_vector.h` (the format, its checks and the
per-pixel coverage). This mod's shaders include them:

| File | What it draws |
| --- | --- |
| `models_scope_reticle.ps` (also `models_scope_reticle_precise.s`) | Stock 3DSS scope lens |
| `scope_custom_reticle.h` | PiP lenses |
| `reticle_atlas_reflex.h`, `models_reflex_reticle*.ps`, `reticle_reflex_vertex.h` | Reflex and holographic sights |
| `scripts/z_3d_scopes_reticle_editor.script` | The Reticle Editor |
| `scripts/reticle_scope_controls.script` | The editor's mark and zoom controls |
| `scripts/z_3d_scopes_reticle_glow_mcm.script` | The Reticle Glow MCM tab |

The engine side (glow passes, the 3DSS reticle pass, the SVG builder) is described in the engine's
[reticle format reference](https://github.com/asuparabekon/xray-monolith-bodycam/blob/bodycam-mt/src/Layers/xrRender/reticle_vector/README.md).
