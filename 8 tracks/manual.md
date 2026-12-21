# 8 tracks

Eight tape tracks instead of four. Tracks 5 to 8 record, play, loop, lift, drop, clear and undo like 1 to 4, and the tape, mixer and signal-flow screens show all eight.

## Tracks 5 to 8

hold `tape`, press `T1` / `T2` / `T3` / `T4`

On the tape, hold `tape` and press `T1` to `T4` to select track 5 to 8. `T1` to `T4` on their own still pick 1 to 4. The selected track's number shows at the top left.

![The tape with track 6 selected: 6 at the top left, the tracks' lanes along the bottom](manual/tape.png)

## The keys on the tape

| Hold `tape` and | What it does |
| --- | --- |
| hold `T1` to `T4` | Solo track 5 to 8, the same way holding `T1` to `T4` solos 1 to 4. Hold several to solo them together. |
| `shift` + `T1` to `T4` | Mute or unmute track 5 to 8. `shift` + `T1` to `T4` without `tape` still mutes 1 to 4. |
| turn `blue` / `ochre` | Volume and pan of the selected track, any of the eight. With tape automation on, `blue` jumps between its marks instead: set the volume in the mixer. |

## In the mixer

hold `mixer`

On the levels page, hold the `mixer` key to see tracks 5 to 8. While you hold it:

- the knobs set their levels;
- `shift` + a knob sets their pan, and `shift` + a click puts it back in the centre;
- a click of a knob, or `shift` + `T1` to `T4`, mutes or unmutes that track.

Let go and you're back on 1 to 4.

## Good to know

- Everything stays with the tape: the audio, the clips, the volume and pan of 5 to 8, and which track was selected. Mutes aren't saved, same as stock.
- On a full disk your tapes stay whole. If a red notice says **DISK FULL: TAPE NOT SAVED** (open-field 0.55 or newer), free some room on the unit, by deleting a sound for example, with that tape still loaded: it's saved by itself within about ten seconds. Until then, don't load another tape, don't open the disk mode and don't switch off, or what you recorded after the disk filled up is lost.
- With scratch tape, undo and redo work on all eight tracks after you switch to the scratch and back. This needs open-field 0.55 or newer.
- Tape automation's levels above 100 are heard with 8 tracks 25 or newer, on all eight tracks.
- In disk mode, each tape folder shows **track_5.wav** to **track_8.wav** next to the usual four.
- Don't copy a file onto **track_5.wav** to **track_8.wav** in disk mode: importing onto tracks 5 to 8 is not supported.
- Import onto **track_1.wav** to **track_4.wav** only in the folder of the tape that is loaded on the unit. An import into another tape can give that tape the loaded tape's settings and lose the clips of its tracks 5 to 8.
- Not tried on a unit yet: MIDI control of tracks 5 to 8, and the cassette and mini-disc tape styles with eight tracks.
- Without the pack, the stock firmware still plays the tape: tracks 1 to 4 are stored exactly the way it stores them, and 5 to 8 sit beside them in files it leaves alone.

> One thing to watch: if you record on that tape without the pack, the firmware may reuse tape that tracks 5 to 8 were using. When the pack is back, those parts of 5 to 8 play silence. Tracks 1 to 4 are never touched.

## Version 19

Copy a tape's folder off the unit in disk mode and **track_5.wav** to **track_8.wav** now hold their audio. Before 19 they came out empty. Copying files back onto **track_5.wav** to **track_8.wav** isn't supported, so leave those four alone when you copy onto the unit.

To go back, copy 8 tracks 18 over it: [its file is at commit `eb76f11`](https://github.com/LaP0573/open-field-packs/raw/eb76f11e3192d9f0e1957b1ebb5fc2216b805ed7/8%20tracks.pack).
