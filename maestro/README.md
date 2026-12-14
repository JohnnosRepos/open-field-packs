# maestro

A chord sequencer for synth and drum sounds. One key plays a whole chord, in the key you pick. The left half of the keyboard holds twelve chords from a library of chord sets; the right half suggests where to go next, or plays a melody over the chord. The screen shows what each key plays.

## Turning it on

- On a synth or drum sound, hold **shift** and press the **sequencer key**: the unit's list of sequencers. Pick **MAESTRO**.
- After every start the sequencer is off and the keys play plain notes. Press the sequencer key once and maestro's page comes up. Press it again for plain notes.

## The page

- The top row, in the knob colours: the key (C MAJ), the set, HUMANIZE, and FIELD or MELODY in the red pill (in melody mode, the layout's name). +BASS, BASS or ARP shows in red under it.
- Left: wind chimes, one per key, a tube per note. Blue for a chord of the key, ochre for one from outside it. The chord you played last is lit.
- Middle: the maestro on his podium, and a board naming the chord that sounds.
- Under the board, small grey lines name the parts that play on a sound of their own (below), as CHORDS 2 or BASS D3 for drum 3. A part on the sound you're on shows no line.
- Keys, chords and the dolls' notes are spelled the way chord charts spell them, with flats where music uses them: Bb major rather than A# major, and Ab and Bb major chords in C major rather than G# and A#. Maestro draws the flat and sharp signs itself, beside the letter: the unit's font has no flat, and its sharp fills in to a dot on the small plates.
- Right, in field mode: twelve kites, one suggestion per key. The colour is the mood, dark indigo to bright yellow; the height is how far the move goes. White keys stay in the key, black keys step outside it.
- Right, in melody mode: the choir of dolls. The front row sings the chord's own notes from its root up, the back row what the black keys play in the layout you picked (below).

## The keys

- **A left key** plays its chord. The kites and dolls follow the one you played last. A bare hook is an empty key.
- **A right key in field mode** plays its suggestion while you hold it. Nothing else moves.
- **Hold a right key and tap a left key**: the suggestion goes onto that key. The tapped key doesn't sound; its plate takes the new name. With GREY CONFIRM on (below), a key that already holds a chord blinks and waits for a grey press.
- **Hold a left key and press the blue knob**: that key is cleared, a bare hook.
- **Hold shift and a left key, then press a right key**: that chord takes the right key's note as its root and keeps its kind: Cm7 and an F make Fm7. Here the right half is a plain keyboard, F to E, and doesn't sound. An empty key gets a major chord on that note.
- **A right key in melody mode** plays its note over your chord.
- **The arrows** are the unit's octave, as always. They move the melody only.
- **Shift + left or right arrow**: the chords' octave, -3 to +3, for everything the left keys play and the kites. It shows after the key, as MAJ +1.
- **Hold a left key, then shift + left or right arrow**: that chord alone moves an octave, -3 to +3, on top of the chords' octave. The board shows it after the name, as C +1 or MIN7 +1.

## The knobs

- **Blue**: turn for the key, all 24 major and minor keys in one row. Press to put the last chord back as the set has it.
- **Ochre**: turn for the set: the library's sets, then your saves. Press for the set browser (below). Hold to save. Shift + press: the set's twelve chords back as loaded.
- **Grey**: turn for HUMANIZE, 0 to 100: each strike's timing and loudness loosen, more as it rises. Press to strike the chords you hold again. In melody mode, shift + press steps to the next layout.
- **Red**: turn for the play mode: chord, chord + bass, bass or arp. A quick press switches FIELD and MELODY. Shift + press mutes the left chords (the chimes go dim): they still steer the kites and dolls, which always sound. Record the chords to tape, mute them, play a melody over them.

Under shift, three knobs reshape the chord you played last, and its key keeps the change as you turn:

- **Shift + blue**: octave and inversion, seven steps (0 ROOT, -1 INV1, ...), then twelve voicings (version 18): open, drop 2, drop 3 and spread, each from the root or the first or second inversion, named OPEN, D2, D3 or SPR with R, I1 or I2 after it.
- **Shift + ochre**: maj, min, dim, aug, sus2, sus4.
- **Shift + grey**: triad, 6th, 7th, maj7, 9th, 11th, 13th, add9. The 11th and 13th play five notes and leave out the plain fifth, so they don't turn to mud; a second inversion puts it back in the bass. 11sus2 and 11sus4 keep the fifth; 13sus2 and 13sus4 leave it out too and play the 11th instead.
- **Shift + red**: HOLD (right) or FREE (left). With HOLD the last chord rings after you let go, until the next left key.

## The play modes

Hold the red knob down and the top row shows the play mode's settings. Turn any knob, the red one too, to set them; hold shift as well for more.

- **chord**: blue the strum, 0 to 250 ms. Ochre the order: low-high, high-low, alternate, outside-in, inside-out, random. HUMANIZE plays here.
- **bass**: each chord you hold plays a bass line instead. Blue the pattern: hold, pulse, root-fifth, octave, walk, 1-5-8-5, arpeggio, tresillo, offbeat. Ochre the rate: 1/4, 1/8, 1/8t, 1/16, 1/16t, 1/32. Grey the swing, 0 to 100. Red the length, 10 to 100. With shift: blue the octave, -2 to 5; ochre the note it's built on: chord (the lowest note the chord voices), root, 3rd, 5th or 7th. A fresh install starts on hold.
- **chord + bass** (+BASS on the page): each chord sounds, and its bass line plays under it. The knobs set the bass as in bass mode. With shift: blue the bass's octave, ochre its note, grey the chord's strum, red its order. They're the same settings as in the chord and bass modes: change one here and it's changed there too.
- **arp**: the newest chord you hold plays one arpeggio. Blue the pattern: up, down, up-down, converge, diverge, thumb, pinky, up in 3rds, random, shuffle, walk. Ochre the rate, grey the swing, red the gate, 5 to 100. With shift: blue the notes (chord, +9, power, shell, penta), ochre the octave (-2 to 2), grey the span (1 to 3 octaves), red carry or restart at a new chord.

Bass and arp start on the press and follow the unit's tempo.

## Melody layouts

The white keys always sing the chord's own notes. The black keys follow the layout: shift + a grey press steps to the next one, and the red pill shows its name.

| Layout | The black keys | Over C in C major |
| --- | --- | --- |
| MELODY | the key's notes the chord doesn't have | D F A B D |
| EXTEND | the same, without any note a half step above a chord note | D A B D A |
| BLUES | flat 3rd, 4th, flat 5th and flat 7th over the root, less the chord's own | Eb F Gb Bb Eb |
| APPROACH | a half step under the white key to their right, to slide into it; where that's a chord note, a half step above the white key to their left | D# F# B F# B |
| HYBRID | a mix: EXTEND on the first and fourth, BLUES on the second and fifth, APPROACH on the third | D F B D Eb |

Where a layout would leave fewer than two different notes across the black keys, they play MELODY's notes instead. The layout is kept over a restart, but not in your saves.

## Your progressions

- Everything you set is kept over a restart.
- **Hold the ochre knob** (a line fills under the set's name) to save. It goes to the first free of 64 slots as "my" and its number; the set's place shows SAVED! and the number, or NOT SAVED when all are taken.
- A save keeps the twelve chords with their own octaves and voicings, the key, HUMANIZE, HOLD and the play mode. The play modes' settings, the chords' octave and the layout stay as you have them.
- Saves are files, `01.json` to `64.json`, in the `maestro` folder in disk mode. Copy them to your computer or swap them with friends. Delete one there to free its slot.
- Going back to version 10: it skips a save that holds anything new to version 11 (an 11th or 13th, a chord's own octave, chord + bass) and leaves the file alone. If your current state holds any of them, a layout, or a cleared key as the last one you played, it starts afresh on C major and the first set. A few library sets now hold an 11th or a 13th, so a state on one of those starts afresh too.

## The set browser

A quick press of the ochre knob opens it over the page. The keys keep playing.

- Left: MINE, the eight families and sixteen moods. Blue turns, a blue press ticks or unticks (a small red square).
- Right: the sets that match, your saves first. A red dot marks the loaded one. Ochre turns, an ochre press loads it and closes.
- Ticked families and MINE add up. Ticked moods narrow it down, and only the library's sets have moods. Nothing ticked lists everything.
- A grey or red press closes it.

## A setting: GREY CONFIRM

Off at first. In the unit's settings (shift + COM, then T1), go down to PACKS, turn the ochre knob to MAESTRO and press it; the red knob turns it on or off, T1 goes back.

With it on, a suggestion stored onto a key that already holds a chord doesn't go on right away. The key blinks: press the grey knob while you still hold the suggestion to store it, or let go to leave the key as it was. An empty key takes the suggestion at once, as before.

## A setting: LIGHT VISUALS

Off at first. It's the row under GREY CONFIRM, in the same place (shift + COM, then T1, PACKS, MAESTRO): the ochre knob moves down to it, the red knob turns it on or off, T1 goes back. It switches without a restart.

On, the page takes a simpler look a contributor made: the chords as round tiles with short names, coloured by the kind of chord, in place of the animated scene (version 18, below). It takes a small part of the processor time the scene does. Off, the page is the scene described above.

## A sound for each part

The melody, the chords and the bass can each play on a sound of their own, beside the sound you're on. In the same place as GREY CONFIRM (shift + COM, then T1, PACKS, MAESTRO), three rows follow LIGHT VISUALS: MELODY, CHORDS and BASS. The ochre knob moves down the rows, the red knob changes the sound, T1 goes back.

- **CURRENT**, the start: the part plays on the sound you're on, as before.
- **SYNTH 1** to **SYNTH 8**, **DRUM 1** to **DRUM 8**: the part plays on that sound, whichever sound you're on. On a drum sound each note is moved by octaves onto its 24 keys.

MELODY is what the right keys play in melody mode. CHORDS is the left keys' chords, the arp, and the suggestions the right keys play in field mode. BASS is the bass line, in bass mode and under the chord in chord + bass.

open-field 0.42 or later plays up to four other sounds at once beside the one you're on, so each of the three parts can have a sound of its own. Under 0.40 and 0.41 it plays two: with all three parts on three other sounds, one part's notes are left out.

Some engines work the unit much harder than others, and a heavy sound leaves room for fewer notes. With the chords on the sampler, the bass on phase and the melody on dsynth all playing at once, some of the bass's and the melody's notes are left out; lighter sounds for the parts leave out fewer. Nothing glitches: the notes that don't fit are left out.

The picks are kept over a restart, but not in your saves.

## Without the pack

MAESTRO leaves the list. It changes nothing in the firmware. Your saves stay on the disk.

## What it needs

open-field 0.14 or later. From 0.19 melody mode redraws only what moved and runs at full frame rate. On 0.14 to 0.18 the page is slower but the same. The start screen shows the release: `1.7.3 - open-field 0.19`.

A sound for each part needs open-field 0.40 or later. On an older release the rows offer CURRENT only, and every part plays on the sound you're on, as in version 11.

The quick first opening needs open-field 0.43 or later, which finds the parts of a pack's picture at once.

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
