# maestro

A chord sequencer for synth and drum sounds. One key plays a whole chord, in the key you pick. The left half of the keyboard holds twelve chords from a library of chord sets; the right half suggests where to go next, or plays a melody over the chord. The screen shows what each key plays.

## Turn it on

`shift` + `sequencer`

1. On a synth or drum sound, hold `shift` and press the `sequencer` key: the unit's list of sequencers.
2. Pick **MAESTRO**.
3. Press the `sequencer` key once: maestro's page comes up. Press it again for plain notes.

> After every start the sequencer is off and the keys play plain notes, until you press the `sequencer` key.

## The page

- The top row, in the knob colours: the key (**C MAJ**), the set, and **CHORDS** or **MELODY** in the grey pill at the right. **+BASS**, **BASS** or **ARP** shows in red under it.
- Left: wind chimes, one per key, a tube per note. Blue for a chord of the key, ochre for one from outside it. The chord you played last is lit.
- Middle: the maestro on his podium, and a board naming the chord that sounds.
- Under the board, small grey lines name the parts that play on a sound of their own (below), as **CHORDS 2** or **BASS D3** for drum 3. A part on the sound you're on shows no line.
- Right, in **CHORDS**: twelve kites, one suggestion per key. The colour is the mood, dark indigo to bright yellow; the height is how far the move goes. White keys stay in the key, black keys step outside it. Where two neighbouring suggestions are just as far from the chord, the one that moves the voices less comes first.

