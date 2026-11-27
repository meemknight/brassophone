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
  normalized position from 0 to 100.

The synth API does not expose the track's per-voice amplitude envelope, velocity,
or note-off to the oscillator. Consequently this port uses a fixed 120 ms
timbre and pitch attack and begins a 60 ms vibrato fade at 250 ms after note-on.
It cannot follow the M2 envelope's attack, decay, sustain, velocity or release
as the OP-1 original does; vibrato can continue through release. M2 still
controls the OP-XY's normal amplitude envelope. This is an approximation, not
a sample-exact port.

## Try it

With Open-XY checked out as a sibling:

```sh
python ../open-xy/sdk.py test --machine .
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
