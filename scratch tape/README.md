# scratch tape

A draft tape behind each of your tapes. Tap the tape key and you're on it: record loops and stems there, then tap back and put the good ones on the real tape.

## The tap

On the tape screen, tap `tape`.

- From a tape, it takes you to that tape's scratch. The first time, it makes one, empty.
- From a scratch, it takes you back to its tape.
- If the tape is playing, it stops first. While you record, the tap does nothing.
- Holding `tape` does what it always did. Only a short tap switches.

On a scratch, the word **SCRATCH** stands in ochre under the track number.

## What each side keeps

- Its own clips, its place on the tape and its loop.
- Its own undo and redo steps. You can go to the scratch, come back, and still undo what you did before you left.

The scratch takes your tape's tempo and tape type each time you go to it. Your sounds and master settings don't change when you switch.

To move something across, lift it on one side, tap, and drop it on the other. What you drop is a copy, so deleting the scratch later takes nothing away from your tape.

## The setting: SHORTCUT

In the unit's settings (shift + COM, then T1), go down to PACKS, turn the ochre knob to SCRATCH TAPE and press it. The red knob sets SHORTCUT, T1 goes back.

- TAP: one tap switches.
- DOUBLE: two quick taps do, for when you keep switching by accident.

## In the tape list

Scratch tapes stay out of the list, so you only get to one from its own tape. The scratch you're on is the exception: its row shows, and the label **SCRATCH** stands under the tape type.

- Delete a tape and its scratch is deleted with it.
- Delete a scratch from the list and the next tap on its tape makes a new one, empty.
- A copy of a tape, or of a scratch, is an ordinary tape. It gets a scratch of its own when you tap.

## When the tap says no

| On the screen | What to do |
| --- | --- |
| NO ROOM | A scratch takes one of the unit's eight places, and they're all in use. Delete a tape you don't need. |
| DISK FULL | Less than 2 MB of disk is free. Make some room first. |
| LOAD ITS MASTER | With vtape: this scratch's tape is in vtape's library. Load it from the tape list. |
| NO MASTER TAPE FOUND | The tape this scratch belonged to is gone, so it is an ordinary tape from now on. |
| NO SCRATCH MADE | With vtape: its list of tapes couldn't be read just now. Nothing was changed; try again in a moment. |

## Good to know

- Undo steps last until you load another tape from the list or switch the unit off, as on a stock unit.
- Take the pack off and your scratches are ordinary tapes in the list. Put it back and they're paired again.
- If the power goes right after you delete a tape, its scratch can stay behind. It shows in the list as an ordinary tape, and you can delete it there.
- It works with [vtape](https://github.com/atticusmas/open-field-vtape): tapes in its library can have a scratch too. The scratch itself always needs one of the eight places.
- If you have tape recall, update it to version 9. An older one gives each scratch sounds and master settings of its own, and loads them at every tap.
- If you have 8 tracks, update it to version 24. With an older one, undo steps can be lost when you switch, and a full disk can still damage a tape.
- It needs open-field 0.55 or newer. On an older one it does nothing.
- It changes no place in the firmware.
