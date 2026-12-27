# Graphics profiles

**English** · [Português (Brasil)](graphics.pt-BR.md) · [Installation](../README.md)

Start **Play Realistic.sh** for the Realistic profile. **Play with graphics.sh** starts Balanced by default. Press **F7** to open the mod menu in any profile. Restart the game to switch profiles because the port loads shaders at startup.

| Profile | Requested anisotropic filtering | Extra ESM shadow samples | Noise reduction |
| --- | --- | --- | --- |
| Balanced | 8× | 2 | Moderate |
| Quality | 16× | 4 | Stronger |
| Realistic | 8× | 2 | Moderate |
| Realistic+ | 8× | 4 | Moderate |

Actual filtering depends on your GPU, materials and compatibility settings. All profiles respect the options to reduce or disable filtering.

## Graphics on 1.4 Beta

The generator identifies 59 shaders and adjusts 26 per profile. It preserves the port's six cloud shaders, terrain blending and exposure checks. The temporal filter retains the 1.4 checks for invalid colors and samples outside the previous frame.

## Manual resolution on 1.3 and 1.4 Beta

In any F7 profile, open **Options → Graphics**, set **Automatic** to **No** and **DRS** to **Off**, then adjust **Resolution (%)**. Values from 25% to 99% fix the scene scale in both F10 modes. At 75%, a 1280 × 720 window renders the 3D scene at 960 × 540. The window and interface keep their original size.

Set the slider back to **100%** to let **F10** choose native or adaptive scaling again. With DRS enabled, native mode follows the game's requested scale and adaptive mode uses the PC frame budget. Check `scene=` in the frame samples in `Payback3.log` for the applied percentage.

## Realistic

Realistic softens bright highlights from headlights and the sky in SDR output, adjusts saturation based on brightness and increases atmospheric depth. Direct light reflections vary with camera angle and surface roughness. Temporal anti-aliasing (TAA) and shadow smoothing use the Balanced settings.

Adaptive resolution starts with a **30 FPS target** and **70% to 100% scaling** on each axis. At 1920 × 1080, the lower bound is roughly 1344 × 756 for the scene. The game may round dimensions for alignment. Lowering resolution reduces rendering load, but frame rates can still drop below 8 FPS, especially during loading or CPU stalls.

Press **F10** to toggle adaptive and native resolution. Saved settings in `game-data/pc-controls.ini` and the `PB3_NATIVE_SCALE` environment variable can override the default. In the beta log, `native=0` indicates adaptive resolution. The installer leaves your controls file untouched.

On exit, the launcher summarizes performance if the game wrote FPS samples to `Payback3.log`. A 120-frame average can hide stutter, so the summary also counts samples containing a frame over 125 ms, including loading screens. Use `--debug` to write **PB3-Realista.log**. The previous log moves to **PB3-Realista-anterior.log**.

## Realistic+

Start **Play Realistic+.sh** to try higher lighting quality. The indirect pass traces three rays per shaded point instead of two against the game's environment depth and color maps. It averages contributions separately to reduce sampling noise without raising exposure. The bounce count stays the same. This technique depends on the contents of those maps and does not provide full-scene path tracing.

On smooth surfaces at grazing angles, some diffuse light shifts into the reflection. When the game uses its accurate tracing mode, the shader refines the hit by up to one additional step within the existing six-step limit. ESM shadow filtering uses four extra samples around the center.

Realistic+ keeps the adaptive resolution and temporal filter from Realistic. Extra samples may lower the frame rate or internal resolution. Compare profiles in the same place, at the same time of day and in the same weather. Use `--debug` for a separate `PB3-Realista+.log`. To switch back, close the game and run **Play Realistic.sh**.

## Launch from a terminal

Run one command from the game directory.

```bash
./"Play Realistic.sh"
./"Play Realistic.sh" --debug
./"Play Realistic+.sh" --debug
./"Play with graphics.sh"
./"Play with graphics.sh" --quality
./"Play with graphics.sh" --debug
./"Play with graphics.sh" --quality --debug
```

Balanced and Quality print diagnostics to the terminal and **PB3-Graficos.log**. The previous log moves to **PB3-Graficos-anterior.log**. Search for `anisotropy override` to see the selected limit. The line `PC shader: native_taa.spv` indicates that the module loaded. TAA must be active in the game for the effect to appear.

Open **Play with F7.sh** for the original graphics with the mod menu. All profiles in one installation share the same saves.

## Rendering changes

- With TAA enabled, the spatial filter samples four neighboring pixels and gives less weight to different colors. The temporal filter uses frame history and responds faster to large changes. The original history rejection logic stays active.
- Indirect lighting uses less quantization noise. Some noise remains to reduce banding in gradients.
- Sharpening follows local contrast. SDR output gets a mild contrast curve and a small saturation increase. Extended dynamic range output stays unchanged.
- Directional ESM shadows are softer. Reflections use more detail from the environment map on smooth surfaces. Draw distance stays unchanged.

## Compare profiles

The generator validates 26 SPIR-V modules per profile for Vulkan 1.1. This checks shader structure. Measure performance on your own GPU by comparing the same location, time, weather and resolution. Watch moving car outlines, shadows on the road and reflections. Reopen F7 to refresh the FPS estimate. If you see ghosting or lose performance, try Balanced or the original graphics.

To compare installed files against a fresh build, follow the [verification instructions](../README.md#test-and-verify).
