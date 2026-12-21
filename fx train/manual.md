# fx train

Up to four effects in a row on every synth and drum sound, and on the master. It's one more effect in the sound's own list, and in the master's, called **train**. The train has four wagons, one for each knob colour. Each wagon carries an effect, and the coupled ones play in order after the engine.

## Turn it on

`shift` + `T3`

1. Hold `shift` and press `T3`: the sound's list of effects, as always.
2. Pick **train**. It's in the list by name, among the unit's own effects and the ones other packs add (on my unit, just under terminal).
3. Press `T3`: the train, four wagons behind the engine.

The effect the sound had goes onto the wagon under the lamp: the blue one, unless you've moved the lamp with a tap. From any other page of the sound, `T3` brings you back to the train.

![The sound's list of effects, with train under terminal](manual/list.png)

> Pick any other effect in the list and the sound goes back to one effect, and stays that way after a restart. Its wagons are kept: pick train again and they come back as you left them, with the effect you'd just picked on the wagon under the lamp.

## The train page

`T3`

- `blue` the first wagon
- `ochre` the second
- `grey` the third
- `orange` the fourth

Each knob is one wagon. Turn it to choose the wagon's effect; the sound follows a moment after you stop turning.

![The train: MOTHER, DELAY, PUNCH and FAZER on four wagons, the lamp on the blue one](manual/train.png)

| Key | What it does |
| --- | --- |
| `T3` | The effect page of the wagon under the lamp, with all its knobs. `T3` there brings you back. |
| hold `T3` | Your saved trains, after about half a second. |
| `shift` + `T3` | The list of effects, as on any sound. |
| `T1`, `T2`, `T4` | Leave the page. |

## What a knob does

| On a knob | What it does |
| --- | --- |
| turn | Chooses the wagon's effect. A name in grey is one there isn't room for. |
| tap | Opens that wagon's effect page, and `T3` brings you back. On one of the unit's own effects the lamp moves to that wagon. Nothing happens on an empty wagon. |
| hold | Uncouples the wagon (it goes quiet and costs nothing) or couples it back. |
| `shift` + turn | Moves the wagon one step along the train. |
| `shift` + tap | Random settings for that effect. |
| `shift` + hold | Back to its starting settings. |

A tap right after a turn waits for the new effect to settle on the wagon, a second or two at most, then opens its page.

## Which effects

All the unit's own effects except the vocoder (fazer only if you've unlocked it) and those another pack hides from the unit's lists, plus every effect your other packs add, on any of the four wagons. The same effect can sit on two wagons.

- Tap a wagon carrying another pack's effect for that pack's own page for it. Its knobs set that wagon only, and the lamp stays put. `T3` brings you back.
- A pack's effect can bring its own picture for its wagon.
- Remove a pack and its wagons stay, silent and drawn empty, with their settings kept. Put the pack back and they play again.

Each wagon counts what its effect really takes on your unit, measured while it plays, plus an eighth to spare; an effect that hasn't played about five seconds yet counts what its pack declares. The measures last through a restart.

With open-field 0.51 or later, fx train refuses an effect only when the whole unit has no time left for it: open-field measures that on the unit, with the sound, its effects and LFO, every pack and the tape all counted. On 0.26 to 0.50 it works as fx train 32 did: a budget of the train's own, a bit smaller on the master, and a wagon that pushes the train past it switched off with a red box such as **CUBE OFF: TOO HEAVY**.

Turn onto an effect that won't fit and the knob stops on it anyway: its name shows in grey, **FULL** and the red needle show on the engine, and a line under the rails says what it needs and what is free, as shares of the whole processor, for example "NEEDS 14%, 11% FREE". The need is what the new effect adds over the one the wagon has now; FREE is the figure the **PERFS** page shows as FREE (`shift` + `COM`, `T1`, PERFS), where you can see what takes the rest. The wagon keeps playing the effect it had. Turn on to reach one that fits. A tap on that knob only ends the stop; a second tap opens the page.

> An uncoupled wagon costs nothing, so its knob never stops (the lamp's wagon still does: the unit's own effect switch can turn it on). Coupling a wagon with a hold is held to the same room: if it won't fit, the wagon stays uncoupled and **FULL** shows for a second.

> With open-field 0.51 or later, if an effect starts taking more while you play and the unit runs out of time, open-field switches off what overloads it, with a red box of its own, and the **PERFS** page says what it switched off. fx train doesn't switch wagons off itself.

> With open-field 0.56 or later, when that's another pack's effect on a wagon, only that wagon goes off, and fx train uncouples it as a hold would, saved that way. Hold its knob to couple it again: the effect gets another go, if there's room for it. Or press `orange` on **PERFS** where it says PRESS: BACK ON on the line of that effect's pack, and the wagon couples again by itself, as long as you're still on that sound with that effect on it. On a sound, the wagon under the lamp goes off with the unit's own effect switch, and switching that back on couples it again. Wagons with the unit's own effects aren't touched.

## Auto gain

hold `T3` + turn

Hold `T3` on the train and turn any knob: the card shows **AUTO GAIN** and the amount, 5 % a click, from 0 to 100 %. If your saved trains come up while you're still holding `T3`, keep turning.

