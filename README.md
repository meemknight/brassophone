# Brassophone for OP-XY

> a brass horn that leans into each note

[nvmsocool](https://github.com/nvmsocool) · [Original Hundekraft listing](https://hundekraft.github.io/op1-workshop/categories.js)

An Open-XY synth port of **Brassophone**, created by nick (nvmsocool) for the
original OP-1 and op1r. Original source: [nvmsocool/op1r-src-nvmsocool](https://github.com/nvmsocool/op1r-src-nvmsocool/tree/main/synth_sdk/plugins/brassophone).
It is also available through the [Hundekraft workshop](https://hundekraft.github.io/op1-workshop/).
The exponential phase-warp table, gain compensation, high-note warp reduction,
pitch bend and vibrato design derive from the original. The screen uses nick's
original Brassophone SVG in its original colors, with an optional grayscale
version. Its mutes,
slide, balloon and spinner follow the original screen's controls. Individual
pressed-key marks cannot follow specific pitches: the synth display API reports
only the number of held notes. The untouched source is `brass-handmade-original.svg` and the
color-only version is `brass-handmade-grayscale.svg`.

## Controls

- **Start**: initial brightness, constrained by the sweep amount. It increases
  clockwise, the reverse of the original OP-1 blue control.
- **Sweep**: brightness rise during each note's attack.
- **Vibrato**: pitch modulation depth, up to roughly 90 cents, on a squared curve.
- **Rate**: vibrato speed, 0–32 Hz on a squared curve. The header displays its
  normalized position from 00 to 99.

The synth API does not expose the track's per-voice amplitude envelope, velocity,
or note-off to the oscillator. Consequently this port uses a fixed 120 ms
timbre and pitch attack and begins a 60 ms vibrato fade at 250 ms after note-on.
It cannot follow the M2 envelope's attack, decay, sustain, velocity or release
as the OP-1 original does; vibrato can continue through release. M2 still
controls the OP-XY's normal amplitude envelope. This is an approximation, not
a sample-exact port.

## Presets

The 12 Brassophone presets from the [Hundekraft preset pack](https://github.com/Hundekraft/op1-workshop/blob/781fac30056c3266efab9995e775b99630ce86b2/variants/200000000000007ff/presets.zip)
are included: Brass Pad, Brass Section, Brass Stab, Fanfare, Flute, Flutter Horn,
Horn Swell, Lazy Lead, Muted Horn, Reed Organ, Soft Keys and Tuba. Their four
engine controls are translated from the OP-1 settings; Start is reversed to
match this port's clockwise-brightens control. The OP-XY also includes the
initial sound and the three additional Soft Horn, Bright and Flutter presets.
The SDK workbench offers all 16 sounds. The Open-XY website's playable
showcase starts at the default sound. Selecting Brassophone for a build
includes all 16 files under `content/presets/brassophone/` on the OP-XY.

Each device preset uses the SDK's stock defaults for envelope, filter, effects,
LFO, octave and other OP-XY settings, with pitch-bend range and velocity
sensitivity set to zero. The original OP-1 presets' envelope, effects and
octave are therefore not copied; together with the engine differences above,
these presets will not sound identical to the OP-1 versions.

The extracted source settings and their pinned pack revision are recorded in
`upstream/hundekraft-brassophone.json`. Regenerate with
`python generate_presets.py --sdk ../open-xy`; check the complete conversion
with `python tests/check_presets.py ../open-xy`.

## Hardware CPU measurements

On an OP-XY running OS 1.2.1, one Brassophone voice used **3.839%** of the
audio block budget with all four controls centered. The highest mean was
**3.941%** and the highest single block reached **5.734%**.

| Hardware run | Midpoint mean | Combined mean | Highest single block |
| --- | ---: | ---: | ---: |
| 1 | 3.839% | 3.943% | 5.724% |
| 2 | 3.839% | 3.941% | 5.722% |
| 3 | 3.839% | 3.941% | 5.734% |
| SDK result | **3.839%** | **3.941%** | **5.734%** |

The SDK takes the median of the three means for each setting and keeps
the largest single block across all settings and runs. The combined test
produced both the highest mean and the peak at Start 25%, Sweep 0%,
Vibrato 0% and Rate 87.5%. Both exceed Open-XY's recommended 3.5% per voice.
Among individual controls, Sweep at 0% with the others at their defaults
had the highest mean at 3.890%.

These three captures came from the multi-machine profiling build containing
Brassophone commit `664e6446a01d64d854fcb261d03c65dbac376c7b`. Each
`opxy-synth-c8-sweep-v1` run measured the midpoint, 36 individual settings
and the combined setting. Each test held MIDI note 60 at velocity 127 for
1,000 blocks and measured another 500 blocks after release. Percentages
cover one voice including its oscillator and filter, relative to 580,352
cycles per 64-sample block. They exclude graphics and do not predict
total project CPU use or maximum polyphony.

<details>
<summary>Full OP-XY hardware report for all 38 settings</summary>

| Setting | Mean block budget (median across captures) | Worst observed block |
| --- | ---: | ---: |
| midpoint (stock) | 3.839% | 5.646% |
| Start 0.0% | 3.841% | 5.562% |
| Start 12.5% | 3.830% | 5.594% |
| Start 25.0% | 3.857% | 5.551% |
| Start 37.5% | 3.830% | 5.559% |
| Start 50.0% | 3.851% | 5.638% |
| Start 62.5% | 3.827% | 5.534% |
| Start 75.0% | 3.842% | 5.608% |
| Start 87.5% | 3.827% | 5.533% |
| Start 100.0% | 3.839% | 5.588% |
| Sweep 0.0% | 3.890% | 5.657% |
| Sweep 12.5% | 3.867% | 5.663% |
| Sweep 25.0% | 3.841% | 5.663% |
| Sweep 37.5% | 3.841% | 5.585% |
| Sweep 50.0% | 3.836% | 5.602% |
| Sweep 62.5% | 3.856% | 5.562% |
| Sweep 75.0% | 3.824% | 5.579% |
| Sweep 87.5% | 3.842% | 5.566% |
| Sweep 100.0% | 3.828% | 5.582% |
| Vibrato 0.0% | 3.856% | 5.678% |
| Vibrato 12.5% | 3.830% | 5.545% |
| Vibrato 25.0% | 3.854% | 5.592% |
| Vibrato 37.5% | 3.830% | 5.595% |
| Vibrato 50.0% | 3.853% | 5.585% |
| Vibrato 62.5% | 3.830% | 5.545% |
| Vibrato 75.0% | 3.853% | 5.553% |
| Vibrato 87.5% | 3.830% | 5.565% |
| Vibrato 100.0% | 3.854% | 5.563% |
| Rate 0.0% | 3.822% | 5.548% |
| Rate 12.5% | 3.851% | 5.603% |
| Rate 25.0% | 3.830% | 5.530% |
| Rate 37.5% | 3.854% | 5.579% |
| Rate 50.0% | 3.833% | 5.583% |
| Rate 62.5% | 3.859% | 5.649% |
| Rate 75.0% | 3.838% | 5.557% |
| Rate 87.5% | 3.867% | 5.548% |
| Rate 100.0% | 3.847% | 5.606% |
| Combined with Start 25.0%, Sweep 0.0%, Vibrato 0.0%, Rate 87.5% | 3.941% | 5.734% |

[Measured source](https://github.com/meemknight/brassophone/commit/664e6446a01d64d854fcb261d03c65dbac376c7b)
· [Open-XY profiling method](https://github.com/etcetc000/open-xy/blob/a77247ab0a5bfff934ecf32e180072799e126f76/docs/profiling.md)

Firmware SHA-256 `a1a1b1efdb6fd939e29f4e2f0baa350ae036b75cba28f3c8fd82ecbc9075f83f`

Compile report SHA-256 `cd5dfd66a46fe94a716451016cbb6bbca8e6a5db2acdc578afb42b5a0899bca4`

</details>

## Try it

Use [Open-XY SDK 2](https://github.com/etcetc000/open-xy/tree/a77247ab0a5bfff934ecf32e180072799e126f76)
as a sibling checkout named `open-xy`. The machine keeps its original
`brassophone` ID and the same four saved control slots as the SDK 1 port.

```sh
python ../open-xy/sdk.py test --machine .
python tests/check_presets.py ../open-xy
python ../open-xy/sdk.py preview --machine . --out ../open-xy/local/brassophone-preview-001
python ../open-xy/tools/serve_harness.py --preview ../open-xy/local/brassophone-preview-001
```

Use the compiler options documented in Open-XY's first-machine guide if needed.
Audio, display and project compatibility still need a full device pass. Run
[QA.md](QA.md) on a development firmware after a device test is authorized.

## License

The port is GPL-3.0-or-later. Original Brassophone code and tables are
copyright 2026 nick (nvmsocool); see [LICENSE](LICENSE) and
[UPSTREAM-NOTICE](UPSTREAM-NOTICE) for upstream's additional permission,
which specifically names OP-1 firmware.
