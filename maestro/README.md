# maestro

A chord sequencer for synth and drum sounds. One key plays a whole chord, in the key you pick. The left half of the keyboard holds twelve chords from a library of chord sets; the right half suggests where to go next, or plays a melody over the chord. The screen shows what each key plays.

## Turning it on

- On a synth or drum sound, hold **shift** and press the **sequencer key**: the unit's list of sequencers. Pick **MAESTRO**.
- After every start the sequencer is off and the keys play plain notes. Press the sequencer key once and maestro's page comes up. Press it again for plain notes.

## The page

- The top row, in the knob colours: the key (C MAJ), the set, and CHORDS or MELODY in the grey pill. +BASS, BASS or ARP shows in red under it.
- Left: wind chimes, one per key, a tube per note. Blue for a chord of the key, ochre for one from outside it. The chord you played last is lit.
- Middle: the maestro on his podium, and a board naming the chord that sounds.
- Under the board, small grey lines name the parts that play on a sound of their own (below), as CHORDS 2 or BASS D3 for drum 3. A part on the sound you're on shows no line.
- Keys, chords and the dolls' notes are spelled the way chord charts spell them, with flats where music uses them: Bb major rather than A# major, and Ab and Bb major chords in C major rather than G# and A#. Maestro draws the flat and sharp signs itself, beside the letter: the unit's font has no flat, and its sharp fills in to a dot on the small plates. A doll's note from outside the chord is named from the chord's root, as a chart would: over C the sharp 11th is F#, not Gb.
- Right, in chords mode: twelve kites, one suggestion per key. The colour is the mood, dark indigo to bright yellow; the height is how far the move goes. White keys stay in the key, black keys step outside it.
- Right, in melody mode: the choir of dolls. The front row sings the chord's own notes from its root up, the back row what the black keys play (below).

## The keys

- **A left key** plays its chord. The kites and dolls follow the one you played last. A bare hook is an empty key.
- **A right key in chords mode** plays its suggestion while you hold it, on top of any left chord you hold. Let go of it and the left chord goes on. Nothing else moves.
- **Copy a chord**, in chords mode: hold a left key or a right key and press the ochre knob. COPY? blinks in the set's place. Tap a left key and the chord goes onto it, without a sound; its plate takes the new name. A left key's chord keeps its own octave; a suggestion takes the octave of the key it lands on. A blue press cancels it, so does a turn of any knob, and it lapses after 4 seconds.
- **Hold a left key and press the blue knob**: that key is cleared, a bare hook.
- **Hold an empty left key and shift**, either one first: the key becomes C major, without a sound, and HOLD goes to FREE. Shape it under shift as any chord; it sounds at the first change.
- **Hold shift and a left key, then press a right key**: that chord takes the right key's note as its root and keeps its kind: Cm7 and an F make Fm7. Here the right half is a plain keyboard, F to E, and doesn't sound. An empty key gets a major chord on that note.
- **Shift + a right key, no left key held**: the chord you played last takes that note as its root, its left key keeps it, and what sounds moves with it.
- **A right key in melody mode** plays its note over your chord.
- **The arrows** are the unit's octave, as always. They move the melody only.
- **Shift + left or right arrow**: the chords' octave, -3 to +3, for everything the left keys play and the kites. A popup shows the octave with CHORDS under it, as the unit's own octave popup does. It also stays after the key, as MAJ +1.
- **Hold a left key, then shift + left or right arrow**: that chord alone moves an octave, -3 to +3, on top of the chords' octave. The popup shows the octave with the chord's name, and the board shows it after the name, as C +1 or MIN7 +1.
- **Hold the sequencer key and press the left arrow** to undo the last change to the left half's chords or the set; **the right arrow** brings it back. A tap of the sequencer key alone still starts and stops the sequencer, when you let it go. Undo needs open-field 0.53 or later; on an older one the sequencer key works as before. It goes back up to 32 changes: a copy, a clear, an edit, a new root, a chord's own octave, a load, a set turn. Edits to one key while you hold it count as one change, and so do set turns one after another. The key, the chords' octave, HOLD and the play modes' settings are not undone. A restart forgets them.

## The knobs

