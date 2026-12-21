# tape automation

A level for each tape track that changes along the tape. You put marks on a track: from here on, go to this level, and take this long to get there. Set them one at a time with the tape standing still, or ride the level while the tape plays.

## Getting there

- On the tape screen, **hold the tape key**. After half a second the reels make way for the selected track's level line, and a big number shows its level at the head. Turn blue, grey or red, or press red, and it comes up right away.
- **T1 to T4** pick the track first. With 8 tracks, hold tape and press T1 to T4 for tracks 5 to 8. A quick hold like that leaves the reels where they are.

## Knobs, with the tape key held

| Knob | Turn | Press |
| --- | --- | --- |
| blue | jumps the head to the track's next mark, or turned back, to the one before | |
| red | the level at the head, 0 to 200 (0 is silence, 100 the track's own level in the mixer, 200 twice its signal). Changes the mark at the head, or puts a new one there | takes the mark at the head away. With shift held: clears every mark of the track (press twice) |
| grey | how long the change takes: CUT, 1/4 beat, 1/2 beat, 1 beat, 2 beats, 1 bar, 2, 4, 8 or 16 bars, at the tape's tempo | |

A quick turn of red moves the level in steps of four.

Above 100 the track plays louder than you recorded it, up to twice its signal at 200 (+6 dB), for a part that went down too quiet. The level line has 200 at the top and a dotted line at 100.

## Jump and clear

- **Hold tape and turn blue** to go from mark to mark on the selected track, one mark a step. It works with the tape stopped or playing. Stopped, red and grey then change the mark you landed on; playing, a turn of red starts a ride from there. While the tape plays, a step back skips a mark the head passed less than half a second ago.
- **Hold tape and shift, and press red** to clear the track. The first press asks, with CLEAR? under the number; press again within three seconds and every mark of that track is gone. Let go of tape, turn a knob or just wait, and nothing is cleared. There's no undo for this.

## A ride

Play the tape, hold the tape key and turn red. Your moves are written as you make them, like riding a fader, and the older marks of that track the head passes are taken away. Let go of the tape key, or stop the tape, and the ride ends. Grey and a press of red do nothing during a ride.

## On the tape screen

With the tape key up, each mark is a small notch on its track's lane. It leans the way the level goes: like / where it rises, like \ where it falls, upright where it changes nothing.

## Good to know

- The marks are kept with the tape. They come back after a restart and when you go back to that tape, and a copy of the tape takes them along. A new tape starts with none.
- A track with no marks plays as it always did.
- A mark that starts while the one before it is still changing starts from where that one got to, so the level never jumps.
- A tape holds up to 128 marks, all its tracks together. A ride stops adding them at 120 and shows FULL beside the number.
- On its own it covers tracks 1 to 4, and all eight with 8 tracks 17 or newer. With an older 8 tracks it covers tracks 1 to 4 only, until you update 8 tracks. Without 8 tracks it needs base 56 or newer to change the sound: on an older base the marks are still set and kept, but the sound stays as it is, and the held view says NEEDS BASE 56 at the top right.
- A level above 100 is heard with 8 tracks 25 or newer, on all eight tracks. With an older 8 tracks, or without 8 tracks, it plays as 100, and the held view says HEARD UP TO 100 at the top right while the number is above 100.
- **Going back to 14.** As long as every level on a tape is 100 or lower, and none is 99, the tape is kept exactly as 14 keeps it, so 14 reads it as before. A tape with a level above 100, or at 99, keeps its levels in a new form that 14 can't read (99 is now just under the track as recorded, which 14 has no way to say). **With 14 that tape shows no marks, and putting one on it there loses all of its levels.**
- Take 8 tracks off and the marks on tracks 5 to 8 stay with the tape: they are not shown and not heard, and they come back when 8 tracks does. They still count toward the 128, and toward the ride's 120, so FULL can come up with fewer marks on the screen than that.
- It runs alongside sidechain: a track can be ducked and follow its marks at once.
- With 8 tracks, holding tape and turning blue jumps between marks. On its own, 8 tracks uses that turn for the selected track's volume, so set the volume in the mixer instead. Holding tape and turning ochre still sets the pan.
- If another pack moves the tracks around on the tape screen, the marks follow them, as long as that pack says where it draws them (base 55 or newer).
- With a theme that draws the tracks in other places, the marks stand where the tracks would be without it, until the theme says where it draws them. With 8 tracks under the CONSOLE theme of themes 20, a mark on track 2 shows on the theme's track 6.
- The tape's own undo and redo (hold tape, press an arrow) leave the marks as they are.

## For theme makers

If your pack redraws the tape screen, it can draw the level page in its own style instead of having tape automation's page cut across it. Copy [`build_r41_levels_exports.h`](build_r41_levels_exports.h) into your pack and include it. It declares four names, all taken weak, so your pack still loads without tape automation, or beside 12 and older. Check a name isn't 0 before you call it, and set `page.bytes` to `sizeof page` first.

Since 15 the interface is 3. A level runs from 0 to 200, 100 the track as recorded, where 13 and 14 ran from 0 to 99 with 99 as recorded. The page has two more members after `needs`: `recorded` (100) and `most` (200). Take the header again so your page has room for its 64 bytes. If `page.bytes` comes back under 64, it's 13 or 14 answering, on their old scale. The marks from `op1f_tape_auto_marks` run to 200 the same way.

| Name | What it gives you |
| --- | --- |
| `op1f_tape_auto_page(&page)` | What the page shows in this frame, and 1 while it's up (since 14, from half a second into the hold, or from a turn of blue, grey or red or a press of red): the selected track, the big number, the fade under it (0 is CUT, -1 none), CLEAR?, FULL, a ride, the level where the head crosses the line, and which mark the number is of. |
| `op1f_tape_auto_marks(track, out, most)` | A track's marks, in order along the tape, and how many it has. Each one has its place and its fade's length in tape frames, the level it starts from and the level it goes to. |
| `op1f_tape_auto_column(at)` | The screen column tape automation itself draws a place of the tape at, at the tape screen's zoom of the moment. |
| `op1f_tape_auto_draw(what, now->frame)` | Tells tape automation you draw the level page (`OP1F_TAPE_AUTO_PAGE`), the marks' notches on the tracks (`OP1F_TAPE_AUTO_NOTCHES`), or both, in this frame, so it leaves its own out. |

Call them from your frame function or a late function. Say `op1f_tape_auto_draw` in every frame you draw. Said from your frame function on open-field 0.40 or newer, it keeps tape automation's own drawing out of that very frame; on older open-field, or said from a late function, it's a frame late both ways: the first frame still shows tape automation's under your paint, and the frame after your last saying still leaves its own out. Only the drawing moves to you; the knobs, the marks and the sound stay tape automation's. The marks come in tape frames (44,100 a second from the tape's start) rather than screen columns, because your theme may lay the tape out at its own scale; `op1f_tape_auto_column` gives you the column tape automation would use. Don't list tape automation in your recipe's `works_with`: the weak names are all you need, and an interface number there would keep your pack from loading beside another version. The comments in the header are the whole contract.

## Version 15

Levels now go up to 200. 100 is the track as you recorded it, and 200 is twice its signal, 6 dB louder, so you can bring up a part that went down too quiet. Below 100 a level plays as before, just 0.17 dB quieter. Marks you set at 99 with an older version, the track's own level then, now show 100. The level page has 200 at the top and a dotted line at 100, and the number takes three digits.

To hear a level above 100 you need 8 tracks 25 or newer. With an older 8 tracks, or without 8 tracks, a level above 100 plays as 100 and the page says HEARD UP TO 100.

**Read this before you go back to 14.** As long as every level on a tape is 100 or lower, and none is 99, 15 keeps the tape exactly as 14 does, so going back loses nothing. Once a level is above 100, or at 99, the tape's levels are kept in a new form that 14 can't read. With 14 that tape shows no marks, and putting one on it there loses all of its levels. To keep them, first bring those levels to 100 or under (not 99) with 15.

Version 15 has run in an emulator of the unit on open-field 0.55 with 8 tracks 25. Marks set with 14 came back, 99 showing as 100. Levels of 150 and 200 showed on the page and stayed over a restart. Measured on tracks 1 and 5, 200 played 6.0 dB louder than the track as recorded, 150 played 3.5 dB louder and 50 played 12.1 dB quieter, and a fade from 100 to 200 had no click. A tape went back to 14's form as soon as its last level above 100 came down to 100. There were no faults in the log. It hasn't been on a unit yet.

To go back, copy tape automation 14 over it: [its file is at commit `8c3e786`](https://github.com/LaP0573/open-field-packs/raw/8c3e7864a5e385b704838a9df9e0adb6df29b704/tape%20automation.pack).

## Version 14

Holding tape to pick a track no longer flashes the level page. With 8 tracks, holding tape and pressing T2 to pick track 6 brought the page up over the reels the moment tape went down, and over the tracks' lanes where another pack draws them, as if tape automation had taken the key ([issue #67](https://github.com/LaP0573/open-field-packs/issues/67)). Now the page waits: it comes up once you've held tape for half a second, or as soon as you turn blue, grey or red, or press red, before that. Ochre doesn't bring it up, since with 8 tracks it's the track's pan. The knobs still act right away, and everything else works as in 13. A theme that draws the page itself gets the same timing from `op1f_tape_auto_page`.

Version 14 has run in an emulator of the unit on open-field 0.51 with 8 tracks 21. Tape and T2 picked track 6 with the reels still showing at 150 and 400 ms, and the page was up at 650 ms. A quick tape and T1 showed no page at all. A turn of red or blue brought it up at once, a turn of ochre didn't. Jumping between marks still worked, and there were no faults in the log. It hasn't been on a unit yet.

To go back, copy tape automation 13 over it: [its file is at commit `badc2da`](https://github.com/LaP0573/open-field-packs/raw/badc2da4cd86322de6bcedb7073d95a9777a1022/tape%20automation.pack).

## Version 13

Version 13 changes nothing you see or hear by itself. It's for themes: next to a pack that repaints the whole tape screen, the level page cut across the theme's drawing ([issue #58](https://github.com/LaP0573/open-field-packs/issues/58)). Now a theme can read everything the page shows, draw it its own way and tell tape automation to leave its own page out (above). Until a theme does that, 13 looks and works exactly like 12.

Version 13 has run in an emulator of the unit on open-field 0.46 and on 0.39 (which has no late paint call), next to two stand-in themes of ours that repaint the whole tape screen. The one that says it draws the page showed only its own page and marks, and read the number, the fade, CLEAR?, a ride and the undo popup right. The one that says nothing got tape automation's own page over its screen, as before. On its own, 13's tape screen matched 12's to the pixel. No faults in the log. It hasn't been on a unit yet.

To go back, copy tape automation 12 over it: [its file is at commit `dbd7554`](https://github.com/LaP0573/open-field-packs/raw/dbd75548da6adcdf74a830f222a967bd955d9cdd/tape%20automation.pack).

## Version 12

New in 12:

- Hold tape and turn blue to jump from mark to mark, and hold tape and shift and press red twice to clear a track (above).
- The undo and redo popups show again. Since 11 the held view, drawn over everything, hid them while the tape key was held.
- On the plain 4-track tape screen the held view now covers the reels down to the time ruler, so no cut-off reel arms show under it (open-field 0.40 or newer; with 8 tracks the view already covered everything).
- The marks stay with the clips when the tape screen zooms, on any open-field. Setting a loop's end zooms the screen out to show the loop; on open-field 0.39 and older the marks kept the normal spacing and slid along at the normal tape speed while the clips crawled, until the loop was switched off.

Your marks stay with your tapes as they are.

Version 12 has run in an emulator of the unit on open-field 0.42, with and without 8 tracks 21, and on open-field 0.39: the blue knob went from mark to mark and back, stopped or playing, and passed over the other tracks' marks; the clear asked, then took away only the selected track's marks; the undo popup showed with the tape key held; on 0.39, with a loop set, the notches stayed with the tape while it played. No faults in the log. It hasn't been on a unit yet.

To go back, copy tape automation 11 over it: [its file is at commit `95f9c2b`](https://github.com/LaP0573/open-field-packs/raw/95f9c2b9bde583363548d8ff7f39f49b33bc2586/tape%20automation.pack).
