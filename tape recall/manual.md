# Sounds and settings per tape

Each tape keeps its own sounds and its own master settings. Load a tape and they come back as you left them. There is nothing to press: a change is kept as you make it, and it goes into the tape's file the next time the unit writes the tape.

## What a tape keeps

While **PER TAPE** is on, and it is on from the start:

- its 8 synth sounds and 8 drum sounds, each with its effect and LFO, what other packs keep with a sound, and the sampler and drum recordings they play.

Always, whatever the setting:

- the master EQ, the master effect with its on/off switch (and another pack's effect on it), and the compressor
- the mixer's two memories, `M1` and `M2`
- the tape speed

## Per tape, on or off

`shift` + `COM`, then `T1`

In the unit's settings, go down to **PACKS**, turn `ochre` to **TAPE RECALL** and press it. `orange` turns **PER TAPE** on or off, `T1` goes back.

With it on, each tape has its own sixteen sounds. With it off, the sounds stay as they are when you change tapes, as on a stock unit: the ones you're playing stay where they are, and the other tapes keep theirs for when you turn it on again.

The mixer settings, `M1`, `M2` and the tape speed follow the tape either way.

## Changing tapes

Load another tape and its sounds come back one after the other. All sixteen take about nine seconds.

Meanwhile a small note sits in the top-right corner of the screen: the word **sounds** over sixteen marks, the eight synth sounds then the eight drum sounds. Each mark lights up as its sound lands, the newest one in red, and the note goes away once all sixteen are back. A sound you play before its mark lights up is still the old tape's.

Nothing is copied between two tapes that have their own sounds: the files are moved by renaming them. The other tapes' sounds wait in a folder of the pack's, `user/pf/tape sounds/`, which the disk mode doesn't show.

## Good to know

- A tape with nothing saved, a new one say, keeps what is playing: it starts with a copy of the sounds and settings you had.
- A copy of a tape takes its sounds and settings along.
- With scratch tape, a scratch has no sounds or settings of its own. Tap over to it and what you hear stays as it is. What you change there (a sound, the master settings, `M1`, `M2`, the tape speed) is kept with its tape. This needs open-field 0.55 or newer, as scratch tape does.
- If the power goes in the middle of a change of tapes, the next start finishes it.
- When you delete a tape, its sounds go at the next start. Before it removes them, tape recall looks for the tape among the unit's eight and among the tapes other packs keep on the unit, vtape's for one. If it finds the tape, or can't read something, the sounds stay. This needs open-field 0.52 or newer; with an older one a deleted tape's sounds stay in the folder.
- Version 7 looked at the unit's eight tapes only, so beside vtape it deleted the sounds of vtape's other tapes. If you run both, use version 8 or newer.
- Tapes saved with save mod keep their master EQ, effect, compressor, `M1`, `M2` and speed.
- Don't run it beside save mod. With both on the unit, save mod keeps the master settings, by its own older rules, and tape recall only the sounds. The install page takes save mod off the unit when it puts tape recall on. If you copy files by hand, delete `save mod.pack` from `packs/` in disk mode.
- Test versions of save mod that kept sounds per tape left folders `tape-1` to `tape-8` in `user/pf/save-mod/`. tape recall doesn't read them and leaves them alone. To delete them, use the bootloader's drive mode, as for any pack's folder.
- It needs base 58 or newer (open-field 0.39). On an older base the unit leaves it out at start-up and nothing is kept.
- It changes no place in the firmware.

## Where it came from

tape recall began as save mod, made by [Reverdy-Carrasco](https://github.com/Reverdy-Carrasco). They wrote versions 1 to 4 ([save-mod](https://github.com/Reverdy-Carrasco/save-mod)) and handed it over in December 2026. Version 5 is save mod 4 with the sounds per tape joined to it, under a new name. Their code is in `save_mod.cpp`, under the MIT licence, with their notice at the top. Thank you, Reverdy-Carrasco.