![Maestro's page in CHORDS: the chimes with G lit, the board naming G, twelve kites on the right](manual/field.png)

Keys and chords are spelled the way chord charts spell them, with flats where music uses them: Bb major rather than A# major. A doll's note from outside the chord is named from the chord's root: over C the sharp 11th is F#, not Gb.

## Melody mode

turn `grey`

Turn `grey` right for **MELODY**, left for **CHORDS**. In **MELODY** the kites make way for the choir of dolls. The front row sings the chord's own notes from its root up, the back row what the black keys play.

A right key plays its note over your chord. The arrows are the unit's octave, as always, and move the melody only.

The white keys always sing the chord's own notes. The black keys follow the chord you played last: each plays a note that suits that chord between its two white neighbours, never the same note twice, and few from outside the key. There is nothing to pick.

![MELODY: the chimes and the G board, the choir of dolls on the right with their notes](manual/melody.png)

## The keys

| Press | What it does |
| --- | --- |
| a left key | Plays its chord. The kites and dolls follow the one you played last. A bare hook is an empty key. |
| a right key, in **CHORDS** | Plays its suggestion while you hold it, on top of any left chord you hold. Let go and the left chord goes on. Nothing else moves. |
| in **CHORDS**: hold a left key or a suggestion, press `ochre`, tap a left key | Copies the chord. After the press **COPY?** blinks in the set's place; the tapped key takes the chord without a sound, and its plate the new name. A left key's chord keeps its own octave; a suggestion takes the octave of the key it lands on. A press of `blue` or a turn of any knob cancels it, and it lapses after 4 seconds. |
| hold a left key, press `blue` | Clears that key: a bare hook. |
| hold an empty left key and `shift` | The key becomes C major, without a sound, and **HOLD** goes to **FREE**. Shape it under `shift` as any chord; it sounds at the first change. |
| hold `shift` and a left key, press a right key | That chord takes the right key's note as its root and keeps its kind: Cm7 and an F make Fm7. Here the right half is a plain keyboard, F to E, and doesn't sound. An empty key gets a major chord on that note. |
| `shift` + a right key, no left key held | The chord you played last takes that note as its root, its left key keeps it, and what sounds moves with it. |
| `shift` + left or right arrow | The chords' octave, -3 to +3, for everything the left keys play and the kites. A popup shows the octave with **CHORDS** under it, as the unit's own octave popup does. It also stays after the key, as **MAJ +1**. |
| hold a left key, `shift` + left or right arrow | That chord alone moves an octave, -3 to +3, on top of the chords' octave. The popup shows the octave with the chord's name, and the board shows it after the name, as **C +1** or **MIN7 +1**. |
| hold the sequencer key + left arrow | Undoes the last change to the left half's chords or the set: a copy, a clear, an edit, a new root, a chord's own octave, a load, a set turn. Up to 32 changes back. Edits to one key while you hold it count as one change, and so do set turns one after another. The key, the chords' octave, **HOLD** and the play modes' settings are not undone. A restart forgets them. A tap of the sequencer key alone starts and stops the sequencer when you let it go. Needs open-field 0.53 or later; on an older one the sequencer key works as before. |
| hold the sequencer key + right arrow | Brings back what the last undo took away, until you change something else. |

## The knobs

- `blue` key; press: last chord back
- `ochre` set; press: browser, or the copy with a chord held; hold: save
- `grey` CHORDS or MELODY; press: strike again
- `orange` play mode; press: the play mode's settings

The key is any of the 24 major and minor keys, in one row. A press of `blue` puts the last chord back as the set has it. `ochre` turns through the library's sets, then your saves; `shift` + press brings the set's twelve chords back as loaded. The play mode is chord, bass, chord + bass or arp, in the order `orange` turns through them. **FEEL** is in its settings (below).

Turning `blue`, `ochre` or `orange` leaves what sounds alone: the chords you hold ring on as they were, and your next press plays in the new key, set or play mode. A set loaded from the browser, or the `shift` + `ochre` reload, changes what sounds at once.

`shift` + press `orange` mutes the left chords (the chimes go dim): they still steer the kites and dolls, which always sound. Record the chords to tape, mute them, play a melody over them.

Under `shift`, three knobs reshape the chord you played last. Its key keeps the change as you turn, and the chord strikes again with it: `blue` octave and inversion, seven steps (**0 ROOT**, **-1 INV1**, ...), then twelve voicings (below); `ochre` maj, min, dim, aug, sus2, sus4; `grey` triad, 6th, 7th, maj7, 9th, 11th, 13th, add9. The 11th and 13th play five notes and leave out the plain fifth, so they don't turn to mud; a second inversion puts it back in the bass. 11sus2 and 11sus4 keep the fifth; 13sus2 and 13sus4 leave it out too and play the 11th instead.

Past the seven steps, `shift` + `blue` goes on into twelve voicings: open, drop 2, drop 3 and spread, each from the root or the first or second inversion. The top row names them **OPEN**, **D2**, **D3** or **SPR**, with **R**, **I1** or **I2** after: **D2 I1** is drop 2 from the first inversion. Open lifts every other note, from the second up, an octave; drop 2 and drop 3 take the second or third note from the top down an octave; spread lifts the upper half an octave.

`shift` + `orange` sets **HOLD** (right) or **FREE** (left). With **HOLD** the last chord rings after you let go, until the next left key.

## Chord, bass and arp

tap `orange`

A quick press of `orange` and the top row shows the play mode's settings. They stay until the next quick press; the set browser, leaving maestro's page and the disk mode close them too. Holding `orange` shows them while you hold it. Turn any knob, `orange` too, to set them; hold `shift` as well for more.

- **chord**: `blue` the strum, 0 to 250 ms. `ochre` the order: low-high, high-low, alternate, outside-in, inside-out, random. `grey` **FEEL**, 0 to 100: each strike's timing and loudness loosen, more as it rises. It acts on a chord's strike only, so bass and arp play have none.
- **bass**: each chord you hold plays a bass line instead. `blue` the pattern: hold, pulse, root-fifth, octave, walk, 1-5-8-5, arpeggio, tresillo, offbeat. `ochre` the rate, slow to fast: 1/2, 1/4, 1/4t, 1/8, 1/8t, 1/16, 1/16t, 1/32, 1/32t (the last is twelve notes a beat). `grey` the swing, 0 to 100. `orange` the length, 10 to 100. With `shift`: `blue` the octave, -2 to 5; `ochre` the note it's built on: chord (the lowest note the chord voices, so under drop 2 or drop 3 the note that went down), root, 3rd, 5th or 7th. A fresh install starts on hold.
- **chord + bass** (**+BASS** on the page): each chord sounds, and its bass line plays under it. `blue` the bass's pattern, `ochre` the rate, `grey` **FEEL**, `orange` the length. With `shift`: `blue` the bass's octave, `ochre` its note, `grey` the bass's swing, `orange` the chord's strum. They're the same settings as in the chord and bass modes: change one here and it's changed there too. The chord's order is set in chord play; it's the same setting.
- **arp**: the newest chord you hold plays one arpeggio. `blue` the pattern: up, down, up-down, converge, diverge, thumb, pinky, up in 3rds, random, shuffle, walk. `ochre` the rate (as in bass), `grey` the swing, `orange` the gate, 5 to 100. With `shift`: `blue` the notes (chord, +9, power, shell, penta), `ochre` the octave (-2 to 2), `grey` the span (1 to 3 octaves), `orange` carry or restart at a new chord.

Bass and arp start on the press and follow the unit's tempo.

## Your progressions

hold `ochre`

Hold `ochre` until a line fills under the set's name. The save goes to the first free of 64 slots as "my" and its number; the set's place shows **SAVED!** and the number, or **NOT SAVED** when all are taken.

- A save keeps the twelve chords with their own octaves and voicings, the key, **FEEL**, **HOLD** and the play mode. The play modes' settings and the chords' octave stay as you have them.
- Everything you set is kept over a restart. A voicing goes into **voicings.bin** beside **current.bin** in the **maestro-state** folder.
- Going back to version 20: if the bass's or the arp's rate is at 1/2, 1/4t or 1/32t, it starts afresh on C major and the first set. Saves keep no rate and are not touched.
- Going back to version 19: a drum sound left on maestro goes back to endless. Your saves and the state are as 19 wrote them.
- Going back to version 18: if the bass's or the arp's rate is at 1/16t or 1/32, it starts afresh on C major and the first set. Saves keep no rate and are not touched.
- Going back to version 17: it reads the state, a chord on a voicing taking the nearest of the seven steps. It skips a save that holds a voicing and leaves the file alone.
- Going back to version 10: it skips a save that holds anything new to version 11 (an 11th or 13th, a chord's own octave, chord + bass) and leaves the file alone. If your current state holds any of them, a layout, or a cleared key as the last one you played, it starts afresh on C major and the first set. A few library sets now hold an 11th or a 13th, so a state on one of those starts afresh too.

> Saves are files, **01.json** to **64.json**, in the **maestro** folder in disk mode. Copy them to your computer or swap them with friends. Delete one there, or in the set browser (below), to free its slot.

## The set browser

tap `ochre`

- `blue` families and moods; press: tick
- `ochre` sets; press: load and close
- `grey` press: close
- `orange` press twice: delete one of your saves

A quick press of `ochre` opens it over the page. The keys keep playing.

- Left: **MINE**, the eight families and sixteen moods. A ticked one shows a small red square.
- Right: the sets that match, your saves first. A red dot marks the loaded one.
- Ticked families and **MINE** add up. Ticked moods narrow it down, and only the library's sets have moods. Nothing ticked lists everything.
- **PO-20 ARCADE**, below, is at the end of the library: tick **ELECTRO** and it's the last one listed. Turning `ochre`, it's the last set before your saves.
- To delete one of your saves, put the right cursor on it and press `orange`: **DELETE ?** blinks at the end of its row. Press `orange` again within 3 seconds and the file is gone from the **maestro** folder. Any other knob cancels it. The library's sets can't be deleted. Delete the set that's loaded and the next one in the list loads.
- `grey` closes it; `orange` doesn't. It closes when the unit goes to its disk mode, and doesn't open there.

![The set browser: MINE and the families on the left, POP 1 to POP 9 on the right, the red dot on POP 1](manual/browser.png)

## The PO-20 set

The PO-20 has sixteen chords and maestro twelve left keys. It works out, because four of the sixteen are another one over a different bass note. From left to right, by the PO's own numbers:

- White keys: 1 Dm, 2 Em, 5 F, 6 G, 9 Am, 10 C/A (which is Am7) and 15 C.
- Black keys: 3 Esus, 4 E, 13 A, 14 B/A (a B7 with the A at the bottom) and 16 D.
- The other four, with `shift` + `blue` until the top row shows the inversion: 7 C/G is C on INV2, 8 E/G# is E on INV1, 11 Dm/A is Dm on INV2 and 12 D/A is D on INV2.

Those are the chords in C MAJ. Turn the key and the whole set moves with it.

## A setting: LIGHT VISUALS

`shift` + `COM`, then `T1`

Off at first. In the unit's settings, go down to **PACKS**, turn `ochre` to **MAESTRO** and press it: **LIGHT VISUALS** is the first row. `orange` turns it on or off, `T1` goes back. It switches without a restart.

On, the page takes a simpler look a contributor made, in place of the animated scene. It takes a small part of the processor time the scene does.

- The chords are round tiles, coloured by the kind of chord, named as a lead sheet names them: C, Cm, CM7, B°, Csus2. The tiles carry no dots. The name in the middle, the chord that sounds, is larger. The left tiles dim while the chords are muted.
- The top row is plain: every word in one letter size on one line, no pill and no hold dot. Left to right: the key (blue, as **C** or **A MIN**), the set (ochre), **CHORDS** or **MELODY** (grey), and at the right edge the play mode in red: **CHORD**, **BASS**, **B+CH** for chord + bass, or **ARP**.
- Under `shift` the top row shows the voicing, the quality and the colour, then **FREE** or **HOLD** in red at the right, and the right half's tiles show the roots F to E.
- Open the play mode's settings (`orange`): their words take the place of the row, in the same letters. In chord play the strum, as **STRUM 40**, the order and **FEEL**.

Off, the page is the scene described above.

## A sound for each part

`shift` + `COM`, then `T1`

The melody, the chords and the bass can each play on a sound of their own, beside the sound you're on. In the unit's settings, go down to **PACKS**, turn `ochre` to **MAESTRO** and press it. Three rows follow **LIGHT VISUALS**: **MELODY**, **CHORDS** and **BASS**. `ochre` moves down the rows, `orange` changes the sound, `T1` goes back.

- **CURRENT**, the start: the part plays on the sound you're on, as before.
- **SYNTH 1** to **SYNTH 8**, **DRUM 1** to **DRUM 8**: the part plays on that sound, whichever sound you're on. On a drum sound each note is moved by octaves onto its 24 keys.

**MELODY** is what the right keys play in melody mode. **CHORDS** is the left keys' chords, the arp, and the suggestions the right keys play in chords mode. **BASS** is the bass line, in bass mode and under the chord in chord + bass.

> open-field 0.42 or later plays up to four other sounds at once beside the one you're on, so each of the three parts can have a sound of its own. Under 0.40 and 0.41 it plays two: with all three parts on three other sounds, one part's notes are left out.

Some engines work the unit much harder than others, and a heavy sound leaves room for fewer notes. With the chords on the sampler, the bass on phase and the melody on dsynth all playing at once, some of the bass's and the melody's notes are left out; lighter sounds for the parts leave out fewer. Nothing glitches: the notes that don't fit are left out.

The picks are kept over a restart, but not in your saves.

## Good to know

- You can choose maestro on a synth sound or a drum sound. On a drum sound the parts on **CURRENT** play that drum's keys: each note is moved by octaves onto its 24 keys, as for a part sent to a drum sound in the settings, so a chord strikes several drum keys at once. Parts sent to a synth sound in the settings play there as usual.
- Without the pack, **MAESTRO** leaves the list. It changes nothing in the firmware. Your saves stay on the disk.
- It needs open-field 0.14 or later. From 0.19 melody mode redraws only what moved and runs at full frame rate; on 0.14 to 0.18 the page is slower but the same. The start screen shows the release: 1.7.3 - open-field 0.19.
- A sound for each part needs open-field 0.40 or later. On an older release the rows offer **CURRENT** only, and every part plays on the sound you're on, as in version 11.
