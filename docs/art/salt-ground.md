# Salt ground: material recipe

Status: **[Decided]** direction (Jo, 2026-12-17), **[Lead]** for the numbers below (a starting point to tune by eye in the editor).

## Target look

Most of the desert is **flat, white, with a fine salt grain, almost pristine**. A faint blue cast, **matte** (powder, not ice). Elaborate salt (tyre tracks, trails, heaps, wind marks, orange deposits) will only appear **around buildings and dishes**, later. This first step is the base only.

Why the first try looked bad: one flat colour and big regular polygons, with no fine grain and no large-scale variation. A flat white field needs fine detail up close and a very slow variation far away.

## Source texture

- **Ground052** from ambientCG, licence **CC0** (free, commercial use allowed, no credit needed): <https://ambientcg.com/view?id=Ground052>. Pale sandy ground, about 2 m x 2 m, photogrammetry. Take the **2K** PNG pack (4K only if 2K looks soft up close).
- Not checked yet: the preview image. Jo confirms the colour on import; swap for another pale ground if it is too brown.

## To do in the editor (Jo)

1. Download the ZIP, import `Color`, `NormalGL`, `Roughness` and `AmbientOcclusion` into `Content/Environment/Salt/` as `T_SaltGround_Color`, `T_SaltGround_Normal`, `T_SaltGround_Roughness`, `T_SaltGround_AO`.
   - `T_..._Normal`: compression *Normalmap*. `T_..._Roughness` and `T_..._AO`: untick *sRGB*.
   - The pack has a *NormalGL* (OpenGL) and a *NormalDX* (DirectX) map. Unreal wants the **DirectX** one; if you only have GL, tick *Flip Green Channel* on import.
2. Create `M_SaltGround` (Material, domain Surface, used with Landscape) as below.
3. Make a Material Instance `MI_SaltGround` and assign it to the Landscape. Tune with the parameters, not the graph.

## Graph

Use a **LandscapeCoords** (or `WorldPosition.xy`) so the texture is not stretched by the terrain's slope.

| Piece | How |
| --- | --- |
| Fine grain | Sample Color/Normal/Roughness at `UV = WorldXY / 200` (one tile = 2 m). Parameter `GrainScale`. |
| Break the repetition | Sample the same Color a **second time** at 1/7 of that scale (about 14 m tile), rotated 30 degrees, and blend with `Lerp(…, 0.5)`. Do the same for the normal (blend angle-correct: use `BlendAngleCorrectedNormals`). |
| Blue-white tint | `BaseColor = Desaturate(Color, 0.9) * TintColor`. `TintColor` default (0.92, 0.95, 1.00). Then multiply by `Brightness` (default 1.1) and clamp under 0.95. |
| Large variation | A very large, low-contrast noise (`Noise`, scale about 50 m, or a tiling grey texture) lerping between `TintColor` and `TintColor * 0.9`. Parameter `MacroVariation` (default 0.08). |
| Matte | `Roughness = Lerp(0.85, 1.0, RoughnessTexture)`. `Specular = 0.3`. `Metallic = 0`. |
| Normal strength | Multiply the XY of the normal by `NormalStrength` (default 0.6): a flat desert, grain only visible close. |
| Distance fade | Lerp the normal to flat with `DistanceFade` / `Distance` (from 40 m to 150 m) so far ground is not noisy. |

**Orange deposits** (not validated by Jo): leave out for now. If wanted later, one more lerp towards `(0.85, 0.45, 0.25)` through a large noise mask with `OrangeAmount` default **0**.

## Lighting note

White ground clips fast. If it looks like a white sheet, lower `Brightness` or the sun intensity before touching the texture, and check the exposure (Post Process, fixed exposure, or a min/max EV range) rather than greying the albedo.

## Later (near buildings and dishes)

Salt heaps, tyre tracks, wind marks: Landscape paint layers or decals, plus a few heap meshes. Not started; assets still to find.
