# Testing Brassophone on an OP-XY

Checks to run on a device with a firmware that includes Brassophone, from top to bottom, in one project:
each section leaves the project ready for the next. To run only some sections, set up what their first
line says. Host tests (`python ../open-xy/sdk.py test --machine .`) don't replace these: they can't hear
the sound or see the screen.

Report a failure with the section, the line and what you saw. A photo of the screen helps.

Record the SDK commit and firmware used for each full pass.

## Setup

- Build a firmware with the machine ([building firmware](https://github.com/etcetc000/open-xy/blob/staging/docs/build.md#3-add-your-machine))
  and install it.
- Create a new project, **plain**, without Brassophone: give track 1 a stock sound of its own and save it.
  Later steps load it as a project that never had the machine.
- Create another new project, **qa**, for the pass: don't use a project you care about.
- Track 1: Brassophone (Shift + M1 on track 1, then choose it), with one note on step 1 lasting a whole
  bar, so it sounds all the time while the sequencer plays.
- Press play, and leave it playing unless a step says otherwise.

## Firmware basics

- [ ] The OP-XY boots, and stock engines, effects, the sequencer and project save/load work
- [ ] Brassophone is in the engine list of tracks 1-8 (Shift + M1 there), under its name, and in no other
      track's list

## Its page and controls

- [ ] Start, Sweep, Vibrato and Rate through their whole range, both directions: the sound follows, with no clicks, jumps or
      silence at the ends; each stock caption runs from 00 to 99
- [ ] Fast turns: the value keeps up, no flicker or slowdown
- [ ] The page while playing and while stopped, and after leaving it and coming back: nothing stale,
      missing or drawn twice
- [ ] Every key across the keyboard's octaves starts a note at its pitch, and releasing it ends the note;
      no note gets stuck, also after long holds
- [ ] Chords and fast repeated notes: every note sounds and ends
- [ ] M2 and M3 (envelope and filter) change the sound as on a stock engine

## Brassophone sound and screen

- [ ] Start brightens clockwise; increasing Sweep produces a stronger fixed attack sweep
- [ ] Vibrato fades in after a held note; Rate changes its speed and zero Vibrato disables it
- [ ] Verify low and high pitches, long notes, release tails, and chords for aliasing, clicks or distortion
- [ ] The original horn artwork is visible in color and grayscale, below the header, without clipping
- [ ] Start turns both mutes; Sweep extends and retracts the slide and its four tubes
- [ ] Vibrato scales the balloon and Rate changes the spinner and balloon shake
- [ ] Reduced motion freezes the spinner and balloon shake while controls still move the artwork
- [ ] Playing a chord does not show incorrect individual pressed-key marks
- [ ] Check all 12 named Hundekraft presets, the default and the three additional presets; each loads its own controls
- [ ] Confirm each preset has pitch-bend range 0 and velocity sensitivity 0; other settings start at their defaults
- [ ] Tune the M2 attack and release; the timbre sweep has its own fixed timing

## Parameter locks

- [ ] Lock each control on a step (hold the step, turn the knob): it plays on that step, and the page
      shows the lock while the step is held
- [ ] Several locks on one step, and locks on neighbouring steps: each plays as written
- [ ] Clear the locks: the control plays its own value again

## LFOs

- [ ] The track's LFO (M4) lists the machine's controls by their names, and moving one of them is heard,
      stopped and playing
- [ ] Rate, depth and shape behave as on a stock engine; turning the LFO off stops the movement

Then turn the LFO off.

## Patterns, scenes and songs

- [ ] Give the track a second pattern with different values: each pattern keeps its own
- [ ] Copy a pattern: the copy holds the same values, and changing one leaves the other alone
- [ ] Switch between the patterns while playing and while stopped: the sound and the page follow at once
- [ ] Make scenes 1 and 2 with the two patterns, and a song of scene 1 then scene 2, looping: each scene
      plays its own values from its first bar, on every pass

Then play scene 1.

## Presets

- [ ] Shift + track key lists presets: Brassophone's are listed where they belong, and choosing one sets its
      values
- [ ] Load a project and a preset saved with the SDK 1 port. Confirm Start, Sweep, Vibrato and Rate
      retain their values and that the sound and animation match.
- [ ] Save the track's sound as a preset, change it, load the preset: the saved values come back
- [ ] A stock preset loaded on a track holding Brassophone (and the reverse) gives what it says, with no stray
      values

## Mute

- [ ] Mute the track (hold aux and press the track's key): it's silent, with no click or tail left behind;
      unmute: it plays as before
- [ ] The same from the mixer
- [ ] Muted in scene 2 only: switching between scenes 1 and 2 mutes and unmutes it

Unmute it everywhere.

## Saving and loading

- [ ] Save **qa**, power off and on, load it: the machine is there with every value as you left it, on
      each pattern
- [ ] Change a value, wait a few seconds and power off without saving: the OP-XY starts normally, and
      **qa** loads as last saved
- [ ] Load **plain**: track 1 has its own sound, nothing of **qa** shows. Load **qa** again: all back
- [ ] While playing, load **plain** and then **qa** again: nothing freezes, no stray values
- [ ] Create a new project: put Brassophone on a track; it starts at its defaults
- [ ] On a firmware without Brassophone, open **qa**: it loads, and the rest of the project plays

## CPU

- [ ] Follow [hardware profiling](https://github.com/etcetc000/open-xy/blob/staging/docs/profiling.md):
      a profiling build from committed source, every required workload collected, and the readout
      kept with the commit it measured
- [ ] Run `sdk.py profile report`: inspect both average CPU (`block_percent`) and worst observed block
      CPU (`peak_percent`), and the workload that produced the spike; a heaviest-setting average is not a peak
- [ ] Before submitting, copy the complete generated `cpu` member into the catalog entry; resolve clipped
      or invalid peaks rather than omitting them. Hardware evidence still pending means submission is not ready

## In the builder

Once the machine's catalog entry is merged and released (the beta site from `staging`, open-xy.com from
`main`; see [submitting a machine](https://github.com/etcetc000/open-xy/blob/staging/docs/catalog.md#submit-a-machine)):

- [ ] The builder lists **Brassophone (nvmsocool)** as Community and shows **Brassophone** as its device name.
- [ ] The public card shows **by nvmsocool** and “a brass horn that leans into each note”. Check the source link.
- [ ] A builder install includes all 16 files in `content/presets/brassophone/`. Load each one on the device.
- [ ] Filtering by its kind (synths) lists it, and filtering by the other kinds doesn't
- [ ] Searching its name, and each of its keywords, finds it; its details panel lists its keywords, and
      clicking one lists it among that keyword's machines
- [ ] Choosing it builds a firmware that includes it, and that firmware passes
      [Firmware basics](#firmware-basics)

## Known limits

The original pressed-key marks cannot track individual pitches because the synth display API exposes only a held-note count.

The timbre and pitch attack use fixed timing rather than following M2 or velocity. Vibrato can continue during release because the synth audio API does not expose note-off.