- **Blue**: turn for the key, all 24 major and minor keys in one row. Press to put the last chord back as the set has it.
- **Ochre**: turn for the set: the library's sets, then your saves. Press for the set browser (below); in chords mode with a chord held, the press copies it instead (above). Hold to save. Shift + press: the set's twelve chords back as loaded.
- **Grey**: turn left for chords mode, right for melody mode. The pill says CHORDS or MELODY. Press to strike the chords you hold again.
- **Red**: turn for the play mode: chord, bass, chord + bass or arp. A quick press opens the play mode's settings (below). Shift + press mutes the left chords (the chimes go dim): they still steer the kites and dolls, which always sound. Record the chords to tape, mute them, play a melody over them.

Turning blue, ochre or red leaves what sounds alone: the chords you hold ring on as they were, and your next press plays in the new key, set or play mode. A set loaded from the browser, or the shift + ochre reload, changes what sounds at once.

Under shift, three knobs reshape the chord you played last. Its key keeps the change as you turn, and the chord strikes again with it:

- **Shift + blue**: octave and inversion, seven steps (0 ROOT, -1 INV1, ...), then twelve voicings (version 18): open, drop 2, drop 3 and spread, each from the root or the first or second inversion, named OPEN, D2, D3 or SPR with R, I1 or I2 after it.
- **Shift + ochre**: maj, min, dim, aug, sus2, sus4.
- **Shift + grey**: triad, 6th, 7th, maj7, 9th, 11th, 13th, add9. The 11th and 13th play five notes and leave out the plain fifth, so they don't turn to mud; a second inversion puts it back in the bass. 11sus2 and 11sus4 keep the fifth; 13sus2 and 13sus4 leave it out too and play the 11th instead.
- **Shift + red**: HOLD (right) or FREE (left). With HOLD the last chord rings after you let go, until the next left key.

## The play modes

A quick press of the red knob and the top row shows the play mode's settings. They stay until the next quick press; the set browser, leaving maestro's page and the disk mode close them too. Holding red shows them while you hold it. Turn any knob, the red one too, to set them; hold shift as well for more.

