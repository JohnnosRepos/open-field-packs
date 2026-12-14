# maestro

A chord sequencer for synth and drum sounds. One key plays a whole chord, in the key you pick. The left half of the keyboard holds twelve chords from a library of chord sets; the right half suggests where to go next, or plays a melody over the chord. The screen shows what each key plays.

## Turn it on

`shift` + `sequencer`

1. On a synth or drum sound, hold `shift` and press the `sequencer` key: the unit's list of sequencers.
2. Pick **MAESTRO**.
3. Press the `sequencer` key once: maestro's page comes up. Press it again for plain notes.

> After every start the sequencer is off and the keys play plain notes, until you press the `sequencer` key.

## The page

- The top row, in the knob colours: the key (**C MAJ**), the set, **HUMANIZE**, and **FIELD** or **MELODY** in the red pill at the right (in melody mode the pill names the layout, below). **+BASS**, **BASS** or **ARP** shows in red under it.
- Left: wind chimes, one per key, a tube per note. Blue for a chord of the key, ochre for one from outside it. The chord you played last is lit.
- Middle: the maestro on his podium, and a board naming the chord that sounds.
- Under the board, small grey lines name the parts that play on a sound of their own (below), as **CHORDS 2** or **BASS D3** for drum 3. A part on the sound you're on shows no line.
- Right, in **FIELD**: twelve kites, one suggestion per key. The colour is the mood, dark indigo to bright yellow; the height is how far the move goes. White keys stay in the key, black keys step outside it. Where two neighbouring suggestions are just as far from the chord, the one that moves the voices less comes first.

