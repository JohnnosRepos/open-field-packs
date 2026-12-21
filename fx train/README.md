# fx train

Up to four effects in a row on every synth and drum sound, and on the master. It's one more effect in the sound's own list, and in the master's, called **train**. The train has four wagons, one for each knob colour. Each wagon carries an effect, and the coupled ones play in order after the engine.

## Turning it on

- **Shift + T3** opens the sound's list of effects, as always. **train** is in it by name, among the unit's own effects and the ones other packs add (on my unit, just under terminal). Pick it.
- The effect the sound had goes onto the wagon under the lamp: the blue one, unless you've moved the lamp with a tap.
- **T3** now shows the train: the four wagons. From any other page of the sound, T3 brings you back to it.
- On a sound that isn't on train, T3 is the stock effect page. Nothing changes there.
- Pick any other effect in the list and the sound goes back to one effect, and stays that way after a restart. Its wagons are kept: pick train again and they come back as you left them, with the effect you'd just picked on the wagon under the lamp.

It works the same on drum sounds.

And on amp sounds: a synth sound of the unit's amp engine, the live input played as a sound. Pick **train** in its list the same way, and the wagons play after the amp, in their order, on what comes in at the input: spring, then beignet, after your guitar. The amp's own page and knobs are the unit's, as always. An amp sound's train is held to the same room as any sound's.

## On the master

- On the mixer, **T3** shows the master effect's page, as always. **Shift + T3** opens the master's list of effects, and **train** is in it. Pick it.
- The master's own effect goes onto the wagon under the lamp, and the train shows, with **master** at the top. The other wagons are empty.
- Turn the **tan** knob to put a second effect on, for example beignet: the master now plays its own effect, then beignet. To play beignet first, move its wagon with **shift + turn**.
- From any page of the mixer, **T3** brings you back to the train. **Tap** the wagon under the lamp, or press T3 on the train, for the master effect's own page; T3 there brings you back.
- **Tap** a wagon carrying another pack's effect for that pack's own page for it, as on a sound; T3 there brings you back to the train. That needs open-field 0.27 or later. On 0.26 the tap does nothing and the train stays on the screen.
- The keys and knobs on the train are a sound's (below). T1, T2 and T4 go to the mixer's other pages.
- Pick any other effect in the master's list and the master goes back to one effect. Its wagons are kept: pick train again and they come back.

The master has one train for the whole unit, as it has one master effect. It's kept in fx train's own file, and the master's pick of train is kept by open-field.

Its wagons run in two parts, before the master effect and after it, so any order works. It plays at the same time as the train of the sound you're playing, and both draw on the same processor time (below).

## On the train

- **T3**: the effect page of the wagon under the lamp, with all its knobs. T3 there brings you back to the train.
- **Hold T3** (about half a second): your saved trains (below).
- **Hold T3 and turn any knob**: the train's auto gain (see version 24 below).
- **Shift + T3**: the list of effects, as on any sound.
- T1, T2 and T4 leave the page.

The knobs:

- **Turn**: choose the wagon's effect. The sound follows a moment after you stop turning. A name in grey is an effect there isn't room for (below).
- **Tap**: open that wagon's effect page, with all its knobs, and T3 brings you back. On one of the unit's own effects, the lamp moves to that wagon. On another pack's effect you get that pack's own page for it instead: its knobs set that wagon only, and the lamp stays put. On an empty wagon nothing happens.
- **Hold**: uncouple the wagon (it goes quiet and costs nothing) or couple it back.
- **Shift + turn**: move the wagon one step along the train.
- **Shift + tap**: random settings for that effect.
- **Shift + hold**: back to its starting settings.

## Which effects

All the unit's own effects except the vocoder (fazer only if you've unlocked it), plus every effect your other packs add (open-field 0.31 takes up to 128 of those in all, older releases 16), on any of the four wagons. The same effect can sit on two wagons, on a sound and on the master.