- At 100 % the train comes out as loud as the sound going in. In between, it goes that part of the way.
- At 0 % it's off, and that's where every train starts.
- It only moves while sound is going into the train, so a delay still fades out the way it should.
- It never goes more than 24 dB down or 12 dB up.
- Each train has its own amount, saved with the train.
- A sound file only has so much room for what packs keep in it. If a sound has none left, that sound's amount isn't kept, not even over a restart.

![The train with the AUTO GAIN card at 50%](manual/autogain.png)

## On the master

`mixer`, `shift` + `T3`

1. On the mixer, hold `shift` and press `T3`: the master's list of effects. Pick **train**.
2. The master's own effect goes onto the wagon under the lamp, and the train shows with **master** at the top.
3. Turn `ochre` to put a second effect on, for example beignet: the master plays its own effect, then beignet. To play beignet first, move its wagon with `shift` + turn.

The keys and knobs are a sound's. Tap the wagon under the lamp, or press `T3` on the train, for the master effect's own page. From any page of the mixer, `T3` brings you back to the train. `T1`, `T2` and `T4` go to the mixer's other pages.

Pick any other effect in the master's list and the master goes back to one effect. Its wagons are kept: pick train again and they come back.

The master has one train for the whole unit. It plays at the same time as the train of the sound you're playing, and both draw on the same processor time.

## Saved trains

hold `T3`

- `blue` scroll, tap to load
- `ochre` tap to rename
- `grey` tap to save the train you're on
- `orange` hold to delete

`T3` loads the train under the cursor too. A new save takes the first free slot, named "chain" and its number. To rename, `blue` moves along, `ochre` changes the letter, `grey` or `T3` keeps it, `orange` cancels.

![The list of saved trains with CHAIN 01](manual/saved.png)

> Saved trains are files, 64 slots, in the **fx** folder in disk mode. They're shared: a train saved on the master loads onto a sound, and the other way round.

## With lfo

`T4`

`T4` from the train shows the sound's LFO page. With lfo 12 or later, that's the UFOs when the sound is on ufo, and `T3` from the UFOs brings you back to the train.

On the stock LFO page, the FX destination knob steps through the train's wagons only on a sound that's on train. On any other sound it's stock.

## Good to know

- Each sound keeps its own train, on every synth and drum slot. Save a sound that's on train and the train goes into the sound file with it.
- On an amp sound, the wagons play after the amp on what comes in at the input. Its train is held to the same room as any sound's.
- Some packs' effects have extra settings beyond their four knobs. If the pack is made for it, each wagon keeps its own; otherwise two wagons with the same effect on one sound share them, and a saved train doesn't carry them.
- The master's train is kept in fx train's own file.
- Without the pack, a sound that was on train plays the effect that was under the lamp, as it was saved, and so does the master. A master with another pack's effect under the lamp plays with no effect there. Your saved trains stay on the disk.
- Sounds you set up with an older fx train, with two or more wagons coupled, come back on train by themselves a moment after they load, everything as you saved it. A sound with one wagon loads as that plain effect.
- fx train needs open-field 0.26 or later. Older releases leave it out (the start screen counts it as left out), and nothing of it runs. A tap on a master's wagon carrying another pack's effect needs 0.27. Open-field 0.31 takes up to 128 effects from other packs in all, older releases 16.

## Version 34

With open-field 0.56 or later, a wagon whose effect from another pack open-field switches off for lack of time goes off alone: fx train uncouples it as a hold would, and the rest of the train plays on. A hold couples it again and gives the effect another go, and PRESS: BACK ON on **PERFS**, on the line of that effect's pack, couples it again too while you're still on that sound. On 0.55 or older, 34 is 33 exactly.

To go back, copy fx train 33 over it: [its file is at commit `37f966f`](https://raw.githubusercontent.com/LaP0573/open-field-packs/37f966fa149be9d2ad565749a68f719f1415d5f4/fx%20train.pack).

## Version 33

With open-field 0.51 or later, fx train refuses an effect only when the whole unit has no time left for it, where 32 held the train to a fixed budget of its own. "NEEDS 14%, 11% FREE" gives shares of the whole processor, FREE being the **PERFS** page's FREE. fx train no longer switches wagons off itself there: open-field switches off what overloads the unit, and **PERFS** says what happened. On 0.50 or older, 33 is 32 exactly.

To go back, copy fx train 32 over it: [its file is at commit `62b817d`](https://raw.githubusercontent.com/LaP0573/open-field-packs/62b817da6c10e38a71543a587ee6ca03c439efe4/fx%20train.pack).

## Version 32

Each wagon counts what its effect really takes on your unit instead of what its pack declares; a wagon whose effect climbs past the room is switched off, with a red box, rather than let the sound crackle; a turn on an uncoupled wagon no longer stops at **FULL**; a tap on a knob stopped on a grey name only ends the stop. From hooligan333's report.

To go back, copy fx train 31 over it: [its file is at commit `d826d6d`](https://raw.githubusercontent.com/LaP0573/open-field-packs/d826d6d82827a77e902d2a94e5bd6295b6d046de/fx%20train.pack).

## Version 31

If another of your packs hides some of the unit's own effects from its lists (open-field 0.40 or later), a wagon's knob now skips them too. A wagon that already carries one of them keeps it and plays it. With no such pack, nothing changes.

To go back, copy fx train 30 over it: [its file is at commit `aa4c26e`](https://raw.githubusercontent.com/LaP0573/open-field-packs/aa4c26eb96017a7131ed70299601434269ae92e7/fx%20train.pack).
