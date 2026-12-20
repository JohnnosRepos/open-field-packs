# Building and changing the packs

This page is for people who write packs. If you just want to play them, the [README](README.md) and each pack's manual are all you need.

## The files

| Pack | What it does | Category | Version | Needs | Sources | Size | SHA-256 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| [8 tracks.pack](8%20tracks.pack) | Eight tape tracks instead of four, on the tape and in the mixer. | tape | 24 | base.pack, level 7 | [`8 tracks/`](8%20tracks) | 117,796 bytes | `160f2cf52c4893b4931c93a07d39f18648525ed332ecf0c4d7b7bd89366d5da1` |
| [fx train.pack](fx%20train.pack) | A chain of effects on every sound and on the master, with its presets kept as files. | effects | 33 | base.pack, level 8 | [`fx train/`](fx%20train) | 491,289 bytes | `3dbf8236310472b96624298e947792b9518ba1c625078abd3eb9d24b479fa6b6` |
| [lfo.pack](lfo.pack) | Four LFOs on every sound, with their page and their presets. | modulation | 17 | base.pack, level 8 | [`lfo/`](lfo) | 566,758 bytes | `283ae48f9caca7c3b7a5a48a5e42e6213cae51163204f60d04b4fd9f3890b812` |
| [maestro.pack](maestro.pack) | Chords from one key, with the next chords or a melody on the right half of the keyboard. | sequencing | 22 | base.pack, level 6 | none: the file only | 463,418 bytes | `2c7c7279b0819e1d9f23b50e4b0dbe5ef1c420df8fb0916b1836bbab4048cccc` |
| [more sounds.pack](more%20sounds.pack) | No limit of 500 on your own sounds: saving keeps working past it. | tools | 1 | base.pack, level 1 | none: the file only | 900 bytes | `1b9cce49799b66db28db3aa2456df4a01c01420a1f1e883de3e269b0387c7619` |
| [sidechain.pack](sidechain.pack) | One tape track ducks another, set on a page under shift and the mixer key. | mixer | 11 | base.pack, level 7 | [`sidechain/`](sidechain) | 387,962 bytes | `789e4b81b7ec5bfb7f882ae10b16301c9f942f3b5386253373f6ad62f521b033` |
| [tape automation.pack](tape%20automation.pack) | Track level automation: hold tape, turn the red knob to set a track's level along the tape, or ride it as it plays. | tape | 14 | base.pack, level 7 | [`tape automation/`](tape%20automation) | 24,848 bytes | `d42e532877e771b9585b197882ae43c924ee200eb50da00a4eaaca84b549cb95` |
| [tape recall.pack](tape%20recall.pack) | Each tape keeps its own synth and drum sounds and master settings (EQ, effect, compressor, M1/M2, speed) and brings them back on load. | tape, mixer | 9 | base.pack, level 7 | [`tape recall/`](tape%20recall) | 50,684 bytes | `2b963cbf22efc7e272adced12d7ec5b24cb15f5638869ba907da5f677e3034ae` |
| [scratch tape.pack](scratch%20tape.pack) | A draft tape behind each of your tapes: tap tape to go there, try things out, tap again to come back. | tape | 1 | base.pack, level 7 | [`scratch tape/`](scratch%20tape) | 24,576 bytes | `183916cdbb625bc5d6938363ce1440f6b04e16638d19f7f340ae3544abf2b93f` |

`maestro` and `more sounds` are here as their finished files only. Their sources are not published, so `build.py` does not build them.

`base.pack`, the shared pack every other one needs, is not here: it lies beside the install page in the open-field repository (`builder/base.pack`), and the install page puts it on every unit it installs.

The example packs for people who write packs (`wink`, `yoyo`, `list`, `sketch`, `echo`, `dub`, `crush`, `ping`, `pluck`, `fold` and `trampolines`) are not here either: they live in the open-field repository, under `examples/`, and its build makes their files.

The files for OS 1.7.0 stay in this repository's history, at commit `03adcba`.

## What is where

| Path | What |
| --- | --- |
| `8 tracks/`, `fx train/`, `lfo/`, `sidechain/` | A pack each: its manual (`README.md`), its sources, `recipe.json` (what it is built from and what its card asks of the base), `profile.json` (the places of the firmware it changes, in words and checksums, no byte of the firmware), and in `pictures/` the instructions its screens are made by |
| `scratch tape/`, `tape automation/`, `tape recall/` | A pack each, written for OS 1.7.3 as it is: its manual (`README.md`, `manual.md`), its notes (`changes.json`), its sources, `recipe.json` and `profile.json`, which names no place: none of them changes one. `tape recall/save_mod.cpp` is Reverdy-Carrasco's save mod, under the MIT licence written at its top |
| `maestro/` | Its manual (`README.md`) and its picture. No sources |
| `more sounds/` | Its manual (`README.md`). No sources |
| `shared/` | What `fx train` and `lfo` both use |
| `open-field.json` | The commit of open-field these are built with, and the four headers taken from it |
| `build.py` | The build |
| `built.json` | The size and SHA-256 each finished file must have |
| `firmware-interfaces.md`, `firmware-interfaces.json` | The firmware's functions these sources call, and the words for them |

What to read for what, if you came to learn the base:

- `8 tracks/`: level 7. Values kept with each tape, and pictures that take the place of the unit's. It also shows a pack that has to stand deep in the firmware.
- `fx train/`: level 8. It runs other packs' effects on its wagons, keeps presets as files in folders of its own, and keeps a train with each sound.
- `lfo/`: level 4. The smallest set of asks of the four: a call every frame, pictures and folders, and it works with `fx train` when that is there.
- `sidechain/`: level 7. The shortest of the four to read: a page, values kept with each tape, and a partner pack it can do without.

In a comment, a path that begins with `module/` is a file of open-field, or an older form of one of these files that was never published.

## Building them

This works the way [A first pack](https://github.com/LaP0573/open-field/blob/main/docs/first-pack.md) builds a pack of your own, with open-field's tools and headers and nothing else of it. You need a checkout of open-field with its toolchain in `open-xy/` ([building](https://github.com/LaP0573/open-field/blob/main/docs/build.md) says how), and then:

```bash
python -I build.py --open-field ../open-field
```

It takes the tools and headers from the commit `open-field.json` names, whatever that checkout stands at, builds into `out/`, and says `the same` for each file that comes out byte for byte as kept.

## Changing one

Change the source. Give the pack a higher `version` in its `recipe.json`. Then write the made files again: the table, the card, the directory of pictures and the page of the firmware's functions. The cards are held to your unit's own pictures, so this needs a copy of its folder `content/display`, kept outside this repository:

```bash
python -I build.py --open-field ../open-field --out out-make --make --display ../display
```

And keep what it builds:

```bash
python -I build.py --open-field ../open-field --out out-new --update
```

A pull request is welcome. Say what you tried on a unit and what you did not. open-field's [rules for a change](https://github.com/LaP0573/open-field/blob/main/CONTRIBUTING.md) hold here too, the first above all: nothing of the firmware goes into this repository, not a file, not a log, not a few bytes in a comment.

A file here changes only with a new version of its pack, or when open-field moves to another firmware (the same version, built for the new firmware). It is tried on a unit first, or the pack's manual says that it was not.

What is merged into `main` here reaches owners by itself: the open-field listing follows this repository's `main`, and the install page reads each file from there when it opens, a few minutes after the merge at most. So a new file goes into `main` only when it is ready.