Each wagon counts what its effect really takes on your unit. fx train times each effect another pack adds while it plays and keeps the most it took, a level reached at least eight times within a second (so a lone spike doesn't count), plus an eighth to spare. Until an effect has played about five seconds with sound going into it, it counts what its pack says it needs, or more if it already took more. The measures are kept on the unit, so they last through a restart. The unit's own effects count fixed figures, measured on a unit at their heaviest.

With open-field 0.51 (base 77) or later, the train has no budget of its own. open-field measures how much processor time the whole unit has left with everything that plays (the sound, its effects and LFO, every pack, the tape), and fx train refuses an effect only when the unit doesn't have the time it would add. Older releases: see below.

When you turn onto an effect that won't fit, the knob stops on it anyway:

- its name shows in grey under the wagon, FULL and the red needle show on the engine, and a line under the rails says what it needs and what is free, as shares of the whole processor: for example "NEEDS 14%, 11% FREE". The need is what the new effect adds over the one the wagon has now. FREE is the same figure as FREE on the PERFS page in the unit's settings (shift + COM, T1, PERFS), and that page shows what takes the rest;
- the wagon keeps the effect it had, and keeps playing it;
- turn on to reach one that fits: it's picked as usual. Another that won't fit stops the knob again.

A tap on that knob only ends the stop: the wagon's own name comes back, and a second tap opens its page. A press of another knob, a turn of another knob, moving a wagon, the saved trains' list or leaving the page ends it too.

An uncoupled wagon costs nothing, so its knob never stops: choose any effect for it. The lamp's wagon is the exception: the unit's own effect switch can turn it on, so its knob still stops on an effect that won't fit. Coupling a wagon with a hold is held to the same room: if it won't fit, the wagon stays uncoupled and FULL shows for a second.

With open-field 0.51 or later, if an effect starts taking more while you play (a setting turned up, a busier part) and the unit runs out of time, open-field switches off whatever overloads it, with a red box of its own on any screen, and the PERFS page says what it switched off. fx train leaves that to open-field and doesn't switch wagons off itself. With 0.56 or later, when that's another pack's effect on a wagon, only that wagon goes off and shows uncoupled: hold its knob to couple it again, or press the red knob on PERFS where it says PRESS: BACK ON on the line of that effect's pack, while you're still on that sound.

Some packs' effects have extra settings beyond their four knobs (often on shift). If the pack is made to keep them per wagon, which open-field 0.26 made possible, each wagon keeps its own, in the sound (on the master, in fx train's own file) and in your saved trains. Otherwise they belong to the sound: two wagons with the same effect on one sound share them, and a saved train doesn't carry them.

If a wagon carries another pack's effect and you remove that pack, the wagon stays, silent and drawn empty, with its settings kept. Put the pack back and it plays again.

## Saved trains

**Hold T3** on the train for the list of saved trains.

On the list:

- **Blue**: scroll. Tap blue or press T3 to load.
- **Tap ochre**: rename. Blue moves along, ochre changes the letter, grey or T3 keeps it, red cancels.
- **Tap grey**: save the train you're on. A new save takes the first free slot, named "chain" and its number.
- **Hold red**: delete.

Saved trains are files, 64 slots, in the `fx` folder in disk mode. Copy them to your computer or swap them with friends.

## Your sounds

- Each sound keeps its own train, on every synth and drum slot.
- Save a sound that's on train and the train goes into the sound file with it, and comes back when you load that sound.
- Sounds you set up with an older fx train, with two or more wagons coupled, come back on train by themselves a moment after they load, everything as you saved it. A sound with one wagon loads as that plain effect.

## With lfo

- T4 from the train shows the sound's LFO page. With lfo 12 or later, that's the UFOs when the sound is on ufo, and T3 from the UFOs brings you back to the train. See lfo's manual.
- On the stock LFO page, the FX destination knob steps through the train's wagons only on a sound that's on train. On any other sound it's stock.

## Without the pack, or on an older open-field

A sound that was on train plays the effect that was under the lamp, as it was saved, and so does the master. Your saved trains stay on the disk.

fx train 34 needs open-field 0.26 (base 44) or later; a tap on a master's wagon carrying another pack's effect needs 0.27. Older releases leave it out (the start screen counts it as left out), and nothing of it runs. The install page puts on the newest release, and the start screen then shows its number, such as `1.7.3 - open-field 0.38`.

From 0.26 to 0.50, fx train 34 works exactly as 32: the train keeps a budget of its own (a bit smaller on the master), the percentages are shares of that budget, and fx train itself switches off a wagon that pushes the train past it, with a red box such as "CUBE OFF: TOO HEAVY". From 0.51 to 0.55, it works exactly as 33.

## Version 34

With open-field 0.56 (base 85) or later:

