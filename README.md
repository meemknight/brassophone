# Brassophone for OP-XY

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
Hardware audio, visual behavior, performance and CPU use remain unverified. Run
[QA.md](QA.md) on a development firmware after a device test is authorized.

## License

The port is GPL-3.0-or-later. Original Brassophone code and tables are
copyright 2026 nick (nvmsocool); see [LICENSE](LICENSE) and
[UPSTREAM-NOTICE](UPSTREAM-NOTICE) for upstream's additional permission,
which specifically names OP-1 firmware.
