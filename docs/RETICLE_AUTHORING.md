# Making a reticle

This guide takes you from a blank drawing to a reticle in game. You need Inkscape, a text editor, and the
Bodycam engine v0.4 or newer with this mod.

A reticle is two files named after the texture they replace:

- `<texture>.svg`: the drawing.
- `<texture>.reticle.ini`: its size and lighting.

The game turns them into a reticle when it loads that texture. There is nothing to build.

## 1. Find the texture

Your reticle replaces the bitmap the sight already uses, everywhere that bitmap shows. The shipped ones:

| Sight | Texture |
| --- | --- |
| EOTech (all 3DSS EOTech variants) | `wpn/wpn_addon_scope_eotech_crosshair_dot` |
| 1P59 Giperon | `wpn/scope_reticles/1p59` |
| ACOG 2x | `wpn/scope_reticles/acog_2x` |
| Razor HD Gen III, EBR-9 | `wpn/scope_reticles/cortex/ebr9/cortex` |
| March DR-1F | `wpn/scope_reticles/cortex/dr_1f/cortex` |
| March DR-1F (Shorty) | `wpn/scope_reticles/shorty/dr_1f/shorty` |

For another sight, take the path of its reticle `.dds` under `gamedata/textures` and drop the extension.

## 2. Draw it

Use a square page with the crosshair in the middle. The page stands in for the old bitmap: 3DSS stretches it
over the sight's reticle area, and every 3DSS sight setting (reticle size, parallax, fisheye) still applies.
Keep everything on the page. You can resize or move the drawing later in the settings, without editing it.

Draw every visible part as a **filled shape** and put it in a layer that says what it is:

| Layer | Use it for |
| --- | --- |
| `colour` | Printed or etched lines. The scene lights them. |
| `illum` | Lines that light up when the sight's illumination is on. |
| `fibre` | Lines that always glow from daylight, like an ACOG's fibre optic. |

**Lit lines that replace printed ones.** Often the same line is black when the illumination is off and red
when it is on. Draw it twice: once in `colour`, once in `illum`, and give both shapes the same label in
Inkscape's Object Properties. While lit, the `illum` shape shows and the `colour` one is hidden completely.
The two may differ in shape, colour and opacity. An `illum` shape with no `colour` twin simply disappears when
the illumination is off. `fibre` shapes never hide anything. Shapes without a label don't pair with anything.

Three more layers change how the shapes inside them behave. Nest them with the layers above in either order:

| Layer | Effect |
| --- | --- |
| `sfp` | Keeps its size when the sight zooms (second focal plane). Without it, shapes grow with zoom. The DR-1F uses it for its fixed crosshair over a growing ranging scale. |
| `dial` | Keeps its size and turns with the zoom, like the 1P59's magnification dial. |
| `mark 1`, `mark 2, 3`, … | Shows only with those Mark Switch marks (1 to 15). Shapes outside any `mark` layer show with every mark. |

### Drawing rules

The engine checks these and logs what is wrong:

- Solid fills only. Turn strokes into shapes with **Path > Stroke to Path**.
- No gradients, masks, clip paths, filters, stylesheets, even-odd fills or clones (`<use>`).
- Set opacity on shapes, not groups. For `colour` it makes the line see-through; for `illum` and `fibre` it
  dims the light.
- Holes are fine. For overlapping pieces, **Path > Union** gives the cleanest outline. A piece lying wholly
  inside another piece of the same path draws nothing.
- Labels must be unique within each of `colour`, `illum` and `fibre`. SVG IDs must be unique everywhere; a
  shape without a label is matched by its ID.
- A `mark` layer can't sit inside another `mark` layer, nor `sfp` inside `sfp` or `dial` inside `dial`.

Save as **Inkscape SVG**. Plain SVG drops the layer names. Another editor works if it writes Inkscape's layer
attributes (`inkscape:groupmode="layer"` and `inkscape:label`).

## 3. Write the settings

Create `<texture>.reticle.ini` next to the drawing. It can be empty: the page then fills the reticle area as
drawn. To resize the drawing, or move a crosshair that isn't in the middle of the page:

```ini
[reticle]
scale = 1        ; 2 = twice as large, around the page centre
offset_x = 0     ; moves the drawing right, in % of the page width (-50 to 50; negative = left)
offset_y = 0     ; moves the drawing up (negative = down)
```

The shapes must still fit on the page afterwards. Other lengths in the file (`ghost_offset`, the mask's
`size`, `eye_shift`) are in drawing units and scale with the drawing.

### Lighting

Illuminated reticles light in the sight's Mark Switch colour:

```ini
[illumination]
luminance = 8         ; brightness of the lit lines
glow_strength = 1     ; how strong the glow is next to the lines
glow_size = 1         ; how far the glow spreads
```

- `colour = drawing` lights each shape in its own fill colour instead. Use it for sights without Mark Switch
  colours, like the EOTech.
- `brightness_steps = 0.2, 0.4, 0.7, 1` gives each Mark Switch mark its own brightness.
- The marks and their colours come from the sight's LTX (`ms_count`, `ms_colors`). A black colour means off,
  even with `colour = drawing`. A mark without a colour uses the drawing's colours. A sight with a single lit
  mark stays lit.

For a fibre-optic sight like the ACOG, use a faint illumination and a `[fibre]` section:

```ini
[illumination]
luminance = 0.03
glow_strength = 1
glow_size = 1

[fibre]
strength = 1          ; scales with the sky's brightness
glow_strength = 1
glow_size = 1
```

Fibre ignores the illumination switch and glows in its own drawn colour.

### Holographic sights

A `[holo]` section draws the reticle softer and dimmer, like an EOTech. For laser grain, add a `[mask]` with a
grain image: an uncompressed linear `.dds` (L8, RGB8 or RGBA8, not sRGB), a power of two from 2 to 1024 each way,
from any image editor. Copy the shipped EOTech:
`reticle_sources/wpn/wpn_addon_scope_eotech_crosshair_dot.reticle.ini` and its `_speckle.dds` in this
repository. The grain goes into the built reticle, so players never need the image.

Every key, with its range and default, is in the engine's
[reticle format reference](https://github.com/asuparabekon/xray-monolith-bodycam/blob/bodycam-mt/src/Layers/xrRender/reticle_vector/README.md).
An unknown key is an error.

## 4. Try it in game

Your reticle lives in one folder, `Anomaly/appdata/reticles/`, under the texture's path. The drawing, the
settings and the built reticle sit side by side:

```
appdata/reticles/wpn/scope_reticles/acog_2x.svg           your drawing
appdata/reticles/wpn/scope_reticles/acog_2x.reticle.ini   its settings
appdata/reticles/wpn/scope_reticles/acog_2x.dds           the built reticle, written by the editor
```

A drawing there always wins over the shipped reticle, and no installed file is changed. The `.dds` there is
only output for you to ship; the game never loads it from this folder.

There are two ways to get your drawing there:

- **Load SVG** in the editor: pick your `.svg` anywhere on disk. The editor copies it into the folder above and
  builds the `.dds` next to it. Your original is never touched or read again, so from then on edit the copy
  in `appdata/reticles`, or load your original again after changing it.
- Or copy the `.svg` (and `.reticle.ini`, if you have one) into the folder yourself.

Then:

1. Hold the sight and open **Mods > Reticle Editor** in the ImGui overlay (F11).
2. Change settings and watch the sight update. **Inspect** brings the HUD closer, **Hold aim** keeps the
   sight raised.
3. **Save** writes the `.reticle.ini` and rebuilds the `.dds`.
4. After editing the copied SVG in Inkscape, run `r__reticle_reload <texture>` in the console.

**Reset to original** deletes your drawing and settings, and the shipped reticle comes back. The `.dds` and
grain images stay (another reticle may use the grain).

## 5. When it doesn't show

Search the log for `RETICLE-SVG`:

- `* [RETICLE-SVG] <texture>: N shapes in M pieces`: it built.
- `! [RETICLE-SVG] ...`: what is wrong, for example an unsupported SVG feature, a shape outside the layers
  above, or an unknown setting. The sight shows its old bitmap until you fix it.

`r__reticle_edit_status` shows the result of the last edit or reload.

## 6. Ship it in a mod

Ship the built reticle, not the drawing: the `.dds` the editor wrote in `appdata\reticles\<texture path>.dds`.

1. Copy that `.dds` into your mod at the texture's path, for example
   `gamedata\textures\wpn\wpn_addon_scope_eotech_crosshair_dot.dds`.
2. Put your mod above 3DSS in MO2.

The `.dds` holds everything: shapes, marks, lighting, glow, hologram and grain. Players need no `.svg` or
`.reticle.ini`. Keep your drawing and settings anyway: when a new engine changes the reticle format, an old
`.dds` draws nothing until you Save it again. `tools/reticle_vector/svg_to_vector` in the engine builds the
same file outside the game (`--all` for a whole folder).

To see what players will see, move your `.svg` out of `appdata\reticles`: a drawing there wins over your mod.

## See also

- [RETICLE_ATLASES.md](RETICLE_ATLASES.md): every editor control, the console settings and how the glow works.
- `reticle_sources/`: the shipped drawings. Each `.reticle.ini` explains where its numbers come from.