- When open-field switches off another pack's effect on a wagon because the unit ran out of time, only that wagon goes off, not the whole train. fx train uncouples it, as a hold of its knob would, and the other wagons play on.
- Hold its knob and it couples again: the effect gets another go at once. Or press the red knob on PERFS (shift + COM, T1, PERFS) where it says PRESS: BACK ON on the line of that effect's pack, and the wagon couples again by itself, as long as you're still on that sound with that effect on the wagon. No restart needed.
- On a sound, the wagon under the lamp goes off with the unit's own effect switch, and switching that back on couples it again. Wagons with the unit's own effects aren't touched.

On open-field 0.55 or older, 34 is 33 exactly.

I've run 34 in atticusmas's emulator, op1emu, then on my own OP-1 Field with open-field 0.56 and 60 packs. A heavy test effect of mine, never published, on the second wagon of a sound's train was switched off and showed uncoupled; a hold coupled it again, and after a second switch-off the red knob on PERFS did too. With two heavy wagons the train refused the second one first (NEEDS 55%, 7% FREE).

To go back, copy fx train 33 over it: [its file is at commit `37f966f`](https://raw.githubusercontent.com/LaP0573/open-field-packs/37f966fa149be9d2ad565749a68f719f1415d5f4/fx%20train.pack).

## Version 33

With open-field 0.51 (base 77) or later:

- fx train refuses an effect only when the whole unit has no time left for it, measured on the unit with everything that plays: the sound, its effects and LFO, every pack, the tape. Before, it held the train to a fixed budget of its own, whatever else the unit was doing.
- The line under the rails, such as "NEEDS 14%, 11% FREE", gives shares of the whole processor. The need is what the new effect adds over the one the wagon has now, and FREE is the figure the PERFS page shows as FREE (shift + COM, T1, PERFS), where you can see what takes the rest.
- fx train no longer switches wagons off by itself there. open-field watches the whole unit, switches off what overloads it with a red box of its own, and PERFS says what happened.

Each wagon still counts its effect at what it measured, as in 32. On open-field 0.50 or older, 33 is 32 exactly.

I've run 33 in atticusmas's emulator, op1emu, then on my own OP-1 Field with open-field 0.51 and 49 packs. On a sound's train with MOTHER and CHROMA, a third wagon was refused with NEEDS 14%, 11% FREE, and PERFS showed FREE 10% a few seconds later. A heavy test effect of mine, never published, was switched off by open-field, and PERFS named it.

To go back, copy fx train 32 over it: [its file is at commit `62b817d`](https://raw.githubusercontent.com/LaP0573/open-field-packs/62b817da6c10e38a71543a587ee6ca03c439efe4/fx%20train.pack). Version 32 reads 33's sounds and saved trains as its own.

## Version 32

From hooligan333's report (issue 26):

- The budget counts what each pack's effect really takes on your unit, measured while it plays, instead of the figure its pack declares. Many packs' effects declare the most open-field allows, 84,000 cycles a block, so two of them and the delay filled a sound's train. One that takes less now leaves the room it doesn't use; one that takes more now counts that too. Until an effect has played about five seconds with sound going in, it counts what it declares.
- If an effect climbs past the room while you play, fx train switches that wagon off rather than let the sound crackle, and a red box says so on any screen for about five seconds.
- A turn on an uncoupled wagon no longer stops at FULL: an uncoupled wagon costs nothing. Coupling it is still held to the budget. The lamp's wagon still stops, since the unit's own effect switch can turn it on.
- A tap while the knob stands on a grey name only ends the stop. Before, it opened the page of the effect the wagon still carried.

I've run 32 in atticusmas's emulator, op1emu, four times, then on my own OP-1 Field with open-field 0.46 and 38 other packs: all ran, none left out, no faults. For the test I used a test effect of mine, never published, that takes more processor time the further you turn it up, and that declares 84,000. Played for a few seconds, the unit measured it at 9,754 a block, so fx train counted it at 10,973 instead of 84,000. Turned up next to PUNCH on a sound's train, it was switched off when the train went past 200,000 (eight blocks in a second), with HEAVY OFF: TOO HEAVY in the red box while PUNCH played on; holding the knob to couple it again was refused. On the master's train next to PHONE it was switched off past 160,000 (four blocks in a second). In neither case did the base's own limit have to switch it off first.

To go back, copy fx train 31 over it: [its file is at commit `d826d6d`](https://raw.githubusercontent.com/LaP0573/open-field-packs/d826d6d82827a77e902d2a94e5bd6295b6d046de/fx%20train.pack). Version 31 reads 32's sounds and saved trains as its own and leaves the measures' file alone.

## Version 31

New: the unit's own effects that another pack hides from the unit's effect lists (open-field 0.40, base 60, or later) leave the wagons' picker too; a wagon's knob passes them by. A wagon that already carries a hidden effect keeps it, plays it, and its knob turns on from it. With no such pack, or on an older release, nothing changes. FAZER stays out while the unit keeps it locked, whatever another pack says.

Version 31 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.46 and a test pack that hid five of the unit's effects. On a synth sound and on the master, a wagon's knob walked past those five both ways, a wagon carrying DELAY or CWO kept it and turned on from it, and with the test pack taken off the order was 30's again. No faults in the log.

To go back, copy fx train 30 over it: [its file is at commit `aa4c26e`](https://raw.githubusercontent.com/LaP0573/open-field-packs/aa4c26eb96017a7131ed70299601434269ae92e7/fx%20train.pack). Version 30 reads 31's sounds and saved trains as its own.

## Version 30

New in 30: a setting for a lighter train page, and less work for the processor.

The setting is **LIGHT VISUALS**, off at first. In the unit's settings (shift + COM, then T1), go down to PACKS, turn the ochre knob to **FX TRAIN** and press it; the red knob turns it on or off, T1 goes back. It switches without a restart.

On, the train page takes a simpler look a contributor made: each wagon's sound as a moving line in its knob's colour, with its effect's name under it. Off, the page is as in 29.

The light page costs the processor less: about a quarter less time per frame than the full page, in my measure. And in either look fx train now does less every frame: it stops asking open-field for things it already has, and it checks the master's train only while the master is on **train**.

Version 30 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.46, the setting off and on.

To go back, copy fx train 29 over it: [its file is at commit `1d71d7c`](https://raw.githubusercontent.com/LaP0573/open-field-packs/1d71d7c18d386cbf6cbcdfc2edff68024bf155e4/fx%20train.pack).

## Version 29

Version 29 keeps the train steady beside a pack that plays notes on other sounds, such as maestro 13 with its chords and bass on sounds of their own (open-field 0.40 brought those). Before, the train's auto gain rose while those notes sounded. Nothing else changed, and on an older release it plays as 28 did.

It needs the same open-field releases as 28, and your sounds and saved trains stay as they are.

I've run 29 on a unit with open-field 0.41, beside maestro 13's chords and bass on two other sounds, and in atticusmas's emulator, op1emu: no faults.

To go back, copy fx train 28 over it: [its file is at commit `eb76f11`](https://raw.githubusercontent.com/LaP0573/open-field-packs/eb76f11e3192d9f0e1957b1ebb5fc2216b805ed7/fx%20train.pack). Version 28 reads 29's sounds and saved trains as its own.

## Version 28

Version 28 changes nothing you see or hear. It offers two names to other packs, `op1f_spring_base` and `op1f_mother_base`: the places the unit's spring and mother effects take their state from. A pack that runs those effects at places of its own can point one of them at a region of its own, only on the audio thread and around one call of that effect, and puts back the value it found right after the call. It declares both names weak, so that it loads without fx train. The whole contract is the comment beside their definitions in `build_r6c_chain.cpp`.

It needs the same open-field releases as 27, and your sounds and saved trains stay as they are.

I've run 28 in atticusmas's emulator, op1emu, on open-field 0.36 (base 54) with seven other packs: all eight ran, none left out, no faults. The two names were checked on the computer. It hasn't run on a real unit yet.

To go back, copy fx train 27 over it: [its file is at commit `645d2cf`](https://raw.githubusercontent.com/LaP0573/open-field-packs/645d2cf33a4396b3c048d31d8643178a18d0932a/fx%20train.pack). Version 27 reads 28's sounds and saved trains as its own.

## Version 27

New in 27: another pack's effect keeps playing on its settings when the lamp leaves its wagon.

Since 25, when the wagon under the lamp carried another pack's effect and a tap on a different wagon moved the lamp there, the effect left behind stopped using its own settings. It went on playing on settings that weren't its own (left over from an earlier effect on that knob, or all at zero), and a tap on it showed its page with them, until you turned a knob on that page or restarted the unit. Its own settings were kept all along, in the sound and in saved trains. In 27 it keeps playing on them, and its page shows them.

It needs the same open-field releases as 26, and your sounds and saved trains stay as they are.

Version 27 has run on a unit with 30 packs, on open-field 0.36. On a synth sound on train, crush on the second wagon under the lamp, then a tap on delay on the third wagon moved the lamp there, and a tap on crush opened its page at 8 bits, 11025, x1 and 100, its own settings. Similar steps with 26 in an emulator of the unit (crush on the first wagon under the lamp, delay on the third, a tap on delay, then on crush) showed crush at 2 bits, 44100, x1 and 0. With everything put back and a restart, the train was as before. No faults in the unit's log. Not tried on a unit yet: the master's train. I haven't played 27 by ear.

To go back, copy fx train 26 over it: [its file is at commit `26511f6`](https://raw.githubusercontent.com/LaP0573/open-field-packs/26511f6902c6395e4116fde2d5d26cd5db62e9c5/fx%20train.pack). Version 26 reads 27's sounds and saved trains as its own.

## Version 26

New in 26: a pack's effect shows its own picture on its wagon.

Up to 25 a wagon carrying another pack's effect was drawn as the unit's effect that one stands on: boost looked like punch, gate like nitro. An effect pack can now bring a picture of its own for the wagon (open-field's docs, level 8, "Custom wagon artwork"), and the train draws it instead. It rides with the wagon when you move it, sways a little on the line, and goes dim grey on the siding like the others. An effect whose pack brings no picture looks as it did, and so does every effect of the unit's own. The picture stays out from under the auto gain card, as it does under the card after a turn, and the lamp that marks the wagon T3 opens stays in front of it.

It needs the same open-field releases as 25, and your sounds and saved trains stay as they are. The picture is part of the effect's pack: with an older file of that pack, the wagon looks as it did in 25.

hasis ran the picture code on their own unit, and checked it in an emulator of the unit (OS 1.7.3, base.pack 51, with the wagons pack, whose boost, freeze, gate, juneaux, rotary and tape bring pictures): each of the six drawn on a wagon, a wagon moved with shift + turn and uncoupled, the card after a turn over the last wagon, the saved trains' list over the page and gone again, gate's own page from a tap and T3 back. Beignet, which brings no picture, and the unit's own effects looked as before. Not tried: the master's train, a drum sound, the base's own page that asks to confirm something lying over the train, and anything by ear.

Version 26 has run on a unit with 31 packs, on open-field 0.36, with the wagons pack put on for the test. On a synth sound on train, boost showed its own picture on its wagon, and with the lamp on that wagon (a tap moved it there while the wagon carried delay, before I turned it to boost), the lamp stayed in front of the picture. The card after a turn, the auto gain card and the saved trains' list came up with nothing drawn over them, and after a restart the train was as I'd left it. No faults in the unit's log. Not tried on a unit yet: a drum sound and the master's train. I haven't played 26 by ear.

To go back, copy fx train 25 over it: [its file is at commit `a07e7c0`](https://raw.githubusercontent.com/LaP0573/open-field-packs/a07e7c09dc8d69d03858c75ba84fbd75a208d018/fx%20train.pack). Version 25 reads 26's sounds and saved trains as its own.

## Version 25

New in 25: other packs' effects on the wagon under the lamp too.

Up to 24 that wagon skipped them, so an effect like footage or crush could only go on the other three. Now all four wagons offer them, on a sound and on the master.

- Turn the wagon under the lamp onto another pack's effect and the sound stays on train.
- Tap its knob, or press T3 on the train, for that pack's own page. T3 there brings you back.
- It stays there over a restart, and in a sound or a saved train you load.
- On the master, while another pack's effect is under the lamp, the mixer saves the master's own effect switched off. So without fx train the master plays with no effect there.

And one fix, there since 17: turn the wagon under the lamp to NONE and back onto the effect it had, and it could come back uncoupled, silent until you held its knob. Now it comes back as it was.

It needs the same open-field releases as 24, and your sounds and saved trains stay as they are.

Version 25 has run on a unit with 29 packs, on open-field 0.35 plus a fix to the base that isn't released yet: it takes away a short flash of the unit's own effect page when the wagon under the lamp changes effect. On a synth sound on train, shiibe's footage on the wagon under the lamp played, T3 opened its page and brought me back, and it was still there after a restart. Turned to NONE and back, the wagon came back coupled. No faults in the unit's log. Not tried on a unit yet: a drum sound, and another pack's effect under the master's lamp. I haven't played 25 by ear.

To go back, copy fx train 24 over it: [its file is at commit `33f4e77`](https://github.com/LaP0573/open-field-packs/raw/33f4e773f3a0ec25d65bc9cdbba229c512949863/fx%20train.pack). Version 24 reads 25's sounds and saved trains, with one difference: a sound with another pack's effect under the lamp plays that effect alone, as if you'd picked it in the sound's list, and its other wagons are kept but silent until it's back on train. On the master, 24 puts one of the unit's own effects under the lamp in its place: uncoupled if the mixer had saved, otherwise playing on the other pack's settings. Check that wagon after you go back.

## Version 24

New in 24: an auto gain on each train.

Some effects come out a lot louder or quieter than the sound that goes into them, and you end up fixing it on the mixer. 24 can do that for you. Hold **T3** on the train page and turn any knob: the card shows AUTO GAIN and the amount while you turn, 5 % a click, from 0 to 100 %. If your saved trains come up while you're still holding T3, keep turning: it's still the auto gain.

- At 100 % the train comes out as loud as the sound going in. In between, it goes that part of the way.
- At 0 % it's off, and that's where every train starts. With it at 0 the pack plays and saves exactly as 23 does.
- Each train has its own amount: every sound's, and the master's too.
- It only moves while sound is going into the train. When you stop, echo tails and silence leave it where it is, so a delay still fades out the way it should.
- When the train gets louder it comes down within about a fifth of a second. When it gets quieter it comes back up more slowly, over a few seconds, so it doesn't pump with every note. It never goes more than 24 dB down or 12 dB up.
- The amount is saved with the train, so it's back after a restart, in a sound when you save it, and in your saved trains.
- A sound file only has so much room for what the packs keep in it. If a sound has none left (say, a train of effects that keep a lot of their own settings), that sound's amount isn't kept, neither in the sound file nor over a restart, and the unit's log says so.

It needs the same open-field releases as 23, and your sounds and saved trains stay as they are.

I've run 24 in atticusmas's emulator, op1emu, on open-field 0.33 (base 51). It hasn't run on a real unit yet. The card showed AUTO GAIN and the amount while I turned. A synth sound with DELAY on its train and the auto gain at 75 % went in at -17.6 dB and came out at -17.5 dB. The amount was back after a restart. No faults in the log.

To go back, copy fx train 23 over it: [its file is at commit `4640408`](https://github.com/LaP0573/open-field-packs/raw/46404082fa3d945d690e61604cf140e659e88c9d/fx%20train.pack). Version 23 reads 24's sounds and saved trains and only leaves out the amounts.

## Version 23

New in 23, from hooligan333's pull request [27](https://github.com/LaP0573/open-field-packs/pull/27):

- **A quick tap right after a turn opens the page.** Turn a wagon's knob onto another pack's effect and tap that knob straight away, and up to 22 nothing happened: the tap came before the new effect had settled on the wagon, so it was dropped and you had to tap again. Now the tap waits for the effect to settle, a second or two at most, then opens its page. Leave the train page or open your saved trains in that moment and nothing opens. A tap on a wagon you haven't just turned works as before.

It needs the same open-field releases as 22, and your sounds and saved trains stay as they are.

Version 23 has run on a unit, on open-field 0.32 with 19 packs. On a synth sound with the train on, a wagon turned from TERMINAL onto VEFFBOD (another pack's effect) and tapped 32 ms after the turn: the effect settled on the wagon about 160 ms after the tap, and its own page opened then. The same turn and tap with T1 pressed straight after: nothing opened, and the effect still settled on the wagon. A tap on a wagon at rest opened its page at once. On a sound with no room left for VEFFBOD, the turn left the wagon where it was and the tap opened the unit's own page of that wagon's effect, as before. No faults in the unit's log. I haven't played 23 by ear.

To go back, copy fx train 22 over it: [its file is at commit `a23a35c`](https://github.com/LaP0573/open-field-packs/raw/a23a35c6d3bbc70170ae099fdc12208c2e35d02f/fx%20train.pack). Version 22 reads 23's sounds and saved trains as its own.

## Version 22

New in 22, from atticusmas's pull requests [18](https://github.com/LaP0573/open-field-packs/pull/18), [19](https://github.com/LaP0573/open-field-packs/pull/19) and [20](https://github.com/LaP0573/open-field-packs/pull/20):

- **NONE on every empty wagon.** Up to 21 only the last empty wagon was named: the page's picture held one NONE label, which went to each empty wagon in turn and stayed on the last. The picture now holds four, one for each wagon.
- **Saved as text.** fx train keeps every sound's train in one file, `user/op1f.json`, and saves it about half a second after each change: a turn on the train, a sound loaded, another effect picked. Up to 21 our code built the file as the unit's JSON values at every save, and the unit's writer wrote it. 22 writes the file itself, as text, and doesn't write it at all when the new text has the same length and 32-bit sum as what the file holds. If writing it that way ever fails, it saves the way 21 did. On my unit the longest save as text took about 13 ms.
- **A faster start.** At the start the train's page looks up the parts of its picture it moves, shows and hides, 532 of them. Up to 21 it asked the unit for each one by name, one after the other. 22 finds them all in one walk through the picture. Before it trusts the result it asks the unit for two of the parts the old way, and if either answer differs it finds them all the old way, as before. The page looks and works as before, and it's up about 0.7 s sooner at every start.

It needs the same open-field releases as 21, and your sounds and saved trains stay as they are.

Version 22 has run on a unit, on open-field 0.31 with 14 packs. Two empty wagons showed NONE together. The trains file 21 had written was read and saved again, and one wagon went from NONE through CWO, CRUSH, SPRING and VEFFBOD (another pack's effect, its own page opened for the wagon) and back to NONE, a save each time: in a check build that also had the unit's own writer write the file beside each of those six saves, the two matched byte for byte every time, and the same build asked the unit for every part beside the walk: no answer differed. With the release file, five saves: four written as text, one held back because its length and sum matched the file's, none the old way, none failed. From the packs' start to the train page took 4.59 s, against 5.32 s with 21 the same afternoon. No faults in the unit's log. I haven't played 22 by ear.

To go back, copy fx train 21 over it: [its file is at commit `94d9c39`](https://github.com/LaP0573/open-field-packs/raw/94d9c39a0544be98f16ae040d99ab0764744a41e/fx%20train.pack). Version 21 reads 22's sounds and saved trains as its own.

## Version 21

New in 21: a wagon offers every effect your packs add. Before, a wagon offered only the first 17 or 18 effects of packs, counted in the order of the pack files' names. That only showed on open-field 0.31, the first release that takes more than 16: with many effect packs, the effects of packs whose files come late in the alphabet never came up on a wagon, though a saved train or sound that already had one still played it. With 0.31 your packs can add up to 128 effects in all, and a wagon offers every one.

It needs the same open-field releases as 20, and your sounds and saved trains stay as they are.

Version 21 has run on a unit, on open-field 0.31 with test packs that bring the packs' effects to 128: one wagon turned from crush one effect at a time up to the 128th, which played, and the knob stopped there at the end of the list. No faults in the unit's log. I haven't played 21 by ear.

To go back, copy fx train 20 over it: [its file is at commit `0a20031`](https://github.com/LaP0573/open-field-packs/raw/0a20031314fb11b5172cd1a1e68b902ddc085f11/fx%20train.pack). Version 20 reads 21's sounds and saved trains as its own.

## Version 20

New in 20. Most of it is atticusmas's, from [pull request 15](https://github.com/LaP0573/open-field-packs/pull/15), each piece with the label of its commit there:

- **[E] A lighter picture.** The train page's picture still carried the UFO page of fx train 17, which this page no longer shows (lfo 12 shows its own UFOs, from its own picture). Version 20 leaves those parts out: the unit puts the picture together faster at the start and keeps about half a megabyte less of its own memory for it, for the whole session. The page looks and works as before.
- **[D] Names whole, and the train page kept under fast turns.** On a wagon a name of another pack's effect may now be as wide as the wagon's place on the rails, where 19 cut beignet short. On the card after a turn, a name the card's letters can't hold is written in smaller ones, as the unit's own card writes terminal; a name too long for both shows no card, and the wagon's label names it. While the card is up it hides the last wagon's label whole. The number on the save screen shows both its digits. And the train's page no longer goes away under fast turns: turning several knobs fast could leave the sound's own effect page on the screen in place of the train, for good, with T3 there switching the effect off; version 20 notices it within a few frames and brings the train back, and T3 in that state brings it back too.
- **[B] The budget shown.** A turn onto an effect that won't fit stops on it, in grey, with FULL and what it needs, instead of skipping it. Versions 17 to 19 went past such an effect to the next one that fits, so effects seemed to be missing from the list.
- **[C] Amp sounds.** The whole train plays on an amp sound. Up to 19 only the wagon under the lamp played there: the unit plays an amp sound's effect on a path of its own, which fx train didn't reach. Version 20 takes three more places of the firmware, on that path (21 in all).
- **[F] No room, drawn silent.** A wagon is drawn silent when open-field won't run its pack's effect, where 19 drew it as if it played. That happens when open-field's blocks of memory for the packs' effects are used up for the session (open-field issue #80: browsing the list of effects over many packs' effects takes them): the wagon then plays nothing until a restart, and now it looks it.
- **[A] The master.** The train on the master (above, "On the master"). Saved trains are shared: a train saved on the master loads onto a sound, and the other way round. A save on the master shows the clock and "saved!" without the synth's or the drum's box. The wagons of the synth and the drum now share four of the eight places a pack has for other packs' effects (only the sound you play runs its train), and the master has the other four. A pack's effect on a master's wagon keeps its own settings too, as on a sound.

On top of those, two of mine:

- A tap on a master's wagon carrying another pack's effect opens that pack's own page for it, as on a sound. It needs open-field 0.27; on 0.26 the tap does nothing. Everything else of 20 runs on 0.26.
- A pack effect's own settings on a wagon, changed just as you switched to another sound, could be lost (19 lost them too). 20 keeps them.

Version 20 has run on a unit, on open-field 0.27 beside eleven other packs. On a synth sound: crush on a wagon, its own page from a tap, its value moved there, and T3 back. On the master: train picked in the master's list, the master's delay under the lamp, crush on another wagon, and a tap on it bringing up crush's own page, whether the train was opened from the list, from the master effect's page or from the mixer's first page; its value moved, T3 back, and the master's train still there after a restart. The budget's stop on the master, in grey with what it needs. The master's train filled to its budget, every wagon after the master effect, playing without open-field switching it off. The unit kept about half a megabyte more memory free after the start. No faults in the unit's log. I haven't played 20 by ear.

Not tried on a unit yet: an amp sound, a wagon drawn silent when open-field runs out of room for packs' effects, the train page brought back under fast turns, a saved train moved between a sound and the master, and MIDI changing the master's effect under its train.

atticusmas tried his six pieces in his emulator, each alone on top of version 18 and then all six together, with every step his pull request lists, seeded random runs and half-hour soaks: no faults.

To go back, copy fx train 19 over it: [its file is at commit `b892da3`](https://github.com/LaP0573/open-field-packs/raw/b892da35266147d81f9b728ee144fa94307c772c/fx%20train.pack). Version 19 reads 20's sounds and saved trains as its own. The master goes back to its own effect, and 19's next save forgets the master's train.

## Version 19

New in 19: a tap on a wagon carrying another pack's effect opens that effect's own page (galfaroth noticed it did nothing in 18), and a wagon can keep its own extra settings for a pack's effect.

Version 19 has run on a unit, on open-field 0.26 and the test build of it just before: crush on a wagon, a tap opening crush's own page with that wagon's values, a turn moving the wagon's value, and T3 back to the train; galfaroth's veffbode 13 from the listing on a wagon, with its animated page, its knobs and its shift settings; and a test effect made to keep a setting per wagon, which kept it across a restart. No faults in the unit's log. I haven't played 19 by ear.

Not tried on a unit yet: a saved sound or a saved train bringing back a wagon's own settings; two wagons with the same pack's effect on one sound; a sound saved and loaded again, on train and off it; loading a saved train from the list; moving a wagon (shift + turn); holding a knob to couple or uncouple it, shift + hold and shift + tap; renaming and deleting on the list of saved trains; MIDI changing the effect of a sound that's on train; the LFO page's FX destination on a sound that's on train; and turning onto an effect that won't fit (the budget skip, new in version 17).

To go back, copy fx train 18 over it: [its file is at commit `270e04f`](https://github.com/LaP0573/open-field-packs/raw/270e04fd6d401bb93b3cb780f189f1cfea592fb4/fx%20train.pack). Version 18 reads 19's sounds and saved trains as its own and leaves out the settings 19 keeps for a pack's effect on a wagon. A tap on such a wagon then opens nothing again.

One known case, rare but real. On the wagon under the lamp:

1. Turn it to none and press another sound's key within about 0.15 s, before the turn has taken.
2. Later, turn the same wagon to an effect and again press another sound's key that quickly.

The train can then play a different effect than it shows, and go over its budget. To fix it, turn that wagon to an effect that fits, or hold it to uncouple it.