![Maestro's page in FIELD: the chimes with G lit, the board naming G, twelve kites on the right](manual/field.png)

Keys and chords are spelled the way chord charts spell them, with flats where music uses them: Bb major rather than A# major.

## Melody mode

tap `orange`

A quick press of `orange` switches **FIELD** and **MELODY**. In **MELODY** the kites make way for the choir of dolls. The front row sings the chord's own notes from its root up, the back row the key's other notes.

A right key plays its note over your chord. The arrows are the unit's octave, as always, and move the melody only.

![MELODY: the chimes and the G board, the choir of dolls on the right with their notes](manual/melody.png)

### Layouts

`shift` + press `grey`

The white keys always sing the chord's own notes. The black keys follow the layout, and `shift` + a press of `grey` steps to the next one. The pill shows its name, and the dolls their notes.

| Layout | The black keys | Over C in C major |
| --- | --- | --- |
| **MELODY** | the key's notes the chord doesn't have | D F A B D |
| **EXTEND** | the same, without any note a half step above a chord note | D A B D A |
| **BLUES** | flat 3rd, 4th, flat 5th and flat 7th over the root, less the chord's own | Eb F Gb Bb Eb |
| **APPROACH** | a half step under the white key to their right, to slide into it; where that's a chord note, a half step above the white key to their left | D# F# B F# B |
| **HYBRID** | a mix: EXTEND on the first and fourth, BLUES on the second and fifth, APPROACH on the third | D F B D Eb |

Where a layout would leave fewer than two different notes across the black keys, they play MELODY's notes instead. The layout is kept over a restart, but not in your saves.

## The keys

| Press | What it does |
| --- | --- |
| a left key | Plays its chord. The kites and dolls follow the one you played last. A bare hook is an empty key. |
| a right key, in **FIELD** | Plays its suggestion while you hold it. Nothing else moves. |
| hold a right key, tap a left key | The suggestion goes onto that key. The tapped key doesn't sound; its plate takes the new name. With **GREY CONFIRM** on (below), a key that already holds a chord blinks and waits for a press of `grey`. |
| hold a left key, press `blue` | Clears that key: a bare hook. |
| hold `shift` and a left key, press a right key | That chord takes the right key's note as its root and keeps its kind: Cm7 and an F make Fm7. Here the right half is a plain keyboard, F to E, and doesn't sound. An empty key gets a major chord on that note. |
| `shift` + left or right arrow | The chords' octave, -3 to +3, for everything the left keys play and the kites. It shows after the key, as **MAJ +1**. |
| hold a left key, `shift` + left or right arrow | That chord alone moves an octave, -3 to +3, on top of the chords' octave. The board shows it after the name, as **C +1** or **MIN7 +1**. |

## The knobs

- `blue` key; press: last chord back
- `ochre` set; press: browser; hold: save
- `grey` humanize; press: strike again
- `orange` play mode; press: FIELD or MELODY

The key is any of the 24 major and minor keys, in one row. A press of `blue` puts the last chord back as the set has it. `ochre` turns through the library's sets, then your saves; `shift` + press brings the set's twelve chords back as loaded. **HUMANIZE** goes 0 to 100: each strike's timing and loudness loosen, more as it rises. The play mode is chord, chord + bass, bass or arp.

`shift` + press `orange` mutes the left chords (the chimes go dim): they still steer the kites and dolls, which always sound. Record the chords to tape, mute them, play a melody over them.

Under `shift`, three knobs reshape the chord you played last, and its key keeps the change as you turn: `blue` octave and inversion, seven steps (**0 ROOT**, **-1 INV1**, ...), then twelve voicings (below); `ochre` maj, min, dim, aug, sus2, sus4; `grey` triad, 6th, 7th, maj7, 9th, 11th, 13th, add9. The 11th and 13th play five notes and leave out the plain fifth, so they don't turn to mud; a second inversion puts it back in the bass. 11sus2 and 11sus4 keep the fifth; 13sus2 and 13sus4 leave it out too and play the 11th instead.

Past the seven steps, `shift` + `blue` goes on into twelve voicings: open, drop 2, drop 3 and spread, each from the root or the first or second inversion. The top row names them **OPEN**, **D2**, **D3** or **SPR**, with **R**, **I1** or **I2** after: **D2 I1** is drop 2 from the first inversion. Open lifts every other note, from the second up, an octave; drop 2 and drop 3 take the second or third note from the top down an octave; spread lifts the upper half an octave.

`shift` + `orange` sets **HOLD** (right) or **FREE** (left). With **HOLD** the last chord rings after you let go, until the next left key.

## Chord, bass and arp

hold `orange`

Hold `orange` down and the top row shows the play mode's settings. Turn any knob, `orange` too, to set them; hold `shift` as well for more.

- **chord**: `blue` the strum, 0 to 250 ms. `ochre` the order: low-high, high-low, alternate, outside-in, inside-out, random. **HUMANIZE** plays here.
- **bass**: each chord you hold plays a bass line instead. `blue` the pattern: hold, pulse, root-fifth, octave, walk, 1-5-8-5, arpeggio, tresillo, offbeat. `ochre` the rate: 1/4, 1/8, 1/8t, 1/16, 1/16t, 1/32. `grey` the swing, 0 to 100. `orange` the length, 10 to 100. With `shift`: `blue` the octave, -2 to 5; `ochre` the note it's built on: chord (the lowest note the chord voices, so under drop 2 or drop 3 the note that went down), root, 3rd, 5th or 7th. A fresh install starts on hold.
- **chord + bass** (**+BASS** on the page): each chord sounds, and its bass line plays under it. The knobs set the bass as in bass mode. With `shift`: `blue` the bass's octave, `ochre` its note, `grey` the chord's strum, `orange` its order. They're the same settings as in the chord and bass modes: change one here and it's changed there too.
- **arp**: the newest chord you hold plays one arpeggio. `blue` the pattern: up, down, up-down, converge, diverge, thumb, pinky, up in 3rds, random, shuffle, walk. `ochre` the rate, `grey` the swing, `orange` the gate, 5 to 100. With `shift`: `blue` the notes (chord, +9, power, shell, penta), `ochre` the octave (-2 to 2), `grey` the span (1 to 3 octaves), `orange` carry or restart at a new chord.

Bass and arp start on the press and follow the unit's tempo.

## Your progressions

hold `ochre`

Hold `ochre` until a line fills under the set's name. The save goes to the first free of 64 slots as "my" and its number; the set's place shows **SAVED!** and the number, or **NOT SAVED** when all are taken.

- A save keeps the twelve chords with their own octaves and voicings, the key, **HUMANIZE**, **HOLD** and the play mode. The play modes' settings, the chords' octave and the layout stay as you have them.
- Everything you set is kept over a restart. A voicing goes into **voicings.bin** beside **current.bin** in the **maestro-state** folder.
- Going back to version 19: a drum sound left on maestro goes back to endless. Your saves and the state are as 19 wrote them.
- Going back to version 18: if the bass's or the arp's rate is at 1/16t or 1/32, it starts afresh on C major and the first set. Saves keep no rate and are not touched.
- Going back to version 17: it reads the state, a chord on a voicing taking the nearest of the seven steps. It skips a save that holds a voicing and leaves the file alone.
- Going back to version 10: it skips a save that holds anything new to version 11 (an 11th or 13th, a chord's own octave, chord + bass) and leaves the file alone. If your current state holds any of them, a layout, or a cleared key as the last one you played, it starts afresh on C major and the first set. A few library sets now hold an 11th or a 13th, so a state on one of those starts afresh too.

> Saves are files, **01.json** to **64.json**, in the **maestro** folder in disk mode. Copy them to your computer or swap them with friends. Delete one there to free its slot.

## The set browser

tap `ochre`

- `blue` families and moods; press: tick
- `ochre` sets; press: load and close
- `grey` press: close
- `orange` press: close

A quick press of `ochre` opens it over the page. The keys keep playing.

- Left: **MINE**, the eight families and sixteen moods. A ticked one shows a small red square.
- Right: the sets that match, your saves first. A red dot marks the loaded one.
- Ticked families and **MINE** add up. Ticked moods narrow it down, and only the library's sets have moods. Nothing ticked lists everything.

![The set browser: MINE and the families on the left, POP 1 to POP 9 on the right, the red dot on POP 1](manual/browser.png)

## A setting: GREY CONFIRM

`shift` + `COM`, then `T1`

Off at first. In the unit's settings, go down to **PACKS**, turn `ochre` to **MAESTRO** and press it; `orange` turns it on or off, `T1` goes back.

With it on, a suggestion stored onto a key that already holds a chord doesn't go on right away. The key blinks: press `grey` while you still hold the suggestion to store it, or let go to leave the key as it was. An empty key takes the suggestion at once, as before.

## A setting: LIGHT VISUALS

`shift` + `COM`, then `T1`

Off at first. It's the row under **GREY CONFIRM**, in the same place: `ochre` moves down to it, `orange` turns it on or off, `T1` goes back. It switches without a restart.

On, the page takes a simpler look a contributor made, in place of the animated scene. It takes a small part of the processor time the scene does.

- The chords are round tiles, coloured by the kind of chord, with short names: **M** minor, **J7** maj7, **D** dim, **HD7** half-diminished, **+** aug, **S2** and **S4** sus, **A9** add9. The left tiles dim while the chords are muted.
- The top row is smaller: the set's name with its number joined, as "my07", in smaller letters when it's long, and **HUMANIZE** without its two quavers.
- Hold `orange` in chord play: the strum, as **STRUM 40**, and the order take the place of the key and the set's name.

Off, the page is the scene described above.

## A sound for each part

`shift` + `COM`, then `T1`

The melody, the chords and the bass can each play on a sound of their own, beside the sound you're on. In the unit's settings, go down to **PACKS**, turn `ochre` to **MAESTRO** and press it. Three rows follow **LIGHT VISUALS**: **MELODY**, **CHORDS** and **BASS**. `ochre` moves down the rows, `orange` changes the sound, `T1` goes back.

- **CURRENT**, the start: the part plays on the sound you're on, as before.
- **SYNTH 1** to **SYNTH 8**, **DRUM 1** to **DRUM 8**: the part plays on that sound, whichever sound you're on. On a drum sound each note is moved by octaves onto its 24 keys.

**MELODY** is what the right keys play in melody mode. **CHORDS** is the left keys' chords, the arp, and the suggestions the right keys play in **FIELD**. **BASS** is the bass line, in bass mode and under the chord in chord + bass.

> open-field 0.42 or later plays up to four other sounds at once beside the one you're on, so each of the three parts can have a sound of its own. Under 0.40 and 0.41 it plays two: with all three parts on three other sounds, one part's notes are left out.

Some engines work the unit much harder than others, and a heavy sound leaves room for fewer notes. With the chords on the sampler, the bass on phase and the melody on dsynth all playing at once, some of the bass's and the melody's notes are left out; lighter sounds for the parts leave out fewer. Nothing glitches: the notes that don't fit are left out.

The picks are kept over a restart, but not in your saves.

## Good to know

- You can choose maestro on a synth sound or a drum sound. On a drum sound the parts on **CURRENT** play that drum's keys: each note is moved by octaves onto its 24 keys, as for a part sent to a drum sound in the settings, so a chord strikes several drum keys at once. Parts sent to a synth sound in the settings play there as usual.
- Without the pack, **MAESTRO** leaves the list. It changes nothing in the firmware. Your saves stay on the disk.
- It needs open-field 0.14 or later. From 0.19 melody mode redraws only what moved and runs at full frame rate; on 0.14 to 0.18 the page is slower but the same. The start screen shows the release: 1.7.3 - open-field 0.19.
- A sound for each part needs open-field 0.40 or later. On an older release the rows offer **CURRENT** only, and every part plays on the sound you're on, as in version 11.
