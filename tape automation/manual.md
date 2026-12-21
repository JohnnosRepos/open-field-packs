# Track level automation

A level for each tape track that changes along the tape. You put marks on a track: from here on, go to this level, and take this long to get there. Hold `tape` to see them and shape them, or ride the level while the tape plays.

## Set a level

hold `tape`, turn `orange`

- `orange` the level at the head, 0 to 200
- `grey` how long the change takes

On the tape screen, hold `tape`. After half a second the reels make way for the selected track's level line, and the big number is its level at the head. Turn `blue`, `grey` or `orange`, or press `orange`, and it comes up right away. Turn `orange` and a mark goes down at the head: from there on, the track goes to that level. 0 is silence and 100 is the track's own level in the mixer. Above 100 the track plays louder than you recorded it, up to twice its signal at 200 (+6 dB), for a part that went down too quiet. A quick turn moves the level in steps of four. The level line has 200 at the top and a dotted line at 100.

`grey` picks how long the change takes, from **CUT** through **1/4 BEAT** and **1 BAR** up to **16 BARS**. It shows under the number and follows the tape's tempo. When there's already a mark at the head, the knobs change that one.

Pick the track first with `T1` to `T4`. With 8 tracks, hold `tape` and press `T1` to `T4` for tracks 5 to 8. A quick hold like that leaves the reels where they are.

![Track 3's level line with the tape key held: 79 at the head, reached over 1 beat, more marks further along](manual/held.png)

## Take a mark away

hold `tape`, press `orange`

Put the head on the mark, hold `tape` and press `orange` in. That mark is gone, and the others stay as they are.

## Jump to a mark

hold `tape`, turn `blue`

Each step of `blue` moves the head to the selected track's next mark, or turned back, to the one before. No more winding the reels to find them. It works with the tape stopped or playing. Stopped, `orange` and `grey` then change the mark you landed on; playing, a turn of `orange` starts a ride from there. While the tape plays, a step back skips a mark the head passed less than half a second ago, so you can keep stepping back.

## Clear a track

hold `tape` and `shift`, press `orange` twice

The first press asks: **CLEAR?** shows under the number. Press again within three seconds and every mark of the selected track is gone; the other tracks keep theirs. Let go of `tape`, turn a knob or just wait, and nothing is cleared. There's no undo for this.

## On the tape screen

Let go of `tape` and the reels come back. Each mark is a small notch on its track's lane, and it leans the way the level goes: like a slash where it rises, like a backslash where it falls, upright where it changes nothing. The notches follow the screen's zoom, also when setting a loop zooms it out.

![The tape screen at rest: notches on the lanes of tracks 1 and 3 where their levels change](manual/marks.png)

## Ride a level

`play`, hold `tape`, turn `orange`

Play the tape, hold `tape` and turn `orange` as it goes. Your moves are written as you make them, the way you'd ride a fader. The older marks of that track the head passes are taken away, so a ride writes over what was there.

Let go of `tape` or stop the tape and the ride ends. During a ride `grey` and a press of `orange` do nothing.

![A ride on track 1 while the tape plays: the level line written behind the head, 63 at the head](manual/ride.png)

## Good to know

- The marks are kept with the tape. They come back after a restart and when you go back to that tape, and a copy of the tape takes them along. A new tape starts with none.
- A track with no marks plays as it always did.
- A mark that starts while the one before it is still changing starts from where that one got to, so the level never jumps.
- A tape holds up to 128 marks, all its tracks together. A ride stops adding them at 120 and shows **FULL** beside the number.
- On its own it covers tracks 1 to 4, and all eight with 8 tracks 17 or newer. With an older 8 tracks it covers tracks 1 to 4 only, until you update 8 tracks. Without 8 tracks it needs base 56 or newer to change the sound: on an older base the marks are still set and kept, but the sound stays as it is, and the held view says **NEEDS BASE 56** at the top right.
- A level above 100 is heard with 8 tracks 25 or newer, on all eight tracks. With an older 8 tracks, or without 8 tracks, it plays as 100, and the held view says **HEARD UP TO 100** at the top right while the number is above 100.
- Going back to tape automation 14: as long as every level on a tape is 100 or lower, and none is 99, the tape is kept exactly as 14 keeps it. A tape with a level above 100, or at 99, keeps its levels in a new form that 14 can't read. **With 14 that tape shows no marks, and putting one on it there loses all of its levels.** Bring those levels to 100 or under (not 99) with 15 first.
- Take 8 tracks off and the marks on tracks 5 to 8 stay with the tape: they are not shown and not heard, and they come back when 8 tracks does. They still count toward the 128, and toward the ride's 120, so **FULL** can come up with fewer marks on the screen than that.
- It runs alongside sidechain: a track can be ducked and follow its marks at once.
- With 8 tracks, holding `tape` and turning `blue` jumps between marks. On its own, 8 tracks uses that turn for the selected track's volume, so set the volume in the mixer instead. Holding `tape` and turning `ochre` still sets the pan.
- The tape's own undo and redo (hold `tape`, press an arrow) leave the marks as they are. While their popup is up, the held view steps aside so you can read it.
- If another pack moves the tracks around on the tape screen, the marks follow them, as long as that pack says where it draws them (base 55 or newer).