- **chord**: blue the strum, 0 to 250 ms. Ochre the order: low-high, high-low, alternate, outside-in, inside-out, random. Grey FEEL, 0 to 100: each strike's timing and loudness loosen, more as it rises. It acts on a chord's strike only, so bass and arp have none.
- **bass**: each chord you hold plays a bass line instead. Blue the pattern: hold, pulse, root-fifth, octave, walk, 1-5-8-5, arpeggio, tresillo, offbeat. Ochre the rate, slow to fast: 1/2, 1/4, 1/4t, 1/8, 1/8t, 1/16, 1/16t, 1/32, 1/32t (twelve notes a beat). Grey the swing, 0 to 100. Red the length, 10 to 100. With shift: blue the octave, -2 to 5; ochre the note it's built on: chord (the lowest note the chord voices), root, 3rd, 5th or 7th. A fresh install starts on hold.
- **chord + bass** (+BASS on the page): each chord sounds, and its bass line plays under it. Blue the bass's pattern, ochre the rate, grey FEEL, red the length. With shift: blue the bass's octave, ochre its note, grey the bass's swing, red the chord's strum (the chord's order is set in chord play). They're the same settings as in the chord and bass modes: change one here and it's changed there too.
- **arp**: the newest chord you hold plays one arpeggio. Blue the pattern: up, down, up-down, converge, diverge, thumb, pinky, up in 3rds, random, shuffle, walk. Ochre the rate, grey the swing, red the gate, 5 to 100. With shift: blue the notes (chord, +9, power, shell, penta), ochre the octave (-2 to 2), grey the span (1 to 3 octaves), red carry or restart at a new chord.

Bass and arp start on the press and follow the unit's tempo.

## The black keys in melody mode

The white keys always sing the chord's own notes. The black keys follow the chord you played last: each plays a note that suits that chord between its two white neighbours, never the same note twice, and few from outside the key. The back row of dolls names them. There is nothing to pick: the five layouts of versions 11 to 20 are gone.

## Your progressions

- Everything you set is kept over a restart.
- **Hold the ochre knob** (a line fills under the set's name) to save. It goes to the first free of 64 slots as "my" and its number; the set's place shows SAVED! and the number, or NOT SAVED when all are taken.
- A save keeps the twelve chords with their own octaves and voicings, the key, FEEL, HOLD and the play mode. The play modes' settings and the chords' octave stay as you have them.
- Saves are files, `01.json` to `64.json`, in the `maestro` folder in disk mode. Copy them to your computer or swap them with friends. Delete one there, or in the set browser (below), to free its slot.
- Going back to version 20: if the bass's or the arp's rate is at 1/2, 1/4t or 1/32t, it starts afresh on C major and the first set. Saves keep no rate and are not touched.
- Going back to version 10: it skips a save that holds anything new to version 11 (an 11th or 13th, a chord's own octave, chord + bass) and leaves the file alone. If your current state holds any of them, a layout, or a cleared key as the last one you played, it starts afresh on C major and the first set. A few library sets now hold an 11th or a 13th, so a state on one of those starts afresh too.

## The set browser

A quick press of the ochre knob opens it over the page. The keys keep playing.

- Left: MINE, the eight families and sixteen moods. Blue turns, a blue press ticks or unticks (a small red square).
- Right: the sets that match, your saves first. A red dot marks the loaded one. Ochre turns, an ochre press loads it and closes.
- Ticked families and MINE add up. Ticked moods narrow it down, and only the library's sets have moods. Nothing ticked lists everything.
- PO-20 ARCADE, the PO-20 arcade's chords, is at the end of the library: tick ELECTRO and it's the last one listed (see Version 22).
- **Delete one of your saves**: put the right cursor on it and press red. DELETE ? blinks at the end of its row. Press red again within 3 seconds and the file is gone from the `maestro` folder. Any other knob cancels it. The library's sets can't be deleted. Delete the set that's loaded and the next one in the list loads.
- A grey press closes it. Red no longer does. It closes when the unit goes to its disk mode, and doesn't open there.

## A setting: LIGHT VISUALS

Off at first. In the unit's settings (shift + COM, then T1), go down to PACKS, turn the ochre knob to MAESTRO and press it: LIGHT VISUALS is the first row. The red knob turns it on or off, T1 goes back. It switches without a restart.

On, the page takes a simpler look a contributor made, in place of the animated scene. It takes a small part of the processor time the scene does.

- The chords are round tiles, coloured by the kind of chord, named as a lead sheet names them: C, Cm, CM7, B°, Csus2. The tiles carry no dots. The name in the middle, the chord that sounds, is larger.
- The top row: the key (blue, as C or A MIN), the set (ochre), CHORDS or MELODY (grey), and at the right edge the play mode in red: CHORD, BASS, B+CH for chord + bass, or ARP.
- Under shift the top row shows the voicing, the quality and the colour, then FREE or HOLD in red, and the right half's tiles show the roots F to E.

Off, the page is the scene described above.

## A sound for each part

The melody, the chords and the bass can each play on a sound of their own, beside the sound you're on. In the same place as LIGHT VISUALS (shift + COM, then T1, PACKS, MAESTRO), three rows follow it: MELODY, CHORDS and BASS. The ochre knob moves down the rows, the red knob changes the sound, T1 goes back.

- **CURRENT**, the start: the part plays on the sound you're on, as before.
- **SYNTH 1** to **SYNTH 8**, **DRUM 1** to **DRUM 8**: the part plays on that sound, whichever sound you're on. On a drum sound each note is moved by octaves onto its 24 keys.

MELODY is what the right keys play in melody mode. CHORDS is the left keys' chords, the arp, and the suggestions the right keys play in chords mode. BASS is the bass line, in bass mode and under the chord in chord + bass.

open-field 0.42 or later plays up to four other sounds at once beside the one you're on, so each of the three parts can have a sound of its own. Under 0.40 and 0.41 it plays two: with all three parts on three other sounds, one part's notes are left out.

Some engines work the unit much harder than others, and a heavy sound leaves room for fewer notes. With the chords on the sampler, the bass on phase and the melody on dsynth all playing at once, some of the bass's and the melody's notes are left out; lighter sounds for the parts leave out fewer. Nothing glitches: the notes that don't fit are left out.

The picks are kept over a restart, but not in your saves.

## Without the pack

MAESTRO leaves the list. It changes nothing in the firmware. Your saves stay on the disk.

## What it needs

open-field 0.14 or later. From 0.19 melody mode redraws only what moved and runs at full frame rate. On 0.14 to 0.18 the page is slower but the same. The start screen shows the release: `1.7.3 - open-field 0.19`.

A sound for each part needs open-field 0.40 or later. On an older release the rows offer CURRENT only, and every part plays on the sound you're on, as in version 11.

The quick first opening needs open-field 0.43 or later, which finds the parts of a pack's picture at once.

## Version 22

New in 22: **PO-20 ARCADE**, a set with the chords of the PO-20 arcade, the pocket operator. In the set browser, tick ELECTRO and it's the last one listed. Turning ochre, it's the last set before your saves. The top row calls it PO-20.

The PO-20 has sixteen chords and maestro twelve left keys. It works out, because four of the sixteen are another one over a different bass note. From left to right, by the PO's own numbers:

- White keys: 1 Dm, 2 Em, 5 F, 6 G, 9 Am, 10 C/A (which is Am7) and 15 C.
- Black keys: 3 Esus, 4 E, 13 A, 14 B/A (a B7 with the A at the bottom) and 16 D.
- The other four, with shift + blue until the top row shows the inversion: 7 C/G is C on INV2, 8 E/G# is E on INV1, 11 Dm/A is Dm on INV2 and 12 D/A is D on INV2.

Those are the chords in C MAJ. Turn the key and the whole set moves with it.

Version 22 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.54: the set loaded from the browser, each of its twelve keys played and its notes checked, undo and redo, and a restart with the set still there. No faults in the log.

The way back: version 21 is [`maestro.pack` at commit `48afb1b`](https://github.com/LaP0573/open-field-packs/raw/48afb1b1e490d6cd734c33433badbb17d01f9f0f/maestro.pack). It doesn't know the new set: with PO-20 loaded, or a save you reached by turning ochre past PO-20, it starts afresh on C major and the first set, and chords you haven't saved are lost. Your saves stay as they are.

## Version 21

New in 21:

- **A left chord and a suggestion sound together.** Hold a left key and add a right key: both play. Let go of the right key and the left chord goes on.
- **Copy a chord** with the ochre knob: hold a left key or a suggestion, press ochre, and COPY? blinks in the set's place. Tap a left key and the chord goes there, without a sound. A blue press cancels, and it lapses after 4 seconds. The old way, holding a suggestion and tapping a left key, now plays them both, and the setting GREY CONFIRM is gone.
- **An empty key to fill**: hold it and shift, and it becomes C major, without a sound, with HOLD on FREE. Then shape it under shift as any chord.
- **A new root with shift alone**: shift + a right key, with no left key held, puts the chord you played last on that root.
- **Turns leave the sound alone.** Turning the key, the set or the play mode changes what your next press plays, not what rings now. An edit under shift strikes the chord again.
- **The red knob's settings stay open**: a quick press of red opens them, another closes them. Holding red still shows them while you hold.
- **Grey turns between chords and melody**: left for chords, right for melody. The full look's pill says CHORDS or MELODY, in grey. Red's quick press no longer switches them.
- **One way for the black keys** in melody mode, following the chord, in place of the five layouts. A note from outside the chord is named from the chord's root, as a chart would: over C, F# rather than Gb.
- **An octave popup**: shift + the arrows shows the octave in a popup like the unit's own, with CHORDS under it, or the chord's name when you move one chord alone.
- **FEEL** is the old HUMANIZE, moved under the red knob: open red's settings and turn grey, in chord and chord + bass play. It only acts on a chord's strike, so bass and arp have none. A save keeps it as before.
- **The red turn's order** is chord, bass, chord + bass, arp. In chord + bass's settings: blue the bass's pattern, ochre the rate, grey FEEL, red the length. With shift: blue the bass's octave, ochre its note, grey the bass's swing, red the chord's strum.
- **Three new rates** for bass and arp: 1/2, 1/4t and 1/32t, so slow to fast they run 1/2, 1/4, 1/4t, 1/8, 1/8t, 1/16, 1/16t, 1/32, 1/32t. 1/32t is twelve notes a beat.
- **LIGHT VISUALS** names the chords as a lead sheet does (Cm, CM7, B°), drops the dots on the tiles and draws the middle name larger. Its top row is plainer: the key, the set, CHORDS or MELODY, and the play mode. The full look's top row no longer shows the HUMANIZE number.
- **Delete a save from the set browser**: right cursor on it, red twice. The library's sets can't be deleted. Grey closes the browser now, red doesn't, and it closes when the unit goes to its disk mode.
- **Undo and redo** of the left half's chords and the set: hold the sequencer key and press the left arrow to undo, the right arrow to redo, up to the last 32 changes. The sequencer key alone now starts and stops the sequencer when you let it go. This needs open-field 0.53 or later.

Your saves and the state are the files 20 wrote; there is nothing to convert. The undo steps are kept in memory only and a restart forgets them.

Version 21 has run in atticusmas's emulator, op1emu, with open-field 0.51.

The way back: version 20 is [`maestro.pack` at commit `9e2fcca`](https://github.com/LaP0573/open-field-packs/raw/9e2fcca8d332655dddf410dde2197aed4f9be73e/maestro.pack). It reads 21's saves and state, except a rate at 1/2, 1/4t or 1/32t: with one of them set, maestro starts afresh on C major and the first set. Your saved progressions don't hold a rate and stay as they are. A save you deleted stays deleted.

Most of this comes from iofthebehodler's Maestro Extended: the chords playing together, the copy, the empty key, the new root with shift, the turns that leave the sound alone, the grey turn between chords and melody, the black keys, the light look's names and top row, the settings opened by a red press, the delete, FEEL under the red knob, the play modes' order and the new rates. The octave popup and undo are ours. Thank you, iofthebehodler.

## Version 20

New in 20: maestro is in the drum's list of sequencers too. On a drum sound, hold shift and press the sequencer key, and pick MAESTRO, as on a synth sound. There the parts on CURRENT play that drum's keys: each note is moved by octaves onto its 24 keys, as for a part sent to a drum sound in the settings, so a chord strikes several drum keys at once. Parts sent to a synth sound in the settings play there as usual. The synth and the drum can both have maestro chosen; only the one you're on plays. Nothing else changed, and your saves and the state are the files 19 wrote.

Version 20 has run in atticusmas's emulator, op1emu, with open-field 0.50: MAESTRO in the drum's list, chords sounding on a drum kit, chord + bass with the bass on the same drum key as the chord's root, and a trip to the synth and back between chords. No faults in the log, and no note left out. An earlier build of it, without 19's faster rates, ran on a unit with open-field 0.50 beside 47 other packs: MAESTRO in the drum's list, its page on a drum sound, and chords played there.

The way back: version 19 is [`maestro.pack` at commit `9150332`](https://github.com/LaP0573/open-field-packs/raw/915033292f407ce9f094436e2f57bae266885b02/maestro.pack). With it, a drum sound left on maestro goes back to endless.

## Version 19

New in 19:

- **Faster bass and arp.** Hold the red knob in bass or arp and turn ochre: after 1/16 come 1/16t and 1/32. That's six and eight notes a beat. Swing, gate and length work at the new rates as at the old ones.

Version 18 can't read a state saved at 1/16t or 1/32. Go back to 18 with one of them set and maestro starts afresh on C major and the first set. Your saved progressions don't hold a rate and stay as they are.

Version 19 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.49. The top row showed 1/16T and 1/32 in bass and in arp, the knob stopped at 1/32, and 1/32 was still set after a restart. At 1/32 the arp's notes came about 64 ms apart, half the spacing at 1/16. No faults in the log.

The way back: version 18 is [`maestro.pack` at commit `62b817d`](https://github.com/LaP0573/open-field-packs/raw/62b817da6c10e38a71543a587ee6ca03c439efe4/maestro.pack).

## Version 18

New in 18:

- **Voicings.** Shift + blue goes on past the seven registers into twelve voicings: open, drop 2, drop 3 and spread, each from the root or the first or second inversion. The top row names them OPEN, D2, D3 and SPR, with R, I1 or I2 after: D2 I1 is drop 2 from the first inversion. Open lifts every other note, from the second up, an octave; drop 2 and drop 3 take the second or third note from the top down an octave; spread lifts the upper half an octave. A chord keeps its voicing in a saved progression.
- **The bass**, built on the chord, starts on the lowest note the chord actually voices, so under drop 2 or drop 3 it plays the note that went down. A fresh install starts the bass pattern on hold, where it was pulse. A state saved by 17 keeps its pattern.
- **The right half.** Where two neighbouring suggestions are just as far from the left chord, the one that moves the voices less now comes first. Over C in C major the white keys read Fmaj7, F, Amin7, G7, Dmin7, Emin7, Bdim. The twelve chords are 17's, and the left chord's voicing doesn't move them.
- **LIGHT VISUALS** has round tiles with their own lettering and short chord names, coloured by the kind of chord: M minor, J7 maj7, D dim, HD7 half-diminished, + aug, S2 and S4 sus, A9 add9. The top row is smaller: the set's name with its number joined, as "my07", in smaller letters when it's long, and HUMANIZE without its two quavers. Hold the red knob in chord play and the strum, as STRUM 40, and the order take the place of the key and the set's name. The light look's picture went from 105 KB to 6 KB.

With LIGHT VISUALS off, the page looks as in 17 but for the voicings' names under shift and the right half's new order.

A voicing past the seven registers is kept in a new file, `voicings.bin`, beside `current.bin` in the `maestro-state` folder. `current.bin` keeps its form, with the nearest of the seven registers in it.

The round tiles and the top row are the work of the contributor who made 17's light look, and the voicings, the bass on hold and the new order on the right started in their version too. Thank you.

Version 18 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.46 and the other packs. A state and a progression saved by 17 came over as they were, the bass still on its pulse, and nothing was written until something changed. A chord put on OPEN R kept its voicing through a restart. With LIGHT VISUALS on, the tiles followed every key, and turning the setting off brought the scene back. Going back to 17 skipped the progression with the new voicing and left it alone, and 18 then took that chord on its nearest register. No faults in the log at any start.

The way back: version 17 is [`maestro.pack` at commit `aa4c26e`](https://github.com/LaP0573/open-field-packs/raw/aa4c26eb96017a7131ed70299601434269ae92e7/maestro.pack). It reads 18's state, a chord on a new voicing taking the nearest of the seven registers. It skips a progression saved with a new voicing and leaves the file alone.

## Version 17

Version 17 adds the setting LIGHT VISUALS (above): the chords as tiles, a lighter page a contributor made. Off, the page is as in 16.

The settings under PACKS, MAESTRO now read GREY CONFIRM, LIGHT VISUALS, MELODY, CHORDS, BASS. What you picked before keeps its value.

Version 17 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.46, the setting off and on.

The way back: version 16 is `maestro.pack` at commit `1d71d7c`.

## Version 15

Version 15 sets its page up in one go the first time you open it, instead of over about fifty frames with the screen black. With open-field 0.43 the page comes up in a fraction of a second; before, it took about two seconds. Nothing on the page, its knobs or its keys changed, and your saves and the state are the same files. There was no public version 14.

Version 15 has run on an emulated unit with open-field 0.43's base: the page whole at its first opening, field and melody mode, every part found. From the sequencer key to the page set up: 188 ms there, where version 13 took 1,231 ms on the same emulator.

The way back: version 13 is `maestro.pack` at commit `acd9f8e`.

## Version 13

Version 13 adds a sound for each part: the settings MELODY, CHORDS and BASS, and the lines under the board. Nothing on the page's knobs or keys changed. Your saves and the state are the same files version 11 wrote. There was no public version 12.

Version 13 has run on a unit with open-field 0.41: the three rows under PACKS, and the chords on synth 2 with the bass on synth 3, played and listened to. No fault of maestro's in the unit's log. On an emulated unit: the chords and the bass on two other sounds at their pitches, a third part on a third sound left out, the picks back after a restart, and on open-field 0.39 the rows CURRENT only, with the chords on the sound you're on.

The way back: version 11 is `maestro.pack` at commit `0851815`.

## Version 11

Version 11 adds chord + bass, 11th and 13th chords, clearing a key, a chord's own octave, a new root from the right half, five melody layouts and the setting GREY CONFIRM. A save or a state that uses none of them is the same file version 10 wrote. A few library sets written with a 13th or a min11 now play it, where version 10 played a 9th.

Version 11 has run on a unit beside 29 other packs: chord + bass and its settings, an 11th and a 13th, a chord's own octave, a new root and back, a key cleared and brought back, the five layouts, GREY CONFIRM on and off with a stored suggestion and one let go, and two restarts. It read the state version 10 had left; after the round, with everything set back, that file was byte for byte the same.

How it plays has run on a unit since version 7: the keys, a suggestion stored on a key, the set reloaded, a save, the set browser, bass with two chords held at once, the arp and its settings, the span 1 to 3 among them, both octaves (shift + arrows, and the arrows alone), picking it from the list, the folder in disk mode, and a power cycle.

Not tried on a unit yet: a synth sound saved and loaded again while maestro is chosen.

The way back: version 10 is `maestro.pack` at commit `9d4ba5d`.
