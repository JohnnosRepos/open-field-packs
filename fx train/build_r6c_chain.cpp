// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// 2026-12-21: fx train 34 (a wagon the base switched off for the sound budget goes off the normal way):
// under a base that says which of a host pack's places it switched off (base 85, rack_back) such a wagon is uncoupled
// as a hold does it, a hold couples it again and gives its place another go, and PERFS bringing it back couples it
// again (back_before, back_after, from rack_frame). On an older base, fx train 33 as it was.
// 2026-12-14: fx train 33 (his pick: "use the unit's real room"): under a base that measures the unit's room (base 77,
// op1f_sound_free) a wagon is refused only when the unit has no time for it, not when the train's own fixed room is
// full; the dial and the words say shares of the whole block; this pack's guard is off there (unit_room, room_left,
// over_room). On an older base, fx train 32 as it was.
// 2026-12-04: fx train 27 (step R40): a tap that moves the lamp off a wagon carrying a pack's effect in the train
// gives that wagon's rack its own words first (open_wagon_page). Since 25 the rack kept running there on its Live's
// words, last set for another effect on that knob or never (its rack ran on the unit's words while the wagon was the
// first): it played on them, zeros where none were set, and its page showed them until a knob was turned on it.
// 2026-12-02: fx train 26: op1f_chain_racks also hands the picture a wagon's effect offers for itself (rack_art:
// module/op1f_wagon_art.h, the word at +180 of an ask's table of 184 bytes or more, held to the header's limits), for
// the train's page to paint. It is read from the entry the wagon's name was already found by.
// 2026-12-02: the pack `fx train` version 25 (step R38): the first wagon of a train (the synth's, the drum's and the
// master's) offers and plays the packs' effects while its place rides "train", as the other wagons
// do: every wagon. 18 to 24 shut them out there (R14), since a pack's effect
// on the first wagon was a wish the frame turned into a ride of that effect, which ended the train. What changes, and
// nothing else (each place says "R38"):
//
//   * The turn (pick) walks the other wagons' order on the first wagon of a place that rides "train"; its pick of a
//     pack's effect is carried by the wagon (rack_name, its type the effect it stands on), pushed to the unit's slot as
//     any first-wagon pick of that type (mirror_push), and asks no ride: the place keeps riding "train".
//   * mirror_in_train: such a wagon is the train's while its place rides "train" or a ride of it is due (a load). Then
//     the first wagon's Live is a rack's (mirror_live, build_rack), rack_frame makes it ready at the train's place for
//     that knob, and run_positions runs it there in place of the unit's object, on the unit's scratch words (so an LFO
//     aimed at the first wagon turns it, by the type it stands on, as I2's fx_mod does on the others); silent while not
//     ready, never the unit's object of the type it stands on. Its cost is the effect's declared one (cargo_name).
//   * A knob's click on it and T3's tap want its own page (TAKE_HOSTED + knob), as a click on another wagon with one.
//   * Loads (the chain file, a sound's own member, a preset) with one on the first wagon and no flag "kept, not riding"
//     make a ride of "train" due (24: none), and keep it on the first wagon; wish_frame turns it into a ride of the
//     pack's effect only for a place that neither rides "train" nor has a ride of it due (24's path, kept).
//   * The files' integers and members are 24's: no new tag. fx train 24 reading such a file (the way back) makes no
//     ride of "train" due (a pack's effect on the first wagon) and its frame turns the wagon's wish into a ride of
//     that effect: the sound plays the pack's effect alone, its other wagons kept but silent, and the flag "kept, not
//     riding" is written at its next save.
//   * The master (its ride is the base's: no load makes one due, mirror_in_train is its riding "train"). Its first
//     wagon is the master's own effect, which the firmware runs between the train's two parts: with a pack's effect
//     there, the master's effect takes the type the pack's stands on and the wagon's words, switched off at the
//     firmware's switch (mirror_push; mirror_live holds it off), so the firmware runs nothing there, and the rack plays
//     at the first wagon's position in part 0 or 1 (run_positions, on the master's eight words), at the `which` 4 to 7
//     as the master's other wagons, silent while not ready; its `on` the wagon's coupling. A click and T3's tap want
//     its own page (PLACE_MASTER, build_r14_train_input.cpp). The master's element of user/op1f.json keeps its name
//     (24 dropped it at the load). The mixer's own save writes the master's effect as it stands: that type, the
//     wagon's words, off; so without the pack, or on the original firmware, the master plays dry there once the
//     mixer has saved it so. A master taken off "train" with one there (a pick in its list) has the unit's effect it
//     stands on (master_left_train). fx train 24 reading such a master's element drops the name at the load (the
//     unit's effect it stands on, the type and words the file has). Where the mixer saved its own effect switched
//     off, 24 finds it so and takes the first wagon uncoupled: the master rides on, its other wagons play, the first
//     wagon is silent until a hold couples it. Where the unit was switched off before the mixer saved it so, 24 puts
//     the first wagon back with its stored coupling: the master plays the unit's effect it stands on, on the pack's
//     words (the way back is then not dry).
//   * And (R38): a click that makes another wagon the first pushes that wagon's own words and switch
//     where the slot held the pack's effect (mirror_push's `whole`); a sound taken off "train" by a pick in the unit's
//     list with one on its first wagon has the unit's effect it stands on (sound_left_train, as the master's), so the
//     list's pick stands, and one taken off otherwise keeps it waiting (left_wait, left_frame: a ride of "train" again plays
//     it); the unit's object never runs on its words (mirror_held, in both audio paths: the rack or silence, but
//     before a turn's rest the effect of before, as 24), make_live builds its rack at once, mirror_push ends the rack
//     only after the slot's writes; its cost is its declared one at a turn too. The limit: a pick in the unit's list
//     of the very type the first wagon's pack's effect stands on counts only when the ride of "train" ends within 9
//     frames of its apply (PICK_FRAMES), which is the base's own order (op1f_fx_pick_do ends a ride in the same call,
//     before the firmware applies the record). And an older fault (17 to 24): the "off" a push or load of an empty
//     first wagon writes is owed back to the next effect (switch_owed, in mirror_push and mirror_write), never read
//     back as an uncoupling, so a turn through NONE no longer leaves the first wagon and the effects after it off.
//
// 2026-12-02: the pack `fx train` version 24 (step R36: an amount 0 to 100 % per train, set by
// holding T3 on the train page and turning a knob): the train's autogain, its output brought toward the loudness of its
// input. What changes in this unit is in the section "R36 (fx train 24): the train's autogain" (the audio thread, the
// key, the files' gain tail, tag 102, and the presets' "gain"); a train at 0 runs and writes as fx train 23's.
//
// 2026-11-29: fx train 22 (atticusmas's fx train 21, carried onto the picker of our 21): the chain file saved as the pack's own text. Every save of user/op1f.json built the file as
// the firmware's JSON document, one value for each of its integers, and had the firmware write it: 6 to 9 million
// instructions in one frame call, 20 to 35 ms of a frame on a unit, at every save (a save follows every change of a
// sound's effect by 30 frames, so browsing sounds makes them often). save_file now makes the same bytes as text in a
// buffer of its own (chain_element and master_element give each element's integers by the same calls in the same
// order as before) and writes them as the base's op1f_write writes a file, a spare file in tmp/ renamed over the
// file; a text whose 32-bit sum (FNV-1a) and length match what the file holds is not written. The firmware's writer
// stays the way back (save_file_json): the H5 presets kept, the buffer refused, or a write that did not land. A check
// build (FX_TRAIN_SAVE_CHECK) writes the firmware's own document beside the text at every save and compares the two.
//
// 2026-11-29: the pack `fx train` version 21: a wagon's turn offers every effect of the packs the base lists, whatever
// their number (OP1F_EFFECTS_MOST: 128 from base 49, 16 before). 20 copied the picker's order into a table of signed
// chars sized by that number at the frame: built with 16 it offered only the first 17 or 18 entries of the list (the
// base lists them in the order of the pack files' names), built with 128 every entry from the 65th on (index 64)
// became a negative item (a row of none, and its pick a stray type). What
// changes in this unit, and nothing else:
//
//   * The order is no table and no copy: a turn walks it straight from the base's list (order_next, order_prev), its
//     items ints (NONE, a type of the unit's, ORDER_RACK plus an entry's index). The order itself is 20's: none first,
//     then the unit's own its list shows and every entry but a layer, by name in byte order, equal names as 20 sorted
//     them. Its ends, a cargo's place in it (a pack's effect whose pack is away past the end) and every check of a
//     pick and a stand are 20's. The frame keeps only the fazer byte for it (order_fazer).
//   * The walk passes what a pick would pass anyway: a pack's effect on the first wagon, and one that stands on an
//     effect no pack's may ride. A turn scans the list once for each effect it tries. The files are 20's.
//
// 2026-11-28: the pack `fx train` version 20: fx train 19's hosted pages and kept texts (the second note below) together
// with atticusmas's [E] to [A] (the notes before it; the master a third host, the rack places shared). What the two
// make together, and nothing else:
//
//   * The places told. place_told keeps what it told by `which` (hp, told_kept), and rack_frame tells only the
//     playing instrument's wagons and the master's: a switch between a synth and a drum sound tells each of 0 to 3 the
//     newly playing chain's place, effect and kept text before its op1f_rack_ready. The master's wagons are told
//     OP1F_PLACE_MASTER at 4 to 7.
//   * The kept texts are per chain, CI(host, slot), the master's too: in its eighteenth element of user/op1f.json behind
//     the names' tail, the tag 100 and the texts as in a sound's; in a train saved from it, `kept`. The room is a drum
//     sound's. A reader of 19 reads the first seventeen elements and stops: the master's element, texts and all, is left.
//   * The page of a pack's effect (a tap) on the synth and the drum, for the playing instrument (op1f_train_hosted at
//     its `which`), and on the master (its place MASTER_PLACE, its `which` 4 to 7): there the input unit's frame asks
//     it on the mixer with the train up, closes the master's train once the base answers that the page stands under it
//     (OP1F_HOSTED_PAGE_READY, a base after 44), so that it comes up in the train's place, and opens the train again on
//     T3 or where the page then did not come up. The layer's page choice stays the unit's on the mixer; the base after
//     44 lets a hosted page stand in whatever the choice. On base 44 the master's tap brings nothing, the train stays.
//
// 2026-11-27: fx train 20 [B]: a turn that comes to an effect over the ceiling stops on it, where 17 and
// 18 went past it to the next that fits. What changes in this unit, and nothing else:
//
//   * The stand. pick() stops on the first effect that would put the train over CEILING_CYCLES: the wagon keeps the
//     effect it carries, and plays it; browse_knob says which knob stands, and on what (browse_item, browse_type),
//     what it needs and what the rest of the train leaves it (browse_need, browse_left). The refusal of 17 shows for
//     as long as the stand lasts (FULL, the red needle, the sag): op1f_chain_view's full, refused_knob and
//     refused_type follow it. The knob's next turn goes on from the effect it stands on: the next that fits is
//     picked as before, another that does not fit is stood on. So every effect of the list is reached and named, and
//     none seems to be missing.
//   * The end of a stand: a press of any knob, a turn of another knob, a move (shift + turn), the presets' list, another
//     slot, or the train page closing (frame_host). One knob a host.
//   * op1f_train_stand tells the page the knob, the effect's name and the words why ("needs 42%, 37% free": what it
//     needs rounded up, what the rest of the train leaves rounded down, in percent of the ceiling). A line in the log
//     says each stand once, with what every other wagon counts (wagon_cost, which chain_cost now adds up).
//   * A hold that would go over the ceiling is refused as in 17. At either end of the list a turn goes no further, and
//     a stand there stays.
//
// 2026-11-27: fx train 20 [F]: a wagon whose pack's effect the base will not make ready at the wagon's
// place (`op1f_rack_ready` answers neither 0 nor OP1F_NOT_NOW: no room for its working memory, or another refusal)
// plays nothing until a restart; the frame's rack step keeps that for each wagon of the slot on the screen
// (rk.no_room), and op1f_chain_racks tells the page such a wagon is away, so it is drawn silent as a wagon whose pack
// is away, where 18 drew it as if it played. The log line says when it is for want of room. Nothing else of [F] changes in
// this unit; the audio thread's code is 18's.
//
// 2026-11-27: fx train 20 [A]: the master is a third host (host 2, MASTER_HOST), a train of one chain
// that rides "train" in the master's own list of effects. What [A] changes in this unit:
//
//   * The chains. Whatever was kept per host and slot is kept per chain, CI(host, slot): 0 to 7 the synth's, 8 to 15
//     the drum's, 16 the master's (CHAINS). A sound's record, document, LFOs and controller stay the instruments'
//     (INSTRUMENTS); the master has none of them: doc_active and doc_params leave it alone, mirror_document only
//     notes its type, and no pick of the unit's list is made for it (mirror_ride).
//   * The master's first wagon is the master's own effect: its type word, its eight words and its on byte (HOST[2]),
//     written in the firmware's order by slot_put, its object made anew for index 1 and its switch set by the firmware's
//     own function. master_reconcile follows the master's effect as reconcile follows a sound's document, and at a
//     start puts the file's first wagon back where the unit's settings missed it.
//   * The master's sound. op1f_train_master_run runs the other wagons on the master's two buffers in two parts around
//     the master's effect: the wagons placed before the first one in the card's stage before the master's effect
//     (build_r16_master.cpp), the wagons after it in the layer's process; run_positions is the run of a sound's train
//     (18's loop) for a range of positions, on the buses of the call in progress (run_left, run_right).
//   * The budget: the master's train is held to MASTER_CEILING, 160,000 cycles (ceiling_of).
//   * The working memory: the master's four regions are a block of their own (master_pool, 2 MiB of heap 0).
//   * The places of the packs' effects: a pack has eight (op1f_rack_ready's `which`). The synth and the drum share 0
//     to 3 (one instrument plays at a time, and the frame makes ready the places of the one that plays), the master
//     has 4 to 7 (rack_which).
//   * The keys. The master's come from the card's input function (build_r16_master.cpp) through
//     op1f_train_master_key and op1f_train_master_turn, while the train's page is up over the mixer; the page's keys
//     are a sound's (page_key, list_key). op1f_train_up keeps the instruments' records only: the master's is
//     op1f_train_master_open's and the frame's.
//   * The file. The master's chain is the eighteenth element of user/op1f.json: the tag 101, a 1, then its chain as a
//     sound's (the 48 integers and the names' tail). A file without it is 18's: the master starts on its own effect.
// 2026-11-27: the pack `fx train` version 19: a pack's effect on
// a wagon opens its own page, through base 44's hosted pages (module/build_r6e_card.h of open-field's main, "Base 44:
// hosted pages"), and keeps its own settings with the wagon (part 2). What changes in this unit, and nothing else:
//
//   * The click. A knob's click (not shifted) on a wagon other than the first one that carries a pack's effect whose
//     pack is here wishes that wagon's page: take_page TAKE_HOSTED + the knob. The lamp (the first wagon) does not
//     move. An empty wagon, a wagon whose pack is away: nothing, as before; a wagon of the unit's own: as fx train 18.
//   * The page. While the input unit's frame wants it, op1f_train_hosted once a frame: op1f_rack_page for the wagon's
//     `which` (20: rack_which) with its four words as the train keeps them (not the LFOs' turn), the words the
//     page changed put on the wagon as apply_params puts a turn's (the run's and the LFOs' copy, the file's save);
//     OP1F_NOT_HERE where the place is not the one on the screen, does not ride "train", or the wagon no longer
//     carries a pack's effect whose pack is here. The page's end and T3 are the input unit's.
//   * The places. rack_frame tells the base the place each wagon's pack's effect plays for (op1f_rack_place, before
//     op1f_rack_ready: the slot on the screen, 0 to 7 the synth's, 8 + slot the drum's) whenever the wagon at that
//     `which` changes, and OP1F_PLACE_NONE once it no longer carries one.
//   * Part 2, the kept texts (they change the form of files a user keeps). Each wagon carrying a pack's effect keeps that
//     effect's own settings, a JSON object of at most OP1F_HOSTED_KEPT_MOST bytes its pack writes through the base:
//     op1f_rack_kept once a frame for each `which` told a place (kept_frame), a changed text kept on the wagon of the
//     place it plays for and the file written; handed back by op1f_rack_place whenever the wagon at the `which`
//     changes, the text included (20: at a switch of the sound that plays, the text read for the place told before
//     the newly playing one's is told: kept_left). A pick of another effect, an emptied wagon, a document's effect on
//     the first wagon drop it; a shift + turn moves it with the wagon (the wagons are the knobs'). In user/op1f.json's slot arrays and
//     the sound's own member behind the names' tail: the tag 100, then for each knob the text's length and its
//     characters four an integer, the first in the low byte; only where a wagon has a text, so a file without one is
//     as part 1 writes it. A preset's wagon: the member `kept`, the same integers from the length on. The room: the
//     sound's own integers stay within OP1F_PATCH_INTS (kept_room); a text that would pass it is not kept (a line); R36: the gain tail gives way to the texts.
//     fx train 16, 17 and 18 read past the tag 100 (they read up to the names' tail) and past `kept`.
//
// What fx train 18's unit said follows and holds, but where these words say otherwise.
//
// 2026-11-24: the pack `fx train` version 18: the train is the effect layer "train"
// of base 37 (the card's ask 2), no longer a page that takes T3 over. What changes in this unit, and nothing else:
//
//   * The rides. op1f_riding(card, 2) once a frame into op1f_train_rides (bit n place n: 0 to 7 a synth slot, 8 to 15
//     a drum slot, 16 the master), for the key thread and the audio thread; a change marks the host's file to be
//     written, so that the flag below reaches the files at a ride's end.
//   * The sound. A wagon other than the first one (the mirror, the unit's own effect, which plays as always) plays only
//     while its place rides "train". The LFOs' wagon picks aim at those wagons only then; else as on the first wagon.
//     The first wagon's place riding "train" is no pack's effect (mirror_ride_id 0).
//   * The starts. A load of a place's integers (chain_from_values) whose store has another wagon with an effect,
//     coupled, no flag and no pack's effect on the first wagon makes a ride start due RIDE_DELAY_FRAMES frames on,
//     which the input unit's frame asks for (op1f_train_ride_due) and answers (op1f_train_ride_answer).
//   * The flag "kept, not riding": the 48th integer carries FLAG_NOT_RIDING more when the place does not ride, no start
//     is due and none was given up; read `& 0xf` for the parked mask as before, so fx train 16 and 17 ignore it.
//   * The keys come from the base's input (fx train/build_r14_train_input.cpp) through op1f_train_key and
//     op1f_train_turn, which take no controller; the controllers' key words and their handlers are gone, the encoder
//     word stays for the LFO page's destination walk, for a place that rides. On the train page T3 held opens the
//     presets, a tap wants the stock page of the first wagon's effect; a knob's click moves the first wagon and wants
//     its stock page (an empty wagon, or one with a pack's effect: nothing); no browser, no T3 made up for stock; a
//     turn of the first wagon passes over the packs' effects; shift + T3 is always the unit's list. The page wished
//     is taken by op1f_train_take_page; op1f_train_up says once a frame whose train page is up (train_open). The
//     packs' layers are no wagon's cargo.
//
// What fx train 17's unit said follows and holds, but where these words say otherwise.
//
// 2026-11-22: the pack `fx train` version 17: fx train 16's chain unit
// with the cost ceiling kept at a turn and at a hold, and nothing else. The two faults, the mend and what keeps the first
// wagon right at a coupling are from https://github.com/LaP0573/open-field/pull/8, by hooligan333 on GitHub. Built here is the plainer form that
// pull request offers beside the one it proposes, with the effects of other packs (level 8) counted as well.
//
//   * A turn goes on. A turn of a wagon's knob goes past every effect that would put the train over the ceiling, to the
//     next one that fits. The refusal (FULL, the red needle, the name in red) shows only where none fits up to the end
//     of the list, and it names the first one passed. A pick that lands ends that wagon's refusal at once. fx train 16
//     stopped at the first effect over the ceiling, so the effects behind it could not be reached. On the first wagon,
//     where the sound rides a pack's effect until the knob's rest, the effect of the unit's it stands on brings that
//     effect back: such a pick has to fit as both, by its own cost and by what the pack's effect declares, and a turn
//     that has passed an effect since its last rest goes by it, where it would else go no further.
//   * A hold is held to the ceiling. A coupling that would put the train over it is refused as a pick is: the wagon stays
//     uncoupled, nothing is written, and the refusal shows. A pack's effect counts what it declares, the first wagon's
//     ride too; one whose pack is away counts nothing. Uncoupling, and coupling an empty wagon, always go through.
//   * A coupling switches nothing on that was not counted. The first wagon's switch and document follow at once, but
//     while the unit's slot still holds another effect, or waits for a pack's: then the knob's rest brings the effect
//     and its switch together. An empty first wagon is an effect switched off to the unit, and the switch it is owed
//     comes with the effect it is given, or goes to the wagon a tap makes the first one, whose own coupling decides it.
//     Where the unit's own list gives that effect, its pick switches the slot on alone: the document follows it, however
//     many picks the list makes on the way. Another sound's key inside a rest is given what is owed before it is left.
//     Another wagon that still runs the effect of before its last pick falls silent
//     until the rest makes its own. As before, a wagon waiting for its rest runs its effect of before until then (the
//     first wagon's is counted for as long as it runs, also where another sound's key has dropped that pick), and a
//     train loaded from a file and a tap that makes another wagon the first one are not held to the ceiling.
//   * One case is known and left. A first wagon turned to none whose pick another sound's key drops counts nothing while
//     the effect of before is still in its place. Filled up beside it, then turned to an effect and dropped the same way,
//     the train runs over the ceiling (251,300 at punch, punch, mother, nitro) until that wagon lands a pick or is
//     switched off.
//
// What fx train 16's unit said follows and holds, but where these words say otherwise.
//
// Base 29's try on a unit, the mend of its crash (2026-11-21): the pack `fx train` version 16: fx train 15's chain unit
// (fx train 15's chain unit, which stays as it was) with two changes and nothing else.
//
//   * A write of the firmware's effect slot in the firmware's own order. The firmware's own effect apply (1.7.0
//     0x8d4f635c, 1.7.3 0x8d4f635c) sets the word of the instrument's effect object to 0 before it writes the slot's
//     effect type, its eight knob words and its on byte, and makes the object last, only where the slot is the one the
//     GUI shows and the audio mode is the instrument's; the audio thread runs no effect while that word is 0. fx train 15
//     (and every train since H6c) wrote the type and the words first, then the document and a line, and made the object
//     only after them: for that time the object of the sound before ran on the new sound's words. At base 29's try on a unit the
//     delay's own check of its first word refused a mother word on the audio thread, and the unit stopped. Now one
//     helper (slot_put) writes the slot for the three writers (mirror_push, mirror_silent, mirror_write): where the slot
//     written is the one whose object plays (the audio mode is this instrument's and its built slot is this slot), the
//     object's word is set to 0 first; then the type, the eight words and the on byte; then the object is made at once
//     where the firmware's apply makes it (the slot the GUI shows, in this instrument's audio mode, and the one built;
//     the firmware's apply asks the audio mode and the slot the GUI shows, not the GUI's mode, which fx train 15 asked
//     too), else the word is left 0 for the firmware's own change of slot or mode, which makes the object from the type
//     word when its fade ends, as its own apply leaves it. The document and the line come after. While the slot is
//     written the audio thread finds no object, as during the firmware's own apply.
//   * No write of the slot at a load's tell while the firmware's apply is still to come. Since base 29 the base tells
//     the packs of a sound loaded from the unit's own list (and since base 26 of the engine list's sampler sounds and of
//     a sound sent over MIDI) at the next frame, which for a sampler sound nearly always comes before the firmware's own
//     apply of it: the list's job loads the sample between its put and the apply. The chain takes the sound's document
//     into its model at the tell as before (the sound's own train, or the document's effect on the first wagon), but
//     where the document's effect is not the slot's type word yet it writes nothing to the slot (tell_wait, one line):
//     the firmware's apply that follows writes it from that document in its own order, and the chain's reconcile at
//     that apply finds the chain standing and writes nothing. A sound the firmware never applies (one sent over MIDI to
//     another slot) leaves that slot as the firmware has it until its apply comes, as without the pack.
//
// What fx train 15's unit said follows and holds, but where these words say otherwise.
//
// Base 29's mends (2026-11-21, after base 28's try on a unit: T3 and the wagons' order), the pack
// `fx train` version 15: fx train 14's chain unit (which stays as it was) with two changes.
//
//   * M1, the wagon's order. A turn of a wagon's knob walks one order, the unit's own list's: none first, then every
//     effect the unit's list shows (its own but the vocoder, which the list never shows, and fazer only while the
//     unit shows it: the byte the list's builder reads, set while the unit's fazer is unlocked) and every effect the
//     packs registered, all sorted by name in byte order, as the unit's list sorts its rows. fx train 14 walked the
//     factory catalog's order of the unit's eleven (its comment called it the browser's order; it never was) and then
//     the packs' effects past the end. The order is a small table made at the first frame the base's list is read and
//     made again only when that list or the fazer byte changes (the base's list is fixed from its first frame on); a
//     turn reads the table the frame made last (two tables, the frame writes the one not in use and then names it).
//     The ends stay ends; a pack's effect whose pack is away stands past the end, a type the order does not hold (the
//     vocoder, fazer while hidden) at its start, as before.
//   * M5, T3 after the sequencer: the train's half. T3 on the train opens the first wagon's page only when the train's
//     page is the one on the screen in the instrument's own mode at the last frame (the train unit's word,
//     op1f_train_seen); where it is not (the sequencer's view, another page over it), T3 shows the train: the train
//     unit asks its page again, as its own request (op1f_train_show_again), which also takes the page out of the place
//     the base set it aside in, and nothing goes to the firmware. And the record that the train is open ends where its
//     page has left the screen: when the unit is in the instrument's own mode and no page of this pack has been on the
//     screen for GONE_FRAMES frames in a row (another page over it, a page the base did not put back), as a change of
//     mode ends it (the GUI's word, as before). A visit to another view of the base's (the sequencer's, mode 7) keeps
//     it while away: the base keeps the train's page set aside for the instrument's mode and puts it back when the unit
//     returns; if it does not, the record ends then. So T3 from the sequencer always brings the train, the knobs never
//     act on a train that is not on the screen, and the instrument's key brings back the train where the base puts it
//     back.
//
// What fx train 14's unit said follows and holds, but where these words say otherwise.
//
// Step R5 (base 28), the pack `fx train` version 14: the chain unit of fx train 13 (which
// stays as it was for the packs before) with the effects of other packs on its wagons (level 8 of the base,
// module/build_r5_card.h), and nothing else. The requirement: any effect made by anyone shows both in the
// unit's own effect list and as a possible wagon of the train. The base keeps the list of every registered effect and
// offers any pack a way to run one inside its own sound work (op1f_rack_list, op1f_rack_at, op1f_rack_ready,
// op1f_rack_run); this unit uses those and nothing made for it.
//
//   * The wagon picker (a knob turned on the train) walks the eleven effects of the unit's own as before, then every
//     registered effect, in the list's order (R6b: one order, the unit's list's, M1 above). A wagon with a pack's effect keeps the effect of the unit's that it
//     stands on (`rides`) as its type: the knob rows, the knobs' travel, the LFOs aimed at it, the random key's values
//     are that effect's, as the base keeps them for a sound. Its name is kept beside it (rack_name).
//   * Such a wagon, when it is not the first one (the mirrored wagon, which the unit's own slot shows), plays the
//     pack's effect: from the frame, op1f_rack_ready makes the effect ready at the train's own place for that wagon,
//     `which` = 4 x host + knob (0 to 3 the synth's knobs, 4 to 7 the drum's: a wagon is its knob, so the effect's
//     memory and its tail go with the wagon when it moves); on the audio thread, in the chain's order at the wagon's
//     position, op1f_rack_run with the wagon's four words as the unit keeps them (OP1F_RACK_WORDS: the words the LFOs
//     turned this block, else the wagon's own), `on` as its coupling says, `fresh` when the chain was rebuilt. A run
//     the base refuses leaves the wagon silent: the sound passes it dry, never through the unit's own effect.
//   * The first wagon plays through the unit's own effect object, as always. When the sound's place rides a pack's
//     effect (op1f_rack_at: the base's ride, picked in the unit's list), it is named by that effect. The first wagon
//     is given a pack's effect the way the owner gives one in the unit's list: the unit's own pick of the effect's id
//     (0x8d4f398c, whose head is the base's), after the knob's rest on the train, and at a tap that makes a wagon with
//     a pack's effect the first one (its own four values put back over the effect's start values the next two frames).
//     When the first wagon leaves a wagon whose place rode a pack's effect for another wagon, that wagon keeps the
//     effect and plays it on the train; but where the new first wagon carries the very effect of the unit's that the
//     ride stands on, the place goes on riding the pack's effect, which the new first wagon then plays and is named by,
//     and the one that was first plays the unit's own effect (the contract's wrinkle, 4.5).
//   * A wagon whose pack is away stays on the train, silent, with its name and its words; nothing of it is reset or
//     rewritten; it plays again when the pack is back. On the first wagon such a wish holds the unit's effect off.
//   * Kept: in the chain file and in an instrument's integers a pack's wagon is the type 32 + the effect it stands on
//     (an older train reads that as an empty wagon) and its name rides in a tail of its own behind every other (the tag
//     99 and four names of four integers, four characters each); in a preset file the wagon's `fx` is the pack's
//     effect's name, never one of the unit's eleven, with `rides` beside it. A file with no pack's wagon is written
//     byte for byte as fx train 13 wrote it.
//
// What follows is the elder's description, which holds.
//
// Step R4c (base 27), the pack `fx train` version 13: the chain unit of step R2 (which stays
// as it was for the packs before) with one change and nothing else. Its save of user/op1f.json (save_file) tells the
// pack lfo, once the file is written, that the chain's file was written now: op1f_lfo_file_chain_saved, a name lfo
// offers from its version 11 on and this unit asks optionally. Until fx train 12 lfo's own file took a run of the
// synth's slots 0 to 7 collected in a row (op1f_lfo4_store_save) for that sign, which bound the order in which any unit
// of this pack asked the LFO unit for a slot, and which a save that left out a slot not known yet (at a start) did not
// give. The save gives the word whatever slots it holds. Where lfo is away the name is 0 and nothing is called; a lfo
// of before version 11 does not run beside this pack (both are of interface 3).
//
// What follows is the elder's description, which holds.
//
// Step R2, the pack `fx train`: the chain unit as the pack carries it from R2 on. A sibling of
// Build H's chain unit, which stays as it was for the packs built before. What changed, and nothing else:
//
//   * The effect presets lie in the pack's own folder, the first folder of its card (user/pf/fx/), no longer in
//     user/fx/. A slot's path is asked of the base (op1f_path) into a buffer of forty characters: user/pf/fx/NN.json
//     has eighteen, past the fifteen a stock string keeps in its own buffer, so the text the string puts on the heap
//     is freed after each write, as json_text frees a long text. The writer keeps nothing of the string.
//   * The folder is the base's to make: the scan makes no folder and no file. A slot whose file is not there is an
//     empty slot. A preset deleted on the unit (the red knob held) has its file taken off the disk through the base
//     (op1f_remove) at the pack's next frame call, so that the disk mode never shows a file the pack emptied; a slot
//     whose file is still to be taken off is not free for a save. When the base does not take it at once (the disk
//     mode is open) the delete is dropped, never tried later: the file stays, and the preset is in the list again.
//   * The presets of user/fx/ are copied into the pack's folder once, by shared/build_r2_move.cpp, from the pack's
//     frame call, before anything reads the store. Until that copy has ended well the store is shut: a scan is owed;
//     a save, a rename and a delete write nothing and go the way of a write that failed, and so until the first scan
//     since the copy has run, which tells the empty slots from the copied ones; the frame call says how many. That
//     scan runs in the pack's frame call right after the copy ends, asked or not (op1f_fx_presets_owed).
//     op1f_fx_holds_preset is this unit's own rule of a file that holds a preset, which the copy asks of each file.
//   * At the end of each of the four key handlers the train's page step runs (op1f_train_page_now, the pack's train
//     unit), so that the page the pack asks the base for follows the key at the next frame; not for the keys that play
//     notes (13 to 53), which may come on the audio thread and never change the page.
//
// The rest is the elder's, unchanged; its description follows and holds, but where it says the presets lie in
// user/fx/ and the scan makes the folder and the missing files.
//
// Build H images H1 to H3: the chain's engine, the train's knobs and keys and the persistence. H1 to H1g painted a
// provisional train page as text and
// boxes over the finished frame; since H2 the page is a screen of the GUI's own, drawn from the chain's view by
// Build H's train page unit (op1f_chain_view, below), and this unit paints nothing. H3 adds the bus peak the train runs on,
// the refused pick's type for the page, shift + T3 on the train as the whole-chain bypass (every wagon onto its siding,
// the couplings remembered in the file) and the file's tag 92 with the remembered couplings as a 48th integer (a tag-91
// file of 47 integers still loads). H3b arms the hold only on a clean press (no turn of the knob in the quarter second
// before it: a knob pressed while it is turned fired holds the owner did not mean) and logs every hold, every press
// that armed none and every follow of the mirror's fx_active byte, the three paths that move a wagon by themselves.
// H4b (section 20.6) times the hold and the clean window by the core's cycle counter as milliseconds (every timer
// had counted GUI frames, and the train page's frame rate is not 58 a second for sure: a try on the unit found the hold
// long), shortens the window to 120 ms and logs the frame rate (the `chain clock:` line) for the read-out.
// H5 (section 21) adds the chain presets: a list in the stock browser's shape under shift + T3 (the whole-chain
// bypass of H3 gave up the key), a hold of shift + T3 saving the chain as a preset, the list loading, renaming and
// deleting; the store travels in the module's file as a tag-93 element; the screen is Build H's presets unit's.
// H5b (section 21.8): every text in the font's lowercase (the OS font's table is indexed by the character code and
// holds the letters at the lowercase codes; H5's capitals drew icons and question marks), the default name's maker
// no longer compares the name with its own slot (H5 named every preset chain 99), and the save shows: stock's save
// screen redrawn at the id 38 with the host's box and the preset's number, "saving" with the clock while shift + T3
// is held (from 200 ms; the save at 700 ms), "saved!" with the check for a second after any save.
// H6c (section 22.10): the record's document follows the mirrored wagon whenever the module puts another effect on
// stock's slot (mirror_document: fx_type, fx_params, fx_active and the type the chain knows the document by; H6b
// left the document at the browser's last effect, so the slots file and the effect page showed that effect's
// parameters), and the frame's follow of the slot's block is counted and, soon after a document write, logged.
// H6 (section 22) makes the presets files: thirty-two slots user/fx/01.json .. 32.json, one JSON object each (the
// name, the order, the four wagons with the effect's name, its coupling and its eight parameters; {} for an empty
// slot), written by stock's json file writer and read by its reader, scanned at the first file load and at every
// list open (a file whose time or size changed is read again, a missing file is made), the disk mode showing them
// as fx/NN.json (Build H's disk unit); the H5 presets of op1f.json's tag-93 element are moved into the first free
// slots once, and the element is written empty from then on. H6b (section 22.7): the folder is made with its
// trailing slash (createFolderRecursive makes the components that end in a slash: H6's user/fx made user alone, and
// every write failed its rename into the missing folder), every write's result is checked and counted, the H5
// element stays in op1f.json until its presets have landed in files, and the slots are sixty-four.
// H4 lifts the one-wagon-per-type rule (section 20): every module-built instance gets a private state region (512 KB
// of C heap 0, eight regions for the eight wagon slots of the two hosts) and the fixed state the H0 census found is
// redirected to it around the instance's process call on the audio thread: the delay's and cwo's pointer-table
// entries (0x84ad0700[0], 0x84ad06f8[0], read inside their process), the spring's and mother's region bases through
// the module words op1f_spring_base / op1f_mother_base that the three CALL.a stubs of build_h_regions.s load in place
// of stock's immediates, and nitro's three static words at 0x080266e8 copied in and out; the L1 buffers 0x11904004 and
// 0x11904604 are scratch filled and consumed within one call and need nothing, and grid's and phone's "addresses" of
// the census were fixed-point constants. Stock's own instances (the mirrored wagon's producer, the master effect's at
// index 1) keep stock's regions. Without the pool (the allocation refused) the H1 rule stands as before.
//
// The model (study section 3): four wagons, each bound to one knob for good (the colour travels with the wagon); a
// wagon carries one effect or none, coupled (its effect runs) or uncoupled (skipped, costing nothing); the chain
// runs in position order after the engine, inside the instrument's second stage, where stock ran its one effect.
//
// What stock does, as read for H1 (study sections 6 and 9):
//   * Both sound controllers (synth, vtable 0x8401364c; drum, 0x8400e88c) share the key-down handler 0x8c0cfe7c and
//     the key-up 0x8c0cf364; their shifted key-down (0x8c0cf904 / 0x8c0b6e1e) and encoder (0x8c0d5c10 / 0x8c0b7634)
//     handlers differ. The host is the word at this + 0xc (0 synth, else drum), the page at this + 0x28 (0 engine,
//     1 envelope, 2 effect, 3 lfo). The dispatchers 0x8c0b1ae8 (key-down), 0x8c0b1b58 (shifted key-down) and
//     0x8c0b1b8c (key-up) call the current controller's virtual with (this, event*) or (this, key), the key the
//     first word of the event (the handlers read nothing else of it), and run a fallback when the handler returns
//     0. The keys: T1..T4 = 6..9 (T3 = 8 sets page 2, and on page 2 toggles fx_active through the controller's
//     virtual at vtable + 0x50); the encoder handler gets (this, index + 4 while shift is held, delta). A knob's
//     physical press (blue to orange) arrives at key-down as the key 61..64 (at the shifted key-down while shift is
//     held) and its release at key-up as the same key; then, when the knob was not turned while pressed, the key
//     handler 0x8c0b1468 synthesizes a click: the key 54..57 at key-down (shifted by shift at the release) and at
//     key-up (section 10.3; H1 had the press and the click confused). Shift + T3 calls the virtual at vtable + 0x3c
//     (this, slot): the effect browser.
//   * Stock's effect is one slot per host: the type word 0x11904794[slot] (synth) / 0x119047b4[slot] (drum), the
//     eight parameter words at 0x119036e0 + 0x20 slot / 0x119039e0 + 0x20 slot (copied every block into the ctx
//     0x11904754 the effect reads), the fx_active byte at 0x84a0154c + slot / 0x84a0155c + slot, the producer
//     object in the slot 0x84a03c84, shared by the synth and the drum: 0x8d505390(0, type) nulls the slot pointer,
//     builds the type's object through the factory 0x8f011068 into the fixed storage 0x11906918, calls its init
//     (vtable + 0xc)(this, 0) and publishes the pointer; the second stages test the pointer for null, then the
//     fx_active byte, then call process (vtable + 8)(this, L bus 0x11902ba0, R bus 0x11902ca0, ctx). The GUI's pick
//     path 0x8f007bf8(index, type) is that build and nothing else.
//   * A sound slot's settings are a document the firmware keeps in memory: a record of 52 bytes for each slot
//     (0x080235dc + 52 slot for the synth, 0x0802377c + 52 slot for the drum) with the slot's number in its second
//     word and the JSON object in its third. The firmware's setters write a key of the document and see to it that
//     the slot's file is written: 0x8d4f3b9c(record, eight words) for the effect's parameters, each stored as the
//     word shifted right by sixteen, and 0x8d4f3c24(record, value) for the effect's on-off. A record's document is
//     put onto the sound by the fifth function of the record's table (0x8d4f635c for the synth and 0x8d4f4e2c for
//     the drum, in the words 0x8401f894 and 0x8401f870, at which this unit's two wrappers stand): the effect's type
//     from its name, the parameter words, the on-off byte and, for the slot that is played, the effect's object
//     built anew. The effect browser and the loading of a preset go the same way. A key the firmware does not know
//     is not kept in such a document from one start to the next, which is why the chain has a file of its own
//     (below). The effects' names come from the firmware's table at 0x8490e288, in the order 0 delay, 1 grid,
//     2 punch, 3 phone, 4 spring, 5 mother, 6 nitro, 7 cwo, 8 vocoder, 9 terminal, 10 fazer.
//
// H1's design:
//   * The module owns the whole chain. The start stubs (build_h_fx.s) hand stock a null producer, so stock's own
//     call is skipped; the end stubs call op1f_fx_chain_run(host), which runs the coupled wagons in position order
//     on the two buses. Wagon instances are built by the module through each type's constructor and init into its
//     own memory, except the "mirrored" wagon: the one stock's slot shows and edits (its type word, parameters and
//     fx_active byte, its effect page, its browser), whose instance is stock's own producer object. Tapping a wagon
//     makes it the mirror (stock's slot takes its type and parameters, stock's producer is rebuilt as the browser
//     does it) and opens stock's effect page for it, so every effect keeps its real page and knobs. Until the
//     frame hook has put a slot's chain together, the end stubs run stock's producer as stock would.
//   * One wagon per effect type (study 6.3: eight of the types keep state in fixed memory), and the delay and nitro
//     exclude each other (they share the L1 state 0x11904004): the H1 rule, lifted in H4 (section 20; the shared L1
//     word turned out to be scratch). A pick that would push the chain over the ceiling
//     (the summed per-type maxima of H1a, 200,000 cycles) is refused and shown.
//   * The chain is saved in the module's own file, user/op1f.json (H1e): an array of the tag and the sixteen slots'
//     chains (the mirror, the document's effect type the chain was last reconciled with, the order, then per knob
//     the type, the coupling and the eight parameters as stock's integers), read at the first reconcile and written
//     half a second after the last change, or at once when the shutdown countdown begins. The preset documents
//     cannot carry it: the boot sets each record's document from the slots file whole and then rebuilds it from the
//     known keys (0x8d4f787c, run by 0x8d4f5544 after every set), which the H1d read-out showed as `key none` at
//     every apply while the file held the key. The chain is reconciled against the record's document (H1d): after
//     stock applied a document (the wrappers on the two records' apply vtable words, H1b), when the module first
//     sees a slot and when the slot's type word changes under the module; the document's own fx_type is compared
//     with the type the chain was last reconciled with: equal means a stale document re-applied, and the chain
//     stands, its mirrored wagon written back into the slot; different means the browser picked (or a preset was
//     loaded), and the mirrored wagon takes the document's effect. A slot without a chain of its own gives the
//     document's effect on the blue wagon, the others empty. Each reconcile logs one line (the first forty).
//   * The train: T3 opens it (from any page, when the train unit's screen exists: op1f_train_available), T3 on it
//     opens the mirrored wagon's effect page, T3 on the effect page opens it again; a knob's turn picks the wagon's effect (the label at once, the instance after a 150 ms
//     rest), shift + turn moves the wagon, a tap (the click stock synthesizes at a release without a turn) opens
//     its page (the browser for an empty wagon), a hold (400 ms from the press) couples or uncouples it, with the
//     click after it swallowed, shift + tap randomizes its parameters with stock's own random-preset value function
//     (H1c), shift + hold resets them; a turn while pressed is a pick and cancels the hold, and a press within
//     120 ms of a turn arms no hold (H3b: a quarter second; H4b: the window and the hold in milliseconds of the core
//     clock, not frames); shift + T3 on the train opens the presets list with a tap and saves the chain as a new
//     preset with a hold (H5; H3's whole-chain bypass under that key is gone). The train closes when another page
//     key is pressed or the mode leaves the host.
//
// GUI thread: the four handlers, op1f_chain_frame (per frame), op1f_fx_patch_apply, op1f_chain_view. Audio thread: op1f_fx_chain_run
// (no logging, no division, no floats). Shared state is written by the GUI thread in whole words; the audio thread
// reads it once per block and tolerates a block of staleness.

#include "build_h_chain.h"
#include "build_i_lfo4.h"
#include "build_i_patch.h"
#include "build_q_quiet.h"
#include "op1f_wagon_art.h"                                 // 26: the picture a pack's effect offers for its wagon
#include "build_r6e_card.h"                                 // R5: level 8's list and runs beside levels 1 to 7's words; R14: base 35's layers (op1f_riding, the layer helpers)

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int i32;

typedef void (*LogFn)(int level, const char* file, int line, const char* format, ...);
typedef int (*EncoderFn)(void* self, int index, int delta);
typedef void (*ApplyFn)(void* descriptor);
typedef void (*ProcessFn)(void* self, int* left, int* right, void* ctx);
typedef void (*InitFn)(void* self, int index);
typedef void (*CtorFn)(void* storage);
typedef void (*ArrayCtorFn)(void* storage, int count, int size, void* ctor, void* dtor);
typedef void (*BuildProducerFn)(int index, int type);
typedef void (*SetActiveDocFn)(void* record, int value);
typedef void (*SetParamsDocFn)(void* record, const u32* words);
typedef int (*RandomParamFn)(int type, int index, int bias);     // 0x8d51233c: stock's random value for an effect parameter, the JSON integer in the low half
typedef void (*JsonToStringFn)(void* out_string, void* json);     // 0x8c084782: the json's text into a std::string (the data pointer at +0)
typedef int (*FxTypeOfNameFn)(void* string);                       // 0x8fca7b08: the effect type of a name, as the apply uses it
typedef int (*JsonBoolFn)(void* json);                              // 0x8c084b94
typedef int (*JsonSizeFn)(void* json);                              // 0x8c084c22
typedef void* (*JsonLookupFn)(void* json, const char* key);          // 0x8c085e84: the member, inserted when missing
typedef int (*JsonHasFn)(void* json, const char* key);               // 0x8c085068
typedef void* (*JsonGetFn)(void* json, const char* key);             // 0x8c084f74
typedef void* (*JsonAtFn)(void* json, int index);                   // 0x8c084ee0
typedef int (*JsonIntFn)(void* json);                                // 0x8c084840
typedef void (*JsonCtorFn)(void* json, int kind);                    // 0x8c085ba8(json, kind): a fresh value of that kind; 0 is null, which the first push turns into an array
typedef void (*JsonFromIntFn)(void* json, int value);                // 0x8c083b1c
typedef void (*JsonPushFn)(void* array, void* value);                // 0x8c085d54
typedef void (*JsonAssignFn)(void* target, void* value);             // 0x8c0845b8
typedef void (*JsonDtorFn)(void* json);                              // 0x8c0844e0
typedef int (*JsonReadFileFn)(const char* path, void* json);         // 0x8c0534d0: the file parsed into the json, non-zero on success
typedef int (*JsonWriteFileFn)(void* path_string, void* json);       // 0x8c053168: the json written to the path, a stock string object
typedef void (*StringCtorFn)(void* out, const char* text);           // 0x8c03e434: a stock string object from text

#define STOCK_LOG ((LogFn)0x8c053a20u)
#define STOCK_BUILD_PRODUCER ((BuildProducerFn)0x8d505390u)
typedef void (*OnMasterFn)(u32 on);
#define STOCK_ON_MASTER ((OnMasterFn)0x8d5042c0u)                  // 20: the master's effect switched on or off
#define STOCK_SET_ACTIVE_DOC ((SetActiveDocFn)0x8d4f3c24u)
#define STOCK_SET_PARAMS_DOC ((SetParamsDocFn)0x8d4f3b9cu)
#define STOCK_RANDOM_PARAM ((RandomParamFn)0x8d51233cu)
#define STOCK_ARRAY_CTOR ((ArrayCtorFn)0x8fcc76bcu)
#define STOCK_PATCH_APPLY ((ApplyFn)0x8d4e9724u)
#define STOCK_APPLY_SYNTH ((ApplyFn)0x8d4f635cu)
#define STOCK_APPLY_DRUM ((ApplyFn)0x8d4f4e2cu)
#define STOCK_JSON_LOOKUP ((JsonLookupFn)0x8c085e84u)
#define STOCK_JSON_HAS ((JsonHasFn)0x8c085068u)
#define STOCK_JSON_GET ((JsonGetFn)0x8c084f74u)
#define STOCK_JSON_AT ((JsonAtFn)0x8c084ee0u)
#define STOCK_JSON_INT ((JsonIntFn)0x8c084840u)
#define STOCK_JSON_CTOR ((JsonCtorFn)0x8c085ba8u)
#define STOCK_JSON_FROM_INT ((JsonFromIntFn)0x8c083b1cu)
#define STOCK_JSON_PUSH ((JsonPushFn)0x8c085d54u)
#define STOCK_JSON_ASSIGN ((JsonAssignFn)0x8c0845b8u)
#define STOCK_JSON_DTOR ((JsonDtorFn)0x8c0844e0u)
#define STOCK_JSON_TO_STRING ((JsonToStringFn)0x8c084782u)
#define STOCK_FX_TYPE_OF ((FxTypeOfNameFn)0x8fca7b08u)
#define STOCK_JSON_BOOL ((JsonBoolFn)0x8c084b94u)
#define STOCK_JSON_SIZE ((JsonSizeFn)0x8c084c22u)
#define STOCK_JSON_READ_FILE ((JsonReadFileFn)0x8c0534d0u)
#define STOCK_JSON_WRITE_FILE ((JsonWriteFileFn)0x8c053168u)
#define STOCK_STRING_CTOR ((StringCtorFn)0x8c03e434u)
// R5: the instruments' pick of an entry of the unit's effect list for a slot's record, as the list makes it: R0 the
// record (0x080235dc + 52 x slot for the synth, 0x0802377c + 52 x slot for the drum), R1 the entry's id; its two callers
// 0x8d4f6e4a and 0x8d4f6ea4 (1.7.3 0x8d4f7f9a, 0x8d4f7ff4) hand it those, and the list's pick then switches the
// controller's effect on (+0x4c). Nothing is answered. From base 28 on its head is the base's (W2): an id of a pack's
// effect makes the place ride it and the firmware picks the effect it stands on.
typedef void (*PickFn)(void* record, int id);
#define STOCK_PICK ((PickFn)0x8d4f398cu)
#define RD32(a) (*(volatile u32*)(a))
#define RD8(a) (*(volatile u8*)(a))
#define WR32(a, v) (*(volatile u32*)(a) = (u32)(v))
#define WR8(a, v) (*(volatile u8*)(a) = (u8)(v))

static const char LOG_FILE[] = "../src/main/op1f_chain.cpp";
static const char FILE_PATH[] = "user/op1f.json";             // 14 characters: short enough to live inside the string object, nothing to free
static const char FX_TYPE_KEY[] = "fx_type";
// 20: the two keys as one array of ours, one zero between them, so that the linker does not lay them out as two strings
// side by side with their padding.
static const char FX_KEYS[] = "fx_params\0fx_active";
#define FX_PARAMS_KEY (FX_KEYS)
#define FX_ACTIVE_KEY (FX_KEYS + 10)

enum { HOSTS = 3, SLOTS = 8, WAGONS = 4, TYPES = 11, NONE = -1, PARAMS = 8, CHAIN_TAG = 91, CHAIN_TAG_V2 = 92 };
// 20: the hosts are the synth (0), the drum (1) and the master (2, one chain: its slot is always 0). Their chains stand
// in arrays of CHAINS, by CI(host, slot).
enum { INSTRUMENTS = 2, MASTER_HOST = 2, CHAINS = INSTRUMENTS * SLOTS + 1 };
#define CI(h, s) ((u32)(h) * (u32)SLOTS + (u32)(s))
enum { CHAIN_INTS = 3 + WAGONS + WAGONS * (2 + PARAMS) };                  // 47: the H1e to H2 chain (the tag 91)
enum { CHAIN_INTS_V2 = CHAIN_INTS + 1 };                                   // 48: H3 adds the bypass's remembered couplings (the tag 92)
enum { BUS_SAMPLES = 64 };
enum { KEY_T1 = 6, KEY_T3 = 8, KEY_T4 = 9, KEY_CLICK0 = 54, KEY_PRESS0 = 61, PAGE_FX = 2, PAGE_LFO = 3 };
// H6h: the LFO's type words and parameter blocks beside the effect's, and the two descriptor
// tables the converter 0x8d510b64 reads as (min, max, step), six bytes per parameter, 48 per type; the static tables read as
// (0, 0, step) for every knob parameter, which the knobs' behaviour contradicts, so every knob turn on the effect and LFO pages
// is logged with the entry and the word before and after (H6h: the first twenty-four lines; H6i: a budget per knob and
// a range line when the knob rests, see stock_knob_turn).
static const u32 LFO_TYPE_ARRAY[HOSTS] = { 0x119035a0u, 0x119035c0u }, LFO_BLOCK[HOSTS] = { 0x119037e0u, 0x11903ae0u };
static const u32 FX_DESCRIPTORS = 0x840afe60u, LFO_DESCRIPTORS = 0x840af940u;
// The six LFO kinds' names are stock's own and are read where stock keeps them (packs L3; until then this unit carried
// them, in stock's order): six entries of eight bytes at 0x84d256c4, the name's address and the kind. That table is not in the image: one of the
// constructors the start code runs before main fills it (0x8fca6224, the word at 0x08002424 of the constructors' table;
// the walk is 0x8fcc4dd0, called at 0x11a00152 right before main). Stock's own lookup of a kind by its name, 0x8fca618c,
// walks the same six entries. This
// table says where each name's address stands. The effects' names come from stock's table 0x8490e288 (fx_name).
#define LFO_NAME_ENTRY(kind) ((const char* const*)(0x84d256c4u + 8u * (kind)))
static const char* const* const LFO_NAMES[6] = { LFO_NAME_ENTRY(0), LFO_NAME_ENTRY(1), LFO_NAME_ENTRY(2), LFO_NAME_ENTRY(3), LFO_NAME_ENTRY(4), LFO_NAME_ENTRY(5) };
#define RD16(a) (*(volatile u16*)(a))
// 20: the master's train is held to MASTER_CEILING: its wagons run in the card's stage before the master's effect and
// in the layer's process after it, each of which declares 84,000 cycles, and the base switches either off when eight
// of its calls in a second each take more than twice that (168,000).
enum { MASTER_CEILING = 160000 };
enum { CEILING_CYCLES = 200000, BLOCK_CYCLES = 580500, REST_FRAMES = 9, SAVE_DELAY_FRAMES = 30, FLASH_FRAMES = 60, PRINT_FRAMES = 232 };
enum { HOLD_MS = 400, CLEAN_MS = 120, CYCLES_PER_MS = 400000 };
// H5 (section 21): the chain presets, a list at the screen id 37 (85 until H6c; H6d moved it below the power popup's 82) under shift + T3.
enum { PRESETS = 64, NAME_CHARS = OP1F_PRESET_NAME, PRESET_INTS = NAME_CHARS + CHAIN_INTS_V2, ROOT_TAG_V3 = 93, LIST_ROWS = OP1F_PRESET_ROWS, FLASH_MS = 1000 };   // 64 slots (H6b; H5 and H6 had 32); the file's root tag 93 carries the presets as the seventeenth element (91: none)
enum { FLASH_NONE = 0, FLASH_SAVED = 1, FLASH_DELETED = 2, FLASH_FULL = 3 };
enum { SAVE_SHOW_MS = 200, SAVE_HOLD_MS = 700, SAVED_MS = 1000 };                 // H5b: shift + T3 held: the save screen from 200 ms, the save at 700 ms, the confirmation for a second
enum { SAVE_NONE = OP1F_SAVE_NONE, SAVE_SAVING = OP1F_SAVE_SAVING, SAVE_SAVED = OP1F_SAVE_SAVED };   // the save screen's states (the header's, for the presets unit)
// H6 (section 22): the presets as files, one per slot; since R2 in the pack's own folder, the first of its card (user/pf/fx/NN.json has 18 characters: past a stock string's own buffer, whose text is freed after the write).
enum { PRESET_FORMAT = 1, JSON_OBJECT_KIND = 7, JSON_STRING_KIND = 4, JSON_BOOL_KIND = 5 };
static const char KEY_FORMAT[] = "op1f_fx_preset", KEY_NAME[] = "name", KEY_ORDER[] = "order", KEY_WAGONS[] = "wagons", KEY_FX[] = "fx", KEY_ON[] = "on", KEY_PARAMS[] = "params";
static const char KEY_RIDES[] = "rides";                                          // R5: a pack's effect's wagon: the unit's effect it stands on, behind the three
static const char KEY_KEPT[] = "kept";                                            // 19: a pack's effect's wagon: its kept text as integers, the length first
static const char KEY_GAIN[] = "gain";                                            // R36: the preset's autogain amount, at its top level, only above 0
typedef int (*FileSizeFn)(const char* path);                                      // 0x8c051f9c: the file's size, -1 when it is not there
typedef u32 (*FileMtimeFn)(const char* path);                                     // 0x8fcbc350: the file's modification time, 0 when it is not there
typedef void (*JsonFromCstrFn)(void* json, const char* text);                     // 0x8c084430: the value becomes a string copied from the text (the kind 4)
typedef void (*JsonFromBoolFn)(void* json, int value);                            // 0x8c083aec: the value becomes a bool (the kind 5)
#define STOCK_FILE_SIZE ((FileSizeFn)0x8c051f9cu)
#define STOCK_FILE_MTIME ((FileMtimeFn)0x8fcbc350u)
#define STOCK_JSON_FROM_CSTR ((JsonFromCstrFn)0x8c084430u)
#define STOCK_JSON_FROM_BOOL ((JsonFromBoolFn)0x8c083aecu)
enum { KNOB_BLUE = 0, KNOB_OCHRE = 1, KNOB_GREY = 2, KNOB_RED = 3 };
static const char ALPHABET[] = " abcdefghijklmnopqrstuvwxyz0123456789-.";          // the rename editor's letters, in the font's lowercase (the OS font keeps the capitals' shapes at the lowercase codes; the uppercase codes are icons: H5b)
enum { ALPHABET_COUNT = 39 };
// R14: the screens come and go by the base's pages (the input unit's frame: op1f_layer_page, op1f_page_show), so no
// screen request of the firmware's is made here any more (fx train 17's STOCK_REQUEST_SCREEN, from the key thread and
// masked from the frame).
extern "C" int __attribute__((weak)) op1f_presets_available() asm("op1f_presets_available");   // Build H's presets unit (H5): the list screen exists
// R2: the pack's card (written by tools/pack_build.py from the recipe), whose first folder holds the presets; the copy
// of the presets of user/fx/ into it (build_r2_move.cpp), which says whether the store may be used. R14: fx train 17's
// page step (op1f_train_page_now, op1f_train_seen, op1f_train_show_again) is gone with its key handlers.
extern "C" const Op1fCard op1f_card_fx_train asm("op1f_card_fx_train");
extern "C" int op1f_r2_move_done(void) asm("op1f_r2_move_done");
enum { PRESETS_FOLDER = 0, PATH_ROOM = 40, SHUT_LINES = 16, REMOVE_LINES = 16, NOTE_KEY_FIRST = 13, NOTE_KEY_LAST = 53 };
// R14: the layer "train" is the card's ask 2; a place is 0 to 7 a synth slot, 8 + slot a
// drum slot, 16 the master. A ride start after a load: no sooner than RIDE_DELAY_FRAMES frames on, again at the next
// frame on OP1F_NOT_NOW up to RIDE_TRY_FRAMES frames after it was first due (lfo 12's rule). The flag "kept, not riding"
// rides on the 48th integer. The page a key wishes (op1f_train_take_page). The keys whose down this unit took.
enum { TRAIN_ASK = 2, PLACES = INSTRUMENTS * SLOTS, RIDE_DELAY_FRAMES = 5, RIDE_TRY_FRAMES = 120, RIDE_LINES = 40, FLAG_NOT_RIDING = 256 };
enum { TRAIN_STAGE_ASK = 3, MASTER_PLACE = OP1F_PLACE_MASTER, MASTER_FILE_TAG = 101 };                       // 20: the card's stage before the master's effect; the master's place (16)
enum { TAKE_NONE = 0, TAKE_OWN = 1, TAKE_UNIT = 2, TAKE_HOSTED = 4, KEYS_KEPT = 96 };   // 19: TAKE_HOSTED + knob (4 to 7): the page of the pack's effect on that wagon
enum { PLACE_RETRY_FRAMES = 32, WHICHES = 2 * WAGONS };                                   // 20: a place the base refused is told again this many frames on; 20: the card's eight `which` (rack_which)
static struct {                                                                      // 20: the hosted pages (the display thread's); 20: by `which`, which the synth and the drum share
    u32 told[WHICHES];                                                               // the place op1f_rack_place was last told for the `which`, + 1; 0 none (OP1F_PLACE_NONE)
    char told_name[WHICHES][16];                                                     // the effect it was told for
    int refused[WHICHES];                                                            // op1f_rack_place's answer when it refused the last told (the base holds none of it), else 0
    u32 refused_at[WHICHES];                                                         // the frame of that refusal: tried again PLACE_RETRY_FRAMES on
    u32 clicks, pages, changes, place_calls, place_lines, page_lines, place_refusals;
    int said_page;                                                                   // the last refusal of op1f_rack_page said (a line at each new one)
} hp;
extern "C" volatile unsigned op1f_train_rides asm("op1f_train_rides");
volatile unsigned op1f_train_rides;                                                  // the frame's op1f_riding(card, TRAIN_ASK): bit n for place n (16 the master)
static u32 place_of(int host, u32 slot) { return host == MASTER_HOST ? (u32)MASTER_PLACE : (u32)host * (u32)SLOTS + (slot & 7u); }   // 20
static int place_rides(int host, u32 slot) { return (int)((op1f_train_rides >> place_of(host, slot)) & 1u); }
// 20: a wagon's place of the card's own (op1f_rack_ready's `which`, eight a pack): the knob for the synth and the drum,
// which share 0 to 3 (one instrument plays at a time: the frame makes ready the places of that one alone), 4 + the knob
// for the master. 18 had 4 x host + knob.
static u32 rack_which(int host, int knob) { return host == MASTER_HOST ? (u32)(WAGONS + knob) : (u32)knob; }
static struct {                                                                      // the ride starts a load makes due (the display thread's, but `due` read by the key thread's flag)
    u8 due[PLACES], no_flag[PLACES];                                                 // a start is due; one was given up (no flag until the place rides or loads again)
    u32 due_at[PLACES], first_due[PLACES];                                           // the frame it is due at; the frame it was first due at
    u32 next, lines, started, given_up, others;                                      // where the next walk starts; the lines; the starts, give-ups, places found on another effect
    int in_frame;                                                                    // op1f_chain_frame is running: a load now is a load of this frame
} rd;
static u8 ride_began[HOSTS];                                                         // bit s: the host's slot s began to ride "train" at this frame (rides_frame, for frame_host; the display thread's)
// 20: what the train unit's page step last saw of the master's train over the mixer (build_r6b_train.cpp), and the
// frames in a row the mixer has shown no page of this pack while the master's train is open.
extern "C" int __attribute__((weak)) op1f_train_seen(int host) asm("op1f_train_seen");
enum { TRAIN_SEEN_AWAY = -1, TRAIN_SEEN_NONE = 0, TRAIN_SEEN_OURS = 1, TRAIN_SEEN_TRAIN = 2, GONE_FRAMES = 30 };
static int master_away_frames;
static volatile int take_page;                                                       // the page a key wished (TAKE_...), for op1f_train_take_page
static u32 down_taken[KEYS_KEPT / 32];                                               // the keys whose down op1f_train_key took: their up is this unit's
static struct {                                                                      // R2: the store's own words beside the elder's
    volatile u32 owed;                                                               // a scan asked while the store was shut: 1, or 2 for a forced one
    volatile u32 removing[2];                                                        // the slots whose file is to be taken off the disk, a bit each
    u32 dropped;                                               // removals dropped because the base answered not now (the disk mode open)
    volatile u32 shut_writes, shut_deletes;                                          // saves and renames, and deletes, that wrote nothing while the store was shut
    u32 said_writes, said_deletes, shut_lines;                                       // what the frame call has said of them
    u32 removed, remove_failures, remove_lines;
} r2;
static int removal_owed(int slot) { return (int)((r2.removing[slot >> 5] >> (slot & 31)) & 1u); }
                  // H4b: the hold and the clean window in milliseconds of the core clock (400 MHz, the measurement unit's time base; H1 to H4 counted 23 frames for the hold and H3b 15 for the window)
enum { SWALLOW_FRAMES = 10, INIT_WAIT_FRAMES = 300 };                                // the click after a hold; the wait for a record's document at boot
enum { OBJECT_BYTES = 512 };
// H4 (section 20): the fixed state outside a producer's object, per type, and the private region a module instance gets.
enum { REGION_BYTES = 512 * 1024, REGION_COUNT = INSTRUMENTS * WAGONS, REGION_ALIGN = 32, REGION_HEAP = 0 };   // 4 MiB of C heap 0 (32 MiB, 1.4 MiB in stock's use); 19: the master's four are a block of their own
enum { STATE_NONE = 0, STATE_TABLE_DELAY = 1, STATE_TABLE_CWO = 2, STATE_BASE_SPRING = 3, STATE_BASE_MOTHER = 4, STATE_STATIC_NITRO = 5 };
static const u8 STATE_KIND[TYPES] = { STATE_TABLE_DELAY, STATE_NONE, STATE_NONE, STATE_NONE, STATE_BASE_SPRING, STATE_BASE_MOTHER, STATE_STATIC_NITRO, STATE_TABLE_CWO, STATE_NONE, STATE_NONE, STATE_NONE };
static const u32 REGION_USED[TYPES] = { 176400, 0, 0, 0, 58272, 0x42318, 0, 262144, 0, 0, 0 };   // the bytes of its region a type writes, cleared at the build: the delay's 44,100-word line, the spring's 58,272, the mother's 0x42318, cwo's 128K halfwords
static const u32 DELAY_TABLE = 0x84ad0700u, CWO_TABLE = 0x84ad06f8u;             // the pointer tables the two read inside process (entry 0; stock's entries point at its two 512 KB regions 0x84ad02c4 / 0x84b502c4)
static const u32 NITRO_STATIC = 0x080266e8u;                                      // the static struct nitro's inner process keeps in L2: the words 0..2 move (the envelope follower), 4 and 5 are constants set once
static const u32 MOTHER_REGION_CTOR = 0x8d507338u;                                // constructs a mother region as the boot constructs stock's two (two sub-blocks: the positions and a 32 KB clear each)
static const u32 SPRING_BASE_STOCK = 0x84ab3fb0u, MOTHER_BASE_STOCK = 0x8402960cu;
enum { NITRO_STATIC_WORDS = 3 };
typedef void* (*HeapMallocFn)(int heap_index, u32 size);                          // 0x8fcc5a68 (build_b_cache.cpp)
typedef void (*RegionCtorFn)(void* region);
#define STOCK_HEAP_MALLOC ((HeapMallocFn)0x8fcc5a68u)
typedef void (*FreeFn)(void* block);                                               // 0x8d4e63cc: the match of 0x8d4e63bc, the allocator stock's strings use
#define STOCK_FREE ((FreeFn)0x8d4e63ccu)
extern "C" volatile u32 op1f_spring_base asm("op1f_spring_base");                  // read by the stubs of build_h_regions.s in place of stock's immediates
extern "C" volatile u32 op1f_mother_base asm("op1f_mother_base");
volatile u32 op1f_spring_base = SPRING_BASE_STOCK;
volatile u32 op1f_mother_base = MOTHER_BASE_STOCK;
// For other packs (R61, fx train 28): both words are exported from version 28 on and keep their names and this
// meaning. Each is the address the unit's spring (op1f_spring_base) or mother (op1f_mother_base) process takes its
// state from: stock's own region while no instance of a pack runs. A pack declares them weak, so that it loads
// without fx train. A pack may set one only on the audio thread, around one call of that process, to a region of
// its own, and puts the value it saved back right after the call, as run_live does below (stock's own instances,
// the mirrored wagon's and the master effect's, read the word too and must find stock's region). Sizes, as this
// file sizes its instances' regions: a region is REGION_BYTES = 512 KiB, 32-byte aligned, of which the spring writes
// the first 58,272 bytes and the mother the first 0x42318 (270,104); both are cleared over those bytes when the
// instance is built, and a mother region is then constructed as the boot constructs stock's two (MOTHER_REGION_CTOR
// above, called with the region's address).
static const u32 MODE_GUI = 0x84d21088u, MODE_AUDIO = 0x11902da4u, FX_PRODUCER = 0x84a03c84u, STOCK_CTX = 0x11904754u;
static const u32 L_BUS = 0x11902ba0u, R_BUS = 0x11902ca0u, FX_NAME_TABLE = 0x8490e288u;
static const u32 BASE_MODE = 0x8400f978u;                       // 20: the base's mode word (3 the mixer, 8 the list of effects over it)
enum { MODE_MIXER = 3, MODE_LIST = 8 };
static const u32 POWER_POPUP_SHOWN = 0x84c9b3e4u;             // the power popup's byte: 1 while the countdown popup is on the screen (set by 0x8fc6144c, cleared by 0x8fc61438)

struct HostAddr {
    u32 slot_word, built_slot, type_array, param_block, fx_active, patch_table;
    u32 key_down, key_shift, key_up, encoder;                 // stock's handlers (R14: only the encoder is called, for the turns the module leaves alone)
};
static const HostAddr HOST[HOSTS] = {
    { 0x11904704u, 0x84a01524u, 0x11904794u, 0x119036e0u, 0x84a0154cu, 0x080235dcu, 0x8c0cfe7cu, 0x8c0cf904u, 0x8c0cf364u, 0x8c0d5c10u },
    { 0x11904708u, 0x84a01528u, 0x119047b4u, 0x119039e0u, 0x84a0155cu, 0x0802377cu, 0x8c0cfe7cu, 0x8c0b6e1eu, 0x8c0cf364u, 0x8c0b7634u },
    // 20: the master. No slot words (one chain), its type word, its eight words (which its block hands its effect), its
    // on byte; no record, no controller of its own (the mixer's keys come through the card's input function).
    { 0, 0, 0x11902e24u, 0x11903be0u, 0x84a0156cu, 0, 0, 0, 0, 0 },
};
static const u32 MASTER_PRODUCER = 0x84a03c88u;                 // 20: the master's effect object, index 1 of the effect objects

// R6b (M1): the knob walks the unit's list's order (21: order_next and order_prev, below); fx train 14 walked the
// factory catalog's fx_types order of the unit's eleven here (vocoder left out, then the packs' effects past the end),
// which its comment called the browser's order. The firmware's enumeration: 0 delay, 1 grid, 2 punch, 3 phone, 4 spring,
// 5 mother, 6 nitro, 7 cwo, 8 vocoder, 9 terminal, 10 fazer.
enum { TYPE_DELAY = 0, TYPE_NITRO = 6, TYPE_VOCODER = 8, TYPE_TERMINAL = 9, TYPE_FAZER = 10 };
static const u32 FAZER_SHOWN = 0x8401f0f4u;                // the byte the unit's list's builder reads: not 0 while fazer is unlocked (it is shown)
static const u32 CTOR[TYPES] = { 0x8d5061fcu, 0x8d508984u, 0x8d50f8f0u, 0x8d511ac8u, 0x8d517c84u, 0x11a071bau, 0x8d50822cu, 0x8d50256cu, 0, 0, 0x8d510616u };
static const u32 COST_MAX[TYPES] = { 22400, 53000, 83100, 47400, 49600, 44300, 40800, 44500, 0, 36300, 16800 };   // H1a, cycles per block
static const short DEFAULTS[TYPES][PARAMS] = {                                                                     // content/op1_factory.json, fx_types[].default_params
    { 8000, 8000, 8000, 8000, 0, 0, 0, 0 }, { 8000, 8000, 18000, 18000, 8000, 8000, 8000, 8000 }, { 6000, 15000, 20000, 28000, 8000, 8000, 8000, 8000 },
    { 8000, 8000, 8000, 16000, 8000, 8000, 8000, 8000 }, { 8000, 15000, 2000, 20000, 8000, 8000, 8000, 8000 }, { 17000, 0, 17000, 17000, 0, 0, 0, 0 },
    { 500, 0, 10500, 16000, 0, 0, 0, 0 }, { 5000, 8192, 16384, 32767, 0, 0, 0, 0 }, { 16384, 16384, 16384, 11253, 0, 0, 0, 0 },
    { 18203, 13235, 8091, 32767, 0, 0, 0, 0 }, { 7802, 20560, 9322, 21695, 0, 0, 0, 0 } };

struct Wagon { i32 type; i32 coupled; u32 params[PARAMS]; };
struct Stat { u32 sum, count, max; };
struct Live {                                                  // a module-built instance, one per host and knob
    void* volatile obj;                                        // the audio thread reads this once per block
    u32 ctx[PARAMS];                                           // the eight parameter words the instance reads
    i32 type;                                                  // the type built, or NONE
    u32 which;                                                 // the buffer in use
    u32 buf[2][OBJECT_BYTES / 4];
    u8* region;                                                // H4: the instance's private state region (REGION_BYTES), or 0 without the pool
    u32 nitro_state[NITRO_STATIC_WORDS];                       // H4: a nitro instance's copy of the static words, swapped in around its call
    volatile int kind;                                         // H4: the state kind of the built type (written before obj; the audio thread reads it after obj)
    // R5: a wagon with a pack's effect. Its `obj` is a word of zeros of this unit's (rack_token), so that the LFOs'
    // fx side turns its words as it turns any wagon's; nothing is ever called through it.
    volatile u32 rack;                                         // 0: no pack's effect (the object runs); RACK_SILENT: one that plays nothing now; else its id, ready at the wagon's place
    volatile u32 fresh;                                        // the next run tells the effect it starts anew (the chain rebuilt, the effect put on the wagon)
    volatile u32 tails;                                        // the effect rings out while its wagon is uncoupled (OP1F_EFFECT_TAILS)
    char rack_name[16];                                        // the pack's effect this Live was set up for, "" for none (the display thread's)
};
struct Json { u32 words[4]; };                                 // a stock json value is 12 bytes; 16 for alignment

// R5: the effects of other packs on the wagons (level 8). A wagon's type stays the unit's effect the pack's stands on;
// its name is kept here, "" for an effect of the unit's own. The type 32 + that effect stands for such a wagon in the
// chain file and an instrument's integers, with the names in a tail of their own (the tag 99, then four integers a
// knob, four characters each, the first in the low byte); a preset file names it, with `rides` beside.
enum { RACK_NAME = 16, RACK_TYPE = 32, RACK_TAG = 99, RACK_WORDS = 4, RACK_INTS = 1 + WAGONS * RACK_WORDS, RACK_SILENT = 1, RACK_LINES = 40,
       RESTORE_FRAMES = 2, HOLD_LINES = 8 };
static char rack_name[CHAINS][WAGONS][RACK_NAME];
// 19: a wagon's kept text, the settings its pack's effect wrote for it through the base (op1f_rack_kept): a JSON object
// of at most OP1F_HOSTED_KEPT_MOST bytes, "" for none; kept_name the effect it was kept for (a text counts only while
// the wagon carries that effect: kept_of). In the files behind the names' tail: the tag 100, then for each knob the
// text's length and its characters, four an integer, the first in the low byte (KEPT_TAG). A preset's wagon: the
// member `kept`, the same integers from the length on.
enum { KEPT_TAG = 100, KEPT_BYTES = OP1F_HOSTED_KEPT_MOST, KEPT_ROOM = KEPT_BYTES + 1, KEPT_WORDS = (KEPT_BYTES + 3) >> 2,
       KEPT_INTS_MOST = 1 + WAGONS * (1 + KEPT_WORDS), KEPT_LINES = 8 };
static char kept_text[CHAINS][WAGONS][KEPT_ROOM];              // 20: per chain, CI(host, slot), the master's too
static char kept_name[CHAINS][WAGONS][RACK_NAME];
static char told_kept[WHICHES][KEPT_ROOM];                     // the text the base holds for the `which` (handed by op1f_rack_place, or answered by op1f_rack_kept)
static struct {
    u32 answers, stored, refused, odd, skipped, stored_lines, refused_lines, odd_lines, load_lines;
    volatile u32 load_refused;                                 // texts of a train or a sound loaded that passed the room (any thread; said by the frame)
    u32 load_said;
} kp;
static void kept_drop(int host, u32 slot, int k) {             // the wagon's effect changed: its text goes
    kept_text[CI(host, slot)][k][0] = 0;
    kept_name[CI(host, slot)][k][0] = 0;
}
static u32 rack_token[HOSTS][WAGONS];                          // the words of zeros the pack's wagons' Lives point at
static const Op1fRackEntry* volatile rack_entries;             // the base's list, taken once given (the same from the first frame to the end)
static volatile u32 rack_entry_count;
static volatile u32 mirror_ride_id[HOSTS], mirror_ride_slot[HOSTS];   // the frame's op1f_rack_at for the slot on the screen: the id the place rides (0 none), and the slot
static struct {                                                // the first wagon's own values put back after the unit's pick gave the effect its start values
    int due, slot, keep, coupled;
    u32 frame;
    u32 params[PARAMS];
} restore[HOSTS];
static struct {
    u32 builds, silent_lines, ride_lines, rides, hold_offs, hold_lines, converts;
    volatile u32 runs[HOSTS], refused[HOSTS];                  // the audio thread's counts: runs the base took, runs it did not
    char said[HOSTS][WAGONS][RACK_NAME];                       // the name each Live's state was last said for
    char refused_name[HOSTS][RACK_NAME];                       // the pack's effect a refused pick named, "" for one of the unit's
    int said_how[HOSTS][WAGONS];
    u8 no_room[HOSTS][WAGONS];                                 // 20: the base would not make this wagon's pack's effect ready: silent until a restart (1 for want of room, 2 another answer); the frame's
} rk;

static Wagon wagons[CHAINS][WAGONS];
static volatile u32 order_word[CHAINS];                        // byte p = the knob at position p; written whole
static volatile u8 mirror[CHAINS];                             // the knob stock's slot shows
static i32 doc_type[CHAINS];                                   // the document's effect type the chain was last reconciled with
static u8 known[CHAINS];                                       // the slot's chain is the module's own (from the file, or made in this session)
static int file_loaded;
static int keep_h5_presets;                                    // H6b: the H5 presets element is written back as read while its presets could not become files
static Json h5_presets;
enum { JSON_ARRAY_KIND = 6 };                                  // the kind byte (json + 4) of an array: the list walk of the size getter's table (H1g; H1f had learnt 0, the null a fresh value starts as)
static u8 initialised[CHAINS];
static u8 bypass_mask[CHAINS];                                 // H3: the couplings shift + T3 parked, 1 << knob; always 0 since H5 (a file's mask re-couples at the load)
static struct {                                                // H6: the presets store, one slot per file user/fx/NN.json, shared by both hosts
    u8 used[PRESETS];                                          // the slot's file holds a preset
    char name[PRESETS][NAME_CHARS + 1];                        // per slot, in the font's lowercase
    int values[PRESETS][CHAIN_INTS_V2];                        // per slot: a tag-92 chain (chain_values); the mirror and the document type are the slot's own at the load
    u32 mtime[PRESETS];                                        // the file's time at the last read
    int size[PRESETS];                                         // and its size (a changed file is read again at the next scan)
    int order[PRESETS];                                        // the used slots in slot order: the list's rows
    int count;                                                 // used slots
    int scanned;                                               // the folder was scanned once (the first file load)
    char rack[PRESETS][4][16];                                 // R5: per slot and knob, the pack's effect's name of a wagon whose type in `values` is 32 + the effect it stands on
    char kept[PRESETS][WAGONS][KEPT_ROOM];                     // 19: per slot and knob, the kept text of that pack's effect, "" for none
    u8 gain[PRESETS];                                          // R36: per slot, the autogain's amount (the member "gain"), 0 for none
} presets;
static struct {                                                // H5: the list's state
    int open[HOSTS], cursor[HOSTS], first[HOSTS], editing[HOSTS], caret[HOSTS];
    int loaded_slot[HOSTS];                                    // the slot the chain was loaded from or saved as, or -1 (H6: a slot, not a row)
    char buffer[HOSTS][NAME_CHARS + 1];                        // the rename editor's text
    int flash_kind, flash_slot, flash_until_ms;                // one row's word for a second: saved, deleted, list full (the row of that slot)
    int pending_delete_slot;                                   // the slot emptied when its deleted flash ends, or -1
    int t3_pressed[HOSTS], t3_ms[HOSTS], t3_acted[HOSTS];      // shift + T3 held: the save after HOLD_MS, else the tap at the release
    int pressed[HOSTS][WAGONS], press_ms[HOSTS][WAGONS], acted[HOSTS][WAGONS], swallow_until[HOSTS][WAGONS];   // the knobs on the list (the red hold deletes)
    int keep_loaded;                                           // mark_dirty leaves `loaded` alone while a preset is saved, loaded, renamed or deleted
    int save_state, save_host, save_slot, save_ms;             // H5b: the save screen: SAVING from 200 ms of the hold (save_ms the press), SAVED for a second after a save (save_ms the save); the slot shown as its number
    char row_text[LIST_ROWS][NAME_CHARS + 1];
    char wagon_text[WAGONS][NAME_CHARS + 6];
    char cell_text[NAME_CHARS][2];
    u32 opens, saves, loads, deletes, renames;
    u32 mirror_moves;                                          // H6g: loads that moved the mirror to a loaded effect (the mirrored knob's wagon was empty)
    u32 scans, rereads, writes, write_failures, migrated, folder_made;   // H6: the files (H6b: the failed writes counted)
} ls;
static volatile u32 bus_peak[HOSTS];                           // H3: the instrument bus's largest sample since the frame last read it (the audio thread writes, the frame clears)
static i32 stock_type_seen[CHAINS];                            // the slot's type word at the last look
static u32 memory[CHAINS][WAGONS][TYPES][PARAMS];               // each wagon's parameters per effect it carried
static u8 memory_set[CHAINS][WAGONS][TYPES];
#if defined(__has_include)
#if __has_include("build_fm3_live_fast.s")
#include "build_fm3_live_fast.s"
#endif
#endif
#ifdef OP1F_FX_TRAIN_LIVE_FAST
// FM3, a measure only (packs/fm3/fx train.json, which names build_fm3_live_fast.s and so turns this on; off in every
// other build, whose bytes stay as they were): every Live is reached through live_where, which starts at the pack's own
// array and is moved once to the card's memory ask `live` when the base has given fast memory (live_move_frame).
static Live live_home[HOSTS][WAGONS];
static Live (*live_where)[WAGONS] = live_home;
#define live live_where
static_assert(sizeof(live_home) == 13392, "packs/fm3/fx train.json's ask `live` is 13392 bytes");
#else
static Live live[HOSTS][WAGONS];
#endif
static u8* region_pool;                                       // H4: the heap-0 block the regions are cut from (0 when refused)
static int regions_ready;
static u8* master_pool;                                        // 20: the master's four regions, a block of their own (0 when refused)
static int master_regions_ready;
static int regions_for(int host) { return host == MASTER_HOST ? master_regions_ready : regions_ready; }
static struct { volatile u32 before, after, no_stage; } master_stat;   // 20: what the master's train ran this period (the audio thread counts, the frame's line reads and clears)
static volatile int chain_ready[HOSTS];
static volatile Stat chain_stat[HOSTS];
static volatile Stat wagon_stat[HOSTS][WAGONS];

static struct {
    u32 frames;
    int print_countdown;
    int train_open[HOSTS];
    int current_slot[HOSTS];                                   // the slot whose chain is live, or -1
    u32 ms, last_cycles, cycle_acc;                            // H4b: milliseconds of the core clock since the first frame, from the CYCLES deltas between frames
    u32 frames_at_clock, ms_at_clock;                          // H4b: the last `chain clock:` line's frame count and time
    int pressed[HOSTS][WAGONS], press_ms[HOSTS][WAGONS], press_shift[HOSTS][WAGONS], acted[HOSTS][WAGONS];   // H4b: the press timed in milliseconds
    int swallow_until[HOSTS][WAGONS];                          // the click that follows a hold is not a tap
    int hold_armed[HOSTS][WAGONS];                             // H3b: the press was clean (no turn of the knob in the quarter second before it)
    int last_turn_ms[HOSTS][WAGONS];                           // H3b: the knob's last encoder step on the train (H4b: in milliseconds)
    int pending_type[HOSTS][WAGONS], pending_since[HOSTS][WAGONS];   // a pick waiting for the knob's rest
    int push_pending[HOSTS];                                   // the mirror's pick waiting for the rest
    int dirty[HOSTS], dirty_since[HOSTS];
    int flash_until[HOSTS];
    int turn_knob[HOSTS], turn_frame[HOSTS];                   // the knob last turned on the train, for the page's card (H2)
    int turn_move[HOSTS];                                      // that turn was a move (H3: the page's hop)
    int refused_knob[HOSTS], refused_type[HOSTS];              // the pick that did not fit, shown during the flash (H3)
    u32 picks, moves, taps, holds, randoms, resets, refusals, saves, loads, adopts, builds, page_opens, train_opens, mirror_syncs, bypasses;
    u32 inits, swallowed, reconciles, restores;
    u32 turn_presses, follows;                                 // H3b: presses that armed no hold; the mirror's coupling following stock's fx_active byte
    u32 diag_lines;                                            // reconcile log lines printed (the first forty)
    u32 doc_writes, doc_lines, doc_ms;                         // H6c: the record's document rewritten for the mirror (the lines printed, the first twenty-four; the time of the last)
    u32 knob_turns, turn_lines[2], range_lines, row_mask[2];   // H6h, H6i: knob turns on the effect and LFO pages passed to stock; the per-turn lines printed (effect, LFO), the range lines, the descriptor rows printed (a bit per type)
    u8 probes_full;                                            // H6i: the table of knobs is full and its line is printed
    u32 clamps, ghosts, value_lines, rows_next;                // H6j: stored parameters held to their knob's range, ghost delays taken as empty, their lines (the first twenty-four), the next descriptor row of the boot's print
    u32 param_follows, early_follows, param_lines;             // H6c: the mirrored wagon's parameters following the slot's block; those within two seconds of a document write (the first twenty-four logged)
    u32 lfo4_carried;                                          // J5f: sounds whose LFOs the chain file held while the LFO unit was away, carried to the next save
    char line[200];
    QuietGate quiet;                                           // Q1: the gate of the periodic lines (build_q_quiet.h); the last field, so that no other field's place moved
} st;

extern "C" u32 op1f_fx_t0[HOSTS] asm("op1f_fx_t0");          // the start stubs' stamps (build_h_fx.cpp)
extern "C" u32 __attribute__((weak)) op1f_fx_voices asm("op1f_fx_voices");   // Q1 (build_h_fx.cpp): what the synth stage's own records counted in the last period, 0 while no synth voice sounds
extern "C" void __attribute__((weak)) op1f_lfopage_frame() asm("op1f_lfopage_frame");     // Build I's LFO page unit (I2, I3): the LFO pages' wagon marker, every frame
extern "C" void __attribute__((weak)) op1f_lfo4_block(int host) asm("op1f_lfo4_block");   // build_i_lfo4.cpp (I5, I6): the three other LFOs' fx-side calls, first in the chain's run
extern "C" void __attribute__((weak)) op1f_lfo4_frame() asm("op1f_lfo4_frame");           // build_i_lfo4.cpp: its frame work on the GUI thread (the instances built, the holds, the log)
// X7 (fx train 29): the base's word, not 0 while it renders an extra sound (the extra's sound + 1) inside the audio
// block. The train's state is the sound on the screen's, so on an extra op1f_fx_chain_run and lfofx_apply do what the
// unit would do and nothing of their own. Weak: on a base without it the address is 0 and nothing changes. The PC's
// harnesses (OP1F_HOST) get a word of the unit's own here, 0 unless a test sets it.
// The type is the one the base's header gives the name since base 59's part is in open-field's main (read only for a
// pack): another type here does not build beside it. A test that wants a value other than 0 puts a word of its own in
// the two host lines' place.
#ifdef OP1F_HOST
extern "C" const volatile unsigned op1f_extra_now;
const volatile unsigned op1f_extra_now = 0;
#else
extern "C" const volatile unsigned __attribute__((weak)) op1f_extra_now asm("op1f_extra_now");
#endif
// R14: the weak op1f_lfotrain_* key calls of I6 are gone (no pack offers them since lfo 12 takes its keys through the base).
extern "C" void __attribute__((weak)) op1f_lfo4_store_load(int slot, const int* values) asm("op1f_lfo4_store_load");   // a synth slot's three other LFOs and its lamp, from the chain file
extern "C" int __attribute__((weak)) op1f_lfo4_store_save(int slot, int* values) asm("op1f_lfo4_store_save");         // the same for the file; 0 while the slot has nothing but stock's one LFO on the first wagon
extern "C" void __attribute__((weak)) op1f_lfo_file_chain_saved() asm("op1f_lfo_file_chain_saved");   // R4c (lfo 11): the chain's file was written now, and lfo's own file follows it
// I8: the LFO presets (Build I's LFO presets unit), a library of its own beside this unit's: its folder and files at the first file load, its frame work
extern "C" void __attribute__((weak)) op1f_lfopresets_scan() asm("op1f_lfopresets_scan");
extern "C" void __attribute__((weak)) op1f_lfopresets_frame() asm("op1f_lfopresets_frame");
// I9: an instrument carries its train and its LFOs (Build I's patch unit): what a patch loaded from a file brought for its slot, and that unit's frame work
extern "C" int __attribute__((weak)) op1f_patch_pending(int host, int slot, int* out) asm("op1f_patch_pending");
extern "C" void __attribute__((weak)) op1f_patch_frame() asm("op1f_patch_frame");

static u32 cycles() {
    u32 c;
    asm volatile("%0 = CYCLES;" : "=d"(c));
    return c;
}

static u32 udiv(u32 n, u32 d) {
    if (d == 0) return 0;
    u32 q = 0, r = 0;
    for (int i = 31; i >= 0; --i) {
        r = (r << 1) | ((n >> i) & 1u);
        if (r >= d) { r -= d; q |= 1u << i; }
    }
    return q;
}

static char* put_text(char* p, const char* s) {
    while (*s) *p++ = *s++;
    return p;
}

static char* put_u32(char* p, u32 v) {
    char digits[10];
    int n = 0;
    do {
        u32 q = udiv(v, 10);
        digits[n++] = (char)('0' + (v - q * 10));
        v = q;
    } while (v);
    while (n) *p++ = digits[--n];
    return p;
}

static const char* fx_name(int type) {
    if (type < 0) return "none";
    if (type >= TYPES) return "?";
    return *(const char* const*)(FX_NAME_TABLE + 8u * (u32)type);
}

static u32 ceiling_of(int host) { return host == MASTER_HOST ? (u32)MASTER_CEILING : (u32)CEILING_CYCLES; }   // 20

// 33 (his pick of 2026-12-14): the unit's room. A base that measures it (base 77: the mark op1f_sound_free_1 and the
// word op1f_sound_free, both imported weak) says in op1f_sound_free() what one block (580,498 cycles) has free, in per
// mille, under its guard's line at its heaviest moment. Under such a base a pick or a coupling is refused only when its
// figure, in per mille of a block, is above that plus the figure of what the wagon carries now (room_left); the dial
// and the words say shares of the whole block; this pack's own guard is off (guard_block: the base's switches a part
// off on the unit's measured overload). A sound's train and the master's alike. On an older base both names are 0:
// fx train 32's fixed room per train (ceiling_of), its words and its guard, unchanged.
extern "C" const char sound_free_mark OP1F_NAMED("op1f_sound_free_1") __attribute__((weak));
extern "C" unsigned op1f_sound_free() OP1F_NAMED("op1f_sound_free") __attribute__((weak));
enum { MILLE_MUL = 1806, MILLE_SHIFT = 20, MILLE_CYCLES_MOST = 2000000, MILLE_FREE_MOST = 1000, TENTH_MUL = 6554, TENTH_SHIFT = 16 };
static int unit_room() { return &sound_free_mark != 0 && &op1f_sound_free != 0; }

// 34: a wagon the base switched off for the sound budget goes off the normal way, and comes
// back the normal way. A base that tells a host pack so (base 85: the mark op1f_rack_back_1, the words op1f_rack_off
// and op1f_rack_again, all imported weak) answers op1f_rack_off(which) 1 while the effect made ready at the pack's place
// `which` is switched off by it (an answer, not an ask), and op1f_rack_again(which), from the frame, gives that effect
// another go at once. Under such a base rack_frame, for a wagon whose pack's effect plays at the train's place (a
// sound's first wagon too while it is the train's, mirror_in_train: its rack runs at the train's place, not at a place
// of the base, so its "off" is its hold's, the unit's on byte off and its document; the unit's key switching that byte
// on again while it is remembered is its coupling) and whose pack is here: a place found off while its wagon is
// coupled uncouples the wagon as a hold does (drawn and saved uncoupled; BACK_BASE); a place found off while its wagon
// is uncoupled already is only remembered (BACK_SEEN); a coupling since (a hold, held to the room as 33's; a load) has
// the frame call op1f_rack_again for its place before the effect is asked and run again (back_before, or back_after
// when the last answer was not this wagon's); and a place the base switches on again by itself (PERFS) while its
// BACK_BASE wagon is still uncoupled couples the wagon again (back_after). op1f_rack_off answers for the record the
// place holds now, which the synth's and the drum's wagons share and op1f_rack_ready moves only once it answers 0 or
// OP1F_NOT_HERE: it is trusted only behind such an answer for this wagon's effect (back_seen). A hold in the frame the
// base uncoupled its wagon stands as the owner's uncoupling (back_hold). What is remembered is forgotten, nothing
// coupled, once the wagon's place is no longer asked for that effect (another effect, the other instrument plays,
// another slot or a preset: make_live, preset_load), and at a restart: the file keeps a plain uncoupling.
// On an older base the three are 0: fx train 33's wagon, silent and drawn as one whose pack is away.
extern "C" const char rack_back_mark OP1F_NAMED("op1f_rack_back_1") __attribute__((weak));
extern "C" int op1f_rack_off(const Op1fCard* card, unsigned which) OP1F_NAMED("op1f_rack_off") __attribute__((weak));
extern "C" int op1f_rack_again(const Op1fCard* card, unsigned which) OP1F_NAMED("op1f_rack_again") __attribute__((weak));
static int rack_back() { return &rack_back_mark != 0 && &op1f_rack_off != 0 && &op1f_rack_again != 0; }
enum { BACK_NONE = 0, BACK_BASE = 1, BACK_SEEN = 2, BACK_LINES = 40 };
static u8 back_off[HOSTS][WAGONS];                             // 34: BACK_*, for the effect back_id names, at the wagon's place (the slot on the screen's)
static u32 back_id[HOSTS][WAGONS];
static u32 back_seen[HOSTS][WAGONS];                           // 34: the effect the wagon's last ask was answered 0 or OP1F_NOT_HERE for (the place's record its own); 0 none
static u32 back_frame[HOSTS][WAGONS];                          // 34: the frame (st.frames) back_after uncoupled the wagon in
static u32 back_lines;
// 33: cycles a block in per mille of a block, rounded up: 1806 / 2^20 for 1000 / 580,498 (0.02 % under), no division;
// held to MILLE_CYCLES_MOST first, so that the product stays within 32 bits
static u32 per_mille(u32 cycles) {
    if (cycles > (u32)MILLE_CYCLES_MOST) cycles = MILLE_CYCLES_MOST;
    return (cycles * (u32)MILLE_MUL + (1u << MILLE_SHIFT) - 1u) >> MILLE_SHIFT;
}
// 33: per mille in percent, rounded down (6554 / 2^16 for 1 / 10: exact below 16,000 per mille), and rounded up
static u32 percent_down(u32 mille) { return (mille * (u32)TENTH_MUL) >> TENTH_SHIFT; }
static u32 percent_up(u32 mille) { return percent_down(mille + 9u); }
static u32 unit_free() { u32 f = op1f_sound_free(); return f > (u32)MILLE_FREE_MOST ? (u32)MILLE_FREE_MOST : f; }
// 33 (the review): the base measures what the unit has free once a period (four seconds), so a figure let on since
// is not in it yet. Every wagon's figure (per mille, its cargo's) as it was when op1f_sound_free last changed, or 8 s
// after the last change of a train (mark_dirty), whichever came first (room_watch; room_of below).
enum { ROOM_SETTLE_MS = 8000 };
static u16 room_then[CHAINS][WAGONS];
static u32 room_free_seen, room_snapped, room_changed, room_changed_ms;
static const char* host_word(int host) { return host == MASTER_HOST ? "master" : host ? "drum" : "synth"; }   // 20: for the lines
static int host_of(void* self) { return *(int*)((u8*)self + 0xc) ? 1 : 0; }
static int* page_of(void* self) { return (int*)((u8*)self + 0x28); }
static u32 gui_slot(int host) { return host == MASTER_HOST ? 0u : RD32(HOST[host].slot_word) & 7u; }
static u32 patch_record(int host, u32 slot) { return HOST[host].patch_table + 52u * slot; }
// 20: a sound's record and document, which the master has not (the mixer's own save writes the master's effect from its
// words): these two leave the master alone.
static void doc_active(int host, u32 slot, int on) { if (host < INSTRUMENTS) STOCK_SET_ACTIVE_DOC((void*)patch_record(host, slot), on); }
static void doc_params(int host, u32 slot, const u32* params) { if (host < INSTRUMENTS) STOCK_SET_PARAMS_DOC((void*)patch_record(host, slot), params); }
static int knob_at(int host, u32 slot, int pos) { return (int)((order_word[CI(host, slot)] >> (8 * pos)) & 3u); }
static u32 word_of(int value) { return (u32)value << 16; }
static int int_of(u32 word) { return (int)word >> 16; }

static void set_order(int host, u32 slot, const int* knobs) {
    u32 w = 0;
    for (int p = 0; p < WAGONS; ++p) w |= (u32)(knobs[p] & 3) << (8 * p);
    order_word[CI(host, slot)] = w;
}

static int conflicts(int host, int a, int b) {                  // the H1 rule: kept for the fallback without regions only (H4); 19: by host
    if (regions_for(host)) return 0;
    if (a < 0 || b < 0) return 0;
    if (a == b) return 1;
    return (a == TYPE_DELAY && b == TYPE_NITRO) || (a == TYPE_NITRO && b == TYPE_DELAY);
}

// ---------------------------------------------------------------- R5: the packs' effects (level 8)

static int name_same(const char* a, const char* b) {                      // two names of up to fifteen characters
    for (int i = 0; i < RACK_NAME; ++i) {
        if (a[i] != b[i]) return 0;
        if (a[i] == 0) return 1;
    }
    return 1;
}

static void name_put(char* to, const char* from) {                        // at most fifteen characters, zero padded
    int i = 0;
    for (; i < RACK_NAME - 1 && from && from[i]; ++i) to[i] = from[i];
    for (; i < RACK_NAME; ++i) to[i] = 0;
}

// The base's list, by an entry's place in it: entries of `bytes` each (20 at level 8; a later base may hand more).
static const Op1fRackEntry* rack_entry(u32 i) {
    const Op1fRackEntry* list = rack_entries;
    if (list == 0 || i >= rack_entry_count) return 0;
    u32 stride = list->bytes < (u32)sizeof(Op1fRackEntry) ? (u32)sizeof(Op1fRackEntry) : list->bytes;
    return (const Op1fRackEntry*)((const u8*)list + stride * i);
}

static int rideable(int type) {                                          // the eight effects of the unit's a pack's may stand on: delay, grid, punch, phone, spring, nitro, cwo, terminal
    return type == 0 || type == 1 || type == 2 || type == 3 || type == 4 || type == 6 || type == 7 || type == TYPE_TERMINAL;
}

// The registered effect of a name, or 0: none of that name (its pack away), or the list empty.
static const Op1fRackEntry* rack_find(const char* name) {
    if (name == 0 || name[0] == 0) return 0;
    u32 n = rack_entry_count;
    for (u32 i = 0; i < n; ++i) {
        const Op1fRackEntry* e = rack_entry(i);
        if (e && e->effect && name_same(e->effect->head.name, name)) return e;
    }
    return 0;
}

static int rack_index(const Op1fRackEntry* entry) {                      // its place in the list
    u32 n = rack_entry_count;
    for (u32 i = 0; i < n; ++i) if (rack_entry(i) == entry) return (int)i;
    return -1;
}

static int rack_rides(const Op1fRackEntry* e) { return (e && rideable((int)e->rides)) ? (int)e->rides : NONE; }

static const char* rack_name_of(const Op1fRackEntry* e) { return e && e->effect ? e->effect->head.name : ""; }

// The effect the first wagon of the slot on the screen rides through the base, while its type is the one the ride
// stands on: the frame's op1f_rack_at, kept for the threads that may not ask the base (the key thread).
static const Op1fRackEntry* mirror_entry(int host, u32 slot) {
    u32 id = mirror_ride_id[host];
    if (id == 0 || mirror_ride_slot[host] != slot) return 0;
    for (u32 i = 0; i < rack_entry_count; ++i) {
        const Op1fRackEntry* e = rack_entry(i);
        if (e && e->id == id) return rack_rides(e) == wagons[CI(host, slot)][mirror[CI(host, slot)]].type ? e : 0;
    }
    return 0;
}

// The pack's effect a wagon carries: its own name, or for the first wagon the effect its place rides.
static const char* cargo_name(int host, u32 slot, int knob) {
    if (rack_name[CI(host, slot)][knob][0]) return rack_name[CI(host, slot)][knob];
    if (knob == mirror[CI(host, slot)]) { const Op1fRackEntry* e = mirror_entry(host, slot); if (e) return rack_name_of(e); }
    return 0;
}

// The word a line says for a wagon: its pack's effect's name, else the unit's own effect's.
static const char* wagon_word(int host, u32 slot, int knob) {
    const char* name = cargo_name(host, slot, knob);
    return name ? name : fx_name(wagons[CI(host, slot)][knob].type);
}

// A pack's effect's start values as the four words of the effect it stands on, the knob's whole travel for the value's
// whole range, by the base's own arithmetic (base 28's effects unit, word_of and ratio: the knob's row, its
// lowest signed and its highest unsigned; the ratio's whole part and its fraction of sixteen bits rounded up), so that
// the words are the ones the base writes at a pick of the unit's list; the other four words, and a knob whose row has
// no span, the effect's defaults. No runtime: every product fits in 32 bits, and the divisions are the unit's own.
static void rack_start_params(const Op1fRackEntry* e, int type, u32* out) {
    for (int i = 0; i < PARAMS; ++i) out[i] = word_of(DEFAULTS[type][i]);
    const Op1fEffect* fx = e->effect;
    u32 count = fx->count > 4u ? 4u : fx->count;
    for (u32 i = 0; i < count; ++i) {
        u32 row = FX_DESCRIPTORS + 48u * (u32)type + 6u * i;
        int lo = (int)(short)RD16(row), hi = (int)RD16(row + 2u);
        const Op1fParam* p = &fx->params[i];
        if (hi <= lo || p->high <= p->low || (u32)(p->high - p->low) > 65535u) continue;
        u32 span = (u32)(hi - lo), range = (u32)(p->high - p->low);
        u32 q = udiv(span, range), f = udiv(((span - q * range) << 16) + range - 1u, range);
        int start = p->start < p->low ? p->low : (p->start > p->high ? p->high : p->start);
        u32 d = (u32)(start - p->low);
        int v = lo + (int)(d * q + ((d * f) >> 16));
        out[i] = word_of(v > hi ? hi : v);
    }
}

// ---------------------------------------------------------------- the instances

static void construct(void* storage, int type) {
    if (type == TYPE_TERMINAL) {                               // the factory's own sequence (producer_factory.cpp)
        u8* b = (u8*)storage;
        *(u32*)b = 0x840ae684u;
        STOCK_ARRAY_CTOR(b + 0x0c, 4, 8, (void*)0x8f011052u, 0);
        STOCK_ARRAY_CTOR(b + 0x2c, 4, 8, (void*)0x8f011052u, 0);
        STOCK_ARRAY_CTOR(b + 0x4c, 2, 8, (void*)0x8f011052u, 0);
        STOCK_ARRAY_CTOR(b + 0x64, 2, 16, (void*)0x8f011038u, 0);
        STOCK_ARRAY_CTOR(b + 0x84, 2, 16, (void*)0x8f011038u, 0);
        return;
    }
    ((CtorFn)CTOR[type])(storage);
}

static int buildable(int type) { return type >= 0 && type < TYPES && (CTOR[type] != 0 || type == TYPE_TERMINAL); }

// Builds the wagon's instance of `type` in the spare buffer and publishes it; anything else unpublishes. H4: an
// instance whose type keeps state outside its object gets the Live's private region first (cleared over the bytes the
// type writes; a mother region constructed as the boot constructs stock's two), and a Live that still holds an
// instance is only unpublished this frame: the build follows at the next frame's call, when the audio thread has left
// the old instance and its region may be cleared (the frame is 17 ms, the block 1.45 ms).
static void build_live(int host, int knob, int type) {
    Live* l = &live[host][knob];
    l->rack = 0;                                                   // R5: no pack's effect on this wagon from here (the audio thread reads it first)
    l->rack_name[0] = 0;
    if (!buildable(type)) {
        l->obj = 0;
        l->type = NONE;
        l->kind = STATE_NONE;
        return;
    }
    if (l->obj) {
        l->obj = 0;
        l->type = NONE;                                            // the pending type differs from NONE: the caller comes back next frame
        return;
    }
    int kind = regions_for(host) ? STATE_KIND[type] : STATE_NONE;
    if (kind != STATE_NONE) {
        u32* r = (u32*)l->region;
        u32 words = REGION_USED[type] / 4;
        for (u32 i = 0; i < words; ++i) r[i] = 0;
        if (kind == STATE_BASE_MOTHER) ((RegionCtorFn)MOTHER_REGION_CTOR)(l->region);
        for (int i = 0; i < NITRO_STATIC_WORDS; ++i) l->nitro_state[i] = 0;
    }
    u32 which = l->which ^ 1u;
    u32* buf = l->buf[which];
    for (int i = 0; i < OBJECT_BYTES / 4; ++i) buf[i] = 0;
    construct(buf, type);
    u32* vtable = *(u32**)buf;
    ((InitFn)vtable[3])(buf, 0);
    l->which = which;
    l->type = type;
    l->kind = kind;
    asm volatile("" ::: "memory");                                 // the kind and the region before the pointer the audio thread reads
    l->obj = buf;
    ++st.builds;
    STOCK_LOG(3, LOG_FILE, 10, "chain build: %s knob %d %s, state kind %d, region %08x", host_word(host), knob, fx_name(type), kind, (u32)l->region);
}

// R5: a wagon with a pack's effect: no object of the unit's is built for it. Its Live takes the type the effect stands
// on and a word of zeros as its object (the LFOs' fx side turns its words by that type); it plays nothing until the
// frame has made the effect ready at the wagon's place (rack_frame), and then tells the effect it starts anew. The
// Live is unpublished first, so that the audio thread meets either the wagon before or this one, never half of each.
static void build_rack(int host, int knob, int type, const char* name) {
    Live* l = &live[host][knob];
    l->obj = 0;
    l->rack = 0;
    asm volatile("" ::: "memory");
    l->type = type;
    l->kind = STATE_NONE;
    name_put(l->rack_name, name);
    l->fresh = 1;
    l->tails = 0;
    l->rack = RACK_SILENT;
    asm volatile("" ::: "memory");
    l->obj = (void*)&rack_token[host][knob];
    ++rk.builds;
    if (rk.builds <= (u32)RACK_LINES)
        STOCK_LOG(3, LOG_FILE, 40, "chain rack: %s knob %d carries '%s', standing on %s", host_word(host), knob, l->rack_name, fx_name(type));
}

// R5: the Live a wagon wants: its own effect's object, or its pack's effect.
static void build_wagon(int host, int knob, const Wagon* w, const char* name) {
    if (name && name[0] && w->type >= 0) build_rack(host, knob, w->type, name);
    else build_live(host, knob, w->type);
}

// ---------------------------------------------------------------- the audio thread

// 20: the buses of the run in progress (the audio thread's): the instrument's two, or the master's sum.
static int* run_left;
static int* run_right;

// 32 (open-field-packs issue 26): what a pack's effect costs as it plays, and the guard of a train that climbs past its
// room. Per wagon a window of a second of the core clock (u32 differences: the wrap is harmless), tied to the effect's
// id and the slot (a change of either starts a new one): the eight longest runs of the coupled effect (the base's rule,
// a level reached eight times in a second, so a lone spike does not count) and the runs whose bus going in had sound
// (an eighth of its samples, one at least 1 << 21, about -60 dB); at its end the eighth longest (0 under eight runs) and
// that count to the frame (gauge_frame), a sequence word odd while written. Per host the block's wagons' run times
// summed (guard_sum: the master's two parts together); eight blocks over the ceiling in a second flag the train to the
// frame once (guard_frame), with each wagon's eighth longest run of its window so far. No division, no firmware call.
// 32 (the reviews): each wagon's run time in the block too (block_dt: every run of its effect, coupled or ringing out,
// or the unit's object; not a run the base answers without calling the effect); over the blocks over the ceiling, each
// wagon's runs and counted figures summed (over_dt, over_counted). At the eighth such block (the master's fourth, before
// the base's own eight switch a part of its train off) the audio thread itself picks, among the wagons whose pack's
// effect ran in those blocks (a rack's, or a sound's first wagon's ride through the unit's object: carried), coupled or
// not, the one whose runs went most over what it was counted at (wagon_counted, the frame's; 0 while uncoupled: a
// ring-out counts nothing), if any went over, and the next ones after it while their mean runs fall short of the blocks'
// mean overshoot; it holds them (held_off, held_id: their runs skipped from the next block on, while each carries that
// effect) and hands each hold to the frame in the wagon's own record (hold_out, its own sequence word), and counts again
// from zero: a train still over loses its next wagon at the next eight (four) blocks. None went over: said once a window
// (guard_out). The frame switches a held wagon off (held_down) and releases the hold once it has acted on it and the
// wagon is coupled again after that switch-off, or its Live carries another effect (a rack silent for a while, the
// other instrument playing, is no change); a slot built anew releases its holds.
enum { GAUGE_WINDOW = 1000 * CYCLES_PER_MS, GAUGE_TOP = 8, GAUGE_LOUD = 1 << 21, GUARD_SHIFT = 3, GUARD_SHIFT_MASTER = 2, GAUGE_RUNS_MOST = 1 << 20,
       GUARD_MASTER_MARGIN = 8000 };                                         // 32: the master's cover goes this far under its ceiling
struct Gauge { u32 id, slot, start, runs, loud, top[GAUGE_TOP]; };          // the window in progress (slot + 1; 0 none yet)
struct GaugeOut { volatile u32 seq, id, slot, level, loud; };                // its last window, for the frame
struct Guard { u32 slot, start, over, flagged; };                            // the host's window of blocks over the ceiling (slot + 1; flagged: none picked)
struct GuardOut { volatile u32 seq, slot, sum, none, id[WAGONS], level[WAGONS]; };   // its last act, for the frame (32: none picked; the windows to fold)
struct HoldOut { volatile u32 seq, slot, id, run, counted, sum; };           // 32: a wagon's hold, for the frame: its runs' and counts' mean over the blocks
static Gauge gauge[HOSTS][WAGONS];
static GaugeOut gauge_out[HOSTS][WAGONS];
static Guard guard[HOSTS];
static GuardOut guard_out[HOSTS];
static HoldOut hold_out[HOSTS][WAGONS];
static u32 guard_sum[HOSTS];                                                 // the block's wagons' run times so far
static u32 block_dt[HOSTS][WAGONS];                                          // 32: each wagon's, in the block so far
static u32 over_dt[HOSTS][WAGONS], over_counted[HOSTS][WAGONS], over_sum[HOSTS];   // 32: over the blocks over the ceiling counted so far (over_sum: their sums)
static volatile u32 wagon_counted[HOSTS][WAGONS];                            // 32: the frame's: each wagon's counted figure, of the slot the audio thread runs
static volatile u32 wagon_ride[HOSTS];                                       // 32: the frame's: the pack's effect a sound's first wagon rides there (0 none)
static volatile u32 held_off[HOSTS][WAGONS], held_id[HOSTS][WAGONS];         // 32: the guard's holds: the slot + 1 (0 none) and the effect held

static void guard_clear(int host) {                                          // 32: a new block's sums
    guard_sum[host] = 0;
    for (int k = 0; k < WAGONS; ++k) block_dt[host][k] = 0;
}

// 32: the pack's effect a wagon of the slot runs now: its rack's (0 while silent), or the first wagon's ride (a sound
// that does not ride "train": the unit's object the base wraps runs it, timed in our run). Any thread.
static u32 carried(int host, int knob, u32 slot) {
    u32 rack = live[host][knob].rack;
    if (rack) return rack == (u32)RACK_SILENT ? 0u : rack;
    return knob == mirror[CI(host, slot)] ? wagon_ride[host] : 0u;
}

static int held(int host, int knob, u32 slot) {                              // 32: its runs skipped
    return held_off[host][knob] == slot + 1u && held_id[host][knob] == carried(host, knob, slot);
}

static int loud_at(int v) { return v >= GAUGE_LOUD || v <= -GAUGE_LOUD; }
static int bus_loud() {                                                      // 32: the bus going in had sound
    for (int i = 0; i < BUS_SAMPLES; i += 8) if (loud_at(run_left[i]) || loud_at(run_right[i])) return 1;
    return 0;
}

static void gauge_clear(Gauge* g, u32 now) {
    g->start = now;
    g->runs = 0;
    g->loud = 0;
    for (int i = 0; i < GAUGE_TOP; ++i) g->top[i] = 0;
}

// 32: a coupled pack's effect's run taken (`now` its start): into its wagon's window, the window ended first when a
// second has passed.
static void gauge_run(int host, int knob, u32 id, u32 slot, u32 now, u32 dt, int loud) {
    Gauge* g = &gauge[host][knob];
    if (g->id != id || g->slot != slot + 1u) {
        g->id = id;
        g->slot = slot + 1u;
        gauge_clear(g, now);
    } else if (now - g->start >= (u32)GAUGE_WINDOW) {
        GaugeOut* o = &gauge_out[host][knob];
        ++o->seq;
        o->id = id;
        o->slot = slot;
        o->level = g->runs >= (u32)GAUGE_TOP ? g->top[GAUGE_TOP - 1] : 0u;
        o->loud = g->loud;
        ++o->seq;
        gauge_clear(g, now);
    }
    if (g->runs < (u32)GAUGE_RUNS_MOST) ++g->runs;
    if (loud && g->loud < (u32)GAUGE_RUNS_MOST) ++g->loud;
    if (dt > g->top[GAUGE_TOP - 1]) {                                        // kept longest first
        int i = GAUGE_TOP - 1;
        while (i > 0 && g->top[i - 1] < dt) { g->top[i] = g->top[i - 1]; --i; }
        g->top[i] = dt;
    }
}

static void guard_count_clear(int host) {                                    // 32: count the blocks over the ceiling from zero
    guard[host].over = 0;
    over_sum[host] = 0;
    for (int k = 0; k < WAGONS; ++k) { over_dt[host][k] = 0; over_counted[host][k] = 0; }
}

// 32: a block of the slot's train ended (the master's after its second part): its sum against the ceiling; a block over
// adds its sum and each wagon's run and count to the sums. At the eighth (the master's fourth) the wagons that ran most
// over their counts in them are held, largest first, then (none over, or not enough) the heaviest runs of the others,
// as many as it takes for their mean runs to cover the blocks' mean overshoot (the third review's 1: on the master one
// at a time would lose the race with the base's own eight; its 4: counts that rose with the runs leave none over), each
// handed to the frame in its own record; the count starts again.
static void guard_block(int host, u32 slot) {
    u32 sum = guard_sum[host];
    Guard* g = &guard[host];
    u32 now = cycles();
    if (g->slot != slot + 1u || now - g->start >= (u32)GAUGE_WINDOW) {
        g->slot = slot + 1u;
        g->start = now;
        g->flagged = 0;
        guard_count_clear(host);
    }
    if (sum > ceiling_of(host) && !unit_room()) {                           // 33: off under a base that measures the unit's room
        ++g->over;
        over_sum[host] += sum;
        for (int k = 0; k < WAGONS; ++k) { over_dt[host][k] += block_dt[host][k]; over_counted[host][k] += wagon_counted[host][k]; }
        u32 shift = host == MASTER_HOST ? (u32)GUARD_SHIFT_MASTER : (u32)GUARD_SHIFT;
        if (g->over >= (1u << shift)) {
            u32 need = (over_sum[host] >> shift) - ceiling_of(host), covered = 0, picked = 0;   // the mean overshoot (each block was over)
            if (host == MASTER_HOST) need += (u32)GUARD_MASTER_MARGIN;     // the fourth review's 2: the master left a margin under its ceiling, a part's peaks short of the base's own eight
            while (covered < need) {
                int pick = -1, most = 0, heaviest = -1;
                u32 id = 0, id_heaviest = 0, run_most = 0;
                for (int k = 0; k < WAGONS; ++k) {                           // a pack's effect's wagon that ran in those blocks (a held one ran in none)
                    u32 c = carried(host, k, slot);
                    if (((picked >> k) & 1u) || !c || over_dt[host][k] == 0u) continue;
                    int over = (int)(over_dt[host][k] - over_counted[host][k]);
                    if (over > most) { most = over; pick = k; id = c; }      // over its count first, the most over first
                    if (over_dt[host][k] > run_most) { run_most = over_dt[host][k]; heaviest = k; id_heaviest = c; }
                }
                if (pick < 0) { pick = heaviest; id = id_heaviest; }         // the fourth: none over its count (their counts rose with them), the heaviest run
                if (pick < 0) break;
                picked |= 1u << pick;
                covered += over_dt[host][pick] >> shift;
                HoldOut* h = &hold_out[host][pick];
                ++h->seq;
                h->slot = slot;
                h->id = id;
                h->run = over_dt[host][pick] >> shift;
                h->counted = over_counted[host][pick] >> shift;
                h->sum = sum;
                ++h->seq;
                held_id[host][pick] = id;
                held_off[host][pick] = slot + 1u;                            // skipped from the next block on
            }
            if (picked || !g->flagged) {
                GuardOut* o = &guard_out[host];
                ++o->seq;
                o->slot = slot;
                o->sum = sum;
                o->none = picked ? 0u : 1u;
                for (int k = 0; k < WAGONS; ++k) {
                    const Gauge* w = &gauge[host][k];
                    int same = w->slot == slot + 1u && w->id != 0u && w->id == live[host][k].rack;
                    o->id[k] = same ? w->id : 0u;
                    o->level[k] = same && w->runs >= (u32)GAUGE_TOP ? w->top[GAUGE_TOP - 1] : 0u;
                }
                ++o->seq;
            }
            if (!picked) g->flagged = 1;                                     // none: said once a window
            guard_count_clear(host);
        }
    }
    guard_clear(host);
}

static void run_one(int host, int knob, void* obj, void* ctx) {
    u32* vtable = *(u32**)obj;
    if (vtable == 0) return;
    u32 t = cycles();
    ((ProcessFn)vtable[2])(obj, run_left, run_right, ctx);
    u32 dt = cycles() - t;
    volatile Stat* s = &wagon_stat[host][knob];
    s->sum += dt;
    s->count += 1;
    if (dt > s->max) s->max = dt;
    guard_sum[host] += dt;                                                   // 32
    block_dt[host][knob] += dt;                                              // 32: the wagon's, in the block
}

// H4: a module instance's call with its fixed state pointed at its private region (section 20): the pointer-table
// entry the delay or cwo reads inside process, the base word the spring's or mother's stubs load, or nitro's three
// static words copied in and out; stock's values are put back after the call, so stock's own instances (the mirror,
// the master effect) never see the module's regions. The kind is read after obj (build_live publishes it before).
static void run_live(int host, int knob, void* obj, void* ctx) {         // I2: ctx is the instance's own words, or the copy stock's LFO turned this block
    Live* l = &live[host][knob];
    switch (l->kind) {
    case STATE_TABLE_DELAY: {
        volatile u32* entry = (volatile u32*)DELAY_TABLE;
        u32 saved = entry[0];
        entry[0] = (u32)l->region;
        run_one(host, knob, obj, ctx);
        entry[0] = saved;
        break;
    }
    case STATE_TABLE_CWO: {
        volatile u32* entry = (volatile u32*)CWO_TABLE;
        u32 saved = entry[0];
        entry[0] = (u32)l->region;
        run_one(host, knob, obj, ctx);
        entry[0] = saved;
        break;
    }
    case STATE_BASE_SPRING: {
        u32 saved = op1f_spring_base;
        op1f_spring_base = (u32)l->region;
        run_one(host, knob, obj, ctx);
        op1f_spring_base = saved;
        break;
    }
    case STATE_BASE_MOTHER: {
        u32 saved = op1f_mother_base;
        op1f_mother_base = (u32)l->region;
        run_one(host, knob, obj, ctx);
        op1f_mother_base = saved;
        break;
    }
    case STATE_STATIC_NITRO: {
        volatile u32* words = (volatile u32*)NITRO_STATIC;
        u32 saved[NITRO_STATIC_WORDS];
        for (int i = 0; i < NITRO_STATIC_WORDS; ++i) { saved[i] = words[i]; words[i] = l->nitro_state[i]; }
        run_one(host, knob, obj, ctx);
        for (int i = 0; i < NITRO_STATIC_WORDS; ++i) { l->nitro_state[i] = words[i]; words[i] = saved[i]; }
        break;
    }
    default:
        run_one(host, knob, obj, ctx);
        break;
    }
}

// ---------------------------------------------------------------- I2: the stock LFO's effect destination on any wagon
//
// The rule: the LFO is stock's own, with every target stock has;
// the one thing added is that its effect destination can turn the knobs of any effect wagon of the train, not
// only the wagon under the lamp (stock's slot effect).
//
// How stock reaches its slot effect (sections 5.3, 8.3, 10.1): once a block the second stage copies the slot's
// eight effect words into the scratch 0x11904754, then calls the fx-side LFO object's apply,
// object->vtable[2](object, the slot's LFO block, 2 for the synth or 5 for the drum), which adds its offset to the
// scratch through stock's converter with the descriptor row of the slot's effect type (the word at type_array +
// 4 x slot), then the effect runs on the scratch.
//
// What the module does, with stock's own code doing every part of the LFO: a stub in place of the 8-byte load
// before that call (0x11a05500 for the synth, 0x11a0404e for the drum; build_i_lfofx.s) hands stock a table whose
// third word is the wrapper below, so stock calls the wrapper with its own arguments. For a wagon other than the
// lamp's, the wrapper puts that wagon's eight words into the scratch and its effect type into the slot's type word,
// calls stock's apply, keeps what the scratch holds after it for the wagon's run of this block, and puts the lamp's
// words and type back. The audio thread runs a block to its end before the GUI thread runs again (one core), so
// nothing else sees the two swapped for the length of the call. The wagon's own words, which the knobs, the chain
// file and the preset files hold, are never written.
//
// Which wagon: one choice per sound slot, 0 for the wagon under the lamp (stock's own way, and what every sound has
// until the destination knob is turned inside the effect's range) or 1 to 4 for the wagon of a knob. A chosen wagon
// that carries no effect counts as no choice: the LFO turns the lamp's effect, as stock. The choice is kept in the
// chain file after a chain's 48 integers (the tag 96 and the choice), not in stock's document.
//
// Where the swap is made: only for the LFO types whose apply has been read through for what it reads for the effect
// (the slot from 0x8d503078 / 0x8d503064, the effect type from the slot's type word, that type's flag byte and
// descriptor row, the scratch), told by the class of the fx-side object, and only while the type's destination is
// the effect as its own apply decodes the destination word. I2: the value LFO (the apply 0x8d50c308, the vtable
// 0x840ae3bc, the word's top four bits 2). I3: the random, element and velocity LFOs (the applies 0x8d50bbc0,
// 0x8d50a8b0, 0x8d50cf14, the vtables 0x840ae258, 0x840ae0b0, 0x840ae550, the word's top five bits 2 through the
// decoders 0x8d50b8a6, 0x8d50a44c, 0x8d50cc2e; what else they read is their own: the random's generator and seed,
// the element's and the velocity's source buffers at 0x080268c4 and 0x08026aa8, none of it the scratch or the
// type word). Every other class and destination passes to stock's apply untouched.
//
// I4: the midi LFO (the apply 0x8d50a23c, the vtable 0x840adf4c) has four destinations of its own, the block's words
// 4 to 7 (the same four classes as the three above), each with its parameter in the word four before it and its
// value in the four words at 0x0802e3e0; the apply walks the four in one call and keeps nothing between calls. Each
// destination has a choice of wagon of its own, so the wrapper calls stock's apply once for the lamp's effect with
// the other wagons' destinations masked (the class 0, which this call's class does nothing with), then once per
// other wagon with only that wagon's destinations left, that wagon's words and type swapped in as above. With no
// destination on another wagon than the lamp's it is one call of stock's apply, untouched.
enum { LFO_TYPE_VALUE = 1, LFO_TYPE_RANDOM = 2, LFO_TYPE_ELEMENT = 3, LFO_TYPE_MIDI = 4, LFO_TYPE_VELOCITY = 5, LFO_DEST_KNOB = 2, LFO_DEST_WORD = 2, LFO_DEST_FX = 2, LFOFX_TAG = 96, LFOFX_LINES = 48, LFOFX_PERIOD_LINES = 64 };
// I4: the midi LFO's four destinations: the block's words 4 to 7, set by the shifted knobs (the handler's indexes 4 to 7); the tag of their choices in the chain file
enum { MIDI_DESTS = 4, LFO_MIDI_DEST_WORD = 4, LFO_MIDI_DEST_KNOB = 4, LFOMIDI_TAG = 97 };
// I6: a synth slot's three other LFOs and its lamp ride after the two pairs: the tag 98 and the LFO unit's integers (build_i_lfo4.h)
enum { LFO4_TAG = 98, LFO4_INTS = OP1F_LFO4_STORE_INTS, LFO4_MIN = OP1F_LFO4_STORE_MIN, LFO4_AT = CHAIN_INTS_V2 + 4 };   // I7: one more integer than I6 wrote (the order on the page); a file of I6's is read with it missing
// the value LFO's destination word, as the H6i read-out and the apply 0x8d50c308 give it: the value's top four bits
// the destination (2 the effect), bit 11 the form shared by all voices (the page's FREE); the knob runs from 1024 to 11264
enum { LFO_FX_LO = 8192, LFO_FX_SHARED = 10240, LFO_FX_HI = 11264, LFO_FX_PARK = 9216, LFO_FX_PARK_SHARED = 10752, LFO_UNDER_FX = 7168 };
// I3: the random, element and velocity LFOs' destination word, as their decoders read it with the class of the call:
// the value's top five bits, four classes of 2048 (0 the engine, 1 the envelope, 2 the effect, 3 the three direct
// ones), no shared form; the knob runs from 1024 to 7168 (the I2 read-out's rows). The parked values are the middles.
enum { LFO4_FX_LO = 4096, LFO4_FX_HI = 6144, LFO4_FX_PARK = 5120, LFO4_UNDER_FX = 3072, LFO4_OVER_FX = 6656 };
static const u32 VALUE_LFO_FX_VTABLE = 0x840ae3bcu;           // the value LFO's fx-side class (one object at 0x11906ef8 for both hosts)
static const u32 RANDOM_LFO_FX_VTABLE = 0x840ae258u, ELEMENT_LFO_FX_VTABLE = 0x840ae0b0u, VELOCITY_LFO_FX_VTABLE = 0x840ae550u;   // I3: the three's fx-side classes (the same object, built again by the type's init)
static const u32 MIDI_LFO_FX_VTABLE = 0x840adf4cu;            // I4: the midi LFO's
static const u32 LFO_FX_OBJECT[HOSTS] = { 0x84a01570u, 0x84a01574u };   // the hosts' fx-side LFO object pointers (the stages read them at 0x11a051be and 0x11a03d6e), for the log
typedef int (*LfoApplyFn)(void* object, u32* block, int cls);

static u8 lfo_fx_pick[CHAINS];                                 // 0 the wagon under the lamp; 1..4 the wagon of knob 0..3
static u8 lfo_midi_pick[CHAINS][MIDI_DESTS];                   // I4: the same choice for each of the midi LFO's four destinations

// J5f: the LFO unit's integers of each synth slot, carried while the LFO unit is away. The pack `lfo` is a file of its
// own since J5f, and with it away this unit would write the chain file, and an instrument's file, without the three
// other LFOs of each sound: the next save would drop them. So what the chain file
// or an instrument held is kept as it was read and written back as it was, and the LFOs are there again when the pack
// is. With the LFO unit there nothing here is used.
// lfo4-carry-begin
static int lfo4_kept[SLOTS][LFO4_INTS];
static u8 lfo4_kept_has[SLOTS];

static void lfo4_keep(u32 slot, const int* more) {
    for (int i = 0; i < LFO4_INTS; ++i) lfo4_kept[slot][i] = more[i];
    lfo4_kept_has[slot] = 1;
}

static void lfo4_drop(u32 slot) { lfo4_kept_has[slot] = 0; }

static int lfo4_carried(u32 slot, int* more) {
    if (!lfo4_kept_has[slot]) return 0;
    for (int i = 0; i < LFO4_INTS; ++i) more[i] = lfo4_kept[slot][i];
    return 1;
}
// lfo4-carry-end
struct FxMod {                                                 // the audio thread's: a wagon's words as stock's LFO left them this block
    u32 words[PARAMS];
    void* obj;                                                 // the instance they were made for: another instance on the knob runs on its own words
    int valid;
};
static FxMod fx_mod[HOSTS][WAGONS];                            // by the wagon's knob (I4: the midi LFO can turn several wagons in a block; I2 and I3 kept one set a host)
static volatile u32 lfofx_turned[HOSTS], lfofx_idle[HOSTS], lfofx_stock[HOSTS];   // blocks: a wagon's words turned; the LFO kept off the lamp's effect with its wagon parked or not built; stock's own way
extern "C" volatile u32 op1f_lfofx_calls[HOSTS] asm("op1f_lfofx_calls");
volatile u32 op1f_lfofx_calls[HOSTS];                           // I5: stock's fx-side LFO applies the wrapper has seen, by host (build_i_lfo4.cpp calls its twin once for each)
static u32 lfofx_lines, lfofx_period_lines;                    // the knob's lines and the periodic lines printed

// The wagon the LFO's effect destination turns: the chosen one while it carries an effect, else the one under the lamp.
static int lfo_fx_knob_of(int host, u32 slot) {
    int pick = lfo_fx_pick[CI(host, slot)];
    return (pick && wagons[CI(host, slot)][pick - 1].type >= 0) ? pick - 1 : mirror[CI(host, slot)];
}

// I4: the wagon the midi LFO's destination i turns, by the same rule.
static int lfo_midi_knob_of(int host, u32 slot, int i) {
    int pick = lfo_midi_pick[CI(host, slot)][i];
    return (pick && wagons[CI(host, slot)][pick - 1].type >= 0) ? pick - 1 : mirror[CI(host, slot)];
}

// Is the effect this class's destination, as its own apply decodes the block's destination word. 0 for a class
// whose apply has not been read through: stock's way.
static int lfo_class_to_fx(u32 vtable, const u32* block) {
    i32 word = (i32)block[LFO_DEST_WORD];
    if (vtable == VALUE_LFO_FX_VTABLE) return (word >> 28) == (i32)LFO_DEST_FX;
    if (vtable == RANDOM_LFO_FX_VTABLE || vtable == ELEMENT_LFO_FX_VTABLE || vtable == VELOCITY_LFO_FX_VTABLE) return (word >> 27) == (i32)LFO_DEST_FX;
    return 0;
}

// I4: the midi LFO. target[i] is the knob of the wagon destination i turns, or -1 when it is not the effect.
static int lfofx_apply_midi(int host, void* object, u32* block, int cls, LfoApplyFn real, u32 slot) {
    int target[MIDI_DESTS];
    int lamp = mirror[CI(host, slot)];
    int other = 0;
    for (int i = 0; i < MIDI_DESTS; ++i) {
        target[i] = ((i32)block[LFO_MIDI_DEST_WORD + i] >> 27) == (i32)LFO_DEST_FX ? lfo_midi_knob_of(host, slot, i) : -1;
        if (target[i] >= 0 && target[i] != lamp) other = 1;
    }
    if (!other || !chain_ready[host]) {
        lfofx_stock[host] = lfofx_stock[host] + 1;             // every effect destination on the lamp's wagon, or none: stock's own way, untouched
        return real(object, block, cls);
    }
    u32 part[PARAMS];
    for (int i = 0; i < PARAMS; ++i) part[i] = block[i];
    for (int i = 0; i < MIDI_DESTS; ++i) if (target[i] >= 0 && target[i] != lamp) part[LFO_MIDI_DEST_WORD + i] = 0;
    int result = real(object, part, cls);                      // the lamp's effect, by the destinations that are its own
    volatile u32* ctx = (volatile u32*)STOCK_CTX;
    volatile u32* type_word = (volatile u32*)(HOST[host].type_array + 4u * slot);
    u32 kept[PARAMS];
    for (int i = 0; i < PARAMS; ++i) kept[i] = ctx[i];         // the scratch as that call left it: the lamp's effect runs on it
    u32 kept_type = *type_word;
    for (int knob = 0; knob < WAGONS; ++knob) {
        if (knob == lamp) continue;
        int mine = 0;
        for (int i = 0; i < MIDI_DESTS; ++i) if (target[i] == knob) mine = 1;
        if (!mine) continue;
        Live* l = &live[host][knob];
        const Wagon* w = &wagons[CI(host, slot)][knob];
        void* obj = l->obj;
        i32 type = l->type;
        if (obj == 0 || type != w->type || type < 0 || type >= TYPES || !w->coupled) {
            lfofx_idle[host] = lfofx_idle[host] + 1;           // parked or not built this block: nothing to turn, and the apply keeps no state to run on
            continue;
        }
        for (int i = 0; i < PARAMS; ++i) part[i] = block[i];
        for (int i = 0; i < MIDI_DESTS; ++i) if (target[i] != knob) part[LFO_MIDI_DEST_WORD + i] = 0;
        for (int i = 0; i < PARAMS; ++i) ctx[i] = l->ctx[i];
        *type_word = (u32)type;
        real(object, part, cls);
        FxMod* m = &fx_mod[host][knob];
        for (int i = 0; i < PARAMS; ++i) { m->words[i] = ctx[i]; ctx[i] = kept[i]; }
        *type_word = kept_type;
        m->obj = obj;
        m->valid = 1;
        lfofx_turned[host] = lfofx_turned[host] + 1;
    }
    return result;                                             // stock's answer for the lamp's effect: its page copy as stock makes it
}

static int lfofx_apply(int host, void* object, u32* block, int cls) {
    if (&op1f_extra_now && op1f_extra_now) return ((LfoApplyFn)(*(u32**)object)[2])(object, block, cls);   // X7: an extra sound renders: the unit's own LFO apply, nothing of the train's
    op1f_lfofx_calls[host] = op1f_lfofx_calls[host] + 1;       // I5
    LfoApplyFn real = (LfoApplyFn)(*(u32**)object)[2];
    u32 slot = RD32(HOST[host].built_slot) & 7u;               // the slot stock's apply reads the effect type of (0x8d503078 / 0x8d503064)
    if (!place_rides(host, slot)) {                            // R14: the other wagons play only while the place rides "train": the pick is the first wagon's, stock's own way
        lfofx_stock[host] = lfofx_stock[host] + 1;
        return real(object, block, cls);
    }
    if (*(u32*)object == MIDI_LFO_FX_VTABLE) return lfofx_apply_midi(host, object, block, cls, real, slot);   // I4
    int knob = lfo_fx_knob_of(host, slot);
    if (knob == mirror[CI(host, slot)] || !chain_ready[host] || !lfo_class_to_fx(*(u32*)object, block)) {
        lfofx_stock[host] = lfofx_stock[host] + 1;             // the wagon under the lamp, another LFO type, another destination: stock's own way, untouched
        return real(object, block, cls);
    }
    volatile u32* ctx = (volatile u32*)STOCK_CTX;
    u32 kept[PARAMS];
    for (int i = 0; i < PARAMS; ++i) kept[i] = ctx[i];
    Live* l = &live[host][knob];
    const Wagon* w = &wagons[CI(host, slot)][knob];
    void* obj = l->obj;
    i32 type = l->type;
    if (obj == 0 || type != w->type || type < 0 || type >= TYPES || !w->coupled) {
        real(object, block, cls);                               // the LFO runs on (its phase); its wagon is parked or not built this block, and the lamp's effect is not its target
        for (int i = 0; i < PARAMS; ++i) ctx[i] = kept[i];
        lfofx_idle[host] = lfofx_idle[host] + 1;
        return 0;
    }
    volatile u32* type_word = (volatile u32*)(HOST[host].type_array + 4u * slot);
    u32 kept_type = *type_word;
    for (int i = 0; i < PARAMS; ++i) ctx[i] = l->ctx[i];
    *type_word = (u32)type;                                    // the descriptor row stock's converter holds the result to is this wagon's
    real(object, block, cls);
    FxMod* m = &fx_mod[host][knob];
    for (int i = 0; i < PARAMS; ++i) { m->words[i] = ctx[i]; ctx[i] = kept[i]; }
    *type_word = kept_type;
    m->obj = obj;
    m->valid = 1;
    lfofx_turned[host] = lfofx_turned[host] + 1;
    return 0;                                                  // the lamp's effect did not move: no copy for its page (0x8d504854)
}

extern "C" int op1f_lfofx_apply_synth(void* object, u32* block, int cls) asm("op1f_lfofx_apply_synth");
extern "C" int op1f_lfofx_apply_synth(void* object, u32* block, int cls) { return lfofx_apply(0, object, block, cls); }
extern "C" int op1f_lfofx_apply_drum(void* object, u32* block, int cls) asm("op1f_lfofx_apply_drum");
extern "C" int op1f_lfofx_apply_drum(void* object, u32* block, int cls) { return lfofx_apply(1, object, block, cls); }
// the tables the stubs hand stock in place of the object's vtable: stock reads the word at +8 and calls it
extern "C" const LfoApplyFn op1f_lfofx_table_synth[3] asm("op1f_lfofx_table_synth");
extern "C" const LfoApplyFn op1f_lfofx_table_synth[3] = { 0, 0, op1f_lfofx_apply_synth };
extern "C" const LfoApplyFn op1f_lfofx_table_drum[3] asm("op1f_lfofx_table_drum");
extern "C" const LfoApplyFn op1f_lfofx_table_drum[3] = { 0, 0, op1f_lfofx_apply_drum };

// ---------------------------------------------------------------- I6: the fx side of the three other LFOs
//
// Four LFOs per sound: the one under the LFO train's lamp is stock's slot
// LFO, served by the wrapper above; the three others are objects of stock's LFO classes that build_i_lfo4.cpp keeps
// and calls. Their fx-side apply comes here, from that unit, first thing in the chain's run: after stock's own LFO
// has had its call and before any wagon reads its words. Each of them has an effect wagon of its own choice, as
// stock's LFO has since I2 (0 the wagon under the effect train's lamp, 1 to 4 the wagon of a knob), and the midi
// kind one for each of its four destinations.
//
// What differs from the wrapper above. The apply is called once a block whatever the destination, as stock calls
// its own (the kinds advance their state in it; the value kind's fx-side call advances the oscillator its voices
// read in the FREE form). A wagon's words start from what stock's LFO or an earlier one of the three left them at
// this block (fx_mod), so several LFOs on one wagon add up as their offsets add up on the scratch for the lamp's
// effect. On the lamp's effect the call is stock's apply on the scratch as it stands, and its answer goes back to
// the caller, which sends stock's page its copy.
static volatile u32 lfox_turned[HOSTS], lfox_idle[HOSTS], lfox_stock[HOSTS];   // blocks, as lfofx_turned, lfofx_idle and lfofx_stock, for the three other LFOs

// The wagon a choice turns: the chosen one while it carries an effect, else the one under the lamp.
static int extra_knob_of(int host, u32 slot, int pick) {
    return (pick > 0 && pick <= WAGONS && wagons[CI(host, slot)][pick - 1].type >= 0) ? pick - 1 : mirror[CI(host, slot)];
}

// One wagon that is not the lamp's, turned: its words into the scratch and its type into the slot's type word, the
// apply, the result kept for the wagon's run of this block, the scratch and the type word put back. A wagon that is
// parked or not built gets nothing; the kinds that keep a phase still have their call (call_parked), on a scratch
// that is put back.
static void extra_turn(int host, u32 slot, int knob, void* object, u32* block, int cls, LfoApplyFn real, int call_parked) {
    volatile u32* ctx = (volatile u32*)STOCK_CTX;
    u32 kept[PARAMS];
    for (int i = 0; i < PARAMS; ++i) kept[i] = ctx[i];
    Live* l = &live[host][knob];
    const Wagon* w = &wagons[CI(host, slot)][knob];
    void* obj = l->obj;
    i32 type = l->type;
    if (obj == 0 || type != w->type || type < 0 || type >= TYPES || !w->coupled) {
        if (call_parked) {
            real(object, block, cls);
            for (int i = 0; i < PARAMS; ++i) ctx[i] = kept[i];
        }
        lfox_idle[host] = lfox_idle[host] + 1;
        return;
    }
    FxMod* m = &fx_mod[host][knob];
    const u32* from = (m->valid && m->obj == obj) ? m->words : l->ctx;   // as an LFO before this one left them at this block, else the wagon's own
    volatile u32* type_word = (volatile u32*)(HOST[host].type_array + 4u * slot);
    u32 kept_type = *type_word;
    for (int i = 0; i < PARAMS; ++i) ctx[i] = from[i];
    *type_word = (u32)type;
    real(object, block, cls);
    for (int i = 0; i < PARAMS; ++i) { m->words[i] = ctx[i]; ctx[i] = kept[i]; }
    *type_word = kept_type;
    m->obj = obj;
    m->valid = 1;
    lfox_turned[host] = lfox_turned[host] + 1;
}

// Audio thread. Non-zero when the lamp's effect was moved on the scratch (stock's answer).
extern "C" int op1f_lfofx_extra(int host, void* object, u32* block, int pick, const u8* midi_pick) asm("op1f_lfofx_extra");
extern "C" int op1f_lfofx_extra(int host, void* object, u32* block, int pick, const u8* midi_pick) {
    LfoApplyFn real = (LfoApplyFn)(*(u32**)object)[2];
    int cls = host ? 5 : 2;
    if (!chain_ready[host]) {
        lfox_stock[host] = lfox_stock[host] + 1;
        return real(object, block, cls);
    }
    u32 slot = RD32(HOST[host].built_slot) & 7u;
    if (!place_rides(host, slot)) {                            // R14: no ride of "train": every pick is the first wagon's (the lamp's effect on the scratch)
        lfox_stock[host] = lfox_stock[host] + 1;
        return real(object, block, cls);
    }
    u32 vtable = *(u32*)object;
    int lamp = mirror[CI(host, slot)];
    if (vtable == MIDI_LFO_FX_VTABLE) {                        // four destinations, each with its wagon: a call for the lamp's effect, one for each other wagon (as lfofx_apply_midi)
        int target[MIDI_DESTS];
        int other = 0;
        for (int i = 0; i < MIDI_DESTS; ++i) {
            target[i] = ((i32)block[LFO_MIDI_DEST_WORD + i] >> 27) == (i32)LFO_DEST_FX ? extra_knob_of(host, slot, midi_pick[i]) : -1;
            if (target[i] >= 0 && target[i] != lamp) other = 1;
        }
        if (!other) {
            lfox_stock[host] = lfox_stock[host] + 1;
            return real(object, block, cls);
        }
        u32 part[PARAMS];
        for (int i = 0; i < PARAMS; ++i) part[i] = block[i];
        for (int i = 0; i < MIDI_DESTS; ++i) if (target[i] >= 0 && target[i] != lamp) part[LFO_MIDI_DEST_WORD + i] = 0;
        int result = real(object, part, cls);
        for (int knob = 0; knob < WAGONS; ++knob) {
            if (knob == lamp) continue;
            int mine = 0;
            for (int i = 0; i < MIDI_DESTS; ++i) if (target[i] == knob) mine = 1;
            if (!mine) continue;
            for (int i = 0; i < PARAMS; ++i) part[i] = block[i];
            for (int i = 0; i < MIDI_DESTS; ++i) if (target[i] != knob) part[LFO_MIDI_DEST_WORD + i] = 0;
            extra_turn(host, slot, knob, object, part, cls, real, 0);
        }
        return result;
    }
    int knob = extra_knob_of(host, slot, pick);
    if (knob == lamp || !lfo_class_to_fx(vtable, block)) {     // the lamp's effect, another destination, a class not read through: stock's apply on the scratch as it stands
        lfox_stock[host] = lfox_stock[host] + 1;
        return real(object, block, cls);
    }
    extra_turn(host, slot, knob, object, block, cls, real, 1);
    return 0;
}

// What the LFO unit's log line says of the fx side: the three counts since the last call.
extern "C" void op1f_lfofx_extra_counts(u32* out) asm("op1f_lfofx_extra_counts");
extern "C" void op1f_lfofx_extra_counts(u32* out) {
    out[0] = lfox_turned[0]; out[1] = lfox_idle[0]; out[2] = lfox_stock[0];
    lfox_turned[0] = 0; lfox_idle[0] = 0; lfox_stock[0] = 0;
}

// R5: a wagon's pack's effect run once, through the base, at the wagon's place in the chain, on the instrument's two
// buses: the wagon's four words as the unit keeps them (those the LFOs turned this block, else the wagon's own), on as
// its coupling says (an effect with tails rings out while the wagon is uncoupled; the base calls nothing for one
// without), fresh until a run has reached the effect. Timed into the wagon's own measure. A run the base refuses leaves
// the buses as they were: the wagon is silent. No line, no division, nothing of the firmware's.
// R38: `values` the words to run on where given (the first wagon's: the unit's scratch, which stock's LFOs turn).
// 32: a coupled run taken goes into the wagon's window (gauge_run), every run taken into the block's sum.
static void run_rack(int host, int knob, const Wagon* w, Live* l, u32 id, const int* values, u32 slot) {
    void* obj = l->obj;
    FxMod* m = &fx_mod[host][knob];
    Op1fRackRun run;
    run.bytes = (u32)sizeof(Op1fRackRun);
    run.id = id;
    run.form = OP1F_RACK_WORDS;
    run.frames = BUS_SAMPLES;
    run.left = run_left;
    run.right = run_right;
    run.values = values ? values : (const int*)((m->valid && m->obj == obj) ? m->words : l->ctx);
    run.on = w->coupled ? 1u : 0u;
    run.fresh = l->fresh ? 1u : 0u;
    int loud = run.on ? bus_loud() : 0;                       // 32: before the run, the bus going in
    u32 t = cycles();
    int answer = op1f_rack_run(&op1f_card_fx_train, rack_which(host, knob), &run);
    u32 dt = cycles() - t;
    if (answer != 0) {
        rk.refused[host] = rk.refused[host] + 1;
        return;
    }
    rk.runs[host] = rk.runs[host] + 1;
    if (run.on || l->tails) l->fresh = 0;                     // the effect was called: it has been told
    volatile Stat* s = &wagon_stat[host][knob];
    s->sum += dt;
    s->count += 1;
    if (dt > s->max) s->max = dt;
    guard_sum[host] += dt;                                    // 32
    if (run.on || l->tails) block_dt[host][knob] += dt;       // 32: a ring-out's too; not a run that called nothing
    if (run.on) gauge_run(host, knob, id, slot, t, dt, loud);
}

// P62 (fx train 30): the light look's tap (fx train/build_p62_train_light.cpp, the outside contributor's TRAIN v10 to v24,
// their B1 display-only ring, taken as they wrote it less its peak envelope, which their page no longer reads): after
// each wagon has run, every eighth sample of the block, the mean of left and right, into a ring of 32 for that wagon;
// a sequence word odd while the audio thread writes. It runs only while op1f_p62_tap is the host's number plus one:
// the frame sets it while the light look is on and its page dresses that host's train, 0 otherwise (one word read
// and compared per wagon run, nothing else, while the look is off). No allocation, division or firmware call.
#ifdef OP1F_HOST
extern "C" volatile u32 op1f_p62_tap;
volatile u32 op1f_p62_tap;
#else
extern "C" volatile u32 op1f_p62_tap asm("op1f_p62_tap");
volatile u32 op1f_p62_tap;
#endif
#define TV_ON(host) (op1f_p62_tap == (u32)(host) + 1u)
static volatile u32 tv_slot[HOSTS];
struct WaveTap { volatile u32 seq, write, count; volatile int data[32]; };
static WaveTap wave_tap[HOSTS][WAGONS];

static void tv_begin_block(int host, u32 slot) {
    if (tv_slot[host] != slot + 1u) {
        for (int k = 0; k < WAGONS; ++k) {
            WaveTap& t = wave_tap[host][k];
            ++t.seq;
            t.write = 0;
            t.count = 0;
            ++t.seq;
        }
        tv_slot[host] = slot + 1u;
    }
}
static void tv_measure(int host, int knob) {
    WaveTap& t = wave_tap[host][knob];
    ++t.seq;
    u32 at = t.write;
    for (int i = 0; i < BUS_SAMPLES; i += 8) {
        t.data[at] = ((run_left[i] >> 16) + (run_right[i] >> 16)) >> 1;
        at = (at + 1u) & 31u;
    }
    t.write = at;
    if (t.count < 32u) t.count += 8u;
    ++t.seq;
}
// The frame's: the tap's word set (the host's number plus one, or 0); on a change every host's rings start again at
// their next block.
extern "C" void op1f_p62_tap_set(u32 word) asm("op1f_p62_tap_set");
extern "C" void op1f_p62_tap_set(u32 word) {
    if (op1f_p62_tap == word) return;
    for (int h = 0; h < HOSTS; ++h) tv_slot[h] = 0;
    op1f_p62_tap = word;
}
// The frame's snapshot of a wagon's ring, oldest first, 31 points: 0 when the audio thread changed it meanwhile, it is
// not full, or it is another slot's; else its sequence word.
extern "C" u32 op1f_p62_scope_read(int host, int slot, int knob, int* out) asm("op1f_p62_scope_read");
extern "C" u32 op1f_p62_scope_read(int host, int slot, int knob, int* out) {
    if (host < 0 || host >= HOSTS || knob < 0 || knob >= WAGONS || slot < 0 || tv_slot[host] != (u32)slot + 1u) return 0;
    const WaveTap& t = wave_tap[host][knob];
    u32 seq = t.seq;
    if ((seq & 1u) || t.count < 32u) return 0;
    u32 at = t.write;
    for (int j = 0; j < 31; ++j) out[j] = t.data[(at + (u32)j) & 31u];
    if (seq != t.seq || tv_slot[host] != (u32)slot + 1u) return 0;
    return seq;
}

// 20: the wagons at the positions [from, to) of the slot's train, on run_left and run_right: the first wagon through
// stock's object while `lamp` (a sound's: the master's own effect runs in the firmware, between the master's two
// parts), every other wagon while `extras` (the place rides "train"). 18's loop, for a range of positions.
static int mirror_held(int host, u32 slot);
static void run_positions(int host, u32 slot, int from, int to, int lamp, int extras) {
    Wagon* ws = wagons[CI(host, slot)];
    u32 ord = order_word[CI(host, slot)];
    int mir = mirror[CI(host, slot)];
    for (int pos = from; pos < to; ++pos) {
        int knob = (int)((ord >> (8 * pos)) & 3u);
        Wagon* w = &ws[knob];
        if (w->type < 0) continue;
        if (held(host, knob, slot)) continue;                     // 32: the guard's wagon, while it carries what was held: silent, a ring-out cut
        if (knob == mir) {
            u32 rack = live[host][knob].rack;                     // R38: a pack's effect on the first wagon of a place in the train: its run at the train's place (on the scratch's words), or silence; never the unit's object it stands on
            if (rack) {                                           // R38: the master's on its own eight words (no LFO turns them; its effect is switched off)
                if (extras && rack != (u32)RACK_SILENT) { run_rack(host, knob, w, &live[host][knob], rack, (const int*)(host == MASTER_HOST ? HOST[host].param_block : STOCK_CTX), slot); if (TV_ON(host)) tv_measure(host, knob); }
                continue;
            }
            if (mirror_held(host, slot)) continue;                // R38: its rack not ready while the slot holds its words: silence, never the unit's object on them
            if (!lamp || !RD8(HOST[host].fx_active + slot)) continue;
            void* obj = (void*)RD32(FX_PRODUCER);
            if (obj) { run_one(host, knob, obj, (void*)STOCK_CTX); if (TV_ON(host)) tv_measure(host, knob); }
        } else {
            if (!extras) continue;
            u32 rack = live[host][knob].rack;                     // R5: a pack's effect on this wagon: its run, or silence
            if (rack) {
                if (rack != (u32)RACK_SILENT) { run_rack(host, knob, w, &live[host][knob], rack, 0, slot); if (TV_ON(host)) tv_measure(host, knob); }
                continue;
            }
            if (!w->coupled) continue;
            void* obj = live[host][knob].obj;
            if (obj) { run_live(host, knob, obj, (fx_mod[host][knob].valid && fx_mod[host][knob].obj == obj) ? (void*)fx_mod[host][knob].words : (void*)live[host][knob].ctx); if (TV_ON(host)) tv_measure(host, knob); }   // H4: the instance's fixed state on its own region; I2: the words stock's LFO turned this block, when it aims at this wagon; P62: the light look's tap
        }
    }
}

static void peak_of(int host, const int* bus) {                // H3: the bus's largest sample, for the page
    int peak = 0;
    for (int i = 0; i < BUS_SAMPLES; ++i) { int v = bus[i]; if (v < 0) v = -v; if (v > peak) peak = v; }
    if ((u32)peak > bus_peak[host]) bus_peak[host] = (u32)peak;
}

// ---------------------------------------------------------------- R36 (fx train 24): the train's autogain
//
// At the end of a train its output is brought toward the loudness of its input by an amount kept per chain, 0 to 100 %
// in steps of 5 (0 at first: the audio path untouched, nothing measured, nothing multiplied). Set by holding T3 on
// the train page and turning any knob (ag_turn).
//
// The files. In user/op1f.json's slot arrays, the master's element and the sound's
// own member: the gain tail, the tag 102 (AG_TAG) then the amount, right behind the kept texts' tail when there is one,
// else right behind the names' tail; only when the amount is above 0 (a names' tail of four empty names is then written
// for a chain that has none), so a train at 0 writes fx train 23's integers. Read (gain_from_tail): a 102 there followed
// by a multiple of 5 from 5 to 100 is the amount, anything else 0. Its two integers come out of the sound's room
// after the kept texts (ag_tail_fit): when the texts leave no room for them, the amount gives way (a pack's effect's own
// settings matter more), stays in memory, and a line says it was not saved. A preset: the member "gain" at its top level, only above 0;
// its load sets the chain's amount, 0 when it has none. fx train 23 reads up to the kept texts' tail and past "gain".
//
// The bus is Q1.31 (the card's header: full scale -2^31 to 2^31 - 1). A level is the mean absolute value of the
// block's 64 left and 64 right samples, each shifted down 8 bits before the sum, so the sum is the mean over two:
// at most 2^30 (AG_FULL), no overflow. Two followers, the entry's and the exit's, with the same dynamics, one pole a
// block (64 samples, 1.45 ms): up by 1/32 of the gap (46 ms), down by 1/2048 (2.97 s), so that a train whose
// loudness builds within a note (a delay's repeats) is matched at what it builds to and the gain stays put through the
// next notes (in a test: under 1 dB within a note after the first), while a louder effect picked
// mid-play is matched within about 180 ms. The activity gate: a block whose entry's own level is under
// AG_FLOOR (60.2 dB under full scale) moves nothing; one at the floor or above but more than 12 dB under the entry's
// follower moves no gain and decays both followers by 1/1024 (1.49 s), the same factor, so their ratio and the gain
// stay put and a player who goes on softer passes the gate again within about a second; the multiplier stays,
// still applied. So silence, the tails after the notes and an effect's echoes never move the gain (a first
// build let a delay's echoes pull the tail 8 dB down). While either follower is under AG_FLOOR the gain holds
// too. Else the gap log2(entry) - log2(exit) (fixed-point log2 in 1/65536 of an
// octave: the highest bit and a table), held to -24 .. +12 dB, times the amount (in 1/1024: no division by 100) is
// the target; the gain moves to it by 1/32 + 1/64 a block going down (31 ms), by 1/512 going up (0.74 s); a table of
// exp2 makes its multiplier (4096 for unity), ramped across the block from the
// last block's, the output held to full scale. The amount back to 0 (or the ride ended) after a gain: one block more
// ramps the last multiplier to unity (ag_fade), then nothing. No division, no long long, nothing of the firmware's,
// nothing logged: counters for the frame's line (ag_line).
enum { AG_STEP = 5, AG_MOST = 100, AG_SHOW_MS = 1000, AG_FULL = 1 << 30, AG_FLOOR = 1 << 20, AG_UNITY = 4096, AG_DETENTS_MOST = 20 };
enum { AG_TAG = 102, AG_TAIL_INTS = 2 };                       // the files' gain tail: the tag, then the amount
enum { AG_DOWN_MOST = -261247, AG_UP_MOST = 130624 };          // -24 dB and +12 dB in 1/65536 of an octave (dB / 6.0206 x 65536)
static const int AG_LOG2[33] = {                               // log2(1 + i/32) x 65536
    0, 2909, 5732, 8473, 11136, 13727, 16248, 18704, 21098, 23433, 25711, 27936, 30109, 32234, 34312, 36346, 38336,
    40286, 42196, 44068, 45904, 47705, 49472, 51207, 52911, 54584, 56229, 57845, 59434, 60997, 62534, 64047, 65536 };
static const int AG_EXP2[33] = {                               // 2^(i/32) x 16384
    16384, 16743, 17109, 17484, 17867, 18258, 18658, 19066, 19484, 19911, 20347, 20792, 21247, 21713, 22188, 22674, 23170,
    23678, 24196, 24726, 25268, 25821, 26386, 26964, 27554, 28158, 28774, 29405, 30048, 30706, 31379, 32066, 32768 };
static u8 ag_amount[CHAINS];                                   // by CI(host, slot): 0 to 100, steps of 5 (the key thread writes, the audio thread reads)
static struct {
    int entry, exit;                                           // the followers: the mean |sample| over two (AG_FULL full scale)
    int gain;                                                  // the applied gain, log2 in 1/65536 of an octave (0 unity)
    int mult;                                                  // its multiplier in the last block, 1/4096
    u32 chain;                                                 // the chain it follows (CI)
    int on;                                                    // it ran on `chain` and was not reset since (else it starts anew: the followers at 0, the gain unity); the master's paused blocks keep it
    int entered;                                               // the master: part 0 measured the entry this block
    int active;                                                // this block passed the activity gate (ag_enter)
} ag[HOSTS];
static volatile u32 ag_blocks[HOSTS], ag_held[HOSTS], ag_active[HOSTS], ag_no_stage;   // the audio thread's counts, read and cleared by ag_line
static u8 ag_unsaved[CHAINS];                                  // the chain's amount was left out of its last write (the room short): its line said
static int ag_press_turned[HOSTS], ag_turn_seen[HOSTS], ag_turn_ms[HOSTS];   // the key thread's: a turn while T3 is down, when
static int ag_hold_list[HOSTS];                                // the list open by this press's T3 hold, no key nor turn on it since (list_frame sets it)

static int ag_level(const int* left, const int* right) {
    u32 sum = 0;
    for (int i = 0; i < BUS_SAMPLES; ++i) {
        int l = left[i], r = right[i];
        u32 a = l < 0 ? 0u - (u32)l : (u32)l;
        u32 b = r < 0 ? 0u - (u32)r : (u32)r;
        sum += (a >> 8) + (b >> 8);
    }
    return (int)sum;
}

static int ag_follow(int y, int x) {                           // x and y from 0 to AG_FULL; the answer too (the shifts of a negative gap round down: held at 0)
    int d = x - y;
    if (d > 0) return y + (d >> 5);
    y += d >> 11;
    return y < 0 ? 0 : y;
}

static int ag_log2(u32 x) {                                    // log2(x) x 65536, any x (0 answers 0)
    if (x == 0) return 0;
    int p = 0;
    u32 t = x;
    if (t >> 16) { t >>= 16; p += 16; }
    if (t >> 8) { t >>= 8; p += 8; }
    if (t >> 4) { t >>= 4; p += 4; }
    if (t >> 2) { t >>= 2; p += 2; }
    if (t >> 1) p += 1;
    u32 m = (p <= 30 ? x << (30 - p) : x >> 1) - (1u << 30);   // the fraction under the highest bit, 30 bits
    int i = (int)(m >> 25);
    int rest = (int)((m >> 9) & 0xffffu);
    return p * 65536 + AG_LOG2[i] + (((AG_LOG2[i + 1] - AG_LOG2[i]) * rest) >> 16);
}

static int ag_exp2(int g) {                                    // 2^(g / 65536) x 4096, g from AG_DOWN_MOST to AG_UP_MOST
    int n = g >> 16;                                           // -4 to 1
    int f = g & 0xffff;
    int i = f >> 11, rest = f & 0x7ff;
    int m = AG_EXP2[i] + (((AG_EXP2[i + 1] - AG_EXP2[i]) * rest) >> 11);
    int s = 2 - n;                                             // 1 to 6
    return (m + (1 << (s - 1))) >> s;
}

static int ag_mul(int v, int m) {                              // v x m / 4096 held to full scale, m under 2^14
    int hi = v >> 16;
    u32 lo = (u32)v & 0xffffu;
    int p = hi * m;
    if (p >= (1 << 27)) return 0x7fffffff;
    if (p < -(1 << 27)) return (int)0x80000000u;
    int r = (int)((lo * (u32)m) >> 12);
    int s = p * 16;
    if (s > 0x7fffffff - r) return 0x7fffffff;
    return s + r;
}

// The multiplier ramped across the block from `from` to `to` (1/4096), reaching `to` at the last sample; at unity both
// ends, the samples as they are.
static void ag_ramp(int from, int to, int* left, int* right) {
    if (from == AG_UNITY && to == AG_UNITY) return;
    int g = from * 64, step = to - from;
    for (int i = 0; i < BUS_SAMPLES; ++i) {
        g += step;
        int m = g >> 6;
        left[i] = ag_mul(left[i], m);
        right[i] = ag_mul(right[i], m);
    }
}

// Before the wagons: the follower of the entry (the state starts anew for another chain or after a reset: ag_fade).
// The activity gate: the block is active when its entry's own level is at the floor or above and no more than 12 dB
// under the entry's follower (4 x level >= follower, as level >= follower / 4); else (silence, the tails after the
// notes, the echoes of an effect while nothing is played) nothing moves: the followers and the gain hold.
static void ag_enter(int host, u32 ci, const int* left, const int* right) {
    if (!ag[host].on || ag[host].chain != ci) {
        ag[host].entry = 0; ag[host].exit = 0; ag[host].gain = 0; ag[host].mult = AG_UNITY;
        ag[host].chain = ci;
        ag[host].on = 1;
    }
    int level = ag_level(left, right);
    ag[host].active = level >= (int)AG_FLOOR && level >= (ag[host].entry >> 2);
    if (ag[host].active) ag[host].entry = ag_follow(ag[host].entry, level);
    else if (level >= (int)AG_FLOOR) {                         // sound, but more than 12 dB under: both followers decay together (the lock-in's way out)
        ag[host].entry -= ag[host].entry >> 10;
        ag[host].exit -= ag[host].exit >> 10;
    }
}

// After them: on an active block the follower of the exit and the gain moved (held while a follower is under the
// floor); the multiplier ramped across the block (flat when nothing moved).
static void ag_leave(int host, int amount, int* left, int* right) {
    ag_blocks[host] = ag_blocks[host] + 1;
    if (ag[host].active) {
        ag[host].exit = ag_follow(ag[host].exit, ag_level(left, right));
        ag_active[host] = ag_active[host] + 1;
    }
    if (!ag[host].active || ag[host].entry < (int)AG_FLOOR || ag[host].exit < (int)AG_FLOOR) ag_held[host] = ag_held[host] + 1;
    else {
        int diff = ag_log2((u32)ag[host].entry) - ag_log2((u32)ag[host].exit);
        if (diff < (int)AG_DOWN_MOST) diff = AG_DOWN_MOST;
        if (diff > (int)AG_UP_MOST) diff = AG_UP_MOST;
        int target = (diff * (int)(((u32)amount * 1311u) >> 7)) >> 10;   // the amount in 1/1024 (100 % 1024)
        int d = target - ag[host].gain;
        if (d < 0) ag[host].gain += (d >> 5) + (d >> 6);
        else ag[host].gain += d >> 9;
    }
    int from = ag[host].mult, to = ag_exp2(ag[host].gain);
    ag[host].mult = to;
    ag_ramp(from, to, left, right);
}

// The amount gone to 0 (or the ride ended) after a block that applied a gain: one block more, the multiplier ramped
// from the last block's to unity (nothing measured), so that the gain ends without a step; then nothing, as at 0.
static void ag_fade(int host, int* left, int* right) {
    int from = ag[host].mult;
    ag[host].on = 0;
    ag[host].gain = 0;
    ag[host].mult = AG_UNITY;
    ag_ramp(from, AG_UNITY, left, right);
}

// The master's part 1 with an amount but no entry this block (its stage dropped for a block or more, or its word a
// frame late): the multiplier ramped to unity as ag_fade does, the followers, the gain and the chain kept (`on`
// stays), so that the entry back on the same chain resumes from them (ag_leave ramps unity back to the gain).
static void ag_pause(int host, int* left, int* right) {
    int from = ag[host].mult;
    ag[host].mult = AG_UNITY;
    ag_ramp(from, AG_UNITY, left, right);
}

extern "C" void op1f_fx_chain_run(int host) asm("op1f_fx_chain_run");
extern "C" void op1f_fx_chain_run(int host) {
    if (&op1f_lfo4_block) op1f_lfo4_block(host);               // I5: the second LFO's fx-side call, before any wagon reads the scratch
    u32 slot = RD32(HOST[host].built_slot) & 7u;
    if (&op1f_extra_now && op1f_extra_now) {                   // X7: an extra sound renders (slot is its own): its effect as the unit runs it, then out, before the autogain, the LFO's turned words, the peak and the counters
        void* obj = (void*)RD32(FX_PRODUCER);
        u32* vtable = obj ? *(u32**)obj : 0;
        if (vtable && RD8(HOST[host].fx_active + slot) && !mirror_held(host, slot)) ((ProcessFn)vtable[2])(obj, (int*)L_BUS, (int*)R_BUS, (void*)STOCK_CTX);
        return;
    }
    run_left = (int*)L_BUS;                                    // 20: the instrument's buses
    run_right = (int*)R_BUS;
    guard_clear(host);                                         // 32: this block's sums
    if (TV_ON(host)) tv_begin_block(host, slot);               // P62: the light look's tap, while its page shows this host
    if (chain_ready[host]) {
        u32 rides = op1f_train_rides;                             // R14: read once a call
        int extras = (int)((rides >> ((u32)host * (u32)SLOTS + slot)) & 1u);   // the other wagons play only while the place rides "train"
        u32 ci = CI(host, slot);
        int amount = extras ? (int)ag_amount[ci] : 0;          // R36: the autogain, while the place rides "train"
        int fade = !amount && ag[host].on && ag[host].mult != (int)AG_UNITY;   // the first block at 0 after a gain: its ramp to unity
        if (amount) ag_enter(host, ci, (const int*)L_BUS, (const int*)R_BUS);
        else if (!fade) ag[host].on = 0;
        run_positions(host, slot, 0, WAGONS, 1, extras);
        if (amount) ag_leave(host, amount, (int*)L_BUS, (int*)R_BUS);
        else if (fade) ag_fade(host, (int*)L_BUS, (int*)R_BUS);
        guard_block(host, slot);                               // 32: the train's sum against its ceiling
    } else {                                                   // as stock: the slot's producer while fx_active
        void* obj = (void*)RD32(FX_PRODUCER);
        if (obj && RD8(HOST[host].fx_active + slot) && !mirror_held(host, slot)) run_one(host, mirror[CI(host, slot)], obj, (void*)STOCK_CTX);   // R38: not on a first wagon's pack's effect's words (silence until its rack is ready)
        if (ag[host].on) ag_fade(host, (int*)L_BUS, (int*)R_BUS);   // R36: a gain of before ramped to unity (the chain not ready: a build under way)
    }
    for (int k = 0; k < WAGONS; ++k) fx_mod[host][k].valid = 0;   // I2: the turned words were this block's
    peak_of(host, (const int*)L_BUS);                          // H3: the train runs while the instrument sounds
    u32 total = cycles() - op1f_fx_t0[host];
    volatile Stat* c = &chain_stat[host];
    c->sum += total;
    c->count += 1;
    if (total > c->max) c->max = total;
}

// 20: the master's train, on the audio thread, in two parts around the master's own effect, which is the first wagon
// (the unit's effect under the layer): the card's stage before the master's effect (part 0) runs the wagons placed
// before the first one; the layer's process after it (part 1) runs the wagons after it. Where the stage is not called
// (the base left it aside or switched it off: master_stage_ok 0), part 1 runs the wagons before the first one too,
// first: the first wagon then comes first in the sound. Nothing while the master does not ride "train". Timed into the
// master's section.
static int position_of(int host, u32 slot, int knob) {
    for (int p = 0; p < WAGONS; ++p) if (knob_at(host, slot, p) == knob) return p;
    return 0;
}

static volatile u32 master_stage_ok;                            // the frame's op1f_stage for the stage's ask
extern "C" void op1f_train_master_run(int part, int* left, int* right) asm("op1f_train_master_run");
extern "C" void op1f_train_master_run(int part, int* left, int* right) {
    const int host = MASTER_HOST;
    if (!chain_ready[host] || !place_rides(host, 0)) {         // R36: a gain applied at the block before ends with part 1's ramp to unity (ag_fade)
        if (part != 0 && ag[host].on) ag_fade(host, left, right);
        ag[host].entered = 0;
        guard_clear(host);                                     // 32: no train, no sum
        return;
    }
    u32 t0 = cycles();
    run_left = left;
    run_right = right;
    int split = position_of(host, 0, mirror[CI(host, 0)]);
    int amount = (int)ag_amount[CI(host, 0)];                  // R36: the autogain spans both parts, the master's effect between: only with the stage
    if (part == 0) {
        if (TV_ON(host) && tv_slot[host] != 1u) tv_begin_block(host, 0);   // P62: the light look's tap
        if (amount && master_stage_ok) { ag_enter(host, CI(host, 0), left, right); ag[host].entered = 1; }
        else ag[host].entered = 0;                             // `on` stays for part 1's pause or fade
        if (split > 0) { run_positions(host, 0, 0, split, 0, 1); master_stat.before = master_stat.before + 1; }
    } else {
        if (TV_ON(host)) {                                     // P62: the light look's tap; the master's own effect ran between the two parts: its output, before the wagons after it
            tv_begin_block(host, 0);
            int mir = mirror[CI(host, 0)];
            if (!live[host][mir].rack && !mirror_held(host, 0) && wagons[CI(host, 0)][mir].type >= 0 && RD8(HOST[host].fx_active)) tv_measure(host, mir);
        }
        if (!master_stage_ok && split > 0) { run_positions(host, 0, 0, split, 0, 1); master_stat.no_stage = master_stat.no_stage + 1; }
        run_positions(host, 0, split, WAGONS, 0, 1);
        master_stat.after = master_stat.after + 1;
        if (amount && master_stage_ok && ag[host].entered && ag[host].on) ag_leave(host, amount, left, right);
        else if (amount) {                                     // the stage gone or no entry this block: the multiplier to unity, the followers and the gain kept for the entry's return
            if (!master_stage_ok) ag_no_stage = ag_no_stage + 1;
            if (ag[host].on) ag_pause(host, left, right);
        } else if (ag[host].on) ag_fade(host, left, right);   // the amount at 0: a gain of before ramped to unity, then anew
        ag[host].entered = 0;
        peak_of(host, left);
        guard_block(host, 0);                                  // 32: both parts' wagons (part 0's left in guard_sum), against the master's ceiling
    }
    u32 total = cycles() - t0;
    volatile Stat* c = &chain_stat[host];
    c->sum += total;
    c->count += 1;
    if (total > c->max) c->max = total;
}

// ---------------------------------------------------------------- the wagons' values

static void params_default(int type, u32* out) {
    for (int i = 0; i < PARAMS; ++i) out[i] = type >= 0 ? word_of(DEFAULTS[type][i]) : 0;
}

static void remember(int host, u32 slot, int knob, const Wagon* w) {
    if (w->type < 0) return;
    if (rack_name[CI(host, slot)][knob][0]) return;                    // R5: a pack's effect's words are not its type's own
    for (int i = 0; i < PARAMS; ++i) memory[CI(host, slot)][knob][w->type][i] = w->params[i];
    memory_set[CI(host, slot)][knob][w->type] = 1;
}

static void slot_write_params(int host, u32 slot, const u32* params) {
    for (int i = 0; i < PARAMS; ++i) WR32(HOST[host].param_block + 0x20u * slot + 4u * i, params[i]);
}

static void slot_read_params(int host, u32 slot, u32* params) {
    for (int i = 0; i < PARAMS; ++i) params[i] = RD32(HOST[host].param_block + 0x20u * slot + 4u * i);
}

static int slot_type(int host, u32 slot) {
    int type = (int)RD32(HOST[host].type_array + 4u * slot);
    return (type >= 0 && type < TYPES) ? type : NONE;
}

// R6c (fx train 16): the slot's object is the one the audio thread runs: the audio mode is this instrument's and its
// built slot (the slot whose words the audio thread copies for the effect) is this slot.
static int slot_plays(int host, u32 slot) {
    if (host == MASTER_HOST) return 1;                         // 20: the master's effect runs at every block
    return (int)RD32(MODE_AUDIO) == host && (RD32(HOST[host].built_slot) & 7u) == slot;
}

// R6c: the firmware's effect slot written in the firmware's own order (its effect apply, 1.7.0 0x8d4f635c, 1.7.3
// 0x8d4f635c): where the slot plays, the object's word set to 0 first, so that the audio thread runs no effect while
// the type and the words change; then the type word, the eight words, the on byte; then the object made where the
// firmware's apply makes it (the slot plays and is the one the GUI shows), else the word left 0 for the firmware's
// change of slot or mode, which makes the object from the type word at the end of its fade. The caller writes the
// document and its line after. Answers 1 where it made the object.
static int slot_put(int host, u32 slot, int type, const u32* params, int on) {
    if (host == MASTER_HOST) {
        // 20: the master's effect, in the order of a sound's apply: its object's word 0 first (the audio thread tests it
        // before the master's effect and runs none meanwhile), then the type word, the eight words and the on byte 0,
        // then the object made anew for index 1, then the firmware's own switch (on_master), as the base puts the
        // master's effect back. The mixer's own save writes the master's effect from these words.
        WR32(MASTER_PRODUCER, 0);
        WR32(HOST[host].type_array, type);
        slot_write_params(host, 0, params);
        WR8(HOST[host].fx_active, 0);
        STOCK_BUILD_PRODUCER(1, type);
        STOCK_ON_MASTER(on ? 1u : 0u);
        return 1;
    }
    int plays = slot_plays(host, slot);
    if (plays) WR32(FX_PRODUCER, 0);
    WR32(HOST[host].type_array + 4u * slot, type);
    slot_write_params(host, slot, params);
    WR8(HOST[host].fx_active + slot, on ? 1 : 0);
    if (!plays || gui_slot(host) != slot) return 0;
    STOCK_BUILD_PRODUCER(0, type);
    return 1;
}

// Clears every other wagon whose type conflicts with `type` (the one-wagon-per-type rule after an adoption; nothing
// with the regions of H4, where conflicts() is 0).
static void dedupe(int host, u32 slot, int keep_knob, int type) {
    for (int k = 0; k < WAGONS; ++k) {
        if (k == keep_knob || rack_name[CI(host, slot)][k][0]) continue;   // R5: a pack's effect builds nothing of its type
        Wagon* w = &wagons[CI(host, slot)][k];
        if (conflicts(host, w->type, type)) {
            remember(host, slot, k, w);
            w->type = NONE;
            for (int i = 0; i < PARAMS; ++i) w->params[i] = 0;
            if (st.current_slot[host] == (int)slot) { st.pending_type[host][k] = NONE; st.pending_since[host][k] = (int)st.frames - REST_FRAMES; }
        }
    }
}

static void set_text(void* obj, const char* key, const char* text);       // the json helpers, below
static int doc_fx_active(void* doc);

// H6c: the record's document follows the effect the module puts on stock's slot. Stock keeps the slot's effect in
// the document as well (fx_type, fx_params, fx_active): the slots file carries it, the boot and a slot switch
// apply it, and the effect page's widgets read it, so a document left at the browser's last effect while the
// module had put another on the slot (a pick on the mirror knob, a preset load) showed that effect's parameters
// and saved them to the slots file: the H6b finding (synth_slots.json said delay with fazer's defaults while the
// slot ran nitro, then fazer). The type word, the block and the byte were right; the document is written here
// with them, and the type the chain knows the document by follows, so the next apply finds the chain standing.
// fx_type has no stock setter (its seven references are reads): the name goes in through the json string setter
// on the key's entry; the fx_params setter queues the record's write job (the changed virtual), so the slots
// file follows as after a knob turn on the page. Every write is logged (the first twenty-four).
static void mirror_document(int host, u32 slot, const Wagon* w, const char* why) {
    if (host == MASTER_HOST) { doc_type[CI(host, slot)] = w->type; return; }   // 20: the master has no document: its words are what the mixer saves
    void* record = (void*)patch_record(host, slot);
    void* doc = (void*)(patch_record(host, slot) + 8);
    int had = doc_type[CI(host, slot)];
    set_text(doc, FX_TYPE_KEY, fx_name(w->type));
    STOCK_SET_PARAMS_DOC(record, w->params);
    STOCK_SET_ACTIVE_DOC(record, w->coupled ? 1 : 0);
    doc_type[CI(host, slot)] = w->type;
    ++st.doc_writes;
    st.doc_ms = st.ms;
    if (st.doc_lines < 24) {
        ++st.doc_lines;
        STOCK_LOG(3, LOG_FILE, 22, "chain document: %s s%u (%s): %s onto the slot and the document (the document had %s), %s, params %d %d %d %d; %u documents written in all",
                  host_word(host), slot, why, fx_name(w->type), fx_name(had), w->coupled ? "coupled" : "uncoupled",
                  int_of(w->params[0]), int_of(w->params[1]), int_of(w->params[2]), int_of(w->params[3]), st.doc_writes);
    }
}

// Stock's slot and the mirrored wagon agree. When the slot already runs the wagon's effect, stock's values are the
// authority (its document carries the knob turns made on the effect page, its fx_active byte the toggles), and the
// wagon takes them (H1f; H1e had written the wagon's values over them, zeros for every slot it had just met). When the
// slot runs another effect, it takes the wagon's type, parameters and coupling, and the producer is rebuilt as the
// browser does it, in the host's own mode only (the producer storage is shared by the synth and the drum; stock
// rebuilds from the type word otherwise).
static u8 switch_owed[CHAINS];                                 // 17: 1 + the knob of the first wagon coupled while its switch was left to the rest (empty, or the slot another effect's); 0 none
static u8 document_owed[CHAINS];                               // 17: 1 + the first wagon's knob where an effect came over a switch owed with the document saying off; 0 none
// 17: the switch owed, given: the slot's and its document's.
static void switch_give(int host, u32 slot) {
    switch_owed[CI(host, slot)] = 0;
    document_owed[CI(host, slot)] = 0;
    WR8(HOST[host].fx_active + slot, 1);
    doc_active(host, slot, 1);
}

// 17: the document owed, given once the slot's switch is found on (the unit's list switches the slot on and not its document).
static void document_give(int host, u32 slot, int knob) {
    if (document_owed[CI(host, slot)] != knob + 1 || !RD8(HOST[host].fx_active + slot)) return;
    document_owed[CI(host, slot)] = 0;
    doc_active(host, slot, 1);
}

// 17: the sound slot left at a change of slot, which drops a push that waits: what is owed is given first.
static void switch_leave(int host, u32 slot) {
    int knob = mirror[CI(host, slot)];
    const Wagon* w = &wagons[CI(host, slot)][knob];
    if (w->type < 0 || rack_name[CI(host, slot)][knob][0] || slot_type(host, slot) != w->type) return;
    if (switch_owed[CI(host, slot)] == knob + 1 && w->coupled && st.push_pending[host]) switch_give(host, slot);
    document_give(host, slot, knob);
}

// R38: whether a pack's effect on the first wagon is the train's (played by the rack at the train's place, no ride of
// it): a sound's place that rides "train", or whose ride of it a load made due; the master while it rides "train" (its
// ride is the base's: no load makes one due).
static int mirror_in_train(int host, u32 slot) {
    if (host == MASTER_HOST) return place_rides(host, 0);
    return place_rides(host, slot) || rd.due[host * SLOTS + (int)slot];
}

// R38: the first wagon carries a pack's effect that is the train's (mirror_in_train): the unit's object of the type it
// stands on never runs for it (run_positions, op1f_fx_chain_run: its rack, or silence while that is not ready), and it
// counts its declared cost (wagon_cost). Any thread: a name's first byte and the rides' word.
static int mirror_carries(int host, u32 slot) {
    int m = mirror[CI(host, slot)];
    return rack_name[CI(host, slot)][m][0] && wagons[CI(host, slot)][m].type >= 0 && mirror_in_train(host, slot);
}

// R38: the unit's slot holds the first wagon's pack's effect's words (set where mirror_push
// writes them for the train; cleared once a push, a load, an adoption or the end of the train has written another
// effect's words, after those writes); and a sound's place that left "train" with one on its first wagon, no pick of
// the unit's list seen yet (rides_frame, record_applied, left_frame): its wagon is kept as it is, no ride of it asked.
static volatile u8 slot_pack_words[CHAINS];
static u8 left_wait[CHAINS];
static u32 applied_at[CHAINS];                                                       // the frame + 1 of the slot's last apply (record_applied), 0 none

// R38: the unit's object of the type the first wagon's pack's effect stands on is skipped (run_positions,
// op1f_fx_chain_run: the rack plays, or silence while it is not ready) only while the slot holds that effect's words, in
// the train or waiting for a pick after it: before a turn's rest the effect of before plays, as fx train 24 had it.
static int mirror_held(int host, u32 slot) {
    u32 ci = CI(host, slot);
    int m = mirror[ci];
    return slot_pack_words[ci] && rack_name[ci][m][0] && wagons[ci][m].type >= 0 && (mirror_in_train(host, slot) || left_wait[ci]);
}

// R38: the first wagon's Live: a rack's (build_rack, made ready by rack_frame, run by run_positions in place of the
// unit's object) while it carries a pack's effect in the train; else none, the unit's object plays it. At the knob's
// rest (the frame without a push waiting, and mirror_push): before it the wagon plays what it played. The master's
// effect, which the firmware runs itself, is held off meanwhile at the firmware's switch (another switch: MIDI).
static void mirror_live(int host, u32 slot) {
    int m = mirror[CI(host, slot)];
    Live* l = &live[host][m];
    const Wagon* w = &wagons[CI(host, slot)][m];
    const char* name = rack_name[CI(host, slot)][m];
    if (mirror_in_train(host, slot) && name[0] && w->type >= 0) {
        if (!l->rack || l->type != w->type || !name_same(l->rack_name, name)) build_rack(host, m, w->type, name);
        if (host == MASTER_HOST && RD8(HOST[host].fx_active)) STOCK_ON_MASTER(0u);
        return;
    }
    if (!l->rack && !l->rack_name[0]) return;
    l->rack = 0;                                                                   // the audio thread meets the unit's object from now on
    asm volatile("" ::: "memory");
    l->obj = 0;
    l->rack_name[0] = 0;
    l->type = NONE;
}

static void mirror_silent(int host, u32 slot);
// R38: `whole` where the slot held another wagon's pack's effect until now (a click that made this wagon the first):
// the wagon's own words and switch go to the slot, never read from it.
static void mirror_push(int host, u32 slot, int whole = 0) {
    int knob = mirror[CI(host, slot)];
    Wagon* w = &wagons[CI(host, slot)][knob];
    if (rack_name[CI(host, slot)][knob][0] && w->type >= 0 && mirror_in_train(host, slot)) {
        // R38: a pack's effect on the first wagon in the train: the rack plays it (its Live first, so that no block meets
        // the unit's object of the type it stands on), and the slot takes that type with the wagon's words and coupling,
        // as a pick of that type would, the wagon's words kept (the pick's start values, not the slot's)
        mirror_live(host, slot);
        if (host == MASTER_HOST) {
            // R38: the master's effect, which the firmware runs between the train's two parts: that type with the
            // wagon's words, switched off at the firmware's switch, so that it runs nothing there (the rack's `on` is
            // the wagon's coupling); what the mixer's own save writes
            if (slot_type(host, slot) != w->type) slot_put(host, slot, w->type, w->params, 0);
            else {
                slot_write_params(host, slot, w->params);
                if (RD8(HOST[host].fx_active)) STOCK_ON_MASTER(0u);
            }
            doc_type[CI(host, slot)] = w->type;
        } else if (slot_type(host, slot) == w->type) {
            slot_write_params(host, slot, w->params);
            doc_params(host, slot, w->params);
            WR8(HOST[host].fx_active + slot, w->coupled ? 1 : 0);
            if (w->coupled != doc_fx_active((void*)(patch_record(host, slot) + 8))) doc_active(host, slot, w->coupled);
        } else {
            slot_put(host, slot, w->type, w->params, w->coupled);
            mirror_document(host, slot, w, "push");
        }
        switch_owed[CI(host, slot)] = 0;
        stock_type_seen[CI(host, slot)] = slot_type(host, slot);
        slot_pack_words[CI(host, slot)] = 1;                                     // R38: the slot holds its words now (mirror_held)
        return;
    }
    if (rack_name[CI(host, slot)][knob][0] && w->type >= 0) {                     // R5: a pack's effect wished on the first wagon: the frame rides it
        mirror_silent(host, slot);
        return;
    }
    // R38: the first wagon played a pack's effect in the train until this pick: its rack ends before the unit's object
    // plays, and the slot (which held that effect's words and, on the master, its switch off) takes the wagon's pick
    // whole, as another type would, even where the unit's effect picked is the type the pack's stood on
    int was_rack = whole || live[host][knob].rack != 0 || live[host][knob].rack_name[0] != 0;   // R38: or the slot held the first wagon of before's (open_wagon_page)
    if (w->type >= 0) {
        if (slot_type(host, slot) == w->type && !was_rack) {
            slot_read_params(host, slot, w->params);
            if (switch_owed[CI(host, slot)] == knob + 1 && w->coupled) switch_give(host, slot);   // 17: the switch a hold left to this rest, not read back as off
            w->coupled = RD8(HOST[host].fx_active + slot) ? 1 : 0;
        } else {
            slot_put(host, slot, w->type, w->params, w->coupled);                   // R6c: the firmware's order, the object made before the document
            mirror_document(host, slot, w, "push");                                 // H6c: the document too
        }
        switch_owed[CI(host, slot)] = 0;
    } else {
        WR8(HOST[host].fx_active + slot, 0);
        if (host < INSTRUMENTS && doc_fx_active((void*)(patch_record(host, slot) + 8))) doc_active(host, slot, 0);   // H6c: an empty mirror wagon is an inactive effect in the document as well (19: the master has none)
        if (w->coupled) switch_owed[CI(host, slot)] = (u8)(knob + 1);            // R38: that "off" is the empty wagon's own, not an uncoupling: the next effect brings the wagon's coupling (17's switch owed; a push of the slot's own type read our 0 back, 17 to 24)
    }
    // R38: the rack ends only now, after the slot's writes (slot_put clears the producer's word first, then the type and
    // the words): until here the rack plays, so that no block runs the unit's object of the type the pack's effect stood
    // on, on its words; then the slot holds another effect's words
    mirror_live(host, slot);
    slot_pack_words[CI(host, slot)] = 0;
    stock_type_seen[CI(host, slot)] = slot_type(host, slot);
}

// R5: the first wagon with a pack's effect it has not yet been given (a wish: a pick waiting for the frame, or one
// whose pack is away): the slot holds the effect it stands on with the wagon's words, switched off in the slot and in
// its document, so the sound passes it dry and a file says no effect is on.
static void mirror_silent(int host, u32 slot) {
    int knob = mirror[CI(host, slot)];
    Wagon* w = &wagons[CI(host, slot)][knob];
    if (host == MASTER_HOST) {                                                     // 20: the master: no document
        if (slot_type(host, slot) != w->type) slot_put(host, slot, w->type, w->params, 0);
        else WR8(HOST[host].fx_active, 0);
        doc_type[CI(host, slot)] = w->type;
        stock_type_seen[CI(host, slot)] = slot_type(host, slot);
        return;
    }
    void* record = (void*)patch_record(host, slot);
    void* doc = (void*)(patch_record(host, slot) + 8);
    WR8(HOST[host].fx_active + slot, 0);
    if (slot_type(host, slot) != w->type) {
        slot_put(host, slot, w->type, w->params, 0);                               // R6c: the firmware's order, switched off
        set_text(doc, FX_TYPE_KEY, fx_name(w->type));
        STOCK_SET_PARAMS_DOC(record, w->params);
        doc_type[CI(host, slot)] = w->type;
    }
    if (doc_fx_active(doc)) STOCK_SET_ACTIVE_DOC(record, 0);
    stock_type_seen[CI(host, slot)] = slot_type(host, slot);
}

static void mark_dirty(int host);
static u8 wish_from_pick[CHAINS];                              // R5: the first wagon's wish came from a pick on the train: the effect's start values, not the wagon's words

// R5: the first wagon given the pack's effect it wishes, the way the owner gives a sound one in the unit's list: the
// unit's own pick of the effect's id, which the base takes (W2): the place rides the effect, the firmware picks the
// effect it stands on, applies the record and asks for the slots file (the apply's reconcile takes that effect onto
// the first wagon, whose wish is spent first). The wagon keeps its coupling (the list's pick switches the effect on;
// the train's keeps the wagon's), and, where `keep`, its own four words, which the base writes over with the effect's
// start values at its next frame: put back now and at the frames that follow (restore). Nothing while the pack is away.
static void mirror_ride(int host, u32 slot, int keep) {
    if (host == MASTER_HOST) return;                                       // 20: the master has no record to pick on (R38: a pack's effect on its first wagon is the train's, mirror_in_train)
    int knob = mirror[CI(host, slot)];
    const Op1fRackEntry* e = rack_find(rack_name[CI(host, slot)][knob]);
    if (e == 0) return;
    Wagon* w = &wagons[CI(host, slot)][knob];
    u32 saved[PARAMS];
    for (int i = 0; i < PARAMS; ++i) saved[i] = w->params[i];
    int coupled = w->coupled;
    rack_name[CI(host, slot)][knob][0] = 0;
    kept_drop(host, slot, knob);                               // 19: the ride's values are the sound's own, kept by the base
    wish_from_pick[CI(host, slot)] = 0;
    switch_owed[CI(host, slot)] = 0;                               // 17: the ride brings the wagon's own switch
    document_owed[CI(host, slot)] = 0;
    void* record = (void*)patch_record(host, slot);
    STOCK_PICK(record, (int)e->id);
    w = &wagons[CI(host, slot)][mirror[CI(host, slot)]];
    w->coupled = coupled;
    WR8(HOST[host].fx_active + slot, coupled ? 1 : 0);
    if (keep) {
        for (int i = 0; i < PARAMS; ++i) w->params[i] = saved[i];
        slot_write_params(host, slot, saved);
        STOCK_SET_PARAMS_DOC(record, saved);
    }
    restore[host].due = 1;
    restore[host].slot = (int)slot;
    restore[host].keep = keep;
    restore[host].coupled = coupled;
    restore[host].frame = st.frames;
    for (int i = 0; i < PARAMS; ++i) restore[host].params[i] = saved[i];
    stock_type_seen[CI(host, slot)] = slot_type(host, slot);
    mirror_ride_id[host] = e->id;                                          // the frame asks the base again; meanwhile the train names it
    mirror_ride_slot[host] = slot;
    ++rk.rides;
    if (rk.ride_lines < (u32)RACK_LINES) {
        ++rk.ride_lines;
        STOCK_LOG(3, LOG_FILE, 41, "chain ride: %s s%u knob %d: the first wagon given '%s' by the unit's pick of entry %u (on %s), %s, %s", host_word(host), slot, knob,
                  rack_name_of(e), e->id, fx_name(rack_rides(e)), coupled ? "coupled" : "uncoupled", keep ? "its own values kept" : "the effect's start values");
    }
    mark_dirty(host);
}

// R5: the frames after the unit's pick put the first wagon's coupling, and its own four words where they are kept,
// back over what the base set at its frame (the effect's start values, the switch it keeps for a ride).
static void restore_frame(int host, u32 slot) {
    if (!restore[host].due || restore[host].slot != (int)slot) return;
    u32 age = st.frames - restore[host].frame;
    if (age == 0) return;
    if (age > (u32)RESTORE_FRAMES) { restore[host].due = 0; return; }
    Wagon* w = &wagons[CI(host, slot)][mirror[CI(host, slot)]];
    if (slot_type(host, slot) != w->type) { restore[host].due = 0; return; }
    if (restore[host].keep) {
        u32 now[PARAMS];
        slot_read_params(host, slot, now);
        int differs = 0;
        for (int i = 0; i < PARAMS; ++i) if (now[i] != restore[host].params[i]) differs = 1;
        if (differs) {
            slot_write_params(host, slot, restore[host].params);
            doc_params(host, slot, restore[host].params);
        }
        for (int i = 0; i < PARAMS; ++i) w->params[i] = restore[host].params[i];
    }
    if ((RD8(HOST[host].fx_active + slot) ? 1 : 0) != (restore[host].coupled ? 1 : 0)) WR8(HOST[host].fx_active + slot, restore[host].coupled ? 1 : 0);
    w->coupled = restore[host].coupled;
}

// R5: the first wagon's wish, at each frame for the slot on the screen: given where its pack is here (the pick's start
// values, or the wagon's own words); held silent where it is away, in the slot and in its document (the unit's own key
// on the effect's page switches the effect the wish stands on, which plays nothing of the pack's: the file must not say
// it is on), the wagon's own coupling kept.
static void wish_frame(int host, u32 slot) {
    if (host == MASTER_HOST) return;                                       // 20: as mirror_ride
    if (mirror_in_train(host, slot)) return;                               // R38: the train's (mirror_push, mirror_live): no ride of it
    if (left_wait[CI(host, slot)]) return;                                 // R38: the train left, no pick seen yet: kept as it is (left_frame)
    int knob = mirror[CI(host, slot)];
    if (!rack_name[CI(host, slot)][knob][0] || wagons[CI(host, slot)][knob].type < 0) return;
    if (rack_find(rack_name[CI(host, slot)][knob])) { mirror_ride(host, slot, wish_from_pick[CI(host, slot)] ? 0 : 1); return; }
    if (RD8(HOST[host].fx_active + slot)) {
        WR8(HOST[host].fx_active + slot, 0);
        if (doc_fx_active((void*)(patch_record(host, slot) + 8))) STOCK_SET_ACTIVE_DOC((void*)patch_record(host, slot), 0);
        ++rk.hold_offs;
        if (rk.hold_lines < (u32)HOLD_LINES) {
            ++rk.hold_lines;
            STOCK_LOG(2, LOG_FILE, 42, "chain rack: %s s%u: the first wagon's '%s' has its pack away: the unit's %s is held off", host_word(host), slot,
                      rack_name[CI(host, slot)][knob], fx_name(wagons[CI(host, slot)][knob].type));
        }
    }
}

static void mark_dirty(int host) {
    room_changed = 1;                                          // 33: the snapshot of the figures follows 8 s on (room_watch)
    room_changed_ms = st.ms;
    st.dirty[host] = 1;
    st.dirty_since[host] = (int)st.frames;
    if (!ls.keep_loaded) ls.loaded_slot[host] = -1;            // H5: the chain changed, the lamp goes out
}

// 32: the frame's table of the packs' effects as this unit measured them (gauge_frame), by their place in the base's
// list, kept over a restart by the effect's name (measures_frame): the highest window level folded (cycles a
// block), the runs whose bus going in had sound (held at SOUND_RUNS_MOST), heard once those reach HEARD_RUNS (about
// five seconds of blocks); the level last said in the log.
enum { HEARD_RUNS = 3445, SOUND_RUNS_MOST = 1 << 24, LEVEL_MOST = 1 << 28, MEASURE_MOST = OP1F_EFFECTS_MOST };
struct EffectMeasure { u32 level, sound_runs, heard, said; };
static EffectMeasure measured[MEASURE_MOST];
// 32: the table kept over a restart (measures_frame, user/pf/fxtrain/measures.txt): read once, then marked changed at a
// level risen, runs with sound grown while not yet heard, an effect heard; the chain's clock (st.ms) of the last change.
static struct { u32 read, no_path, changed, changed_ms, tried, tried_ms, known, sum, length, writes, failures, same; } mk;

static const EffectMeasure* measure_of(const Op1fRackEntry* e) {
    int i = rack_index(e);
    return i >= 0 && i < (int)MEASURE_MOST ? &measured[i] : 0;
}

// 32: the figure a pack's effect counts against the ceiling: once heard, its measured level and an eighth more; until
// then what it declares, or that measure where it is higher already (an effect that ran heavier than it says is never
// let back on at what it says). Every count of a pack's effect goes through here.
static u32 pack_figure(const Op1fRackEntry* e) {
    if (e == 0 || e->effect == 0) return 0;
    const EffectMeasure* m = measure_of(e);
    u32 measure = m ? m->level + (m->level >> 3) : 0u;
    if (m && m->heard) return measure;
    return measure > e->effect->cycles ? measure : e->effect->cycles;
}
static int pack_heard(const Op1fRackEntry* e) { const EffectMeasure* m = e ? measure_of(e) : 0; return m && m->heard; }

// R5: a wagon's cost: a pack's effect's is what it declares (nothing while its pack is away), the first wagon's riding
// one's likewise; the unit's own as before. `with_type` with `with_cycles` stands for a pick on `except_knob`: a pack's
// effect's declared cost, or -1 for the type's own. 32: a pack's effect's its figure (pack_figure).
static u32 cargo_cost(int type, const char* name, int coupled) {
    if (type < 0 || type >= TYPES || !coupled) return 0;
    if (name && name[0]) { const Op1fRackEntry* e = rack_find(name); return e ? pack_figure(e) : 0u; }
    return COST_MAX[type];
}

// 17: what runs in the first wagon's place now: the slot's producer, which is the effect of before until a pick's rest
// and for as long as a dropped pick leaves it there. A ride counts what it declares.
static const Op1fRackEntry* mirror_riding(int host, u32 slot);
static u32 mirror_runs(int host, u32 slot) {
    if (wagons[CI(host, slot)][mirror[CI(host, slot)]].type < 0 || !RD8(HOST[host].fx_active + slot)) return 0;
    int type = slot_type(host, slot);
    if (type < 0 || type >= TYPES) return 0;
    const Op1fRackEntry* riding = mirror_riding(host, slot);
    return riding && rack_rides(riding) == type ? pack_figure(riding) : COST_MAX[type];   // 32: its figure
}

// 17: at a turn or a hold (`at_turn`) the first wagon counts no less than what runs there; the needle says what the
// wagons show. 19: a wagon's share alone, for the line of a turn that stands.
static u32 wagon_cost(int host, u32 slot, int k, int at_turn) {
    const Wagon* w = &wagons[CI(host, slot)][k];
    u32 cost = cargo_cost(w->type, cargo_name(host, slot, k), w->coupled);
    if (at_turn && k == mirror[CI(host, slot)] && !mirror_carries(host, slot)) {   // 17; R38: not a pack's effect in the train (the unit's object never runs for it): its declared cost
        u32 runs = mirror_runs(host, slot);
        if (runs > cost) cost = runs;
    }
    return cost;
}

static u32 chain_cost(int host, u32 slot, int except_knob, int with_type, int with_cycles) {
    // 17: at a turn or a hold a knob is left out (`except_knob`), the needle leaves none out
    u32 sum = 0;
    for (int k = 0; k < WAGONS; ++k) {
        if (k == except_knob) {
            if (with_type >= 0 && with_type < TYPES) sum += with_cycles >= 0 ? (u32)with_cycles : COST_MAX[with_type];
            continue;
        }
        sum += wagon_cost(host, slot, k, except_knob >= 0);
    }
    return sum;
}

// 33 (the review): every wagon's figure taken anew (room_then) when what the unit has free changes, or 8 s after the
// last change of a train; at the first look. From the frame, and before a pick or a coupling is weighed.
static void room_watch() {
    if (!unit_room()) return;
    u32 f = unit_free();
    if (room_snapped && f == room_free_seen && !(room_changed && st.ms - room_changed_ms >= (u32)ROOM_SETTLE_MS)) return;
    for (int h = 0; h < HOSTS; ++h)
        for (u32 s = 0; s < (h == MASTER_HOST ? 1u : (u32)SLOTS); ++s)
            for (int k = 0; k < WAGONS; ++k) room_then[CI(h, s)][k] = (u16)per_mille(wagon_cost(h, s, k, 0));
    room_free_seen = f;
    room_changed = 0;
    room_snapped = 1;
}

// 33: the room for a pick or a coupling on the knob under a base that measures the unit's room, per mille of a block:
// what the unit has free, less what every other wagon of every train has gained since that was measured (what one has
// lost given back), plus what this wagon carried then. So a turn does not climb on its own last pick, nor two couplings
// pass on one free figure. Below 0 when the others' gains are more than the unit has free.
static int room_of(int host, u32 slot, int knob) {
    room_watch();
    int gain = 0;
    for (int h = 0; h < HOSTS; ++h)
        for (u32 s = 0; s < (h == MASTER_HOST ? 1u : (u32)SLOTS); ++s)
            for (int k = 0; k < WAGONS; ++k)
                if (h != host || s != slot || k != knob) gain += (int)per_mille(wagon_cost(h, s, k, 0)) - (int)room_then[CI(h, s)][k];
    return (int)unit_free() - gain + (int)room_then[CI(host, slot)][knob];
}

// 33: what the room leaves a pick or a coupling on the knob: under a base that measures the unit's room, room_of (at
// least 0), per mille of a block; else (32) what the rest of the train leaves under its ceiling, in cycles a block. And
// whether an effect of `with_cycles` (-1: the type's own) is over it.
static u32 room_left(int host, u32 slot, int knob) {
    if (unit_room()) { int r = room_of(host, slot, knob); return r < 0 ? 0u : (u32)r; }
    u32 others = chain_cost(host, slot, knob, NONE, -1), ceiling = ceiling_of(host);
    return others >= ceiling ? 0u : ceiling - others;
}
static int over_room(int host, u32 slot, int knob, int with_type, int with_cycles) {
    if (unit_room()) return (int)per_mille(with_cycles >= 0 ? (u32)with_cycles : COST_MAX[with_type]) > room_of(host, slot, knob);
    return chain_cost(host, slot, knob, with_type, with_cycles) > ceiling_of(host);
}

static int type_in_use(int host, u32 slot, int type, int except_knob) {
    for (int k = 0; k < WAGONS; ++k)
        if (k != except_knob && !rack_name[CI(host, slot)][k][0] && conflicts(host, wagons[CI(host, slot)][k].type, type)) return 1;   // R5: not a pack's effect's wagon
    return 0;
}

// R6b (M1): the picker's order: none first, then the unit's own effects its list shows and every registered effect,
// sorted by name in byte order. An item is NONE, a type of the unit's (0 to 10), or ORDER_RACK plus an entry of the
// base's list. 21: no table of it: a turn walks it straight from the base's list (order_next, order_prev), whatever
// the list's length (up to OP1F_EFFECTS_MOST, 128 from base 49), and an item is an int. 20's table of signed chars,
// made at the frame and sized by that number, offered only the list's first 17 or 18 entries built with 16, and
// built with 128 turned every entry from the 65th on (index 64) into a negative item (a row of none, a pick of a stray type).
enum { ORDER_RACK = 64, ORDER_END = -2 };                  // 21: ORDER_END stands past the last item: the walk's end
static volatile u32 order_fazer;                           // 21: the fazer byte as the frame read it last (R6b's order_build read it there)

static const char* order_name(int item) {
    if (item == NONE) return "";
    if (item >= ORDER_RACK) {
        const Op1fRackEntry* e = rack_entry((u32)(item - ORDER_RACK));
        return e ? rack_name_of(e) : "";
    }
    return fx_name(item);
}

static int name_before(const char* a, const char* b) {     // byte order, as the unit's list sorts its rows
    for (u32 i = 0;; ++i) {
        u32 x = (u8)a[i], y = (u8)b[i];
        if (x != y) return x < y;
        if (x == 0) return 0;
    }
}

// 21: whether the order holds the item, of the items `packs` lets in: ORDER_NO_PACKS none of the packs' effects (the
// first wagon's turn), ORDER_RIDEABLE those that stand on an effect a pack's may ride (another wagon's: the others a
// turn passes anyway), ORDER_ALL every one. NONE always; the unit's own as its list shows them; every entry of the
// base's list but a layer.
enum { ORDER_NO_PACKS = 0, ORDER_RIDEABLE = 1, ORDER_ALL = 2 };
// The unit's effects other packs hide from its lists (base 60, the effects hidden): a turn's walk (ORDER_NO_PACKS,
// ORDER_RIDEABLE) passes them by; ORDER_ALL (where a wagon's cargo stands) still holds them, so a wagon that carries one
// keeps it. Both names weak: on an older base they are 0 and every effect the unit's list shows is in the order.
extern "C" const char effect_hide_mark OP1F_NAMED("op1f_effect_hide_1") __attribute__((weak));
extern "C" int op1f_effect_shown(unsigned type) OP1F_NAMED("op1f_effect_shown") __attribute__((weak));
static int order_holds(int item, int packs) {
    if (item == NONE) return 1;
    if (item >= 0 && item < TYPES) {
        if (item == TYPE_VOCODER || (item == TYPE_FAZER && !order_fazer)) return 0;
        return packs == ORDER_ALL || &effect_hide_mark == 0 || &op1f_effect_shown == 0 || op1f_effect_shown((unsigned)item) != 0;
    }
    if (item < ORDER_RACK || packs == ORDER_NO_PACKS) return 0;
    const Op1fRackEntry* e = rack_entry((u32)(item - ORDER_RACK));
    if (e == 0) return 0;
    if (e->effect && (e->effect->head.flags & (u32)OP1F_EFFECT_LAYER)) return 0;   // R14: a layer ("train" itself among them) is no wagon's cargo: the base runs none at a pack's place
    return packs == ORDER_ALL || rack_rides(e) >= 0;
}

// 21: whether item a (its name a_name) stands before item b (b_name): by name in byte order, and of equal names the
// lower item first, which is the order 20's insertion sort left them in (the unit's by type, then the list's by
// index). NONE's name is "" and its item the lowest: it stands first.
static int order_before(int a, const char* a_name, int b, const char* b_name) {
    if (name_before(a_name, b_name)) return 1;
    return !name_before(b_name, a_name) && a < b;
}

// 21: the item after `from` in the order, of those `packs` lets in, or ORDER_END past the last (and from ORDER_END).
// One scan of the unit's eleven and the base's list; `from` need not be one `packs` lets in.
static int order_next(int from, int packs) {
    if (from == ORDER_END) return ORDER_END;
    const char* from_name = order_name(from);
    int best = ORDER_END;
    const char* best_name = 0;
    u32 n = rack_entry_count;
    for (u32 c = 0; c < (u32)TYPES + n; ++c) {
        int item = c < (u32)TYPES ? (int)c : ORDER_RACK + (int)(c - (u32)TYPES);
        if (!order_holds(item, packs)) continue;
        const char* name = order_name(item);
        if (!order_before(from, from_name, item, name)) continue;                 // not after `from`
        if (best != ORDER_END && !order_before(item, name, best, best_name)) continue;
        best = item;
        best_name = name;
    }
    return best;
}

// 21: the item before `from`, of those `packs` lets in: from ORDER_END the last, from the first NONE, and from NONE
// ORDER_END (nothing stands before it: the walk's end). One scan, as order_next.
static int order_prev(int from, int packs) {
    if (from == NONE) return ORDER_END;
    const char* from_name = from == ORDER_END ? 0 : order_name(from);
    int best = NONE;
    const char* best_name = "";
    u32 n = rack_entry_count;
    for (u32 c = 0; c < (u32)TYPES + n; ++c) {
        int item = c < (u32)TYPES ? (int)c : ORDER_RACK + (int)(c - (u32)TYPES);
        if (!order_holds(item, packs)) continue;
        const char* name = order_name(item);
        if (from_name && !order_before(item, name, from, from_name)) continue;    // not before `from`
        if (!order_before(best, best_name, item, name)) continue;
        best = item;
        best_name = name;
    }
    return best;
}

// R5, R6b: where a wagon's cargo stands in the picker's order; a pack's effect whose pack is away stands past the end,
// a type the order does not hold at its start. 21: the item itself (ORDER_END past the end, NONE at the start), not a
// place in a table.
static int cargo_item(int host, u32 slot, int knob) {
    const char* name = cargo_name(host, slot, knob);
    int want = wagons[CI(host, slot)][knob].type;
    if (name) {
        const Op1fRackEntry* e = rack_find(name);
        int i = e ? rack_index(e) : -1;
        if (i < 0) return ORDER_END;
        want = ORDER_RACK + i;
    }
    if (order_holds(want, ORDER_ALL)) return want;
    return name ? (int)ORDER_END : (int)NONE;
}

// 17: the pack's effect the first wagon's place rides as the base has it (the frame's op1f_rack_at), whatever a turn
// not yet at rest has made of the wagon's type. A pick of the effect it stands on brings it back until that rest.
static const Op1fRackEntry* mirror_riding(int host, u32 slot) {
    u32 id = mirror_ride_id[host];
    if (id == 0 || mirror_ride_slot[host] != slot) return 0;
    for (u32 i = 0; i < rack_entry_count; ++i) {
        const Op1fRackEntry* e = rack_entry(i);
        if (e && e->id == id) return e;
    }
    return 0;
}

static u8 turn_passed[HOSTS][WAGONS];                          // 17: the knob's turn has passed an effect since its last rest

// 20: a turn that stands on an effect over the ceiling (pick, below; the header). Written by the key thread (the turns
// and the presses), each a whole word, the knob last; read by the frame, which also ends a stand whose page is gone.
static volatile int browse_knob[HOSTS] = { -1, -1, -1 };      // the knob whose turn stands on such an effect, or -1
static volatile int browse_item[HOSTS], browse_type[HOSTS];   // the effect, an item of the picker's order; the type it stands on
static volatile u32 browse_slot[HOSTS], browse_need[HOSTS], browse_left[HOSTS];   // the slot; its cost, and what the ceiling leaves it (cycles a block; 33: room_left's, per mille of a block under a base that measures the unit's room)
static volatile u32 browse_declared[HOSTS];                   // 32: that cost is what a pack's effect declares (not yet heard), for the line
static volatile u32 browse_net[HOSTS], browse_free[HOSTS];    // 33: under base 77, the words: the need less what the wagon carried at the last measure, and the unit's free (per mille)
static volatile u32 browse_stands;                            // stands since the start, for the log

static void browse_end(int host) { browse_knob[host] = -1; }

// A refused pick or coupling: the page names the effect in red for a second, with FULL and the red needle (H3).
static void refuse(int host, int knob, int type, const char* name) {
    ++st.refusals;
    st.flash_until[host] = (int)st.frames + FLASH_FRAMES;
    st.refused_knob[host] = knob;
    st.refused_type[host] = type;
    name_put(rk.refused_name[host], name);
}

// A turn of the wagon's knob: the next or previous effect in the browser's order (19: one over the ceiling is stood on,
// not picked; 17 went on past it to the next that fits), and past, without
// the regions of H4, the types another wagon carries; the label changes at once, the instance after
// the knob's rest. R5: past the unit's own eleven, every registered effect, in the list's order: the wagon takes the
// effect it stands on as its type and the pack's start values as its four words (a stock effect's remembered words are
// for that effect alone); on the first wagon the pack's effect is a wish the frame turns into a ride after the rest.
// R38: but on the first wagon of a place in the train (mirror_in_train) it is the train's, as on the others: no ride.
static void pick(int host, int knob, int delta) {
    u32 slot = gui_slot(host);
    Wagon* w = &wagons[CI(host, slot)][knob];
    int item = cargo_item(host, slot, knob);                                 // 21: the item itself, walked from the base's list (20: a place in the frame's table)
    if (browse_knob[host] == knob && browse_slot[host] == slot && order_holds(browse_item[host], ORDER_ALL))
        item = browse_item[host];                                            // 20: on from the effect the turn stands on
    int step = delta > 0 ? 1 : -1;
    int first_only = knob == mirror[CI(host, slot)] && !mirror_in_train(host, slot);   // R38: the first wagon of a place in the train walks the others' order
    int packs = first_only ? ORDER_NO_PACKS : ORDER_RIDEABLE;   // 21: the walk passes what the checks below would (one scan an item tried)
    const Op1fRackEntry* riding = knob == mirror[CI(host, slot)] ? mirror_riding(host, slot) : 0;
    if ((int)st.frames - st.pending_since[host][knob] >= REST_FRAMES) turn_passed[host][knob] = 0;
    for (;;) {
        item = step > 0 ? order_next(item, packs) : order_prev(item, packs);
        if (item == ORDER_END) break;                                        // the ends of the list
        const Op1fRackEntry* e = 0;
        int type = item;
        if (type >= ORDER_RACK && first_only) continue;                      // R14: no pack's effect on the first wagon: its pick would make the place ride it and end the train (R38: but in the train, where the rack plays it)
        if (type >= ORDER_RACK) {
            e = rack_entry((u32)(type - ORDER_RACK));
            if (e == 0) return;
            type = rack_rides(e);
            if (type < 0) continue;                                          // not one a pack's effect may stand on (the base refuses such)
        }
        if (!e && type >= 0 && type_in_use(host, slot, type, knob)) continue;
        int back = !e && type >= 0 && riding && type == rack_rides(riding);  // 17: such a pick brings the ride back
        const Op1fRackEntry* over_as = e;
        // 32: an uncoupled wagon costs nothing: its turn walks on as on an empty train (its coupling is held to the ceiling);
        // but the first wagon's turn is held to it still (31's rule): the unit's own effect switch couples it with no check
        int held = w->coupled || knob == mirror[CI(host, slot)];
        int over = held && type >= 0 && over_room(host, slot, knob, type, e ? (int)pack_figure(e) : -1);   // 32: a pack's effect at its figure; 33: the unit's room where the base says it
        if (!over && back && held && over_room(host, slot, knob, type, (int)pack_figure(riding))) {
            over = 1;                                                        // 17: and it has to fit as that too
            over_as = riding;
        }
        if (over) {
            // 20: the turn stands on it (17 went on to the next that fits): the wagon as it was, the page told what it
            // needs and what the rest of the train leaves it, FULL as 17 showed it
            turn_passed[host][knob] = 1;
            browse_item[host] = item;
            browse_type[host] = type;
            browse_slot[host] = slot;
            browse_need[host] = over_as ? pack_figure(over_as) : COST_MAX[type];
            browse_declared[host] = over_as && !pack_heard(over_as) && pack_figure(over_as) == over_as->effect->cycles ? 1u : 0u;   // 32: its figure is what it declares
            browse_left[host] = room_left(host, slot, knob);                 // 33: per mille of a block under a base that measures the unit's room
            if (unit_room()) {                                               // 33: the words read against the unit's FREE
                int net = (int)per_mille(browse_need[host]) - (int)room_then[CI(host, slot)][knob];
                browse_net[host] = net < 0 ? 0u : (u32)net;
                browse_free[host] = unit_free();
            }
            browse_knob[host] = knob;
            ++browse_stands;
            refuse(host, knob, type, rack_name_of(over_as));
            return;
        }
        if (back && turn_passed[host][knob]) continue;                       // 17: no pick of it ends the ride, and the turn would stop there
        if (st.refused_knob[host] == knob) st.flash_until[host] = (int)st.frames;     // 17: this wagon's refusal is over
        browse_end(host);                                                    // 20: and its stand
        remember(host, slot, knob, w);
        w->type = type;
        if (e) {
            rack_start_params(e, type, w->params);                           // R5: the pack's start values
        } else if (type >= 0) {
            if (memory_set[CI(host, slot)][knob][type]) for (int i = 0; i < PARAMS; ++i) w->params[i] = memory[CI(host, slot)][knob][type][i];
            else params_default(type, w->params);
        } else {
            for (int i = 0; i < PARAMS; ++i) w->params[i] = 0;
        }
        name_put(rack_name[CI(host, slot)][knob], rack_name_of(e));
        kept_drop(host, slot, knob);                                         // 19: another effect: the wagon's kept text goes
        if (knob == mirror[CI(host, slot)]) wish_from_pick[CI(host, slot)] = e ? 1 : 0;
        st.pending_type[host][knob] = type;
        st.pending_since[host][knob] = (int)st.frames;
        if (knob == mirror[CI(host, slot)]) st.push_pending[host] = 1;
        ++st.picks;
        mark_dirty(host);
        return;
    }
}

static void move_wagon(int host, int knob, int delta) {
    u32 slot = gui_slot(host);
    int knobs[WAGONS];
    int pos = 0;
    for (int p = 0; p < WAGONS; ++p) {
        knobs[p] = knob_at(host, slot, p);
        if (knobs[p] == knob) pos = p;
    }
    int to = pos + (delta > 0 ? 1 : -1);
    if (to < 0 || to >= WAGONS) return;
    knobs[pos] = knobs[to];
    knobs[to] = knob;
    set_order(host, slot, knobs);
    ++st.moves;
    mark_dirty(host);
}

// 17: a wagon switched on or off. The first wagon's switch and document follow at once; but a coupling while the slot
// still holds another effect, or a pack's effect waits to be given, is left to the push and the ride at the knob's rest,
// which bring the effect and its switch together. Another wagon coupled while its Live is still the effect of before
// its last pick is unpublished until the rest builds its own: no effect runs that the ceiling did not count.
static void couple(int host, u32 slot, int knob, int coupled) {
    Wagon* w = &wagons[CI(host, slot)][knob];
    const char* wish = rack_name[CI(host, slot)][knob];
    w->coupled = coupled ? 1 : 0;                                            // 32: coupled again, a guard's hold on it ends at the next frame (guard_frame)
    if (knob == mirror[CI(host, slot)]) {
        int owed = coupled && (w->type < 0 || slot_type(host, slot) != w->type || wish[0]);
        if (!coupled || w->type < 0 || (slot_type(host, slot) == w->type && !wish[0])) {
            int active = w->type >= 0 && w->coupled;                         // an empty first wagon is an effect switched off to the unit
            WR8(HOST[host].fx_active + slot, active);
            doc_active(host, slot, active);
        }
        switch_owed[CI(host, slot)] = owed ? (u8)(knob + 1) : 0;                 // what is left to the rest, the empty wagon's switch too
        document_owed[CI(host, slot)] = 0;
    } else if (coupled) {
        Live* l = &live[host][knob];
        if (l->type != w->type || !name_same(l->rack_name, wish)) {
            l->obj = 0;
            asm volatile("" ::: "memory");
            l->rack = 0;
            l->rack_name[0] = 0;
            l->type = NONE;
        }
    }
}

// A hold of the wagon's knob couples or uncouples it. 17: a coupling is held to the ceiling as a pick is, a pack's
// effect by what it declares (32: by its figure, pack_figure): over it the wagon stays uncoupled, nothing is written
// and the refusal shows. Uncoupling and coupling an empty wagon always go through.
static void set_coupled(int host, int knob, int coupled) {
    u32 slot = gui_slot(host);
    Wagon* w = &wagons[CI(host, slot)][knob];
    if (coupled && !w->coupled && w->type >= 0 && w->type < TYPES) {
        const char* name = cargo_name(host, slot, knob);
        if (over_room(host, slot, knob, w->type, (int)cargo_cost(w->type, name, 1))) {   // 33: the unit's room where the base says it
            refuse(host, knob, w->type, name);
            return;
        }
    }
    couple(host, slot, knob, coupled);
    mark_dirty(host);
}

// ---------------------------------------------------------------- 32: the measure and the guard, the frame's side

// 32: the place in the base's list of the effect of an id (-1: none, or past the table).
static int measure_index_of(u32 id) {
    if (id == 0) return -1;
    u32 n = rack_entry_count;
    for (u32 i = 0; i < n && i < (u32)MEASURE_MOST; ++i) {
        const Op1fRackEntry* e = rack_entry(i);
        if (e && e->id == id) return (int)i;
    }
    return -1;
}

// 32: a window's level and its runs with sound folded into the effect's measure (the level the highest folded); answers
// the figure the effect was counted at before (0 for an id of no effect in the list). Said in the log: the effect
// heard, and its level risen by more than an eighth over what was said last.
static u32 measure_fold(u32 id, u32 level, u32 loud) {
    int i = measure_index_of(id);
    const Op1fRackEntry* e = i >= 0 ? rack_entry((u32)i) : 0;
    if (e == 0 || e->effect == 0) return 0;
    u32 before = pack_figure(e);
    EffectMeasure* m = &measured[i];
    u32 was_level = m->level, was_runs = m->sound_runs, was_heard = m->heard;
    if (level > (u32)LEVEL_MOST) level = LEVEL_MOST;
    if (level > m->level) m->level = level;
    m->sound_runs = loud >= (u32)SOUND_RUNS_MOST - m->sound_runs ? (u32)SOUND_RUNS_MOST : m->sound_runs + loud;
    if (!m->heard && m->sound_runs >= (u32)HEARD_RUNS) {
        m->heard = 1;
        m->said = m->level;
        STOCK_LOG(3, LOG_FILE, 54, "chain measure: '%s' heard: counted at %u a block from now on (its level %u, the 8th longest run of a second, + 1/8), not the %u declared",   // 32: within the logger's line
                  rack_name_of(e), pack_figure(e), m->level, e->effect->cycles);
    } else if (m->heard && m->level - m->said > (m->said >> 3)) {
        STOCK_LOG(3, LOG_FILE, 55, "chain measure: '%s' rose to a level of %u cycles a block, more than an eighth over the %u said before: counted at %u from now on",
                  rack_name_of(e), m->level, m->said, pack_figure(e));
        m->said = m->level;
    }
    if (m->level > was_level || (!was_heard && (m->heard || m->sound_runs != was_runs))) {   // 32: the kept table changed
        mk.changed = 1;
        mk.changed_ms = st.ms;
    }
    return before;
}

// 32: each wagon's last window as the frame folded it: its effect's id, the slot, the level, and that level less the
// figure the effect was counted at then (above 0: it ran heavier than it was counted).
static u32 gauge_seen[HOSTS][WAGONS], gauge_id[HOSTS][WAGONS], gauge_slot[HOSTS][WAGONS], gauge_level[HOSTS][WAGONS];
static int gauge_excess[HOSTS][WAGONS];
static u32 guard_seen[HOSTS], guard_lines;
enum { GUARD_LINES = 64, NOTICE_MS = 5000 };

// 32: the warning of a wagon the guard switched off (his pick of 2026-12-11: a red box as the base's LOW MEMORY, on any
// screen, in the top right corner, about five seconds; painted by the frame function, op1f_chain_notice): the effect's
// name, and the chain's clock (st.ms) it shows until.
static char notice_name[RACK_NAME];
static u32 notice_until;
static u32 notice_count;                                       // switch-offs warned since the start

static void notice_put(const char* name) {
    name_put(notice_name, name);
    notice_until = st.ms + (u32)NOTICE_MS;
    if (notice_until == 0) notice_until = 1;
    ++notice_count;
}

// 32: the warning for the frame function: the effect's name into `out` (`room` bytes, at least 2) and 1 while it
// shows; 0 and "" when none does. The frame's thread only.
extern "C" int op1f_chain_notice(char* out, int room) asm("op1f_chain_notice");
extern "C" int op1f_chain_notice(char* out, int room) {
    if (out == 0 || room < 2) return 0;
    out[0] = 0;
    if (notice_until == 0 || (int)(notice_until - st.ms) <= 0) { notice_until = 0; return 0; }
    int i = 0;
    for (; i < room - 1 && i < RACK_NAME - 1 && notice_name[i]; ++i) out[i] = notice_name[i];
    out[i] = 0;
    return 1;
}

static void gauge_take(int host, int knob, u32 id, u32 slot, u32 level, u32 loud, int keep_larger) {
    int excess = (int)level - (int)measure_fold(id, level, loud);
    if (keep_larger && gauge_id[host][knob] == id && gauge_slot[host][knob] == slot && gauge_excess[host][knob] >= excess) return;
    gauge_id[host][knob] = id;
    gauge_slot[host][knob] = slot;
    gauge_level[host][knob] = level;
    gauge_excess[host][knob] = excess;
}

// 32: the audio thread's windows ended since the last frame, folded (one a wagon a frame; a window lasts a second).
static void gauge_frame() {
    for (int h = 0; h < HOSTS; ++h)
        for (int k = 0; k < WAGONS; ++k) {
            const GaugeOut* o = &gauge_out[h][k];
            u32 seq = o->seq;
            if ((seq & 1u) || seq == gauge_seen[h][k]) continue;
            u32 id = o->id, slot = o->slot, level = o->level, loud = o->loud;
            if (seq != o->seq) continue;                                   // written meanwhile: at the next frame
            gauge_seen[h][k] = seq;
            gauge_take(h, k, id, slot, level, loud, 0);
        }
}

// 32: the guard's acts on the audio thread (a sound's eight blocks over its ceiling in a second, the master's four, counted
// again after each). The host's last act first: the wagons' windows folded, and where none went over its count, a line.
// Then every wagon's new hold, each in its own record, so that two holds between two frames are both taken: the wagon
// switched off, a coupled one as a hold's uncoupling does, with the refusal's flash when that train is on the screen
// (its hold then held to its new figure), an uncoupled one left so and silent; either way the red box and a line, and
// the hold marked as the frame's switch-off (held_down), whatever the wagon carries by now (the fourth review's 1: a
// turn off and back within the knob's rest left a coupled wagon silent for good): a hold couples it again.
static u32 hold_seen[HOSTS][WAGONS];
static u8 held_down[HOSTS][WAGONS];                                          // 32: the hold's wagon uncoupled (or left so) by the frame: a coupling again ends it

static void guard_frame() {
    for (int host = 0; host < HOSTS; ++host) {
        u32 shift = host == MASTER_HOST ? (u32)GUARD_SHIFT_MASTER : (u32)GUARD_SHIFT;
        u32 slots = host == MASTER_HOST ? 1u : (u32)SLOTS;
        const GuardOut* o = &guard_out[host];
        u32 seq = o->seq;
        if (!(seq & 1u) && seq != guard_seen[host]) {
            u32 slot = o->slot, sum = o->sum, none = o->none, ids[WAGONS], levels[WAGONS];
            for (int k = 0; k < WAGONS; ++k) { ids[k] = o->id[k]; levels[k] = o->level[k]; }
            if (seq == o->seq && slot < slots) {                           // else written meanwhile: at the next frame
                guard_seen[host] = seq;
                for (int k = 0; k < WAGONS; ++k) if (ids[k]) gauge_take(host, k, ids[k], slot, levels[k], 0, 1);   // their windows so far
                if (none && guard_lines < (u32)GUARD_LINES) {
                    ++guard_lines;
                    STOCK_LOG(2, LOG_FILE, 56, "chain guard: %s s%u: block %u over ceiling %u %u times in 1 s: no pack's effect ran, none switched off",
                              host_word(host), slot, sum, ceiling_of(host), 1u << shift);
                }
            }
        }
        for (int k = 0; k < WAGONS; ++k) {
            const HoldOut* h = &hold_out[host][k];
            u32 hs = h->seq;
            if ((hs & 1u) || hs == hold_seen[host][k]) continue;
            u32 slot = h->slot, id = h->id, run = h->run, counted = h->counted, sum = h->sum;
            if (hs != h->seq) continue;                                    // written meanwhile: at the next frame
            hold_seen[host][k] = hs;
            held_down[host][k] = 0;
            if (slot >= slots) continue;
            int at = measure_index_of(id);
            const Op1fRackEntry* e = at >= 0 ? rack_entry((u32)at) : 0; // the held effect (0: its pack away by now)
            Wagon* w = &wagons[CI(host, slot)][k];
            int was = w->coupled;
            if (was) {                                                     // the fourth review's 1: whatever the wagon carries by now (a turn off and back
                couple(host, slot, k, 0);                                  // within the rest, its pack away), so that a hold ends a hold
                mark_dirty(host);
                if (slot == gui_slot(host)) refuse(host, k, w->type, rack_name_of(e));
            }
            held_down[host][k] = 1;
            if (e == 0) continue;                                          // the box and the line only for an effect still known
            notice_put(rack_name_of(e));                                   // 32: the red box, on any screen
            if (guard_lines < (u32)GUARD_LINES) {
                ++guard_lines;
                STOCK_LOG(2, LOG_FILE, 56, "chain guard: %s s%u knob %d '%s' switched off (%s): it ran %u, counted %u; block %u over ceiling %u %u times in 1 s",
                          host_word(host), slot, k, rack_name_of(e), was ? "coupled" : "uncoupled", run, counted, sum, ceiling_of(host), 1u << shift);
            }
        }
    }
    // 32: each wagon's counted figure and a sound's first wagon's ride, of the slot the audio thread runs, for its next
    // pick. Then the holds the frame has taken (held_off read before the record's sequence word: the audio thread runs
    // whole between two of the frame's reads) end once their wagon, switched off by the frame, is coupled again by any
    // path (a hold, a load, the unit's own switch), or once its Live carries another effect (the knob's rest after a
    // turn); a rack silent for a while (the other instrument plays, its pack away) is no change (the third review's 2, 3).
    for (int host = 0; host < HOSTS; ++host) {
        u32 slot = host == MASTER_HOST ? 0u : RD32(HOST[host].built_slot) & 7u;
        for (int k = 0; k < WAGONS; ++k) wagon_counted[host][k] = wagon_cost(host, slot, k, 0);
        wagon_ride[host] = host < INSTRUMENTS && mirror_ride_slot[host] == slot ? mirror_ride_id[host] : 0u;
        for (int k = 0; k < WAGONS; ++k) {
            u32 at = held_off[host][k];
            if (at == 0 || hold_out[host][k].seq != hold_seen[host][k]) continue;
            int end = at > (host == MASTER_HOST ? 1u : (u32)SLOTS);
            if (!end && live[host][k].rack != (u32)RACK_SILENT && held_id[host][k] != carried(host, k, at - 1u)) end = 1;
            if (!end && held_down[host][k] && wagons[CI(host, at - 1u)][k].coupled) end = 1;
            if (end) { held_off[host][k] = 0; held_down[host][k] = 0; }
        }
    }
}

// H3's whole-chain bypass under shift + T3 (toggle_bypass) is gone since H5: the key opens the presets list, and a
// chain whose file remembers parked wagons (the tag-92 mask) gets them back on the line at the load.

static void apply_params(int host, int knob) {
    u32 slot = gui_slot(host);
    Wagon* w = &wagons[CI(host, slot)][knob];
    if (knob == mirror[CI(host, slot)]) {
        slot_write_params(host, slot, w->params);
        doc_params(host, slot, w->params);                                   // stock's own key follows its slot
    } else {
        for (int i = 0; i < PARAMS; ++i) live[host][knob].ctx[i] = w->params[i];
    }
    mark_dirty(host);
}

// Shift + tap: the four knob parameters from stock's own random-preset value function 0x8d51233c(type, index, bias),
// the one its "random preset" job (0x8d4e9724, at 0x8d4e9076) calls for each effect parameter with the descriptor table
// 0x840afe60 behind it, so every value is one stock would write itself (H1b drew 8 to 85 percent of a fixed 0..32767
// scale, which is outside the delay's own ranges: the delay crashed on it); the other four stay at the defaults.
static void randomize(int host, int knob) {
    u32 slot = gui_slot(host);
    Wagon* w = &wagons[CI(host, slot)][knob];
    if (w->type < 0) return;
    if (rack_name[CI(host, slot)][knob][0] && !rack_find(rack_name[CI(host, slot)][knob])) return;   // R5: a pack's effect whose pack is away: nothing rewritten
    for (int i = 0; i < PARAMS; ++i) {
        int value = i < 4 ? (int)(short)STOCK_RANDOM_PARAM(w->type, i, 0) : DEFAULTS[w->type][i];
        w->params[i] = word_of(value);
    }
    ++st.randoms;
    apply_params(host, knob);
}

static void reset_params(int host, int knob) {
    u32 slot = gui_slot(host);
    Wagon* w = &wagons[CI(host, slot)][knob];
    if (w->type < 0) return;
    const char* name = cargo_name(host, slot, knob);                       // R5: a pack's effect's own start values; nothing while its pack is away
    const Op1fRackEntry* e = rack_find(name);
    if (name && !e) return;
    if (e) rack_start_params(e, w->type, w->params);
    else params_default(w->type, w->params);
    ++st.resets;
    apply_params(host, knob);
}

// 20: the stock page of the first wagon's effect: a sound's wished (R14: the input unit's frame shows it); the master's
// is the master effect's own page, under the train, which closes (build_r16_master.cpp).
extern "C" void op1f_train_master_unit_page() asm("op1f_train_master_unit_page");
static void unit_page(int host) {
    if (host == MASTER_HOST) {
        st.train_open[host] = 0;
        op1f_train_master_unit_page();
        return;
    }
    take_page = TAKE_UNIT;
}

// The tap: the wagon becomes the mirror (its effect pushed into the unit's slot) and the stock page of its effect is
// wished (R14: the input unit's frame shows it, the page choice UNIT; fx train 17 made up a T3 for stock here, and
// opened the unit's list for an empty wagon, which is now nothing: the list would end the ride).
static void open_wagon_page(int host, int knob) {
    u32 slot = gui_slot(host);
    int old = mirror[CI(host, slot)];
    if (old != knob) {
        int held = mirror_carries(host, slot);                               // R38: the slot holds the first wagon's pack's effect (the type it stands on, its words; the master's switch off)
        // R5: the wagon that was first, where its place rode a pack's effect, keeps that effect and plays it on the
        // train; but not where the new first wagon carries the very effect of the unit's the ride stands on: then the
        // place goes on riding, the new first wagon plays and is named by the pack's effect, and the old one plays the
        // unit's own (the contract's wrinkle, 4.5: no pick of the unit's list ends a ride but one of another effect)
        const Op1fRackEntry* riding = mirror_entry(host, slot);
        const Wagon* nw = &wagons[CI(host, slot)][knob];
        if (riding && !(rack_name[CI(host, slot)][knob][0] == 0 && nw->type == rack_rides(riding))) {
            name_put(rack_name[CI(host, slot)][old], rack_name_of(riding));
            kept_drop(host, slot, old);                                          // 19: a new pack's effect on that wagon: no text yet
            ++rk.converts;
        }
        // R40: the wagon that was first keeps its Live where it carried a pack's effect in the train (its rack: the frame
        // builds nothing at the knob's rest, the type and the name being the same), and that rack ran on the unit's
        // words until now, never on its own (run_positions). Its own are given before it leaves the first place, so its
        // next block runs on the wagon's words (25 and 26 ran it on the Live's last words: another effect's, or zeros).
        for (int i = 0; i < PARAMS; ++i) live[host][old].ctx[i] = wagons[CI(host, slot)][old].params[i];
        mirror[CI(host, slot)] = (u8)knob;
        if (switch_owed[CI(host, slot)]) switch_owed[CI(host, slot)] = (u8)(knob + 1);   // 17: the slot's "off" was the empty wagon's: the one tapped brings its own switch
        live[host][knob].obj = 0;                                            // the mirror runs through stock's producer
        live[host][knob].rack = 0;
        live[host][knob].rack_name[0] = 0;
        live[host][knob].type = NONE;
        st.pending_type[host][knob] = NONE;
        st.push_pending[host] = 0;
        if (rack_name[CI(host, slot)][knob][0] && rack_find(rack_name[CI(host, slot)][knob]) && !mirror_in_train(host, slot)) mirror_ride(host, slot, 1);   // R5: a pack's effect with its own words, ridden now, before the page's key asks for its screen
        else mirror_push(host, slot, held);                                  // R38: in the train, a pack's effect too (its rack plays it); after one, the new first wagon's own words and switch
        st.pending_type[host][old] = wagons[CI(host, slot)][old].type;          // the former mirror needs a module instance now
        st.pending_since[host][old] = (int)st.frames - REST_FRAMES;
        mark_dirty(host);
    }
    ++st.page_opens;
    unit_page(host);                                                         // 20: the master's own effect page for the master
}

// ---------------------------------------------------------------- the keys (R14: from the base's input)

// H5: the presets list's handlers (defined after the persistence, which they use)
static void t3_press(int host);
static void t3_release(int host);
static void list_release(int host, int knob);
static void list_click(int host, int knob, int shifted);
static void list_turn(int host, int knob, int delta);
static int list_key(int host, int key, int shifted);
static void list_close(int host);
static void presets_leave(int host);
static void list_frame(int host);

// A knob's physical press reaches the controller as the key 61 + knob at key-down (through the shifted key-down
// while shift is held), its release as the same key at key-up; then, when the knob was not turned while pressed,
// the key handler 0x8c0b1468 synthesizes a click, the key 54 + knob at key-down (shifted by shift at the release)
// and at key-up. On the train the press starts the hold timer (frame_host fires it), the release ends it, and the
// click is the tap unless a hold fired just before it (32: or the press ended that knob's stand: it only ends it).
static u8 stand_pressed[HOSTS][WAGONS];                         // 32: the press ended this knob's own stand: its click opens nothing

static void knob_press(int host, int knob, int shifted) {
    int gap = (int)st.ms - st.last_turn_ms[host][knob];
    int stood = browse_knob[host] == knob && browse_slot[host] == gui_slot(host);   // 32: the stand the page shows, on this knob
    browse_end(host);                                                        // 20: a press ends a turn's stand
    if (stood && st.refused_knob[host] == knob) st.flash_until[host] = (int)st.frames;   // 32: and its refusal: the wagon's own name at once
    stand_pressed[host][knob] = (u8)stood;
    st.pressed[host][knob] = 1;
    st.press_ms[host][knob] = (int)st.ms;
    st.press_shift[host][knob] = shifted;
    st.acted[host][knob] = 0;
    st.hold_armed[host][knob] = gap >= CLEAN_MS;                             // H3b: a press right after a turn arms no hold (the click after it is still a tap); H4b: 120 ms
    if (!st.hold_armed[host][knob]) {
        ++st.turn_presses;
        STOCK_LOG(3, LOG_FILE, 7, "chain press: knob %d turned %d ms before the press, no hold armed", knob, gap);
    }
}

static void knob_release(int host, int knob) {
    if (st.pressed[host][knob] && (st.acted[host][knob] || stand_pressed[host][knob])) st.swallow_until[host][knob] = (int)st.frames + SWALLOW_FRAMES;   // 32: the click after a stand's press too
    stand_pressed[host][knob] = 0;
    st.pressed[host][knob] = 0;
}

// The click: shift + click randomises the wagon's values; a click moves the mirror to the wagon and wishes its stock
// page. R14: an empty wagon does nothing. 19: a wagon other than the first that carries a pack's effect whose pack is
// here wishes that effect's own page for the wagon (TAKE_HOSTED + knob), the mirror where it is; its pack away, or the
// first wagon's wish of one: nothing. 20: on the master's train as on a sound's (the input unit's frame closes the
// master's train once the base says the page stands under it); the master's first wagon, its own effect, stays the unit's page.
static int knob_click(int host, int knob, int shifted) {
    if ((int)st.frames < st.swallow_until[host][knob]) {                   // the click after a hold (32: or a stand's press)
        st.swallow_until[host][knob] = 0;
        ++st.swallowed;
        return 1;
    }
    u32 slot = gui_slot(host);
    if (shifted) randomize(host, knob);
    else if (wagons[CI(host, slot)][knob].type >= 0) {
        if (!cargo_name(host, slot, knob)) { ++st.taps; open_wagon_page(host, knob); }
        else if ((knob != mirror[CI(host, slot)] || mirror_in_train(host, slot)) && rack_find(rack_name[CI(host, slot)][knob])) { ++hp.clicks; take_page = TAKE_HOSTED + knob; }   // 20: the master's too; R38: the first wagon's in the train too
    }
    return 1;
}

static int host_of_place(int place) { return place >= (int)OP1F_PLACE_DRUM ? 1 : 0; }
static int valid_place(int place) { return place >= 0 && place < (int)PLACES; }

// The place on the screen: the synth's slot in the synth mode (MODE_GUI 0), 8 + the drum's slot in the drum mode (1),
// -1 in another mode.
extern "C" int op1f_train_place() asm("op1f_train_place");
extern "C" int op1f_train_place() {
    u32 mode = RD32(MODE_GUI);
    if (mode == 0u) return (int)gui_slot(0);
    if (mode == 1u) return (int)OP1F_PLACE_DRUM + (int)gui_slot(1);
    return -1;
}

// The train page's keys, the presets' list not showing: the knobs' press and click, T3 held for
// the presets (a tap wishes the stock page of the first wagon's effect); T1, T2, T4 and every other key are stock's.
static int page_key(int host, int key, int shifted) {
    if (key >= KEY_PRESS0 && key < KEY_PRESS0 + WAGONS) { knob_press(host, key - KEY_PRESS0, shifted); return 1; }
    if (key >= KEY_CLICK0 && key < KEY_CLICK0 + WAGONS) return knob_click(host, key - KEY_CLICK0, shifted);
    if (key == KEY_T3 && !shifted) { t3_press(host); return 1; }             // held HOLD_MS: the presets' list (list_frame); let go before: the tap (t3_release)
    if (key >= KEY_T1 && key <= KEY_T4) presets_leave(host);                 // another page: stock leaves the train's
    return 0;
}

// A key for a place (what: OP1F_DOWN, OP1F_DOWN_SHIFT, OP1F_UP), on the key thread: 1 taken, 0 stock's. The input
// unit calls it while the train page, or the presets over it, is up and the place rides "train"; the up of a down it
// took comes here whatever shows then. The keys 13 to 53 (the keyboard, shift) are never the page's: they may come on
// the audio thread. Shift + T3: 0 always (the unit's list of effects), the presets' list closed first.
extern "C" int op1f_train_key(int place, int key, int what) asm("op1f_train_key");
extern "C" int op1f_train_key(int place, int key, int what) {
    if (!valid_place(place) || key < 0 || key >= KEYS_KEPT || (key >= NOTE_KEY_FIRST && key <= NOTE_KEY_LAST)) return 0;
    int host = host_of_place(place);
    u32 bit = 1u << (key & 31);
    u32* taken = &down_taken[key >> 5];
    if (what == OP1F_UP) {
        int mine = (*taken & bit) != 0;
        *taken &= ~bit;
        if (key >= KEY_PRESS0 && key < KEY_PRESS0 + WAGONS) {             // the knob let go: the list's red hold or the wagon's hold ends (both: the list may have opened while it was down)
            list_release(host, key - KEY_PRESS0);
            knob_release(host, key - KEY_PRESS0);
        }
        if (key == KEY_T3 && ls.t3_pressed[host]) t3_release(host);         // the tap (the hold has opened the list already)
        return mine;
    }
    if ((what != OP1F_DOWN && what != OP1F_DOWN_SHIFT) || !place_rides(host, (u32)place & 7u)) return 0;
    int shifted = what == OP1F_DOWN_SHIFT;
    int answer;
    if (key == KEY_T3 && shifted) { presets_leave(host); answer = 0; }
    else if (ls.open[host]) answer = list_key(host, key, shifted);           // H5: the list over the train takes its keys first
    else answer = page_key(host, key, shifted);
    if (answer) *taken |= bit;
    return answer;
}

// R36: any knob turned while T3 is down on the train page: the autogain's amount of the place's chain, 5 a detent, 0 to
// 100; T3's release then wishes no page and the hold opens no list. A list the hold of this same press opened, used by
// no key nor turn since, closes at such a turn (op1f_train_turn, op1f_train_master_turn): T3 held and turned works
// however long it was held. The host's file marked to be written as a pick's change marks it (the gain tail).
static void ag_turn(int host, u32 slot, int steps) {
    if (steps > (int)AG_DETENTS_MOST) steps = AG_DETENTS_MOST;
    if (steps < -(int)AG_DETENTS_MOST) steps = -(int)AG_DETENTS_MOST;
    u32 ci = CI(host, slot);
    int a = (int)ag_amount[ci] + (int)AG_STEP * steps;
    if (a < 0) a = 0;
    if (a > (int)AG_MOST) a = AG_MOST;
    ls.t3_acted[host] = 1;
    ag_press_turned[host] = 1;
    ag_turn_seen[host] = 1;
    ag_turn_ms[host] = (int)st.ms;
    if (a == (int)ag_amount[ci]) return;
    ag_amount[ci] = (u8)a;
    mark_dirty(host);
}

// R36, for the train page (the display thread): the autogain's amount of the chain at `place` (MASTER_PLACE the
// master's), 0 to 100, or -1 for no such place; *showing 1 while T3 is down and a knob has turned during this press,
// or within AG_SHOW_MS after the last such turn.
extern "C" int op1f_train_gain_view(int place, int* showing) asm("op1f_train_gain_view");
extern "C" int op1f_train_gain_view(int place, int* showing) {
    int master = place == (int)MASTER_PLACE;
    if (showing) *showing = 0;
    if (!master && !valid_place(place)) return -1;
    int host = master ? (int)MASTER_HOST : host_of_place(place);
    u32 slot = master ? 0u : (u32)place & 7u;
    if (showing) *showing = (ls.t3_pressed[host] && ag_press_turned[host]) || (ag_turn_seen[host] && (int)st.ms - ag_turn_ms[host] < (int)AG_SHOW_MS) ? 1 : 0;
    return (int)ag_amount[CI(host, slot)];
}

// A knob turned (knob 0 to 3; shifted: shift held, the wagon moves), on the key thread: the list's scroll, caret and
// letter while it shows, else the wagon's effect before or after. 1. R36: T3 down, no shift: the autogain's amount.
extern "C" int op1f_train_turn(int place, int knob, int steps, int shifted) asm("op1f_train_turn");
extern "C" int op1f_train_turn(int place, int knob, int steps, int shifted) {
    if (!valid_place(place) || knob < 0 || knob >= WAGONS) return 0;
    int host = host_of_place(place);
    if (steps == 0) return 1;
    if (ls.open[host] && ag_hold_list[host] && ls.t3_pressed[host] && !shifted) list_close(host);   // R36: T3 still down: the list its hold opened goes, the turn is the amount's
    if (ls.open[host]) { list_turn(host, knob, steps); return 1; }            // H5
    if (st.pressed[host][knob]) st.acted[host][knob] = 1;                   // a turn while pressed: no hold (stock sends no click either); R36: the amount's turn too
    st.last_turn_ms[host][knob] = (int)st.ms;                               // H3b: a press in the next 120 ms arms no hold (H4b)
    if (ls.t3_pressed[host] && !shifted) { ag_turn(host, (u32)place & 7u, steps); return 1; }   // R36
    ag_turn_seen[host] = 0;                                                 // R36: a wagon's turn or move: the page's card is the wagon's again
    if (shifted || browse_knob[host] != knob) browse_end(host);              // 20: a move, or a turn of another knob, ends a stand
    if (shifted) move_wagon(host, knob, steps);
    else pick(host, knob, steps);
    st.turn_knob[host] = knob;                                              // the page's card (H2)
    st.turn_frame[host] = (int)st.frames;
    st.turn_move[host] = shifted ? 1 : 0;                                   // the page's hop (H3)
    return 1;
}

// The page a key wished since the last read: TAKE_NONE, TAKE_OWN (the train page), TAKE_UNIT (the stock page of the
// first wagon's effect) or, 19, TAKE_HOSTED + knob (the own page of the pack's effect on that wagon). Cleared by the
// read; the display thread (the input unit's frame).
extern "C" int op1f_train_take_page() asm("op1f_train_take_page");
extern "C" int op1f_train_take_page() {
    unsigned was = op1f_mask();                                // the key thread writes the wish: read and cleared as one
    int w = take_page;
    take_page = TAKE_NONE;
    op1f_unmask(was);
    return w;
}

// 19: once a frame while the input unit's frame wants the own page of the pack's effect on the wagon of `knob` at
// `place` (the display thread): op1f_rack_page for that wagon's `which` with its four words as the train keeps them,
// and each word the page changed put on the wagon as a turn's is (apply_params: the run's words and the LFOs' copy,
// the file's save). Answers the base's answer (bits 0 to 3 the words changed, OP1F_HOSTED_PAGE_UP while the page is
// on the screen, or less than 0), or OP1F_NOT_HERE where the place is not the one on the screen or does not ride
// "train", or the wagon no longer carries a pack's effect whose pack is here (the page then ends); 21: OP1F_NOT_NOW,
// the base not asked, while the wagon's pick has not landed (ask again at the next frame). 20: `place` may be
// the master's (MASTER_PLACE, its wagons at the `which` 4 to 7), which the input unit asks only on the mixer.
extern "C" int op1f_train_hosted(int place, int knob) asm("op1f_train_hosted");
extern "C" int op1f_train_hosted(int place, int knob) {
    int master = place == (int)MASTER_PLACE;                                // 20
    if ((!master && !valid_place(place)) || knob < 0 || knob >= WAGONS) return OP1F_NOT_HERE;
    int host = master ? (int)MASTER_HOST : host_of_place(place);
    u32 slot = master ? 0u : (u32)place & 7u;
    if (gui_slot(host) != slot || !place_rides(host, slot)) return OP1F_NOT_HERE;
    if (!master && (int)RD32(MODE_AUDIO) != host) return OP1F_NOT_HERE;     // 20: the synth and the drum share their `which`: only the playing one's instance is its wagon's (the master always plays)
    Wagon* w = &wagons[CI(host, slot)][knob];
    const Op1fRackEntry* e = w->type < 0 ? 0 : rack_find(rack_name[CI(host, slot)][knob]);   // R38: the first wagon's too (the place rides "train": its pack's effect is the train's)
    if (e == 0) return OP1F_NOT_HERE;
    // 21: a pick not landed yet (a tap straight after a turn): the frame builds the wagon's Live at the knob's rest and
    // rack_frame makes its effect ready over the frames after, and until then the base holds no ready instance of it
    // at the `which`. OP1F_NOT_NOW, the base not asked: the input unit asks again at the next frame. A wagon the base
    // refused (rk.no_room) is asked, and the base's answer ends the wish; 34: one the base switched off (back_off) too.
    const Live* l = &live[host][knob];
    if (!name_same(l->rack_name, rack_name[CI(host, slot)][knob]) || (l->rack == (u32)RACK_SILENT && !rk.no_room[host][knob] && !back_off[host][knob])) return OP1F_NOT_NOW;
    int words[RACK_WORDS];
    for (int i = 0; i < RACK_WORDS; ++i) words[i] = (int)w->params[i];
    int answer = op1f_rack_page(&op1f_card_fx_train, (u32)TRAIN_ASK, rack_which(host, knob), words);   // 20: the `which` of [A]'s places
    ++hp.pages;
    if (answer < 0) {
        if (hp.page_lines < (u32)RACK_LINES && answer != hp.said_page) {
            ++hp.page_lines;
            hp.said_page = answer;
            STOCK_LOG(2, LOG_FILE, 60, "chain hosted: %s s%u knob %d: the base did not show the page of '%s' (answer %d)", host_word(host), slot, knob, rack_name_of(e), answer);
        }
        return answer;
    }
    hp.said_page = 0;
    u32 changed = (u32)answer & 15u;
    if (changed) {
        for (int i = 0; i < RACK_WORDS; ++i) if ((changed >> i) & 1u) w->params[i] = (u32)words[i];
        ++hp.changes;
        apply_params(host, knob);                                           // the Live's words (the run's, the LFOs' copy) and the save
    }
    return answer;
}

// The train page left the screen for a host: the presets' list and its hold go, and the knobs held on it let go.
static void train_leave(int host) {
    presets_leave(host);
    for (int k = 0; k < WAGONS; ++k) st.pressed[host][k] = 0;
}

// Once a frame, from the input unit's frame: the place whose train page, or the presets over it, is on the screen,
// -1 for none. Its host's train is open (the view, the holds and the presets read it), the other host's is not.
extern "C" void op1f_train_up(int place) asm("op1f_train_up");
extern "C" void op1f_train_up(int place) {
    int up = valid_place(place) ? host_of_place(place) : -1;
    for (int h = 0; h < INSTRUMENTS; ++h) {                                 // 20: the master's record is op1f_train_master_open's
        int open = h == up;
        if (st.train_open[h] && !open) train_leave(h);
        if (open && !st.train_open[h]) ++st.train_opens;
        st.train_open[h] = open;
    }
}

// H6h: a knob turn stock handles on the effect page or the LFO page, with the descriptor entry the converter uses for it
// (the type word's row, the knob's column; the shift layer is the same column with the knob's value divided by 16) and
// the slot's parameter words before and after, for the read-out: the static tables read as (0, 0, step), and the
// device shows whether the clamp fields are filled at run time or the converter reads otherwise (the LFO study, 5.5).
// H6i: H6h printed one line a turn and twenty-four in all, which the first page's knobs alone would have used up (every
// detent is a turn). Each knob now has an entry of its own (the host, the page, the type, the index with its shift
// bit): the slot's whole eight-word block is read before and after stock's handler, the first two turns and the first
// turns that changed the block print a line each (eight per effect knob, sixteen per LFO knob, whose destination steps
// are worth following one by one), and a knob left alone for a second and a half prints one line with what it reached:
// the lowest and the highest value of its own word (the clamps, once the knob was turned to both ends), the smallest
// and the largest step, the deltas, the words it changed. A type's descriptor row (eight entries of three half-words)
// is printed once, when its first knob is turned. The budgets are counted against the checklist that spends them
// (the PC's tests hold them): twenty-four effect knobs, sixteen LFO knobs.
// H6j: the probe did its work (its read-out: the rows, the law of a turn, the LFO's words) and is
// switched off: left on, it would write up to some 860 lines a boot on the two pages the owner plays most.
// KNOB_PROBE = 1 brings it back as it ran in H6i.
enum { KNOB_PROBE = 0 };
enum { PROBES = 64, PROBE_IDLE_MS = 1500, BLOCK_WORDS = 8, FX_TURN_LINES = 8, LFO_TURN_LINES = 16, FX_TURN_LINES_ALL = 240, LFO_TURN_LINES_ALL = 320, RANGE_LINES_ALL = 300 };
struct KnobProbe {
    u32 key;                                                   // 0 free; else 1 | host << 1 | lfo << 2 | type << 4 | index << 8
    u32 desc;                                                  // the descriptor entry the converter reads for this knob
    u32 slot;                                                  // the sound slot of the last turn
    u32 turns, moved;                                          // the turns passed to stock; those that changed a word of the block
    i32 delta_lo, delta_hi;                                    // the encoder deltas seen
    i32 lo, hi;                                                // the knob's own word, the lowest and the highest seen, before or after a turn
    u32 step_lo, step_hi;                                      // the smallest and the largest change of the own word in one turn
    u32 changed;                                               // bit n: a turn changed word n of the block
    u32 lines;                                                 // the per-turn lines printed for this knob
    u32 dirty_ms;                                              // the time of the last turn
    u8 dirty;                                                  // turned since its last range line
};
static KnobProbe probes[PROBES];

static const char* probe_name(int lfo, u32 type) { return lfo ? (type < 6u ? *LFO_NAMES[type] : "?") : fx_name((int)type); }

static KnobProbe* probe_for(int host, int lfo, u32 type, int index) {
    u32 key = 1u | ((u32)host << 1) | ((u32)lfo << 2) | (type << 4) | ((u32)(index & 7) << 8);
    for (int i = 0; i < PROBES; ++i) {
        if (probes[i].key == key) return &probes[i];
        if (probes[i].key == 0) { probes[i].key = key; return &probes[i]; }   // the entries fill in order; a fresh one is all zeros
    }
    if (!st.probes_full) {
        st.probes_full = 1;
        STOCK_LOG(2, LOG_FILE, 27, "knob probe: the table of %d knobs is full: no line for a further knob", (int)PROBES);
    }
    return 0;
}

static void print_row(int lfo, u32 type) {
    if (st.row_mask[lfo] & (1u << type)) return;
    st.row_mask[lfo] |= 1u << type;
    u32 row = (lfo ? LFO_DESCRIPTORS : FX_DESCRIPTORS) + 48u * type;
    for (u32 half = 0; half < 2u; ++half) {
        u32 e = row + 24u * half;
        STOCK_LOG(3, LOG_FILE, 25, "knob row: %s %s (type %u) at %08x, entries %u to %u, three half-words each: %u %u %u, %u %u %u, %u %u %u, %u %u %u",
                  lfo ? "lfo" : "fx", probe_name(lfo, type), type, row, half * 4u, half * 4u + 3u,
                  (u32)RD16(e), (u32)RD16(e + 2u), (u32)RD16(e + 4u), (u32)RD16(e + 6u), (u32)RD16(e + 8u), (u32)RD16(e + 10u),
                  (u32)RD16(e + 12u), (u32)RD16(e + 14u), (u32)RD16(e + 16u), (u32)RD16(e + 18u), (u32)RD16(e + 20u), (u32)RD16(e + 22u));
    }
}

static int stock_knob_turn(void* self, int host, int index, int delta) {
    int page = *page_of(self);
    int lfo = page == PAGE_LFO;
    if (!KNOB_PROBE || (page != PAGE_FX && !lfo)) return ((EncoderFn)HOST[host].encoder)(self, index, delta);
    u32 slot = gui_slot(host);
    int own = index & 3;                                                     // the knob's own word of the block (the shifted knob adjusts the same word)
    u32 type_word = RD32((lfo ? LFO_TYPE_ARRAY[host] : HOST[host].type_array) + 4u * slot);
    u32 block = (lfo ? LFO_BLOCK[host] : HOST[host].param_block) + 0x20u * slot;
    u32 before[BLOCK_WORDS], after[BLOCK_WORDS];
    for (int w = 0; w < BLOCK_WORDS; ++w) before[w] = RD32(block + 4u * (u32)w);
    int result = ((EncoderFn)HOST[host].encoder)(self, index, delta);
    u32 mask = 0;
    for (int w = 0; w < BLOCK_WORDS; ++w) {
        after[w] = RD32(block + 4u * (u32)w);
        if (after[w] != before[w]) mask |= 1u << w;
    }
    ++st.knob_turns;
    if (type_word >= 16u) return result;                                     // no descriptor row for such a word
    KnobProbe* p = probe_for(host, lfo, type_word, index);
    if (p == 0) return result;
    u32 desc = (lfo ? LFO_DESCRIPTORS : FX_DESCRIPTORS) + 48u * type_word + 6u * (u32)own;
    i32 b = (i32)before[own], a = (i32)after[own];
    if (p->turns == 0) { p->lo = b; p->hi = b; p->delta_lo = delta; p->delta_hi = delta; p->step_lo = 0xffffffffu; p->step_hi = 0; }
    ++p->turns;
    if (delta < p->delta_lo) p->delta_lo = delta;
    if (delta > p->delta_hi) p->delta_hi = delta;
    if (b < p->lo) p->lo = b;
    if (a < p->lo) p->lo = a;
    if (b > p->hi) p->hi = b;
    if (a > p->hi) p->hi = a;
    if (a != b) {
        u32 step = a > b ? (u32)a - (u32)b : (u32)b - (u32)a;
        if (step < p->step_lo) p->step_lo = step;
        if (step > p->step_hi) p->step_hi = step;
    }
    if (mask) ++p->moved;
    p->changed |= mask;
    p->slot = slot;
    p->desc = desc;
    p->dirty = 1;
    p->dirty_ms = st.ms;
    print_row(lfo, type_word);
    u32 per_knob = lfo ? (u32)LFO_TURN_LINES : (u32)FX_TURN_LINES, all = lfo ? (u32)LFO_TURN_LINES_ALL : (u32)FX_TURN_LINES_ALL;
    if ((mask || p->turns <= 2u) && p->lines < per_knob && st.turn_lines[lfo] < all) {   // the first two turns whatever they did, then the turns that changed the block
        ++p->lines;
        ++st.turn_lines[lfo];
        int shown = own;                                                     // the knob's own word, or the lowest word that changed when the own one did not
        if (mask && !(mask & (1u << own))) for (shown = 0; !(mask & (1u << shown)); ++shown) {}
        STOCK_LOG(3, LOG_FILE, 24, "knob turn: %s s%u %s %s knob %d (index %d, delta %d): word %d %08x -> %08x (%d -> %d), changed mask %u; descriptor %08x (%u %u %u); turn %u",
                  host_word(host), slot, lfo ? "lfo" : "fx", probe_name(lfo, type_word), own, index, delta, shown, before[shown], after[shown],
                  int_of(before[shown]), int_of(after[shown]), mask, desc, (u32)RD16(desc), (u32)RD16(desc + 2u), (u32)RD16(desc + 4u), p->turns);
    }
    return result;
}

// H6j: every type's descriptor row printed once, some ten seconds after the first frame, a type a frame (two lines):
// the eleven effects, then the six LFOs, so one read-out holds the whole of both tables as the boot's initialiser
// left them (H6i printed the rows of the types whose knobs were turned: the delay, the terminal, the value LFO).
enum { ROWS_AT_FRAME = 600, LFO_TYPES = 6, ROW_TYPES = TYPES + LFO_TYPES };
static void rows_frame() {
    if (st.rows_next >= (u32)ROW_TYPES || st.frames < (u32)ROWS_AT_FRAME) return;
    u32 n = st.rows_next++;
    if (n < (u32)TYPES) print_row(0, n); else print_row(1, n - (u32)TYPES);
}

// H6i: a knob that rested for a second and a half says what it reached, two lines a frame at most.
static void probes_frame() {
    if (!KNOB_PROBE) return;
    int printed = 0;
    for (int i = 0; i < PROBES && printed < 2; ++i) {
        KnobProbe* p = &probes[i];
        if (p->key == 0) break;                                              // the entries fill in order
        if (!p->dirty || st.ms - p->dirty_ms < (u32)PROBE_IDLE_MS) continue;
        p->dirty = 0;
        if (st.range_lines >= (u32)RANGE_LINES_ALL) continue;
        ++st.range_lines;
        ++printed;
        int host = (int)((p->key >> 1) & 1u), lfo = (int)((p->key >> 2) & 1u), index = (int)((p->key >> 8) & 7u);
        u32 type = (p->key >> 4) & 15u;
        STOCK_LOG(3, LOG_FILE, 26, "knob range: %s s%u %s %s knob %d (index %d): %u turns, %u moved, delta %d..%d; word %08x..%08x (%d..%d), step %08x..%08x; changed mask %u; descriptor %08x (%u %u %u)",
                  host_word(host), p->slot, lfo ? "lfo" : "fx", probe_name(lfo, type), index & 3, index, p->turns, p->moved, p->delta_lo, p->delta_hi,
                  (u32)p->lo, (u32)p->hi, int_of((u32)p->lo), int_of((u32)p->hi), p->step_hi ? p->step_lo : 0u, p->step_hi, p->changed,
                  p->desc, (u32)RD16(p->desc), (u32)RD16(p->desc + 2u), (u32)RD16(p->desc + 4u));
    }
}

// I2: the value LFO's destination knob (index 2, no shift; stock's handler 0x8c0cec20 moves the block's word 2 by 352
// a detent between 1024 and 11264). Below the effect's range the knob is stock's. Inside it one detent is one effect
// wagon: the wagons that carry an effect, in knob order, first in the form of its own phase, then in the form shared
// by all voices (the page's FREE); the word is parked in the middle of the form's range meanwhile and changes only
// when the form changes or the knob leaves the range downwards. With no effect on any wagon the knob is stock's.
//
// Stock's handler is still called for every turn the module takes, with a turn of nothing (a delta of 0 moves no
// value: the converter adds (speed x delta) >> 15): it writes the slot's LFO block into the record's document
// (0x8d4f3c84, which queues the record's write job) and does what stock does after any turn on this page (the
// controller's encoder handler 0x8c0d5c10 / 0x8c0b7634: its hint when the LFO is off, its own bookkeeping).
static u32 lfo_type_word(int host, u32 slot) { return RD32(LFO_TYPE_ARRAY[host] + 4u * slot); }
static u32* lfo_block_of(int host, u32 slot) { return (u32*)(LFO_BLOCK[host] + 0x20u * slot); }

static int next_fx_knob(int host, u32 slot, int from, int dir) {         // the next wagon with an effect after `from` in the direction, or -1
    for (int k = from + dir; k >= 0 && k < WAGONS; k += dir) if (wagons[CI(host, slot)][k].type >= 0) return k;
    return -1;
}

static void lfofx_log_at(int host, u32 slot, const char* what, int value, int knob, int dest) {   // dest: 0 the LFO's one destination; 1 to 4 the midi LFO's (I4)
    if (lfofx_lines >= (u32)LFOFX_LINES) return;
    ++lfofx_lines;
    STOCK_LOG(3, LOG_FILE, 31, "lfo fx: %s s%u %s: the destination word %d of lfo type %u (destination %d), the effect wagon of knob %d (%s)%s",
              host_word(host), slot, what, value, lfo_type_word(host, slot), dest, knob, fx_name(wagons[CI(host, slot)][knob].type), knob == mirror[CI(host, slot)] ? ", the one under the lamp" : "");
}
static void lfofx_log(int host, u32 slot, const char* what, int value) { lfofx_log_at(host, slot, what, value, lfo_fx_knob_of(host, slot), 0); }

// I3: the random, element and velocity LFOs, whose destination word has four classes and no shared form
static int lfo_type_four(u32 type) { return type == (u32)LFO_TYPE_RANDOM || type == (u32)LFO_TYPE_ELEMENT || type == (u32)LFO_TYPE_VELOCITY; }

// Their destination knob: outside the effect's range stock's own step; a step that lands inside starts at the near
// end of the wagons (the first from below, the last from above) with the word parked in the range's middle; inside,
// a detent is a wagon, and a detent past the last or before the first leaves the range for the middle of the class
// next door, the choice kept.
// I4: the word and the choice are the caller's: the block's word 2 and the slot's one choice for the three LFOs, the
// word 4 + n and the destination's own choice for the midi LFO's destination n (dest n + 1 on the log's line).
static int lfo_dest_turn_four(void* self, int host, u32 slot, int index, int delta, int* result, int first, int last, int word_index, u8* pick, int dest) {
    EncoderFn stock = (EncoderFn)HOST[host].encoder;
    u32* word = &lfo_block_of(host, slot)[word_index];
    int value = int_of(*word);
    if (value < LFO4_FX_LO || value >= LFO4_FX_HI) {
        *result = stock(self, index, delta);
        int landed = int_of(*word);
        if (landed >= LFO4_FX_LO && landed < LFO4_FX_HI) {
            *pick = (u8)((value < LFO4_FX_LO ? first : last) + 1);
            *word = word_of(LFO4_FX_PARK);
            *result = stock(self, index, 0);
            mark_dirty(host);
            lfofx_log_at(host, slot, value < LFO4_FX_LO ? "the knob entered the effect's range from below" : "the knob entered the effect's range from above", LFO4_FX_PARK, (int)*pick - 1, dest);
        }
        return 1;
    }
    int dir = delta > 0 ? 1 : -1;
    int at = (*pick && wagons[CI(host, slot)][*pick - 1].type >= 0) ? *pick - 1 : mirror[CI(host, slot)];   // the wagon it turns now (lfo_fx_knob_of's rule)
    int next = next_fx_knob(host, slot, at, dir);
    const char* what;
    int now = value;
    if (next >= 0) {                                                         // the next wagon, the word where it is
        *pick = (u8)(next + 1);
        at = next;
        what = dir > 0 ? "a detent up" : "a detent down";
    } else if (dir > 0) {                                                    // past the last wagon: out upwards
        now = LFO4_OVER_FX;
        what = "up out of the effect's range";
    } else {                                                                 // before the first: out downwards
        now = LFO4_UNDER_FX;
        what = "down out of the effect's range";
    }
    if (now != value) *word = word_of(now);
    *result = stock(self, index, 0);
    mark_dirty(host);
    lfofx_log_at(host, slot, what, now, at, dest);
    return 1;
}

static int lfo_dest_turn(void* self, int host, int index, int delta, int* result) {   // 1: the module took the turn (*result is stock's answer)
    if (*page_of(self) != PAGE_LFO || delta == 0) return 0;
    u32 slot = gui_slot(host);
    u32 kind = lfo_type_word(host, slot);
    if (!initialised[CI(host, slot)]) return 0;
    int midi = kind == (u32)LFO_TYPE_MIDI && index >= LFO_MIDI_DEST_KNOB && index < LFO_MIDI_DEST_KNOB + MIDI_DESTS;   // I4: a shifted knob on the midi LFO's page, one of its four destinations
    if (!midi && (index != LFO_DEST_KNOB || (kind != (u32)LFO_TYPE_VALUE && !lfo_type_four(kind)))) return 0;
    int first = next_fx_knob(host, slot, -1, 1), last = next_fx_knob(host, slot, WAGONS, -1);
    if (first < 0 || first == last) return 0;                                // I3: fewer than two wagons with an effect, nothing to choose: stock's knob
    if (midi) return lfo_dest_turn_four(self, host, slot, index, delta, result, first, last, index, &lfo_midi_pick[CI(host, slot)][index - LFO_MIDI_DEST_KNOB], index - LFO_MIDI_DEST_KNOB + 1);
    if (kind != (u32)LFO_TYPE_VALUE) return lfo_dest_turn_four(self, host, slot, index, delta, result, first, last, LFO_DEST_WORD, &lfo_fx_pick[CI(host, slot)], 0);
    EncoderFn stock = (EncoderFn)HOST[host].encoder;
    u32* word = &lfo_block_of(host, slot)[LFO_DEST_WORD];
    int value = int_of(*word);
    if (value < LFO_FX_LO) {
        *result = stock(self, index, delta);                                // stock's own step; one that lands in the effect's range starts at the first wagon
        if (int_of(*word) >= LFO_FX_LO) {
            lfo_fx_pick[CI(host, slot)] = (u8)(first + 1);
            *word = word_of(LFO_FX_PARK);
            *result = stock(self, index, 0);
            mark_dirty(host);
            lfofx_log(host, slot, "the knob entered the effect's range", LFO_FX_PARK);
        }
        return 1;
    }
    int dir = delta > 0 ? 1 : -1;
    int shared = value >= LFO_FX_SHARED;
    int next = next_fx_knob(host, slot, lfo_fx_knob_of(host, slot), dir);
    const char* what = 0;
    int now = value;
    if (next >= 0) {                                                         // the next wagon, the word where it is
        lfo_fx_pick[CI(host, slot)] = (u8)(next + 1);
        what = dir > 0 ? "a detent up" : "a detent down";
    } else if (dir > 0 && !shared) {                                         // past the last wagon: the shared form, at the first
        lfo_fx_pick[CI(host, slot)] = (u8)(first + 1);
        now = LFO_FX_PARK_SHARED;
        what = "up into the shared form";
    } else if (dir < 0 && shared) {                                          // before the first wagon: the form of its own phase, at the last
        lfo_fx_pick[CI(host, slot)] = (u8)(last + 1);
        now = LFO_FX_PARK;
        what = "down into the form of its own phase";
    } else if (dir < 0) {                                                    // below the first wagon: out of the effect's range, the choice kept
        now = LFO_UNDER_FX;
        what = "down out of the effect's range";
    }                                                                        // else the last wagon in the shared form: the end of the knob's travel
    if (now != value) *word = word_of(now);
    *result = stock(self, index, 0);
    if (what) {
        mark_dirty(host);
        lfofx_log(host, slot, what, now);
    }
    return 1;
}

// what the LFO pages are told (Build I's LFO page unit). R14: while the place does not ride "train" the LFO acts on the
// first wagon (the gates of lfofx_apply and op1f_lfofx_extra), so the pages are told the first wagon; the stored pick
// is kept untouched for the next ride.
extern "C" void op1f_lfofx_view(int host, Op1fLfoFxView* out) asm("op1f_lfofx_view");
extern "C" void op1f_lfofx_view(int host, Op1fLfoFxView* out) {
    u32 slot = gui_slot(host);
    int knob = place_rides(host, slot) ? lfo_fx_knob_of(host, slot) : mirror[CI(host, slot)];
    u32 kind = lfo_type_word(host, slot);
    int value = int_of(lfo_block_of(host, slot)[LFO_DEST_WORD]);
    out->known = initialised[CI(host, slot)];
    out->lfo_type = (int)kind;
    out->steps = kind == (u32)LFO_TYPE_VALUE || lfo_type_four(kind);
    out->to_fx = kind == (u32)LFO_TYPE_VALUE ? value >= LFO_FX_LO : (lfo_type_four(kind) && value >= LFO4_FX_LO && value < LFO4_FX_HI);
    out->knob = knob;
    out->type = wagons[CI(host, slot)][knob].type;
    out->mirror = mirror[CI(host, slot)];
}

// I4: what the midi LFO's page is told: for each of its four destinations, whether it is the effect and which wagon it turns
extern "C" void op1f_lfofx_midi_view(int host, Op1fLfoMidiView* out) asm("op1f_lfofx_midi_view");
extern "C" void op1f_lfofx_midi_view(int host, Op1fLfoMidiView* out) {
    u32 slot = gui_slot(host);
    out->known = initialised[CI(host, slot)];
    out->midi = lfo_type_word(host, slot) == (u32)LFO_TYPE_MIDI;
    int rides = place_rides(host, slot);                                     // R14: not riding, every destination the first wagon's (as op1f_lfofx_view)
    for (int i = 0; i < MIDI_DESTS; ++i) {
        int value = int_of(lfo_block_of(host, slot)[LFO_MIDI_DEST_WORD + i]);
        int knob = rides ? lfo_midi_knob_of(host, slot, i) : mirror[CI(host, slot)];
        out->to_fx[i] = value >= LFO4_FX_LO && value < LFO4_FX_HI;
        out->knob[i] = knob;
        out->type[i] = wagons[CI(host, slot)][knob].type;
    }
}

extern "C" int op1f_fx_encoder(void* self, int index, int delta) asm("op1f_fx_encoder");
// R14: the controllers' encoder word, for the turns the base's input left to stock (the train page's own come through
// op1f_train_turn): on the LFO page the destination knob walks the effect wagons only while the place on the screen
// rides "train"; every other turn is stock's.
extern "C" int op1f_fx_encoder(void* self, int index, int delta) {
    int host = host_of(self);
    int result = 0;
    if (place_rides(host, gui_slot(host)) && lfo_dest_turn(self, host, index, delta, &result)) return result;   // I2, I3: the LFO's destination knob, a wagon a detent inside the effect's range
    return stock_knob_turn(self, host, index, delta);                                                         // H6h: logged on the effect and LFO pages (off since H6j)
}

// ---------------------------------------------------------------- 19: the master's keys and knobs
//
// The mixer's keys reach the master's train through the card's input function (build_r16_master.cpp), which hands these
// what it takes while the train's page is up over the mixer, on the key thread, as a sound's come through
// op1f_train_key. Each answers 1 when it took the event; 0 lets it go on to the firmware (T1, T2, T4: another page of
// the mixer, which closes the train and its list). The knobs' presses are taken, so the firmware makes no click of
// their release: the tap is made here at the release, and a click the firmware still makes of it right after is
// swallowed.
static int master_tap_ms[WAGONS] = { -100000, -100000, -100000, -100000 };   // the tap made at a knob's release, in ms
static int master_down(int key, int shifted) {
    const int host = MASTER_HOST;
    if (key >= KEY_CLICK0 && key < KEY_CLICK0 + WAGONS && (int)st.ms - master_tap_ms[key - KEY_CLICK0] < 300) return 1;
    if (key >= KEY_T1 && key <= KEY_T4 && key != KEY_T3) {                    // another page of the mixer
        presets_leave(host);
        st.train_open[host] = 0;
        return 0;
    }
    if (ls.open[host]) return list_key(host, key, shifted);                   // the presets' list over the train
    return page_key(host, key, shifted);                                      // the train page's keys, as on a sound
}

extern "C" int op1f_train_master_key(int key, int up, int shifted) asm("op1f_train_master_key");
extern "C" int op1f_train_master_key(int key, int up, int shifted) {
    const int host = MASTER_HOST;
    if (!up) return master_down(key, shifted);
    int taken = 0;
    if (key >= KEY_PRESS0 && key < KEY_PRESS0 + WAGONS) {                     // the press was taken: the tap at its release, as the click would come
        int k = key - KEY_PRESS0;
        master_tap_ms[k] = (int)st.ms;
        if (ls.open[host]) { list_release(host, k); list_click(host, k, shifted); }
        else { knob_release(host, k); knob_click(host, k, shifted); }
        taken = 1;
    }
    if (key == KEY_T3 && ls.t3_pressed[host]) { t3_release(host); taken = 1; }   // T3's tap (a hold has opened the list already)
    return taken;
}

// A turn of a knob on the master's train (index 0 to 3, 4 to 7 with shift: the wagon moves), as op1f_train_turn.
extern "C" int op1f_train_master_turn(int index, int delta) asm("op1f_train_master_turn");
extern "C" int op1f_train_master_turn(int index, int delta) {
    const int host = MASTER_HOST;
    if (delta == 0) return 1;
    int knob = index & 3;
    if (ls.open[host] && ag_hold_list[host] && ls.t3_pressed[host] && index < 4) list_close(host);   // R36: as op1f_train_turn
    if (ls.open[host]) { list_turn(host, knob, delta); return 1; }
    if (st.pressed[host][knob]) st.acted[host][knob] = 1;
    st.last_turn_ms[host][knob] = (int)st.ms;
    if (ls.t3_pressed[host] && index < 4) { ag_turn(host, 0u, delta); return 1; }   // R36: T3 down (master_down's page_key), no shift
    ag_turn_seen[host] = 0;                                                 // R36: as op1f_train_turn
    if (index >= 4) move_wagon(host, knob, delta);
    else pick(host, knob, delta);
    st.turn_knob[host] = knob;
    st.turn_frame[host] = (int)st.frames;
    st.turn_move[host] = index >= 4 ? 1 : 0;
    return 1;
}

// The master's train page is up over the mixer or not (build_r16_master.cpp, the key thread; 20: the input unit's frame
// too, which closes it for a wagon's own page and opens it again where that page did not come up); whether the master
// rides "train", for the input function.
extern "C" void op1f_train_master_open(int open) asm("op1f_train_master_open");
extern "C" void op1f_train_master_open(int open) {
    const int host = MASTER_HOST;
    if (open && !st.train_open[host]) ++st.train_opens;
    if (!open && st.train_open[host]) train_leave(host);                    // 20: the presets' list and the knobs held go with it
    st.train_open[host] = open ? 1 : 0;
}
extern "C" int op1f_train_master_rides() asm("op1f_train_master_rides");
extern "C" int op1f_train_master_rides() { return place_rides(MASTER_HOST, 0); }

// ---------------------------------------------------------------- the persistence: the module's own file

// user/op1f.json: an array of the tag 91 and the sixteen slots' chains (synth 0 to 7, then drum 0 to 7), each the 47
// integers of the chain (the tag, the mirror's knob, the document's effect type the chain was last reconciled with,
// the order as four knobs by position, then per knob the type, the coupling and the eight parameters as stock's
// integers, word >>> 16) or an empty array for a slot the module has not seen. Written by stock's json file writer
// as the slots files are, read by its reader at the first reconcile (the boot's first apply, 1.8 s in, on the main
// thread); a missing or damaged file leaves every slot to its document. A value's kind is its byte at +4: 0 null (what
// 0x8c085ba8(json, 0) makes; the first push turns it into an array), 1 an integer as 0x8c083b1c makes it, 2 unsigned,
// 3 float, 6 an array, 7 an object. An array is checked for by its kind before the size read (the size getter's
// table walks the list for 6 and returns the kind byte for the rest); the integer getter 0x8c084840 needs no check:
// it converts the kinds 1, 2 and 3 (a parsed number is a 2 or a 3, so H1e's check against a fresh integer's kind lost
// every number read) and returns 0 with a log line for anything else. H1f had taken the array's kind from a fresh
// value, which is the null 0, so no parsed array passed and the file loaded nothing.

static int is_array(void* j) { return j != 0 && *((u8*)j + 4) == JSON_ARRAY_KIND; }
static void name_trim(char* name);                                           // H5, below
static char lower_of(char c);                                                // H5b, below
static void fx_scan(int force);                                              // H6, below
static int free_slot();
static int fx_write_slot(int slot);
static void rebuild_order();
static void default_name(char* out, int slot);
static int int_at(void* array, int i) { void* e = STOCK_JSON_AT(array, i); return e ? STOCK_JSON_INT(e) : 0; }

// R5: the names of a slot's wagons' packs' effects, "" for a wagon of the unit's own; with `riding`, the first wagon's
// ride counts as its name (a preset keeps it; the chain file and an instrument leave it to the base, which keeps the
// ride with the sound). 1 when any wagon has one.
static int chain_names(int host, u32 slot, char (*names)[RACK_NAME], int riding) {
    int any = 0;
    for (int k = 0; k < WAGONS; ++k) {
        const char* name = rack_name[CI(host, slot)][k];
        if (!name[0] && riding && k == mirror[CI(host, slot)]) name = rack_name_of(mirror_entry(host, slot));
        name_put(names[k], wagons[CI(host, slot)][k].type >= 0 ? name : "");
        if (names[k][0]) any = 1;
    }
    return any;
}

// R5: the names' tail of a slot's integers: the tag, then four integers a knob, four characters each, the first in
// the low byte (RACK_INTS integers).
static void names_tail(char (*names)[RACK_NAME], int* out) {
    out[0] = RACK_TAG;
    for (int k = 0; k < WAGONS; ++k)
        for (int w = 0; w < RACK_WORDS; ++w) {
            u32 v = 0;
            for (int b = 0; b < 4; ++b) v |= (u32)(u8)names[k][4 * w + b] << (8 * b);
            out[1 + RACK_WORDS * k + w] = (int)v;
        }
}

// R5: the names read back from a tail (`in` behind its tag); a name with a character that is not a plain one is none.
static void names_from_tail(const int* in, char (*names)[RACK_NAME]) {
    for (int k = 0; k < WAGONS; ++k) {
        for (int w = 0; w < RACK_WORDS; ++w)
            for (int b = 0; b < 4; ++b) names[k][4 * w + b] = (char)(((u32)in[RACK_WORDS * k + w] >> (8 * b)) & 0xffu);
        names[k][RACK_NAME - 1] = 0;
        for (int c = 0; names[k][c]; ++c) if (names[k][c] < 32 || names[k][c] > 126) { names[k][0] = 0; break; }
    }
}

// R5: the most integers a slot holds (the chain's, the two pairs, the LFO unit's block, the names' tail), and a place to
// read them into, the file's reader's alone (one thread at a time: the start's, or the display thread).
enum { SLOT_INTS_MOST = CHAIN_INTS_V2 + 4 + 1 + LFO4_INTS + RACK_INTS + KEPT_INTS_MOST + AG_TAIL_INTS };   // 19: the kept texts' tail too; R36: the gain tail
static int slot_ints[SLOT_INTS_MOST];

// R5: where the names' tail stands in a slot's integers, behind every block an older reader reads (the LFOs' wagons'
// pairs, the LFO unit's integers): the index of its tag, or -1 when there is none.
static int names_at(const int* v, int n, int host) {
    int at = CHAIN_INTS_V2;
    if (n >= at + 2 && v[at] == LFOFX_TAG) at += 2; else return -1;
    if (n >= at + 2 && v[at] == LFOMIDI_TAG) at += 2; else return -1;
    if (host == 0 && n >= at + 1 + LFO4_MIN && v[at] == LFO4_TAG) at += 1 + LFO4_INTS;
    return (n >= at + RACK_INTS && v[at] == RACK_TAG) ? at : -1;
}

// 19: the kept texts. The room: a sound's own member is the slot's integers, at most OP1F_PATCH_INTS (the patch unit
// takes no more, and 160 numbers of eleven characters stay under OP1F_VALUE_MOST and the slot's 4 KiB); what the
// chain's 48, the two pairs, the LFO unit's block (the synth's, counted whether the sound has it or not) and the names'
// tail leave is the texts' tail's: 40 integers for a synth sound, 91 for a drum sound. A text that would pass it is
// not kept. The same integers go into user/op1f.json, so the file and the member agree. R36: the gain tail's two
// integers come out of the same room, after the texts: when they would pass it, the amount gives way (ag_tail_fit).
static int kept_room_at(int host) {                                            // 20: the master as a drum sound (its element holds no LFO block)
    return (int)OP1F_PATCH_INTS - (CHAIN_INTS_V2 + 4 + (host == 0 ? 1 + LFO4_INTS : 0) + RACK_INTS);
}
static int kept_room(int host, u32 slot) { (void)slot; return kept_room_at(host); }
static int text_len(const char* t) { int n = 0; while (n < KEPT_BYTES && t[n]) ++n; return n; }
static int kept_words(const char* t) { return (text_len(t) + 3) >> 2; }
static void text_put(char* to, const char* from) {                           // at most KEPT_BYTES characters
    int n = 0;
    for (; n < KEPT_BYTES && from[n]; ++n) to[n] = from[n];
    to[n] = 0;
}

// The wagon's kept text: "" for none, or when it was kept for another effect than the one the wagon carries now.
static const char* kept_of(int host, u32 slot, int k) {
    const char* t = kept_text[CI(host, slot)][k];
    if (!t[0] || wagons[CI(host, slot)][k].type < 0 || !rack_name[CI(host, slot)][k][0] || !name_same(kept_name[CI(host, slot)][k], rack_name[CI(host, slot)][k])) return "";
    return t;
}

// A text as it is kept: an object, of plain characters (the space to '~', as names_from_tail takes a name's: no control
// character, no byte from 127 up: its integers, large negative ones, were never seen to come back through the unit's own JSON
// reader), else none.
static int kept_fine(const char* t, int n) {
    if (n < 2 || t[0] != '{' || t[n - 1] != '}') return 0;
    for (int i = 0; i < n; ++i) if ((u8)t[i] < 32u || (u8)t[i] > 126u) return 0;
    return 1;
}

// One text as integers: its length, then its characters, four an integer, the first in the low byte. The count.
static int kept_ints_one(const char* t, int* out) {
    int len = text_len(t), words = (len + 3) >> 2;
    out[0] = len;
    for (int w = 0; w < words; ++w) {
        u32 v = 0;
        for (int b = 0; b < 4; ++b) { int c = 4 * w + b; v |= (u32)(u8)(c < len ? t[c] : 0) << (8 * b); }
        out[1 + w] = (int)v;
    }
    return 1 + words;
}

// One text read back (`in` its length, `n` the integers there): the integers it took, or -1 when they are not a text's.
// A text that is not an object of plain characters is read as none.
static int kept_read_one(const int* in, int n, char* text) {
    text[0] = 0;
    if (n < 1 || in[0] < 0 || in[0] > KEPT_BYTES) return -1;
    int len = in[0], words = (len + 3) >> 2;
    if (1 + words > n) return -1;
    for (int c = 0; c < len; ++c) text[c] = (char)(((u32)in[1 + (c >> 2)] >> (8 * (c & 3))) & 0xffu);
    text[len] = 0;
    if (len && (text_len(text) != len || !kept_fine(text, len))) text[0] = 0;
    return 1 + words;
}

// The slot's texts' tail (the tag, then each knob's text), in `out` (KEPT_INTS_MOST at most); 0 when no wagon has one.
// A text past the room is left out (its length 0), which kept_frame and chain_from_values never let happen.
static int kept_tail(int host, u32 slot, int* out) {
    const char* texts[WAGONS];
    int any = 0;
    for (int k = 0; k < WAGONS; ++k) { texts[k] = kept_of(host, slot, k); if (texts[k][0]) any = 1; }
    if (!any) return 0;
    int n = 0, used = 1 + WAGONS, room = kept_room_at(host);
    out[n++] = KEPT_TAG;
    for (int k = 0; k < WAGONS; ++k) {
        int words = kept_words(texts[k]);
        if (used + words > room) { texts[k] = ""; words = 0; ++kp.skipped; }
        used += words;
        n += kept_ints_one(texts[k], out + n);
    }
    return n;
}

// Where the texts' tail stands: right behind the names' tail; the index of its tag, or -1.
static int kept_at(const int* v, int n, int host) {
    int at = names_at(v, n, host);
    if (at < 0) return -1;
    at += RACK_INTS;
    return (n >= at + 1 + WAGONS && v[at] == KEPT_TAG) ? at : -1;
}

// The four texts read from a tail (`at` its tag); what cannot be read is none, and so is every text behind it.
static void kept_from_tail(const int* v, int n, int at, char (*texts)[KEPT_ROOM]) {
    int p = at + 1, broken = 0;
    for (int k = 0; k < WAGONS; ++k) {
        int took = broken ? -1 : kept_read_one(v + p, n - p, texts[k]);
        if (took < 0) { texts[k][0] = 0; broken = 1; continue; }
        p += took;
    }
}

// R36: an amount as the files may hold it: a multiple of AG_STEP from AG_STEP to AG_MOST, else 0 (no division).
static int ag_valid(int a) {
    for (int m = AG_STEP; m <= (int)AG_MOST; m += AG_STEP) if (a == m) return a;
    return 0;
}

// R36: the amount of a slot's integers (`at` the index of the names' tail's tag, -1 none): the gain tail right behind
// the names' tail, or behind the kept texts' tail when one is there (walked as kept_read_one takes each text); 0 when
// there is none, or when what stands there is not one (another number, cut short, a kept tail that cannot be walked).
static int gain_from_tail(const int* v, int n, int at) {
    if (at < 0) return 0;
    int p = at + RACK_INTS;
    if (p < n && v[p] == KEPT_TAG) {
        if (n < p + 1 + WAGONS) return 0;                                        // not a kept tail (kept_at), nor a gain tail
        ++p;
        for (int k = 0; k < WAGONS; ++k) {
            if (v[p] < 0 || v[p] > KEPT_BYTES) return 0;
            int took = 1 + ((v[p] + 3) >> 2);
            if (p + took > n) return 0;
            p += took;
            if (k < WAGONS - 1 && p >= n) return 0;
        }
    }
    return (p + AG_TAIL_INTS <= n && v[p] == AG_TAG) ? ag_valid(v[p + 1]) : 0;
}

// R36: the gain tail of the amount `a` (the writer's one read of it) in `out`: the tag, the amount; 0 integers for 0.
static int gain_tail(int a, int* out) {
    if (a <= 0) return 0;
    out[0] = AG_TAG;
    out[1] = a;
    return AG_TAIL_INTS;
}

// R36: the gain tail behind a texts' tail of `kept` integers, when both fit the sound's room; else none: the amount
// gives way to the texts (a pack's effect's own settings matter more), stays in memory, and a line says so once
// until a write holds it again (a writer, on the display thread: the frame's save, a patch's member).
static int ag_tail_fit(int host, u32 slot, int amount, int kept, int* out) {
    if (amount <= 0) { ag_unsaved[CI(host, slot)] = 0; return 0; }   // at 0 nothing to save: an amount again with the room short says line 71 again
    u32 ci = CI(host, slot);
    if (kept + (int)AG_TAIL_INTS <= kept_room_at(host)) {
        ag_unsaved[ci] = 0;
        return gain_tail(amount, out);
    }
    if (!ag_unsaved[ci]) {
        ag_unsaved[ci] = 1;
        STOCK_LOG(2, LOG_FILE, 71, "chain gain: %s s%u: its autogain amount %d%% not saved: the kept texts take %d of the %d integers of the sound's room, and they come first",
                  host_word(host), slot, amount, kept, kept_room_at(host));
    }
    return 0;
}

static void chain_values(int host, u32 slot, int* values, int riding) {     // CHAIN_INTS_V2 integers (R5: a pack's wagon as RACK_TYPE + the effect it stands on)
    char names[WAGONS][RACK_NAME];
    chain_names(host, slot, names, riding);
    int n = 0;
    values[n++] = CHAIN_TAG_V2;
    values[n++] = mirror[CI(host, slot)];
    values[n++] = doc_type[CI(host, slot)];
    for (int p = 0; p < WAGONS; ++p) values[n++] = knob_at(host, slot, p);
    for (int k = 0; k < WAGONS; ++k) {
        const Wagon* w = &wagons[CI(host, slot)][k];
        values[n++] = names[k][0] ? RACK_TYPE + w->type : w->type;
        values[n++] = w->coupled;
        for (int i = 0; i < PARAMS; ++i) values[n++] = int_of(w->params[i]);
    }
    int flag = 0;                                                              // R14: the flag "kept, not riding": not riding, no start due, none given up (19: a sound's chain only)
    if (host < INSTRUMENTS) {
        int place = host * SLOTS + (int)slot;
        flag = !place_rides(host, slot) && !rd.due[place] && !rd.no_flag[place];
    }
    values[n++] = bypass_mask[CI(host, slot)] + (flag ? (int)FLAG_NOT_RIDING : 0);  // H3: the 48th integer (read & 0xf for the parked mask)
}

// H6j: the wagon H6 to H6i made of a file's "none" (json_fx_type): an uncoupled delay with eight zero parameters. No knob
// reaches that state (the delay's first parameter starts at 1024, its second at 3276), so it is read as empty, here
// for the chains the unit saved while it ran those images and in the file reader for the presets saved from them.
static int ghost_delay(int type, int coupled, const int* params) {
    if (type != TYPE_DELAY || coupled) return 0;
    for (int i = 0; i < PARAMS; ++i) if (params[i]) return 0;
    return 1;
}

// H6j: a stored knob parameter held to the knob's own range, the type's descriptor row as it stands in memory: the
// minimum a signed half-word, the maximum the next (the H6i read-out: the rows are filled at boot by a static
// initialiser, and a knob turn clamps to them; a delay time above 11264 crashed the delay in H1b). The four knob
// parameters only: the other four words are not a knob's. An entry not filled (the image has 0, 0 there) holds nothing.
static int clamp_param(int host, u32 slot, int knob, int type, int i, int value) {
    if (i >= 4) return value;
    u32 e = FX_DESCRIPTORS + 48u * (u32)type + 6u * (u32)i;
    int lo = (int)(short)RD16(e), hi = (int)(short)RD16(e + 2u);
    if (hi <= lo || (value >= lo && value <= hi)) return value;
    int held = value < lo ? lo : hi;
    ++st.clamps;
    if (st.value_lines < 24) {
        ++st.value_lines;
        STOCK_LOG(3, LOG_FILE, 28, "chain values: %s s%u knob %d (%s) parameter %d: %d held to %d (the knob's range %d..%d)", host_word(host), slot, knob, fx_name(type), i, value, held, lo, hi);
    }
    return held;
}

static void chain_from_values(int host, u32 slot, const int* values, char (*names)[RACK_NAME], char (*texts)[KEPT_ROOM] = 0) {   // CHAIN_INTS_V2 integers (a tag-91 chain padded with 0); R5: the names, or 0; 19: the kept texts, or 0
    int n = 1;
    mirror[CI(host, slot)] = (u8)(values[n++] & 3);
    doc_type[CI(host, slot)] = values[n++];
    wish_from_pick[CI(host, slot)] = 0;
    switch_owed[CI(host, slot)] = 0;                               // 17
    document_owed[CI(host, slot)] = 0;
    int knobs[WAGONS];
    for (int p = 0; p < WAGONS; ++p) knobs[p] = values[n++] & 3;
    for (int k = 0; k < WAGONS; ++k) {
        Wagon* w = &wagons[CI(host, slot)][k];
        int type = values[n++];
        int coupled = values[n++] ? 1 : 0;
        const int* stored = values + n;
        n += PARAMS;
        rack_name[CI(host, slot)][k][0] = 0;                                    // R5: a pack's effect, by the type it stands on and its name
        if (type >= RACK_TYPE && type < RACK_TYPE + TYPES && names && names[k][0] && rideable(type - RACK_TYPE)) {
            type -= RACK_TYPE;
            name_put(rack_name[CI(host, slot)][k], names[k]);
        }
        type = (type >= 0 && type < TYPES) ? type : NONE;
        if (!rack_name[CI(host, slot)][k][0] && ghost_delay(type, coupled, stored)) {   // H6j (R5: never a pack's effect)
            type = NONE;
            coupled = 1;
            ++st.ghosts;
            if (st.value_lines < 24) {
                ++st.value_lines;
                STOCK_LOG(3, LOG_FILE, 29, "chain values: %s s%u knob %d: an uncoupled delay with eight zero parameters (a file's none as H6 to H6i read it) taken as empty", host_word(host), slot, k);
            }
        }
        w->type = type;
        w->coupled = (u8)coupled;
        for (int i = 0; i < PARAMS; ++i) w->params[i] = type >= 0 ? word_of(clamp_param(host, slot, k, type, i, stored[i])) : 0;
    }
    int used = 1 + WAGONS, room = kept_room(host, slot);                   // 19: each pack's effect's text, in the knobs' order, while the room holds (R36: the amount set before)
    for (int k = 0; k < WAGONS; ++k) {
        kept_drop(host, slot, k);
        if (!texts || !texts[k][0] || !rack_name[CI(host, slot)][k][0] || wagons[CI(host, slot)][k].type < 0) continue;
        int words = kept_words(texts[k]);
        if (used + words > room) { kp.load_refused = kp.load_refused + 1u; continue; }   // said by the frame
        used += words;
        text_put(kept_text[CI(host, slot)][k], texts[k]);
        name_put(kept_name[CI(host, slot)][k], rack_name[CI(host, slot)][k]);
    }
    int seen = 0;
    for (int p = 0; p < WAGONS; ++p) seen |= 1 << knobs[p];
    if (seen != 0xf) for (int p = 0; p < WAGONS; ++p) knobs[p] = p;
    set_order(host, slot, knobs);
    u32 parked = (u32)values[CHAIN_INTS] & 0xfu;                            // H3's bypass parked these: back on the line (H5 has no bypass key)
    if (parked) for (int k = 0; k < WAGONS; ++k) if ((parked & (1u << k)) && wagons[CI(host, slot)][k].type >= 0) wagons[CI(host, slot)][k].coupled = 1;
    bypass_mask[CI(host, slot)] = 0;
    if (host >= INSTRUMENTS) return;                                         // 20: the master's ride is the base's (the master's list keeps its pick)
    // R14: a store with another wagon that carries an effect and is coupled (its parked bit too,
    // coupled just above), no flag and no pack's effect on the first wagon makes a ride start due RIDE_DELAY_FRAMES
    // frames on (a load inside the chain's frame counts from this frame, one outside it from the next).
    int place = host * SLOTS + (int)slot;
    rd.due[place] = 0;
    rd.no_flag[place] = 0;
    int m = mirror[CI(host, slot)], extra = 0;
    for (int k = 0; k < WAGONS; ++k) if (k != m && wagons[CI(host, slot)][k].type >= 0 && wagons[CI(host, slot)][k].coupled) extra = 1;
    int flagged = ((u32)values[CHAIN_INTS] & (u32)FLAG_NOT_RIDING) != 0;
    // R38: a pack's effect on the first wagon no longer holds the start back (it is the train's: mirror_in_train), and
    // makes one due even with no other wagon (a train of it alone was riding when written, the flag says otherwise)
    int first_rack = rack_name[CI(host, slot)][m][0] && wagons[CI(host, slot)][m].type >= 0;
    if ((extra || first_rack) && !flagged) {
        rd.due_at[place] = rd.first_due[place] = st.frames + (u32)RIDE_DELAY_FRAMES + (rd.in_frame ? 0u : 1u);
        rd.due[place] = 1;
    }
}

// R14: a place's chain made anew from its document (a sound with none of this unit's integers): nothing due, the flag
// free to follow its ride again.
static void ride_forget(int host, u32 slot) {
    if (host >= INSTRUMENTS) return;                                         // 20
    int place = host * SLOTS + (int)slot;
    rd.due[place] = 0;
    rd.no_flag[place] = 0;
}

static void load_file() {
    file_loaded = 1;
    Json root;
    STOCK_JSON_CTOR(&root, 0);
    int read = STOCK_JSON_READ_FILE(FILE_PATH, &root);
    int tag = int_at(&root, 0);
    int shape = read && is_array(&root) && STOCK_JSON_SIZE(&root) >= 1 + INSTRUMENTS * SLOTS && (tag == CHAIN_TAG || tag == ROOT_TAG_V3);   // H5: the root tag 93 adds the presets
    if (shape) {
        for (int h = 0; h < INSTRUMENTS; ++h) {
            for (u32 sl = 0; sl < SLOTS; ++sl) {
                void* e = STOCK_JSON_AT(&root, 1 + h * SLOTS + (int)sl);
                if (!is_array(e)) continue;
                int tag = int_at(e, 0);
                int count = tag == CHAIN_TAG_V2 ? CHAIN_INTS_V2 : (tag == CHAIN_TAG ? CHAIN_INTS : 0);   // the H3 chain, or an H1e to H2 one
                if (count == 0 || STOCK_JSON_SIZE(e) < count) continue;
                int values[CHAIN_INTS_V2];
                for (int i = 0; i < CHAIN_INTS_V2; ++i) values[i] = i < count ? int_at(e, i) : 0;
                char names[WAGONS][RACK_NAME];                                // R5: the names' tail, behind every other block
                static char texts[WAGONS][KEPT_ROOM];                         // 19: the kept texts' tail, behind the names' (the reader's alone, as slot_ints)
                int with_names = 0, with_texts = 0, amount = 0;
                if (count == CHAIN_INTS_V2) {
                    int size = STOCK_JSON_SIZE(e);
                    int seen = size < (int)SLOT_INTS_MOST ? size : (int)SLOT_INTS_MOST;
                    for (int i = 0; i < seen; ++i) slot_ints[i] = int_at(e, i);
                    int at = names_at(slot_ints, seen, h);
                    if (at >= 0) {
                        names_from_tail(slot_ints + at + 1, names);
                        with_names = 1;
                        int kat = kept_at(slot_ints, seen, h);
                        if (kat >= 0) { kept_from_tail(slot_ints, seen, kat, texts); with_texts = 1; }
                        amount = gain_from_tail(slot_ints, seen, at);          // R36: the gain tail, behind those
                    }
                }
                ag_amount[CI(h, sl)] = (u8)amount;                            // R36: before the texts, whose room it shares
                chain_from_values(h, sl, values, with_names ? names : 0, with_texts ? texts : 0);
                if (count == CHAIN_INTS_V2 && STOCK_JSON_SIZE(e) >= CHAIN_INTS_V2 + 2 && int_at(e, CHAIN_INTS_V2) == LFOFX_TAG) {   // I2: the LFO's effect wagon
                    int pick = int_at(e, CHAIN_INTS_V2 + 1);
                    lfo_fx_pick[CI(h, sl)] = (u8)(pick >= 0 && pick <= WAGONS ? pick : 0);
                    if (STOCK_JSON_SIZE(e) >= CHAIN_INTS_V2 + 4 && int_at(e, CHAIN_INTS_V2 + 2) == LFOMIDI_TAG) {   // I4: the midi LFO's four, four bits each
                        int packed = int_at(e, CHAIN_INTS_V2 + 3);
                        for (int i = 0; i < MIDI_DESTS; ++i) {
                            int one = (packed >> (4 * i)) & 15;
                            lfo_midi_pick[CI(h, sl)][i] = (u8)(one <= WAGONS ? one : 0);
                        }
                        if (h == 0 && STOCK_JSON_SIZE(e) >= LFO4_AT + 1 + LFO4_MIN && int_at(e, LFO4_AT) == LFO4_TAG) {   // I6: the three other LFOs and the lamp's place
                            int more[LFO4_INTS];
                            int have = STOCK_JSON_SIZE(e) - (LFO4_AT + 1);
                            for (int i = 0; i < LFO4_INTS; ++i) more[i] = i < have ? int_at(e, LFO4_AT + 1 + i) : -1;   // I7: what a file of I6's does not have reads as -1
                            if (&op1f_lfo4_store_load) op1f_lfo4_store_load((int)sl, more);
                            else { lfo4_keep(sl, more); ++st.lfo4_carried; }           // J5f: the LFO unit is away: carried to the next save
                        }
                    }
                }
                known[CI(h, sl)] = 1;
                ++st.loads;
            }
        }
    }
    fx_scan(1);                                                              // H6: the presets' folder and files (made when missing)
    if (&op1f_lfopresets_scan) op1f_lfopresets_scan();                       // I8: the LFO presets' folder and files, at the same moment
    int migrated = 0, failed = 0;
    if (shape && tag == ROOT_TAG_V3 && STOCK_JSON_SIZE(&root) >= 2 + INSTRUMENTS * SLOTS) {    // the H5 presets of the seventeenth element, moved into the first free slots
        void* pa = STOCK_JSON_AT(&root, 1 + INSTRUMENTS * SLOTS);
        if (is_array(pa)) {
            int n = STOCK_JSON_SIZE(pa);
            for (int j = 0; j < n; ++j) {
                void* e = STOCK_JSON_AT(pa, j);
                if (!is_array(e) || STOCK_JSON_SIZE(e) < PRESET_INTS) continue;
                int s = free_slot();
                if (s < 0) break;
                for (int c = 0; c < NAME_CHARS; ++c) {
                    int code = int_at(e, c);
                    presets.name[s][c] = (code >= 32 && code < 127) ? lower_of((char)code) : ' ';
                }
                presets.name[s][NAME_CHARS] = 0;
                name_trim(presets.name[s]);
                if (!presets.name[s][0]) default_name(presets.name[s], s);
                for (int v = 0; v < CHAIN_INTS_V2; ++v) presets.values[s][v] = int_at(e, NAME_CHARS + v);
                for (int k = 0; k < WAGONS; ++k) presets.kept[s][k][0] = 0;          // 19: an H5 preset keeps no text
                presets.gain[s] = 0;                                                // R36: nor an amount
                presets.used[s] = 1;
                if (fx_write_slot(s)) ++migrated;                                   // H6b: counted only when the file landed
                else { presets.used[s] = 0; ++failed; }
            }
            if (migrated) { rebuild_order(); ls.migrated += (u32)migrated; }
            if (migrated && !failed) { st.dirty[0] = 1; st.dirty_since[0] = (int)st.frames; }   // the element is written empty at the next save, once every preset is a file (H6b: H6 dropped it while the writes failed)
            else if (failed) keep_h5_presets = 1;                                 // the element is written back as it was
        }
    }
    if (keep_h5_presets && shape && tag == ROOT_TAG_V3 && STOCK_JSON_SIZE(&root) >= 2 + INSTRUMENTS * SLOTS) {   // H6b: the element kept whole while a file could not be written
        STOCK_JSON_CTOR(&h5_presets, 0);
        STOCK_JSON_ASSIGN(&h5_presets, STOCK_JSON_AT(&root, 1 + INSTRUMENTS * SLOTS));
    }
    // 20: the eighteenth element, the master's (a reader of 18 stops at the seventeenth): the tag 101, a 1, then the
    // master's chain as a sound's (its 48 integers and the names' tail). The fork `train` writes the same element, so the
    // file moves between the two. 20 to 24: the master's first wagon carries none of the packs' effects: one there (a
    // file of that fork) is the unit's effect it stands on. R38: it keeps it, the train's while the master rides "train"
    // (mirror_in_train); master_left_train makes it the unit's effect it stands on where the master no longer does.
    if (shape && tag == ROOT_TAG_V3 && STOCK_JSON_SIZE(&root) >= 3 + INSTRUMENTS * SLOTS) {
        void* e = STOCK_JSON_AT(&root, 2 + INSTRUMENTS * SLOTS);
        int size = is_array(e) ? STOCK_JSON_SIZE(e) - 2 : 0;
        if (size >= CHAIN_INTS_V2 && int_at(e, 0) == MASTER_FILE_TAG && int_at(e, 2) == CHAIN_TAG_V2) {
            int seen = size < (int)SLOT_INTS_MOST ? size : (int)SLOT_INTS_MOST;
            for (int i = 0; i < seen; ++i) slot_ints[i] = int_at(e, 2 + i);
            char names[WAGONS][RACK_NAME];
            int at = seen >= CHAIN_INTS_V2 + RACK_INTS && slot_ints[CHAIN_INTS_V2] == RACK_TAG ? CHAIN_INTS_V2 : -1;   // the tail: its tag and four names
            if (at >= 0) names_from_tail(slot_ints + at + 1, names);
            // 20: the kept texts' tail (the tag 100) right behind the names', as in a sound's element; a file of 19 has none
            static char texts[WAGONS][KEPT_ROOM];
            int kat = at >= 0 && seen >= at + RACK_INTS + 1 + WAGONS && slot_ints[at + RACK_INTS] == KEPT_TAG ? at + RACK_INTS : -1;
            if (kat >= 0) kept_from_tail(slot_ints, seen, kat, texts);
            ag_amount[CI(MASTER_HOST, 0)] = (u8)gain_from_tail(slot_ints, seen, at);   // R36: the gain tail, behind those (before the texts' room)
            chain_from_values(MASTER_HOST, 0, slot_ints, at >= 0 ? names : 0, kat >= 0 ? texts : 0);
            u32 ci = CI(MASTER_HOST, 0);                                          // R38: the first wagon's pack's effect kept (20 dropped it and its text here)
            known[ci] = 1;
            ++st.loads;
        }
    }
    STOCK_LOG(3, LOG_FILE, 8, "chain file: %s, kind %u, %s, %u chains, tag %d, %d presets migrated into the files, %d not (kept in the file), %d slots used", read ? "read" : "not read", *((u8*)&root + 4), shape ? "shape ok" : "no shape", st.loads, tag, migrated, failed, presets.count);
    if (st.lfo4_carried) STOCK_LOG(2, LOG_FILE, 34, "chain file: the LFO pack is away: the LFOs of %u sound(s) are carried as the file has them and written back untouched", st.lfo4_carried);
    STOCK_JSON_DTOR(&root);
}

// 22: the integers of one element of the file, as the firmware's writer had them from the values below: a sound's chain
// (its 48 integers, the LFOs' pair or two pairs, the LFO unit's tag and integers, the names' tag and names, the kept
// texts' tag and texts), or -1 for a chain not known (the file holds null there). The same calls in the same order as
// the save of 20 made them while it built the document, so a pack it calls (lfo) sees the same.
enum { ELEMENT_INTS_MOST = SLOT_INTS_MOST, MASTER_ELEMENT_INTS = 2 + CHAIN_INTS_V2 + RACK_INTS + KEPT_INTS_MOST + AG_TAIL_INTS };
static int chain_element(int h, u32 sl, int* out) {
    if (!known[CI(h, sl)]) return -1;
    int n = 0;
    int values[CHAIN_INTS_V2];
    chain_values(h, sl, values, 0);
    int tail[4] = { (int)LFOFX_TAG, (int)lfo_fx_pick[CI(h, sl)], (int)LFOMIDI_TAG, 0 };
    for (int i = 0; i < MIDI_DESTS; ++i) tail[3] |= (int)lfo_midi_pick[CI(h, sl)][i] << (4 * i);
    int more[LFO4_INTS];
    int have = h != 0 ? 0 : (&op1f_lfo4_store_save ? op1f_lfo4_store_save((int)sl, more) : lfo4_carried(sl, more));   // I6: nothing for a sound that has only stock's LFO, on the first wagon; J5f: what was read, while the LFO unit is away
    char names[WAGONS][RACK_NAME];
    int named = chain_names(h, sl, names, 0);                         // R5: a pack's wagon: its names' tail, behind every block an older image reads
    int amount = (int)ag_amount[CI(h, sl)];                           // R36: read once; a gain tail, behind a names' tail (four empty names when the chain has none)
    int extra = (tail[3] || have || named || amount) ? 4 : 2;         // I4: the midi LFO's four choices ride after I2's pair only when one is made; I6: both pairs stand before the tag 98
    for (int i = 0; i < CHAIN_INTS_V2 + extra; ++i) out[n++] = i < CHAIN_INTS_V2 ? values[i] : tail[i - CHAIN_INTS_V2];   // I2: after the 48 integers the tag 96 and the LFO's effect wagon
    for (int i = 0; have && i < 1 + LFO4_INTS; ++i) out[n++] = i == 0 ? (int)LFO4_TAG : more[i - 1];   // I6: the tag 98 and the LFO unit's integers
    if (named || amount) {                                             // R5: the tag 99 and the names
        names_tail(names, out + n);
        n += RACK_INTS;
        int kn = kept_tail(h, sl, out + n);                            // 19: the tag 100 and the kept texts, behind the names (none: nothing)
        n += kn;
        n += ag_tail_fit(h, sl, amount, kn, out + n);                  // R36: the tag 102 and the amount (0, or no room behind the texts: nothing)
    }
    return n;
}

// 22: the eighteenth element, the master's (load_file): the tag 101, a 1, then the master's chain when known, its names'
// tail and its kept texts' tail as a sound's.
static int master_element(int* ints) {
    int n = 0;
    ints[n++] = MASTER_FILE_TAG;
    ints[n++] = 1;
    if (known[CI(MASTER_HOST, 0)]) {
        chain_values(MASTER_HOST, 0, ints + n, 0);
        n += CHAIN_INTS_V2;
        char names[WAGONS][RACK_NAME];
        int named = chain_names(MASTER_HOST, 0, names, 0);
        int amount = (int)ag_amount[CI(MASTER_HOST, 0)];                 // R36: read once; a gain tail, behind a names' tail (four empty names when it has none)
        if (named || amount) {
            names_tail(names, ints + n);
            n += RACK_INTS;
            int kn = kept_tail(MASTER_HOST, 0, ints + n);                 // 20: the tag 100 and the kept texts, as a sound's (none: nothing)
            n += kn;
            n += ag_tail_fit(MASTER_HOST, 0, amount, kn, ints + n);       // R36: the tag 102 and the amount (0, or no room: nothing)
        }
    }
    return n;
}

// The firmware's writer: the document built value by value and written to the path. 20's and 21's only way; from 22 the way
// back when the pack's own text cannot be made or written.
static void save_file_json(const char* file_path) {
    Json root, chain, item;
    STOCK_JSON_CTOR(&root, 0);
    STOCK_JSON_FROM_INT(&item, ROOT_TAG_V3);                                  // H5: the root carries the presets after the chains
    STOCK_JSON_PUSH(&root, &item);
    STOCK_JSON_DTOR(&item);
    static int ints[ELEMENT_INTS_MOST > MASTER_ELEMENT_INTS ? ELEMENT_INTS_MOST : MASTER_ELEMENT_INTS];   // the frame's alone
    for (int h = 0; h < INSTRUMENTS; ++h) {
        for (u32 sl = 0; sl < SLOTS; ++sl) {
            STOCK_JSON_CTOR(&chain, 0);
            int n = chain_element(h, sl, ints);
            for (int i = 0; i < n; ++i) {
                STOCK_JSON_FROM_INT(&item, ints[i]);
                STOCK_JSON_PUSH(&chain, &item);
                STOCK_JSON_DTOR(&item);
            }
            STOCK_JSON_PUSH(&root, &chain);
            STOCK_JSON_DTOR(&chain);
        }
    }
    Json list;                                                               // H6: the seventeenth element stays, empty: the presets live in user/fx/ (an H5 reader finds no preset here); H6b: the H5 presets written back while their files could not be made
    STOCK_JSON_CTOR(&list, 0);
    if (keep_h5_presets) STOCK_JSON_ASSIGN(&list, &h5_presets);
    STOCK_JSON_PUSH(&root, &list);
    STOCK_JSON_DTOR(&list);
    {                                                                        // 20: the eighteenth element, the master's (load_file)
        int n = master_element(ints);
        Json mine;
        STOCK_JSON_CTOR(&mine, 0);
        for (int i = 0; i < n; ++i) {
            STOCK_JSON_FROM_INT(&item, ints[i]);
            STOCK_JSON_PUSH(&mine, &item);
            STOCK_JSON_DTOR(&item);
        }
        STOCK_JSON_PUSH(&root, &mine);
        STOCK_JSON_DTOR(&mine);
    }
    u32 path[12];
    for (int i = 0; i < 12; ++i) path[i] = 0;
    STOCK_STRING_CTOR(path, file_path);
    STOCK_JSON_WRITE_FILE(path, &root);
    STOCK_JSON_DTOR(&root);
}

// 22: the file as the pack's own text. The firmware's writer took 6 to 9 million instructions for the 1,000 or so
// integers of the file, 20 to 35 ms of one frame on a unit at every save: the frame call's peaks while sounds are
// browsed or knobs turned. The text is the same bytes the firmware writes (compact, the integers in decimal, null for a
// chain not known, a newline at the end: the check build below compares the two at every save), made in the pack's own
// buffer, and written as the base's op1f_write writes its files: a spare file in tmp/, renamed over the file. A text
// whose 32-bit sum (FNV-1a) and length match what the file holds is not written at all (the sum and length are kept
// from the last write, or read from the file once).
typedef int (*OpenFn)(const char* path, const char* mode);                   // 0x8fcba988: a handle, -1 when it cannot be opened
typedef int (*ReadFn)(void* buffer, u32 size, u32 count, int handle);        // 0x8fcba954: the count read
typedef int (*WriteFn)(const void* data, u32 size, u32 count, int handle);   // 0x8fcba8c0: the count written
typedef void (*CloseFn)(int handle);                                         // 0x8fcba8ac
typedef int (*RenameFn)(const char* from, const char* to);                   // 0x8c051f88: 1 when it was made
#define STOCK_OPEN ((OpenFn)0x8fcba988u)
#define STOCK_READ ((ReadFn)0x8fcba954u)
#define STOCK_WRITE ((WriteFn)0x8fcba8c0u)
#define STOCK_CLOSE ((CloseFn)0x8fcba8acu)
#define STOCK_RENAME ((RenameFn)0x8c051f88u)
static const char SAVE_SPARE[] = "tmp/fxtrain_op1f.part";                    // the spare file (the base's are tmp/op1f_NN.part and tmp/op1f_base.part)
static const char SAVE_WRITE_MODE[] = "w+b", SAVE_READ_MODE[] = "rb";        // the texts the base opens its files with
enum { SAVE_TEXT_ROOM = 48 * 1024, INT_TEXT_MOST = 12 };                     // the longest file: 16 chains of ELEMENT_INTS_MOST, the master's, 12 characters an integer at most, brackets
static_assert((1 + INSTRUMENTS * SLOTS * (ELEMENT_INTS_MOST + 1) + 5 + MASTER_ELEMENT_INTS + 1) * INT_TEXT_MOST + 8 <= SAVE_TEXT_ROOM, "the text's room holds the longest file");
static char* save_text;                                                      // SAVE_TEXT_ROOM bytes of heap 0, taken at the first save; 0 before or refused
static int save_text_refused, save_known;                                    // save_known: save_length and save_sum are what the file holds
static u32 save_length, save_sum;
static struct { u32 texts, same, firmware, failures, cycles_most, bytes; } sv;

static u32 text_sum(const char* t, u32 n) {                                  // FNV-1a over the bytes
    u32 h = 2166136261u;
    for (u32 i = 0; i < n; ++i) { h ^= (u8)t[i]; h *= 16777619u; }
    return h;
}

static char* put_int(char* p, int v) {                                       // decimal, by subtraction: nothing is divided
    u32 u = (u32)v;
    if (v < 0) { *p++ = '-'; u = 0u - u; }
    static const u32 TENS[9] = { 1000000000u, 100000000u, 10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u };
    int started = 0;
    for (int i = 0; i < 9; ++i) {
        u32 t = TENS[i];
        int d = 0;
        while (u >= t) { u -= t; ++d; }
        if (d || started) { *p++ = (char)('0' + d); started = 1; }
    }
    *p++ = (char)('0' + u);
    return p;
}

static char* put_array(char* p, const int* ints, int n) {                    // n < 0: null
    if (n < 0) { *p++ = 'n'; *p++ = 'u'; *p++ = 'l'; *p++ = 'l'; return p; }
    *p++ = '[';
    for (int i = 0; i < n; ++i) { if (i) *p++ = ','; p = put_int(p, ints[i]); }
    *p++ = ']';
    return p;
}

// The whole file's text into save_text; its length, or 0 when it cannot be made here (the H5 presets kept: the
// firmware's writer writes them back as they were read).
static u32 file_text() {
    if (keep_h5_presets) return 0;
    char* p = save_text;
    static int ints[ELEMENT_INTS_MOST > MASTER_ELEMENT_INTS ? ELEMENT_INTS_MOST : MASTER_ELEMENT_INTS];   // the frame's alone
    *p++ = '[';
    p = put_int(p, ROOT_TAG_V3);
    for (int h = 0; h < INSTRUMENTS; ++h)
        for (u32 sl = 0; sl < SLOTS; ++sl) { *p++ = ','; p = put_array(p, ints, chain_element(h, sl, ints)); }
    *p++ = ','; p = put_array(p, ints, -1);                                  // the seventeenth element: null (an empty value)
    *p++ = ','; p = put_array(p, ints, master_element(ints));                // the eighteenth, the master's
    *p++ = ']';
    *p++ = '\n';
    return (u32)(p - save_text);
}

// What the file holds now, read once (its sum and length), for the first save to compare with.
static void save_learn() {
    save_known = 1;
    save_length = 0xffffffffu;                                               // matches no text: an unread file is written
    int size = STOCK_FILE_SIZE(FILE_PATH);
    if (size <= 0 || size > (int)SAVE_TEXT_ROOM) return;
    int handle = STOCK_OPEN(FILE_PATH, SAVE_READ_MODE);
    if (handle < 0) return;
    int got = STOCK_READ(save_text, 1, (u32)size, handle);
    STOCK_CLOSE(handle);
    if (got != size) return;
    save_length = (u32)size;
    save_sum = text_sum(save_text, (u32)size);
}

// 1 when the text was written, or when its sum and length matched what the file holds; 0 to leave it to the
// firmware's writer.
static int save_file_text() {
    if (save_text == 0 && !save_text_refused) {
        save_text = (char*)STOCK_HEAP_MALLOC(REGION_HEAP, SAVE_TEXT_ROOM);
        if (save_text == 0) {
            save_text_refused = 1;
            STOCK_LOG(2, LOG_FILE, 66, "chain file: heap %d refused %u bytes for the file's text: the firmware's writer writes it, as before 22", (int)REGION_HEAP, (u32)SAVE_TEXT_ROOM);
        }
    }
    if (save_text == 0) return 0;
    if (!save_known) save_learn();
    u32 n = file_text();
    if (n == 0) return 0;
    u32 sum = text_sum(save_text, n);
    if (n == save_length && sum == save_sum) { ++sv.same; return 1; }
    int handle = STOCK_OPEN(SAVE_SPARE, SAVE_WRITE_MODE);
    if (handle < 0) { ++sv.failures; return 0; }
    int done = STOCK_WRITE(save_text, 1, n, handle);
    STOCK_CLOSE(handle);
    int renamed = done == (int)n ? STOCK_RENAME(SAVE_SPARE, FILE_PATH) : 0;
    int size = renamed ? STOCK_FILE_SIZE(FILE_PATH) : -1;
    if (size != (int)n) {
        ++sv.failures;
        save_known = 0;                                                      // read again at the next save
        if (sv.failures <= 4u) STOCK_LOG(1, LOG_FILE, 67, "chain file: the text of %u bytes did not land (written %d, renamed %d, size %d): the firmware's writer writes it", n, done, renamed, size);
        return 0;
    }
    save_length = n;
    save_sum = sum;
    sv.bytes = n;
    ++sv.texts;
    return 1;
}

#ifdef FX_TRAIN_SAVE_CHECK
// A check build only (never shipped): every save also writes the firmware's document to user/op1f.chk and compares the
// two files byte for byte, with a line for each save.
static const char CHECK_PATH[] = "user/op1f.chk";                            // 13 characters: inside the string object, as FILE_PATH
static char* check_text;
static u32 check_saves, check_differ;
static void save_check() {
    if (save_text == 0) return;
    u32 n = file_text();
    if (n == 0) return;
    save_file_json(CHECK_PATH);
    if (check_text == 0) check_text = (char*)STOCK_HEAP_MALLOC(REGION_HEAP, SAVE_TEXT_ROOM);
    if (check_text == 0) return;
    int size = STOCK_FILE_SIZE(CHECK_PATH), got = -1;
    int handle = size > 0 && size <= (int)SAVE_TEXT_ROOM ? STOCK_OPEN(CHECK_PATH, SAVE_READ_MODE) : -1;
    if (handle >= 0) { got = STOCK_READ(check_text, 1, (u32)size, handle); STOCK_CLOSE(handle); }
    int at = -1;
    if (got != (int)n) at = 0;
    else for (u32 i = 0; i < n; ++i) if (check_text[i] != save_text[i]) { at = (int)i; break; }
    ++check_saves;
    if (at >= 0) ++check_differ;
    STOCK_LOG(3, LOG_FILE, 69, "chain check: save %u: the text %u bytes, the firmware's %d bytes: %s at %d; %u of %u differ", check_saves, n, got, at < 0 ? "the same" : "DIFFER", at, check_differ, check_saves);
}
#endif

static void save_file() {
    u32 t0 = cycles();
    if (!save_file_text()) {                                                 // 22: the pack's own text, else the firmware's writer as in 21
        save_file_json(FILE_PATH);
        save_known = 0;                                                      // what the firmware wrote is read at the next save
        ++sv.firmware;
    }
    u32 took = cycles() - t0;
    if (took > sv.cycles_most) sv.cycles_most = took;
#ifdef FX_TRAIN_SAVE_CHECK
    save_check();
#endif
    ++st.saves;
    if (&op1f_lfo_file_chain_saved) op1f_lfo_file_chain_saved();             // R4c: the file is written: lfo's own file follows it, in this frame (22: also when the file's sum and length matched and nothing was written, as every save told it before)
}

static void save_pending() {
    if (!st.dirty[0] && !st.dirty[1] && !st.dirty[MASTER_HOST]) return;
    st.dirty[0] = st.dirty[1] = st.dirty[MASTER_HOST] = 0;
    save_file();
}

// ---------------------------------------------------------------- 32: the measures kept over a restart

// 32: the packs' effects' measures (measured[]) in the pack's own folder, the second of its card (the place "fxtrain",
// not shown in the disk mode): user/pf/fxtrain/measures.txt, its path asked of the base (op1f_path). Plain text: the
// line MEASURES_HEAD, then a line an effect, `<level> <runs with sound> <name>`, in decimal, the name last (up to
// fifteen characters, as the base lists it). Read once, at the first frame the base's list is known, before
// gauge_frame folds: a line whose effect is in the list fills its measure (heard from HEARD_RUNS runs with sound on); a
// line whose effect is not (its pack away) is kept aside and written back as it was. No file: nothing measured yet,
// quietly; a wrong header: the file ignored; a line it cannot read: that line ignored; a line said for each. Written as
// the chain's file is (a spare file in tmp/ renamed over the file), by the frame alone, never while the disk mode is
// open, ten seconds after the last change and at most once a minute; a text whose sum and length match what the file
// holds is not written; a failed write is counted, said (four times at most) and tried again at the next change.
static const char MEASURES_NAME[] = "measures.txt", MEASURES_SPARE[] = "tmp/fxtrain_measures.part", MEASURES_HEAD[] = "fx train measures 1";
static const u32 DISK_OPEN = 0x84d25bccu;             // not 0 while the disk mode is open (the base reads it into the frame's `disk`)
enum { MEASURES_FOLDER = 1, MEASURES_LINE = 64, MEASURES_CHUNK = 256, MEASURES_QUIET_MS = 10000, MEASURES_EVERY_MS = 60000,
       MEASURES_WRITE_LINES = 16, MEASURES_FAIL_LINES = 4, MEASURES_BAD_LINES = 8 };
struct MeasureKept { char name[RACK_NAME]; u32 level, sound_runs; };
static MeasureKept measures_kept[MEASURE_MOST];       // the lines of effects not in the list, as read
static char measures_path[PATH_ROOM], measures_text[MEASURES_CHUNK], measures_row[MEASURES_LINE];   // the frame's alone
static struct { u32 lines, matched, kept, ignored, said; u32 seen[(MEASURE_MOST + 31) / 32]; } mr;    // the read's counts

static u32 measures_sum(u32 h, const char* t, u32 n) {                       // FNV-1a, carried on
    for (u32 i = 0; i < n; ++i) { h ^= (u8)t[i]; h *= 16777619u; }
    return h;
}

// 32: a decimal number of up to nine digits at *p, held to `most`; 0 when there is none.
static int measures_number(const char** p, const char* end, u32 most, u32* out) {
    const char* q = *p;
    u32 v = 0;
    int digits = 0;
    while (q < end && *q >= '0' && *q <= '9') {
        if (++digits > 9) return 0;
        v = v * 10u + (u32)(*q - '0');
        ++q;
    }
    if (digits == 0) return 0;
    *out = v > most ? most : v;
    *p = q;
    return 1;
}

static int measures_space(const char** p, const char* end) {                 // one space or more
    const char* q = *p;
    while (q < end && *q == ' ') ++q;
    if (q == *p) return 0;
    *p = q;
    return 1;
}

static void measures_ignored(u32 number, const char* line, const char* why) {
    ++mr.ignored;
    if (mr.said >= (u32)MEASURES_BAD_LINES) return;
    ++mr.said;
    STOCK_LOG(2, LOG_FILE, 58, "chain measures: %s line %u ignored (%s): '%s'", measures_path, number, why, line);
}

// 32: one line of the file past its header (`n` characters, `long_line` when it ran past the row's room).
static void measures_take(char* line, u32 n, int long_line, u32 number) {
    while (n > 0 && line[n - 1] == '\r') line[--n] = 0;                      // a line ended as Windows ends them
    if (n == 0 && !long_line) return;                                         // an empty line: nothing
    ++mr.lines;
    const char* p = line;
    const char* end = line + n;
    u32 level = 0, runs = 0;
    if (long_line || !measures_number(&p, end, (u32)LEVEL_MOST, &level) || !measures_space(&p, end) ||
        !measures_number(&p, end, (u32)SOUND_RUNS_MOST, &runs) || !measures_space(&p, end)) {
        measures_ignored(number, line, long_line ? "too long" : "not '<level> <runs with sound> <name>'");
        return;
    }
    u32 chars = (u32)(end - p);
    char name[RACK_NAME];
    int fine = chars >= 1 && chars < (u32)RACK_NAME;
    for (u32 i = 0; fine && i < chars; ++i) fine = p[i] >= 0x20 && p[i] <= 0x7e;
    if (!fine) { measures_ignored(number, line, "a name of 1 to 15 plain characters"); return; }
    for (u32 i = 0; i < (u32)RACK_NAME; ++i) name[i] = i < chars ? p[i] : 0;
    const Op1fRackEntry* e = rack_find(name);
    int i = e ? rack_index(e) : -1;
    if (i >= 0 && i < (int)MEASURE_MOST) {
        u32 bit = 1u << (i & 31);
        if (mr.seen[i >> 5] & bit) { measures_ignored(number, line, "the effect's second line"); return; }
        mr.seen[i >> 5] |= bit;
        EffectMeasure* m = &measured[i];
        m->level = level;
        m->sound_runs = runs;
        m->heard = runs >= (u32)HEARD_RUNS ? 1u : 0u;
        m->said = m->heard ? level : 0u;
        ++mr.matched;
        return;
    }
    for (u32 k = 0; k < mr.kept; ++k)
        if (name_same(measures_kept[k].name, name)) { measures_ignored(number, line, "the effect's second line"); return; }
    if (mr.kept >= (u32)MEASURE_MOST) { measures_ignored(number, line, "no room to keep it"); return; }
    MeasureKept* k = &measures_kept[mr.kept++];
    name_put(k->name, name);
    k->level = level;
    k->sound_runs = runs;
}

// 32: the header (1) or not (0).
static int measures_header(char* line, u32 n, int long_line) {
    while (n > 0 && line[n - 1] == '\r') line[--n] = 0;
    if (long_line) return 0;
    u32 i = 0;
    for (; MEASURES_HEAD[i]; ++i) if (i >= n || line[i] != MEASURES_HEAD[i]) return 0;
    return i == n;
}

static void measures_read() {
    int got = op1f_path(&op1f_card_fx_train, (unsigned)MEASURES_FOLDER, MEASURES_NAME, measures_path, (unsigned)PATH_ROOM);
    if (got <= 0) {
        mk.no_path = 1;
        measures_path[0] = 0;
        STOCK_LOG(2, LOG_FILE, 57, "chain measures: no path for %s in the pack's second folder (%d): the measures last this start only", MEASURES_NAME, got);
        return;
    }
    int size = STOCK_FILE_SIZE(measures_path);
    if (size <= 0) return;                                                    // nothing measured yet, quietly
    int handle = STOCK_OPEN(measures_path, SAVE_READ_MODE);
    if (handle < 0) return;
    u32 at = 0, number = 0, total = 0, h = 2166136261u;
    int long_line = 0, header = -1;                                           // header: -1 not read yet, 0 wrong, 1 read
    while (total < (u32)size && header != 0) {
        u32 ask = (u32)size - total;
        if (ask > (u32)MEASURES_CHUNK) ask = MEASURES_CHUNK;
        int n = STOCK_READ(measures_text, 1, ask, handle);
        if (n <= 0) break;
        h = measures_sum(h, measures_text, (u32)n);
        total += (u32)n;
        for (int i = 0; i < n && header != 0; ++i) {
            char c = measures_text[i];
            if (c != '\n') {
                if (at < (u32)MEASURES_LINE - 1) measures_row[at++] = c; else long_line = 1;
                continue;
            }
            measures_row[at] = 0;
            ++number;
            if (header < 0) header = measures_header(measures_row, at, long_line); else measures_take(measures_row, at, long_line, number);
            at = 0;
            long_line = 0;
        }
    }
    STOCK_CLOSE(handle);
    if (header != 0 && (at || long_line)) {                                   // the last line, no newline behind it
        measures_row[at] = 0;
        ++number;
        if (header < 0) header = measures_header(measures_row, at, long_line); else measures_take(measures_row, at, long_line, number);
    }
    if (header <= 0) {
        STOCK_LOG(2, LOG_FILE, 74, "chain measures: %s does not begin with '%s': the file ignored, written anew at the next change", measures_path, MEASURES_HEAD);
        return;
    }
    if (total == (u32)size) { mk.known = 1; mk.sum = h; mk.length = total; }
    STOCK_LOG(3, LOG_FILE, 57, "chain measures: %s read: %u lines, %u effects of the list, %u kept aside (their packs away), %u ignored",
              measures_path, mr.lines, mr.matched, mr.kept, mr.ignored);
}

// 32: the text, gathered in measures_text and written to `handle` when it is 0 or more: its sum and length, the lines
// of effects of the list and kept aside (MEASURE_MOST lines in all at most); 0 when a write fell short.
static int measures_put(int handle, u32* sum, u32* length, u32* effects, u32* kept) {
    u32 h = 2166136261u, total = 0, at = 0, lines = 0;
    int fine = 1;
    *effects = *kept = 0;
    char* t = measures_text;
    u32 head = 0;
    for (; MEASURES_HEAD[head]; ++head) t[head] = MEASURES_HEAD[head];
    t[head] = '\n';
    at = head + 1;
    u32 n = rack_entry_count;
    for (u32 i = 0; i < n + mr.kept && lines < (u32)MEASURE_MOST; ++i) {
        u32 level = 0, runs = 0;
        const char* name = "";
        if (i < n) {
            const Op1fRackEntry* e = i < (u32)MEASURE_MOST ? rack_entry(i) : 0;
            if (e == 0 || e->effect == 0 || (measured[i].level == 0 && measured[i].sound_runs == 0) || rack_name_of(e)[0] == 0) continue;
            level = measured[i].level; runs = measured[i].sound_runs; name = rack_name_of(e);
            ++*effects;
        } else {
            const MeasureKept* k = &measures_kept[i - n];
            level = k->level; runs = k->sound_runs; name = k->name;
            ++*kept;
        }
        ++lines;
        if (at + (u32)MEASURES_LINE > (u32)MEASURES_CHUNK) {                 // the gathered lines out first
            h = measures_sum(h, t, at);
            total += at;
            if (handle >= 0 && fine) fine = STOCK_WRITE(t, 1, at, handle) == (int)at;
            at = 0;
        }
        char* p = put_int(t + at, (int)level);
        *p++ = ' ';
        p = put_int(p, (int)runs);
        *p++ = ' ';
        for (int c = 0; c < RACK_NAME - 1 && name[c]; ++c) *p++ = name[c];
        *p++ = '\n';
        at = (u32)(p - t);
    }
    h = measures_sum(h, t, at);
    total += at;
    if (handle >= 0 && fine && at) fine = STOCK_WRITE(t, 1, at, handle) == (int)at;
    *sum = h;
    *length = total;
    return fine;
}

static void measures_write() {
    mk.changed = 0;
    u32 sum = 0, length = 0, effects = 0, kept = 0;
    measures_put(-1, &sum, &length, &effects, &kept);
    if (mk.known && sum == mk.sum && length == mk.length) { ++mk.same; return; }   // what the file holds already
    mk.tried = 1;
    mk.tried_ms = st.ms;
    int handle = STOCK_OPEN(MEASURES_SPARE, SAVE_WRITE_MODE);
    int done = handle >= 0 ? measures_put(handle, &sum, &length, &effects, &kept) : 0;
    if (handle >= 0) STOCK_CLOSE(handle);
    int renamed = done ? STOCK_RENAME(MEASURES_SPARE, measures_path) : 0;
    int size = renamed ? STOCK_FILE_SIZE(measures_path) : -1;
    if (size != (int)length) {
        mk.known = 0;                                                         // written whatever the next text is
        ++mk.failures;
        if (mk.failures <= (u32)MEASURES_FAIL_LINES)
            STOCK_LOG(1, LOG_FILE, 73, "chain measures: %s NOT written (%u bytes; spare %d, written %d, renamed %d, size %d): tried again at the next change",
                      measures_path, length, handle, done, renamed, size);
        return;
    }
    mk.known = 1;
    mk.sum = sum;
    mk.length = length;
    ++mk.writes;
    if (mk.writes <= (u32)MEASURES_WRITE_LINES)
        STOCK_LOG(3, LOG_FILE, 59, "chain measures: %s written, %u bytes: %u effects of the list, %u kept aside (their packs away); write %u of this start",
                  measures_path, length, effects, kept, mk.writes);
}

// 32: the frame's step, before gauge_frame: the file read once the base's list is known, then written when due.
static void measures_frame() {
    if (!mk.read) {
        if (rack_entries == 0) return;                                        // the base's list not known yet
        mk.read = 1;
        measures_read();
        return;
    }
    if (!mk.changed || mk.no_path) return;
    if (st.ms - mk.changed_ms < (u32)MEASURES_QUIET_MS) return;                // ten seconds after the last change
    if (mk.tried && st.ms - mk.tried_ms < (u32)MEASURES_EVERY_MS) return;     // once a minute at most
    if (RD32(DISK_OPEN) != 0) return;                                          // the computer owns the folders: after it
    measures_write();
}

// ---------------------------------------------------------------- the presets (H5, section 21; the files H6, section 22)

// The store is thirty-two slots, one file each in the module's folder user/fx/ (01.json .. 32.json), shared by both
// hosts (a chain fits either). A used slot's file is a JSON object: op1f_fx_preset (the format, 1), name (the font's
// lowercase, twelve characters at most), order (the knob at each position), wagons (four objects: fx, stock's name
// of the effect or "none", on, params, the eight integers as stock keeps them); an empty slot's file is {}. The
// files are written by stock's json file writer and read by its reader; the folder is scanned at the first file
// load and at every list open (a file whose time or size changed since the last read is read again, a missing
// file is made), so a file the host wrote through the disk mode (Build H's disk unit shows the folder as fx/) is a
// preset at the next list open. The list is a screen of the GUI's own (Build H's presets unit, the id 37 since H6d) dressed
// from op1f_presets_view; the keys below route to it while it is open.
//   * R14: T3 held HOLD_MS on the train page opens the list (fx train 17: shift + T3's tap, and its hold of 700 ms
//     saved); shift + T3 is the unit's list of effects, which closes the list first.
//   * On the list: the blue knob scrolls, its tap (or T3) loads the highlighted preset into the current slot (the
//     types, the order, the couplings and the parameters; the mirror stays on its knob and takes its new effect,
//     the other instances rebuild) and closes the list; the ochre knob's tap opens the rename editor; the grey
//     knob's tap saves the current chain into the lowest free slot as chain NN (the slot's number), saved! for a
//     second; the red knob held HOLD_MS empties the highlighted preset's slot after a deleted flash of a second (its
//     file becomes {}); T1, T2 and T4 close the list and are stock's.
//   * The editor: the edited preset is scrolled to the window's first row and its name shows in twelve cells; the
//     blue knob moves the caret, the ochre knob steps the letter (space, a to z, 0 to 9, dash, dot), the grey knob's
//     tap or T3 keeps the name (all spaces: chain NN), the red knob's tap cancels.
//   * The lamp marks the slot the chain was loaded from or saved as until the chain changes (any mark_dirty of the
//     chain clears it; the presets' own writes keep it).
// Every save, load, rename, delete, scan and migration logs a line (presets:); the counts go on the presets: line.

static int alphabet_index(char c) {
    for (int i = 0; i < ALPHABET_COUNT; ++i) if (ALPHABET[i] == c) return i;
    return 0;
}

static void name_copy(char* dst, const char* src) {                          // at most NAME_CHARS characters, NUL-terminated
    int i = 0;
    for (; i < NAME_CHARS && src[i]; ++i) dst[i] = src[i];
    dst[i] = 0;
}

static void name_trim(char* name) {                                          // the trailing spaces off
    int n = 0;
    while (name[n]) ++n;
    while (n > 0 && name[n - 1] == ' ') name[--n] = 0;
}

static char lower_of(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }   // H5b: the font's letters are the lowercase codes

static void default_name(char* out, int slot) {                             // chain NN, the slot's number (the file's)
    int n = slot + 1, tens = 0;
    while (n >= 10) { n -= 10; ++tens; }
    char* p = put_text(out, "chain ");
    *p++ = (char)('0' + tens);
    *p++ = (char)('0' + n);
    *p = 0;
}

static void slot_name(int slot, char* out) {                               // NN.json, the slot's number (R2)
    int n = slot + 1, tens = 0;
    while (n >= 10) { n -= 10; ++tens; }
    out[0] = (char)('0' + tens);
    out[1] = (char)('0' + n);
    *put_text(out + 2, ".json") = 0;
}

// R2: user/pf/fx/NN.json, asked of the base: the path's characters, or 0 and an empty path where the base has no
// folder for the pack.
static int fx_path(int slot, char* out) {
    char name[8];
    slot_name(slot, name);
    int got = op1f_path(&op1f_card_fx_train, PRESETS_FOLDER, name, out, PATH_ROOM);
    if (got <= 0) out[0] = 0;
    return got > 0 ? got : 0;
}

static int free_slot() {                                                    // R2: a slot whose file is still to be taken off is not free
    for (int s = 0; s < PRESETS; ++s) if (!presets.used[s] && !removal_owed(s)) return s;
    return -1;
}

static void rebuild_order() {                                               // the used slots in slot order
    int n = 0;
    for (int s = 0; s < PRESETS; ++s) if (presets.used[s]) presets.order[n++] = s;
    presets.count = n;
}

static int row_of_slot(int slot) {                                          // the list row of a slot, or -1
    for (int i = 0; i < presets.count; ++i) if (presets.order[i] == slot) return i;
    return -1;
}

// a json string's characters: a stock string object has its data inline at +4 up to fifteen characters, else a
// pointer there; the length at +0x14 (0x8c03e434)
static void json_text(void* entry, char* out, int max) {
    u32 str[8];
    for (int i = 0; i < 8; ++i) str[i] = 0;
    STOCK_JSON_TO_STRING(str, entry);
    u32 len = str[5], cap = str[6];
    const char* data = cap >= 16 ? (const char*)str[1] : (const char*)&str[1];
    int n = 0;
    if (data) for (; n < max && (u32)n < len && data[n]; ++n) out[n] = data[n];
    out[n] = 0;
    if (cap >= 16 && str[1]) STOCK_FREE((void*)str[1]);                      // a long text lives on the heap
}

static int text_equal(const char* a, const char* b) {
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}

// "delay" .. "fazer" by stock's own names; "none" and anything else none. H6 to H6i asked stock's lookup 0x8fca7b08,
// which answers a name it does not know with type 0, the delay, and an error line (`unknown fx name: 'none'`): every
// empty wagon of a file came back as an uncoupled delay with zero parameters (the H6i read-out: the fifteen library
// files' twenty-one empty wagons). The name is compared here, and stock's lookup is left to stock's own documents.
static int json_fx_type(void* entry) {
    if (!entry || *((u8*)entry + 4) != JSON_STRING_KIND) return NONE;
    char name[16];
    json_text(entry, name, 15);
    for (int type = 0; type < TYPES; ++type) if (text_equal(name, fx_name(type))) return type;
    return NONE;
}

// R5: a wagon's `fx` that names no effect of the unit's: a pack's effect, when its name is a plain one of one to fifteen
// characters and the effect it stands on is known (the wagon's `rides`, else the registered effect's own): its type, with
// the name in `name`; else none (an older train reads every such wagon as empty).
static int json_fx_rack(void* wagon, char* name) {
    name[0] = 0;
    void* entry = STOCK_JSON_GET(wagon, KEY_FX);
    if (!entry || *((u8*)entry + 4) != JSON_STRING_KIND) return NONE;
    char text[RACK_NAME + 1];
    json_text(entry, text, RACK_NAME);
    int n = 0;
    for (; text[n]; ++n) if (text[n] < 32 || text[n] > 126) return NONE;
    if (n == 0 || n > RACK_NAME - 1 || text_equal(text, "none")) return NONE;
    int type = NONE;
    if (STOCK_JSON_HAS(wagon, KEY_RIDES)) type = json_fx_type(STOCK_JSON_GET(wagon, KEY_RIDES));
    if (type == NONE) type = rack_rides(rack_find(text));
    if (!rideable(type)) return NONE;
    name_put(name, text);
    return type;
}

static int json_truth(void* entry) {                                        // true/false, or an integer
    if (!entry) return 0;
    if (*((u8*)entry + 4) == JSON_BOOL_KIND) return STOCK_JSON_BOOL(entry) ? 1 : 0;
    return STOCK_JSON_INT(entry) != 0;
}

static void set_int(void* obj, const char* key, int value) {
    Json item;
    STOCK_JSON_FROM_INT(&item, value);
    STOCK_JSON_ASSIGN(STOCK_JSON_LOOKUP(obj, key), &item);
    STOCK_JSON_DTOR(&item);
}

static void set_text(void* obj, const char* key, const char* text) {
    Json item;
    STOCK_JSON_CTOR(&item, 0);
    STOCK_JSON_FROM_CSTR(&item, text);
    STOCK_JSON_ASSIGN(STOCK_JSON_LOOKUP(obj, key), &item);
    STOCK_JSON_DTOR(&item);
}

static void set_bool(void* obj, const char* key, int value) {
    Json item;
    STOCK_JSON_CTOR(&item, 0);
    STOCK_JSON_FROM_BOOL(&item, value ? 1 : 0);
    STOCK_JSON_ASSIGN(STOCK_JSON_LOOKUP(obj, key), &item);
    STOCK_JSON_DTOR(&item);
}

static void set_ints(void* obj, const char* key, const int* values, int count) {
    Json arr, item;
    STOCK_JSON_CTOR(&arr, 0);
    for (int i = 0; i < count; ++i) {
        STOCK_JSON_FROM_INT(&item, values[i]);
        STOCK_JSON_PUSH(&arr, &item);
        STOCK_JSON_DTOR(&item);
    }
    STOCK_JSON_ASSIGN(STOCK_JSON_LOOKUP(obj, key), &arr);
    STOCK_JSON_DTOR(&arr);
}

// The slot's file: {} for an empty slot, else the object above. The time and size are noted so the next scan does
// not read the module's own write back. 1 when the file landed (H6b: the writer's result and the file's size checked).
static int fx_write_slot(int slot) {
    if (!op1f_r2_move_done() || !presets.scanned) {                            // R2: the store is shut until the presets are copied and read once since: nothing is written, as when a write fails
        ++r2.shut_writes;
        return 0;
    }
    Json root;
    STOCK_JSON_CTOR(&root, JSON_OBJECT_KIND);
    if (presets.used[slot]) {
        const int* v = presets.values[slot];
        set_int(&root, KEY_FORMAT, PRESET_FORMAT);
        set_text(&root, KEY_NAME, presets.name[slot]);
        int order[WAGONS];
        for (int p = 0; p < WAGONS; ++p) order[p] = v[3 + p] & 3;
        set_ints(&root, KEY_ORDER, order, WAGONS);
        Json wagons, w;
        STOCK_JSON_CTOR(&wagons, 0);
        for (int k = 0; k < WAGONS; ++k) {
            const int* wv = v + 3 + WAGONS + k * (2 + PARAMS);
            STOCK_JSON_CTOR(&w, JSON_OBJECT_KIND);
            const char* pack = (wv[0] >= RACK_TYPE && wv[0] < RACK_TYPE + TYPES) ? presets.rack[slot][k] : "";   // R5: a pack's effect's name, never one of the unit's eleven
            if (pack[0]) set_text(&w, KEY_FX, pack);
            else set_text(&w, KEY_FX, wv[0] >= 0 && wv[0] < TYPES ? fx_name(wv[0]) : "none");
            set_bool(&w, KEY_ON, wv[1]);
            set_ints(&w, KEY_PARAMS, wv + 2, PARAMS);
            if (pack[0]) set_text(&w, KEY_RIDES, fx_name(wv[0] - RACK_TYPE));
            if (pack[0] && presets.kept[slot][k][0]) {                            // 19: its kept text, the integers from the length on (an older train reads past it)
                int ints[1 + KEPT_WORDS];
                set_ints(&w, KEY_KEPT, ints, kept_ints_one(presets.kept[slot][k], ints));
            }
            STOCK_JSON_PUSH(&wagons, &w);
            STOCK_JSON_DTOR(&w);
        }
        STOCK_JSON_ASSIGN(STOCK_JSON_LOOKUP(&root, KEY_WAGONS), &wagons);
        STOCK_JSON_DTOR(&wagons);
        if (presets.gain[slot]) set_int(&root, KEY_GAIN, presets.gain[slot]);   // R36: the autogain's amount (an older train reads past it)
    }
    char path[PATH_ROOM];
    int written = 0;
    if (fx_path(slot, path)) {
        u32 str[12];
        for (int i = 0; i < 12; ++i) str[i] = 0;
        STOCK_STRING_CTOR(str, path);
        written = STOCK_JSON_WRITE_FILE(str, &root);                             // the writer writes tmp/NN.json and renames it over the slot's file; 0 when that fails (H6b)
        if (str[6] >= 16 && str[1]) STOCK_FREE((void*)str[1]);                  // R2: the path's text lives on the heap; the writer keeps nothing of it
    }
    STOCK_JSON_DTOR(&root);
    presets.mtime[slot] = path[0] ? STOCK_FILE_MTIME(path) : 0;
    presets.size[slot] = path[0] ? STOCK_FILE_SIZE(path) : -1;
    ++ls.writes;
    if (!written || presets.size[slot] < 0) {
        ++ls.write_failures;
        if (ls.write_failures <= 4) STOCK_LOG(1, LOG_FILE, 20, "presets: the write of %s failed (writer %d, size %d): the folder is missing or the disk is full", path, written, presets.size[slot]);
        return 0;
    }
    return 1;
}

// The slot's file read: a preset when it carries four wagons, else an empty slot (a host's file with an effect
// name stock does not know gets an empty wagon there; a missing name gets chain NN).
static void fx_read_slot(int slot) {
    char path[PATH_ROOM];
    if (!fx_path(slot, path)) { presets.used[slot] = 0; return; }             // R2: the base has no folder for the pack
    Json root;
    STOCK_JSON_CTOR(&root, 0);
    int read = STOCK_JSON_READ_FILE(path, &root);
    presets.used[slot] = 0;
    if (read && *((u8*)&root + 4) == JSON_OBJECT_KIND && STOCK_JSON_HAS(&root, KEY_WAGONS)) {
        void* wagons = STOCK_JSON_GET(&root, KEY_WAGONS);
        if (is_array(wagons) && STOCK_JSON_SIZE(wagons) >= WAGONS) {
            int* v = presets.values[slot];
            for (int i = 0; i < CHAIN_INTS_V2; ++i) v[i] = 0;
            v[0] = CHAIN_TAG_V2;
            for (int p = 0; p < WAGONS; ++p) v[3 + p] = p;
            if (STOCK_JSON_HAS(&root, KEY_ORDER)) {
                void* o = STOCK_JSON_GET(&root, KEY_ORDER);
                if (is_array(o) && STOCK_JSON_SIZE(o) >= WAGONS) for (int p = 0; p < WAGONS; ++p) v[3 + p] = int_at(o, p) & 3;
            }
            int seen = 0;
            for (int p = 0; p < WAGONS; ++p) seen |= 1 << v[3 + p];
            if (seen != 0xf) for (int p = 0; p < WAGONS; ++p) v[3 + p] = p;
            for (int k = 0; k < WAGONS; ++k) {
                int* wv = v + 3 + WAGONS + k * (2 + PARAMS);
                void* w = STOCK_JSON_AT(wagons, k);
                int type = NONE, on = 1;
                presets.rack[slot][k][0] = 0;
                presets.kept[slot][k][0] = 0;
                if (w && *((u8*)w + 4) == JSON_OBJECT_KIND) {
                    if (STOCK_JSON_HAS(w, KEY_FX)) type = json_fx_type(STOCK_JSON_GET(w, KEY_FX));
                    if (type == NONE && STOCK_JSON_HAS(w, KEY_FX)) type = json_fx_rack(w, presets.rack[slot][k]);   // R5: a pack's effect
                    if (STOCK_JSON_HAS(w, KEY_ON)) on = json_truth(STOCK_JSON_GET(w, KEY_ON));
                    if (presets.rack[slot][k][0] && STOCK_JSON_HAS(w, KEY_KEPT)) {              // 19: its kept text
                        void* a = STOCK_JSON_GET(w, KEY_KEPT);
                        if (is_array(a)) {
                            int ints[1 + KEPT_WORDS];
                            int n = STOCK_JSON_SIZE(a);
                            if (n > 1 + KEPT_WORDS) n = 1 + KEPT_WORDS;
                            for (int i = 0; i < n; ++i) ints[i] = int_at(a, i);
                            kept_read_one(ints, n, presets.kept[slot][k]);
                        }
                    }
                }
                wv[0] = presets.rack[slot][k][0] ? RACK_TYPE + type : type;
                wv[1] = type >= 0 ? (on ? 1 : 0) : 1;                          // H6j: an empty wagon is coupled, as a fresh chain's: a later pick sounds at once
                if (type >= 0) {
                    for (int i = 0; i < PARAMS; ++i) wv[2 + i] = DEFAULTS[type][i];
                    if (STOCK_JSON_HAS(w, KEY_PARAMS)) {
                        void* params = STOCK_JSON_GET(w, KEY_PARAMS);
                        if (is_array(params)) {
                            int n = STOCK_JSON_SIZE(params);
                            for (int i = 0; i < PARAMS && i < n; ++i) wv[2 + i] = int_at(params, i);
                        }
                    }
                }
                if (ghost_delay(wv[0], wv[1], wv + 2)) { wv[0] = NONE; wv[1] = 1; }   // H6j: a file saved from a chain that carried H6's ghost
            }
            char name[NAME_CHARS + 1];
            name[0] = 0;
            if (STOCK_JSON_HAS(&root, KEY_NAME)) {
                void* e = STOCK_JSON_GET(&root, KEY_NAME);
                if (e && *((u8*)e + 4) == JSON_STRING_KIND) json_text(e, name, NAME_CHARS);
            }
            for (int c = 0; name[c]; ++c) name[c] = (name[c] >= 32 && name[c] < 127) ? lower_of(name[c]) : ' ';
            name_trim(name);
            if (!name[0]) default_name(name, slot);
            name_copy(presets.name[slot], name);
            presets.gain[slot] = 0;                                                // R36: the member "gain", a number that is an amount, else none
            if (STOCK_JSON_HAS(&root, KEY_GAIN)) {
                void* g = STOCK_JSON_GET(&root, KEY_GAIN);
                u8 kind = g ? *((u8*)g + 4) : 0;
                if (kind >= 1 && kind <= 3) presets.gain[slot] = (u8)ag_valid(STOCK_JSON_INT(g));   // an integer, unsigned or float (the integer getter's kinds)
            }
            presets.used[slot] = 1;
        }
    }
    STOCK_JSON_DTOR(&root);
}

// The folder's sixty-four files. R2: the folder is the base's to make, and the scan makes no file: a slot whose file
// is not there, or whose file is still to be taken off the disk, is an empty slot. A file whose time or size changed
// since the last read (or every file when forced) is read again. While the presets of user/fx/ are being copied into
// the folder the store is shut: the scan is owed, and runs when the copy has ended (op1f_fx_presets_owed).
static void fx_scan(int force) {
    if (!op1f_r2_move_done()) {
        u32 want = force ? 2u : 1u;
        if (r2.owed < want) r2.owed = want;
        return;
    }
    char folder[PATH_ROOM];
    if (op1f_path(&op1f_card_fx_train, PRESETS_FOLDER, 0, folder, PATH_ROOM) <= 0) folder[0] = 0;
    int reread = 0, made = 0;
    for (int s = 0; s < PRESETS; ++s) {
        char path[PATH_ROOM];
        int size = fx_path(s, path) ? STOCK_FILE_SIZE(path) : -1;
        if (size < 0 || removal_owed(s)) {                                         // no file, or one to be taken off: an empty slot, and no file made
            presets.used[s] = 0;
            presets.mtime[s] = 0;
            presets.size[s] = -1;
            continue;
        }
        u32 mtime = STOCK_FILE_MTIME(path);
        if (force || !presets.scanned || mtime != presets.mtime[s] || size != presets.size[s]) {
            fx_read_slot(s);
            presets.mtime[s] = mtime;
            presets.size[s] = size;
            ++reread;
        }
    }
    presets.scanned = 1;
    ++ls.scans;
    ls.rereads += (u32)reread;
    rebuild_order();
    STOCK_LOG(3, LOG_FILE, 19, "presets: scan %u of %s: %d files read, %d made, %d slots used, %u writes failed in all", ls.scans, folder, reread, made, presets.count, ls.write_failures);
}

// R2: this unit's own rule of a file that holds a preset, the one fx_read_slot reads by: an object whose wagons are an
// array of four or more. The copy of the presets of user/fx/ asks it of each file (build_r2_move.cpp).
extern "C" int op1f_fx_holds_preset(void* json) asm("op1f_fx_holds_preset");
extern "C" int op1f_fx_holds_preset(void* json) {
    if (!json || *((u8*)json + 4) != JSON_OBJECT_KIND || !STOCK_JSON_HAS(json, KEY_WAGONS)) return 0;
    void* wagons = STOCK_JSON_GET(json, KEY_WAGONS);
    return is_array(wagons) && STOCK_JSON_SIZE(wagons) >= WAGONS;
}

// R2: from the pack's frame call, once the presets are copied: the files of the presets deleted on the unit taken off
// the disk through the base, then the scan asked while the store was shut, and the first scan in any case: from the
// frame call the copy ends (or the first, where its mark is found) the store has been read, so that a save, a rename
// and a delete are never refused for want of a scan. The base takes a file off only in the pack's own frame call and
// not while the disk mode is open. When it answers not now, the computer has the folder: every removal still owed is
// dropped, never tried later (the file under that name may by then be one the computer brought), the files stay, and
// a forced scan puts the presets back in the list: the deletes did not happen.
extern "C" void op1f_fx_presets_owed(void) asm("op1f_fx_presets_owed");
extern "C" void op1f_fx_presets_owed(void) {
    if (r2.removing[0] | r2.removing[1]) {
        for (int s = 0; s < PRESETS; ++s) {
            if (!removal_owed(s)) continue;
            char name[8];
            slot_name(s, name);
            int answer = op1f_remove(&op1f_card_fx_train, PRESETS_FOLDER, name);
            if (answer == OP1F_NOT_NOW) {
                u32 dropped = 0;
                for (int d = 0; d < PRESETS; ++d) if (removal_owed(d)) ++dropped;
                r2.removing[0] = r2.removing[1] = 0;
                r2.owed = 2u;
                r2.dropped += dropped;
                if (r2.remove_lines < (u32)REMOVE_LINES) {
                    ++r2.remove_lines;
                    STOCK_LOG(2, LOG_FILE, 38, "%s: the disk mode was open: %u delete(s) did not happen, their files stay and the presets are in the list again", "presets", dropped);
                }
                break;
            }
            r2.removing[s >> 5] &= ~(1u << (s & 31));
            if (answer == 0 || answer == OP1F_NO_FILE) { ++r2.removed; continue; }
            ++r2.remove_failures;
            if (r2.remove_lines < (u32)REMOVE_LINES) {
                ++r2.remove_lines;
                STOCK_LOG(1, LOG_FILE, 37, "presets: the file of deleted slot %d could NOT be taken off the disk (%d): the preset is back at the next start", s + 1, answer);
            }
        }
    }
    u32 owed = r2.owed;
    if (owed || !presets.scanned) {                                            // the store read as soon as the copy has ended well, asked or not
        r2.owed = 0;
        fx_scan(owed == 2u);
    }
}

// R2: what a shut store did not write, said from the frame call (a save or a rename may come on the key thread).
static void r2_lines() {
    u32 writes = r2.shut_writes, deletes = r2.shut_deletes;
    if ((writes != r2.said_writes || deletes != r2.said_deletes) && r2.shut_lines < (u32)SHUT_LINES) {
        ++r2.shut_lines;
        STOCK_LOG(2, LOG_FILE, 36, "presets: the store is shut until the presets are copied into the pack's folder: %u saves or renames and %u deletes wrote nothing", writes, deletes);
    }
    r2.said_writes = writes;
    r2.said_deletes = deletes;
}

static void flash(int kind, int slot) {
    ls.flash_kind = kind;
    ls.flash_slot = slot;
    ls.flash_until_ms = (int)st.ms + FLASH_MS;
}

static void list_clamp(int host) {                                          // the cursor inside the list, the window around the cursor
    int n = presets.count;
    if (ls.cursor[host] >= n) ls.cursor[host] = n - 1;
    if (ls.cursor[host] < 0) ls.cursor[host] = 0;
    if (ls.editing[host]) { ls.first[host] = ls.cursor[host]; return; }   // the edited preset on the first row
    int max_first = n > LIST_ROWS ? n - LIST_ROWS : 0;
    if (ls.first[host] > max_first) ls.first[host] = max_first;
    if (ls.first[host] < 0) ls.first[host] = 0;
    if (ls.cursor[host] < ls.first[host]) ls.first[host] = ls.cursor[host];
    if (ls.cursor[host] >= ls.first[host] + LIST_ROWS) ls.first[host] = ls.cursor[host] - LIST_ROWS + 1;
}

static void list_open(int host) {
    if (&op1f_presets_available == 0 || !op1f_presets_available()) return;  // no list screen: shift + T3 does nothing
    fx_scan(0);                                                              // H6: a file the host changed through the disk mode is a preset now
    ls.open[host] = 1;
    ls.editing[host] = 0;
    int row = row_of_slot(ls.loaded_slot[host]);
    if (row >= 0) ls.cursor[host] = row;
    list_clamp(host);
    for (int k = 0; k < WAGONS; ++k) { ls.pressed[host][k] = 0; ls.acted[host][k] = 0; ls.swallow_until[host][k] = 0; }
    ++ls.opens;
}

static void list_close(int host) {
    ls.open[host] = 0;
    ls.editing[host] = 0;
    ag_hold_list[host] = 0;                                                  // R36
}

// The mirrored wagon onto stock's slot with the wagon authoritative (a preset load): mirror_push reads the slot back
// into the wagon when the types agree, which is right for the knobs on the effect page and wrong here.
static void mirror_write(int host, u32 slot) {
    int knob = mirror[CI(host, slot)];
    Wagon* w = &wagons[CI(host, slot)][knob];
    if (rack_name[CI(host, slot)][knob][0] && w->type >= 0) {                     // R5: a pack's effect on the first wagon: ridden with the preset's words, or held off while its pack is away
        if (mirror_in_train(host, slot)) mirror_push(host, slot);                // R38: in the train (riding, or a ride of it due): the rack plays it, the slot takes the type it stands on
        else if (rack_find(rack_name[CI(host, slot)][knob])) mirror_ride(host, slot, 1);
        else mirror_silent(host, slot);
        return;
    }
    if (w->type >= 0) {
        if (slot_type(host, slot) != w->type) {
            slot_put(host, slot, w->type, w->params, w->coupled);                   // R6c: the firmware's order, the object made before the document
            mirror_document(host, slot, w, "load");                                 // H6c: the document too (H6b left it at the browser's last effect)
        } else {
            slot_write_params(host, slot, w->params);
            doc_params(host, slot, w->params);                                      // 20: a sound's document; the master has none
            WR8(HOST[host].fx_active + slot, w->coupled ? 1 : 0);
            doc_active(host, slot, w->coupled);
        }
    } else {
        WR8(HOST[host].fx_active + slot, 0);
        if (w->coupled) switch_owed[CI(host, slot)] = (u8)(knob + 1);            // R38: the empty wagon's "off", owed back to the next effect (as mirror_push)
    }
    slot_pack_words[CI(host, slot)] = 0;                                         // R38: the wagon's own effect's words (mirror_held)
    stock_type_seen[CI(host, slot)] = slot_type(host, slot);
}

static void preset_save(int host) {
    u32 slot = gui_slot(host);
    if (!initialised[CI(host, slot)]) return;
    int s = free_slot();
    if (s < 0) { flash(FLASH_FULL, presets.count ? presets.order[ls.cursor[host]] : -1); return; }
    default_name(presets.name[s], s);
    chain_values(host, slot, presets.values[s], 1);                          // R5: the first wagon's ride kept by its name
    chain_names(host, slot, presets.rack[s], 1);
    for (int k = 0; k < WAGONS; ++k) text_put(presets.kept[s][k], kept_of(host, slot, k));   // 19: each pack's effect's kept text
    presets.gain[s] = ag_amount[CI(host, slot)];                             // R36: the autogain's amount
    presets.used[s] = 1;
    fx_write_slot(s);
    rebuild_order();
    ls.cursor[host] = row_of_slot(s);
    ls.editing[host] = 0;
    list_clamp(host);
    ls.keep_loaded = 1;
    ls.loaded_slot[host] = s;
    ls.keep_loaded = 0;
    flash(FLASH_SAVED, s);
    ls.save_state = SAVE_SAVED;                                                // H5b: "saved!" with the check for a second (the save screen), then the list
    ls.save_host = host;
    ls.save_slot = s;
    ls.save_ms = (int)st.ms;
    ++ls.saves;
    STOCK_LOG(3, LOG_FILE, 14, "presets: saved slot %d as %s from %s s%u (%s, %s, %s, %s)", s + 1, presets.name[s], host_word(host), slot,
              wagon_word(host, slot, 0), wagon_word(host, slot, 1), wagon_word(host, slot, 2), wagon_word(host, slot, 3));
}

static void preset_load(int host, int row) {
    u32 slot = gui_slot(host);
    if (row < 0 || row >= presets.count || !initialised[CI(host, slot)]) return;
    int s = presets.order[row];
    int values[CHAIN_INTS_V2];
    for (int n = 0; n < CHAIN_INTS_V2; ++n) values[n] = presets.values[s][n];
    values[1] = mirror[CI(host, slot)];                                            // the mirror stays on its knob
    values[2] = doc_type[CI(host, slot)];                                          // the document has not changed: the next reconcile finds the chain standing
    ag_amount[CI(host, slot)] = presets.gain[s];                                   // R36: the preset's amount, 0 when it has none (before the texts, whose room it shares)
    chain_from_values(host, slot, values, presets.rack[s], presets.kept[s]);  // R5: a pack's effect by its name; 19: with its kept text
    for (int k = 0; k < WAGONS; ++k) { back_off[host][k] = BACK_NONE; back_seen[host][k] = 0; }   // 34: the preset's couplings stand; the base's switch-off no longer brought back
    int moved_from = -1;
    int m = mirror[CI(host, slot)];
    char* first = rack_name[CI(host, slot)][m];
    // R14 moved the mirror off a pack's effect while the place rode "train" (its pick would have ended the train). R38: no
    // more: there a pack's effect on the first wagon is the train's (mirror_write pushes it, the rack plays it), so the
    // mirror moves only off an empty wagon, to the first effect in signal order, a pack's too.
    if (wagons[CI(host, slot)][m].type < 0) {                                   // H6g: a file whose wagons leave the mirrored knob empty (a two- or three-effect chain made on the PC fills the
        int to = -1, empty = -1;                                                  // blue, ochre and grey knobs): the mirror moves to the first effect in signal order, so stock's page shows an
        for (int p = 0; p < WAGONS && to < 0; ++p) {                              // effect of the chain, on, instead of the previous effect switched off (as first heard on the unit)
            int k = knob_at(host, slot, p);
            if (wagons[CI(host, slot)][k].type < 0) { if (empty < 0) empty = k; }
            else to = k;
        }
        if (to < 0 && first[0]) to = empty;
        if (to < 0 && first[0]) {
            wagons[CI(host, slot)][m].type = NONE;
            for (int i = 0; i < PARAMS; ++i) wagons[CI(host, slot)][m].params[i] = 0;
            first[0] = 0;
            kept_drop(host, slot, m);                                              // 19: and its text
        }
        if (to >= 0 && to != m) { moved_from = m; mirror[CI(host, slot)] = (u8)to; ++ls.mirror_moves; }
    }
    st.push_pending[host] = 0;
    mirror_write(host, slot);                                                  // stock's slot takes the mirrored wagon's effect, parameters and coupling
    st.current_slot[host] = -1;                                                // the live instances follow at the next frame (as after a reconcile)
    ls.keep_loaded = 1;
    mark_dirty(host);                                                          // the chain's own file
    ls.keep_loaded = 0;
    ls.loaded_slot[host] = s;
    ++ls.loads;
    u32 cost = chain_cost(host, slot, -1, NONE, -1);                              // H6f: a file the host wrote is not held to the ceiling the picks are; said in the log
    if (unit_room()) {                                                            // 33: under base 77 the unit's room: the train's gain since the unit's free was measured against it
        room_watch();
        int gain = 0;
        for (int k = 0; k < WAGONS; ++k) gain += (int)per_mille(wagon_cost(host, slot, k, 0)) - (int)room_then[CI(host, slot)][k];
        u32 free = unit_free();
        STOCK_LOG(3, LOG_FILE, 15, "presets: loaded slot %d (%s) onto %s s%u: %s, %s, %s, %s; %u/1000 of a block, the unit %u free%s; mirror knob %d%s", s + 1, presets.name[s], host_word(host), slot,
                  wagon_word(host, slot, 0), wagon_word(host, slot, 1), wagon_word(host, slot, 2), wagon_word(host, slot, 3),
                  per_mille(cost), free, gain > (int)free ? " (OVER THE UNIT'S ROOM)" : "",
                  mirror[CI(host, slot)], moved_from < 0 ? "" : rack_name[CI(host, slot)][moved_from][0] ? " (moved from a pack's effect)" : " (moved from an empty wagon)");
        return;
    }
    STOCK_LOG(3, LOG_FILE, 15, "presets: loaded slot %d (%s) onto %s s%u: %s, %s, %s, %s; %u of %u cycles a block%s; mirror knob %d%s", s + 1, presets.name[s], host_word(host), slot,
              wagon_word(host, slot, 0), wagon_word(host, slot, 1), wagon_word(host, slot, 2), wagon_word(host, slot, 3),
              cost, ceiling_of(host), cost > ceiling_of(host) ? " (OVER THE BUDGET: the block may overrun)" : "",
              mirror[CI(host, slot)], moved_from < 0 ? "" : rack_name[CI(host, slot)][moved_from][0] ? " (moved from a pack's effect)" : " (moved from an empty wagon)");
}

static void preset_delete_now(int s) {
    if (s < 0 || s >= PRESETS || !presets.used[s]) return;
    STOCK_LOG(3, LOG_FILE, 16, "presets: deleted slot %d (%s)", s + 1, presets.name[s]);
    presets.used[s] = 0;
    if (op1f_r2_move_done() && presets.scanned) r2.removing[s >> 5] |= 1u << (s & 31);   // R2: the file is taken off the disk at the pack's next frame call (op1f_fx_presets_owed)
    else ++r2.shut_deletes;                                                    // the store is shut: nothing is written
    rebuild_order();
    for (int h = 0; h < HOSTS; ++h) {
        if (ls.loaded_slot[h] == s) ls.loaded_slot[h] = -1;
        list_clamp(h);
    }
    ++ls.deletes;
}

static void delete_begin(int host) {
    if (!presets.count || ls.pending_delete_slot >= 0 || ls.editing[host]) return;
    int s = presets.order[ls.cursor[host]];
    ls.pending_delete_slot = s;
    flash(FLASH_DELETED, s);                                                   // the row reads deleted for a second, then the list closes up
}

static void rename_begin(int host) {
    if (!presets.count) return;
    ls.editing[host] = 1;
    ls.caret[host] = 0;
    const char* name = presets.name[presets.order[ls.cursor[host]]];
    int c = 0;
    for (; c < NAME_CHARS && name[c]; ++c) ls.buffer[host][c] = name[c];
    for (; c < NAME_CHARS; ++c) ls.buffer[host][c] = ' ';
    ls.buffer[host][NAME_CHARS] = 0;
    list_clamp(host);
}

static void rename_keep(int host) {
    if (!ls.editing[host]) return;
    ls.editing[host] = 0;
    if (ls.cursor[host] < 0 || ls.cursor[host] >= presets.count) { list_clamp(host); return; }
    int s = presets.order[ls.cursor[host]];
    char name[NAME_CHARS + 1];
    name_copy(name, ls.buffer[host]);
    name_trim(name);
    if (name[0] == 0) default_name(name, s);                                   // all spaces: the slot's name
    name_copy(presets.name[s], name);
    fx_write_slot(s);
    list_clamp(host);
    ++ls.renames;
    STOCK_LOG(3, LOG_FILE, 17, "presets: renamed slot %d to %s", s + 1, presets.name[s]);
}

static void rename_cancel(int host) {
    ls.editing[host] = 0;
    list_clamp(host);
}

static void t3_press(int host) {
    ls.t3_pressed[host] = 1;
    ls.t3_ms[host] = (int)st.ms;
    ls.t3_acted[host] = 0;
    ag_press_turned[host] = 0;                                               // R36: no turn of the amount in this press yet
    ag_hold_list[host] = 0;                                                  // nor a list of its hold
}

// R14: T3 let go on the train page before the hold opened the list: the tap, the stock page of the first wagon's
// effect wished (fx train 17: shift + T3's tap opened or closed the list, its hold saved). R36: a list its hold opened
// is the list's own from now on (a turn scrolls it).
static void t3_release(int host) {
    ls.t3_pressed[host] = 0;
    ag_hold_list[host] = 0;
    if (ls.t3_acted[host] || ls.open[host]) return;
    {                                                                        // R38: a pack's effect on the first wagon in the train: its own page, as a click on it (the master's: PLACE_MASTER)
        u32 slot = gui_slot(host);
        int m = mirror[CI(host, slot)];
        if (mirror_in_train(host, slot) && wagons[CI(host, slot)][m].type >= 0 && rack_find(rack_name[CI(host, slot)][m])) { ++hp.clicks; take_page = TAKE_HOSTED + m; return; }
    }
    unit_page(host);                                                         // 20
}

// R14: the list, T3's hold and the save screen go (shift + T3, T1, T2, T4, the train page left).
static void presets_leave(int host) {
    list_close(host);                                                        // R36: and the hold's flag (ag_hold_list)
    ls.t3_pressed[host] = 0;
    if (ls.save_host == host) ls.save_state = SAVE_NONE;
}

static void list_press(int host, int knob) {
    ls.pressed[host][knob] = 1;
    ls.press_ms[host][knob] = (int)st.ms;
    ls.acted[host][knob] = 0;
}

static void list_release(int host, int knob) {
    if (ls.pressed[host][knob] && ls.acted[host][knob]) ls.swallow_until[host][knob] = (int)st.frames + SWALLOW_FRAMES;
    ls.pressed[host][knob] = 0;
}

static void list_click(int host, int knob, int shifted) {
    if ((int)st.frames < ls.swallow_until[host][knob]) {                    // the click after the red hold
        ls.swallow_until[host][knob] = 0;
        return;
    }
    if (shifted) return;
    if (ls.editing[host]) {
        if (knob == KNOB_GREY) rename_keep(host);
        else if (knob == KNOB_RED) rename_cancel(host);
        return;
    }
    if (knob == KNOB_BLUE) { preset_load(host, ls.cursor[host]); list_close(host); }
    else if (knob == KNOB_OCHRE) rename_begin(host);
    else if (knob == KNOB_GREY) preset_save(host);
}

static void list_turn(int host, int knob, int delta) {
    ag_hold_list[host] = 0;                                                 // R36: the list used in this press
    int step = delta > 0 ? 1 : -1;
    if (ls.editing[host]) {
        if (knob == KNOB_BLUE) {
            int c = ls.caret[host] + step;
            if (c >= 0 && c < NAME_CHARS) ls.caret[host] = c;
        } else if (knob == KNOB_OCHRE) {
            char* ch = &ls.buffer[host][ls.caret[host]];
            int i = alphabet_index(*ch) + step;
            if (i < 0) i = ALPHABET_COUNT - 1;
            if (i >= ALPHABET_COUNT) i = 0;
            *ch = ALPHABET[i];
        }
        return;
    }
    if (knob == KNOB_BLUE && presets.count) {
        ls.cursor[host] += step;
        list_clamp(host);
    }
}

// A key-down while the list shows over the train page (shift + T3 is the caller's): 1 taken, 0 stock's. T3 keeps the
// rename or loads, and closes the list; T1, T2 and T4 close it and are stock's; shift + another key does nothing.
static int list_key(int host, int key, int shifted) {
    ag_hold_list[host] = 0;                                                 // R36: the list used in this press
    if (key >= KEY_PRESS0 && key < KEY_PRESS0 + WAGONS) { list_press(host, key - KEY_PRESS0); return 1; }
    if (key >= KEY_CLICK0 && key < KEY_CLICK0 + WAGONS) { list_click(host, key - KEY_CLICK0, shifted); return 1; }
    if (key == KEY_T3 && !shifted) {
        if (ls.editing[host]) rename_keep(host); else preset_load(host, ls.cursor[host]);
        list_close(host);                                                       // back to the train page
        return 1;
    }
    if (key >= KEY_T1 && key <= KEY_T4) { presets_leave(host); return 0; }    // another page: the list closes, stock leaves the train's
    return shifted ? 1 : 0;                                                     // shift + another key on the list: nothing; any other key is stock's
}

static void list_frame(int host) {
    int now = (int)st.ms;
    if (ls.t3_pressed[host] && !ls.t3_acted[host] && now - ls.t3_ms[host] >= HOLD_MS) {   // R14: T3 held on the train page: the list (the input unit's frame shows it over the page)
        ls.t3_acted[host] = 1;
        if (st.train_open[host]) list_open(host);
        ag_hold_list[host] = ls.open[host];                                   // R36: a turn while T3 stays down closes it and sets the amount
    }
    if (ls.save_state == SAVE_SAVED && ls.save_host == host && now - ls.save_ms >= SAVED_MS) ls.save_state = SAVE_NONE;   // H5b: the confirmation ends, the list is back
    if (ls.open[host] && ls.pressed[host][KNOB_RED] && !ls.acted[host][KNOB_RED] && now - ls.press_ms[host][KNOB_RED] >= HOLD_MS) {
        ls.acted[host][KNOB_RED] = 1;
        delete_begin(host);
    }
    if (ls.flash_kind != FLASH_NONE && now - ls.flash_until_ms >= 0) {
        if (ls.flash_kind == FLASH_DELETED && ls.pending_delete_slot >= 0) preset_delete_now(ls.pending_delete_slot);
        ls.pending_delete_slot = -1;
        ls.flash_kind = FLASH_NONE;
    }
}

extern "C" int op1f_chain_list_open(int host) {
    return (host >= 0 && host < HOSTS) ? ls.open[host] : 0;
}

extern "C" int op1f_chain_screen_wanted(int host) {                          // H5b: the save screen over everything, the list over the train
    if (host < 0 || host >= HOSTS) return 0;
    if (ls.save_state != SAVE_NONE && ls.save_host == host) return OP1F_SAVE_SCREEN_ID;
    if (ls.open[host]) return OP1F_PRESETS_SCREEN_ID;
    return 0;
}

// The list's view (Build H's presets unit dresses the screens from it every frame).
extern "C" void op1f_presets_view(int host, Op1fPresetsView* out) {
    out->open = ls.open[host];
    out->count = presets.count;
    out->first = ls.first[host];
    out->cursor = ls.cursor[host];
    out->loaded = row_of_slot(ls.loaded_slot[host]);
    out->editing = ls.editing[host];
    out->caret = ls.caret[host];
    for (int r = 0; r < LIST_ROWS; ++r) {
        int i = ls.first[host] + r;
        int s = i < presets.count ? presets.order[i] : -1;
        const char* text = s >= 0 ? presets.name[s] : "";
        if (ls.flash_kind != FLASH_NONE && s >= 0 && ls.flash_slot == s) text = ls.flash_kind == FLASH_SAVED ? "saved" : (ls.flash_kind == FLASH_DELETED ? "deleted" : "list full");
        if (ls.flash_kind == FLASH_FULL && ls.flash_slot < 0 && r == 0) text = "list full";
        if (presets.count == 0 && r == 0 && ls.flash_kind == FLASH_NONE) text = "no presets";
        if (ls.editing[host] && r == 0) text = "";                             // the cells show the name
        name_copy(ls.row_text[r], text);
        out->row[r] = ls.row_text[r];
    }
    const int* v = presets.count ? presets.values[presets.order[ls.cursor[host] < presets.count ? ls.cursor[host] : 0]] : 0;
    for (int k = 0; k < WAGONS; ++k) {
        int type = v ? v[3 + WAGONS + k * (2 + PARAMS)] : NONE;
        int coupled = v ? v[3 + WAGONS + k * (2 + PARAMS) + 1] : 1;
        char* p = ls.wagon_text[k];
        const char* pack = (v && type >= RACK_TYPE && type < RACK_TYPE + TYPES) ? presets.rack[presets.order[ls.cursor[host] < presets.count ? ls.cursor[host] : 0]][k] : "";
        if (pack[0]) {                                                         // R5: a pack's effect by its name (thirteen characters at most, " off" behind: the row's room)
            for (int c = 0; c < NAME_CHARS + 1 && pack[c]; ++c) *p++ = pack[c];
            if (!coupled) p = put_text(p, " off");
        } else if (type >= 0 && type < TYPES) {
            p = put_text(p, fx_name(type));                                    // stock's own lowercase names
            if (!coupled) p = put_text(p, " off");
        } else {
            *p++ = '-';
        }
        *p = 0;
        out->wagon[k] = ls.wagon_text[k];
    }
    for (int c = 0; c < NAME_CHARS; ++c) {
        ls.cell_text[c][0] = ls.buffer[host][c] ? ls.buffer[host][c] : ' ';
        ls.cell_text[c][1] = 0;
        out->cell[c] = ls.cell_text[c];
    }
    out->save_state = ls.save_state;                                           // H5b
    out->save_host = ls.save_host;
    out->save_number = ls.save_slot + 1;
    int held = (int)st.ms - ls.save_ms;
    int spokes = ls.save_state == SAVE_SAVING ? (int)udiv((u32)(held < 0 ? 0 : held) * (u32)OP1F_SAVE_SPOKES, (u32)SAVE_HOLD_MS) : OP1F_SAVE_SPOKES;
    out->save_progress = spokes > OP1F_SAVE_SPOKES ? OP1F_SAVE_SPOKES : spokes;
}

// ---------------------------------------------------------------- the document

// The document's own effect: fx_type's name through stock's own lookup (the apply does the same).
static int doc_fx_type(void* doc) {
    if (!STOCK_JSON_HAS(doc, FX_TYPE_KEY)) return NONE;
    void* entry = STOCK_JSON_GET(doc, FX_TYPE_KEY);
    if (entry == 0) return NONE;
    u32 str[8];
    for (int i = 0; i < 8; ++i) str[i] = 0;
    STOCK_JSON_TO_STRING(str, entry);                              // a short name stays inside the object: nothing to free
    int type = STOCK_FX_TYPE_OF(str);
    return (type >= 0 && type < TYPES) ? type : NONE;
}

static void doc_fx_params(void* doc, u32* out) {
    for (int i = 0; i < PARAMS; ++i) out[i] = 0;
    if (!STOCK_JSON_HAS(doc, FX_PARAMS_KEY)) return;
    void* array = STOCK_JSON_GET(doc, FX_PARAMS_KEY);
    if (!is_array(array)) return;
    int n = STOCK_JSON_SIZE(array);
    for (int i = 0; i < PARAMS && i < n; ++i) out[i] = word_of(int_at(array, i));
}

static int doc_fx_active(void* doc) {
    if (!STOCK_JSON_HAS(doc, FX_ACTIVE_KEY)) return 0;
    void* entry = STOCK_JSON_GET(doc, FX_ACTIVE_KEY);
    return entry && STOCK_JSON_BOOL(entry) ? 1 : 0;
}

// The document's effect becomes the blue wagon; the others empty.
static void chain_defaults(int host, u32 slot, void* doc, int dt) {
    for (int k = 0; k < WAGONS; ++k) {
        rack_name[CI(host, slot)][k][0] = 0;                                // R5: no pack's effect
        kept_drop(host, slot, k);                                       // 19: nor its text
        Wagon* w = &wagons[CI(host, slot)][k];
        w->type = NONE;
        w->coupled = 1;
        for (int i = 0; i < PARAMS; ++i) w->params[i] = 0;
    }
    int knobs[WAGONS] = { 0, 1, 2, 3 };
    set_order(host, slot, knobs);
    mirror[CI(host, slot)] = 0;
    switch_owed[CI(host, slot)] = 0;                               // 17
    document_owed[CI(host, slot)] = 0;
    Wagon* first = &wagons[CI(host, slot)][0];
    first->type = dt;
    first->coupled = doc_fx_active(doc);
    if (dt >= 0) doc_fx_params(doc, first->params);
    doc_type[CI(host, slot)] = dt;
    ride_forget(host, slot);                                   // R14: one effect: no start due
}

// I9: a new instrument was loaded from a file onto the slot (Build I's patch unit
// saw stock's job put it on the record). Its file carried the slot's integers as this unit's own file holds them
// for a slot, and they are read as load_file reads them; or it carried none, an instrument as stock alone knows
// it, and the slot is forgotten: the reconcile that follows then makes the chain of a slot seen for the first time
// (chain_defaults: the document's effect on the blue wagon, the three others empty). Either way the LFOs' effect
// wagons and the LFO unit's three other LFOs are the instrument's, never the sound key's of before.
static int instrument_lines;

static void instrument_event(int host, u32 slot) {
    if (!&op1f_patch_pending) return;
    static int v[OP1F_PATCH_INTS];                                      // the GUI thread only
    int n = op1f_patch_pending(host, (int)slot, v);
    if (n < 0) return;
    lfo_fx_pick[CI(host, slot)] = 0;
    for (int i = 0; i < MIDI_DESTS; ++i) lfo_midi_pick[CI(host, slot)][i] = 0;
    int own = n >= CHAIN_INTS_V2 && v[0] == CHAIN_TAG_V2, lfos = 0;
    if (own) {
        char names[WAGONS][RACK_NAME];                                  // R5: the names' tail, behind every other block
        int at = names_at(v, n, host);
        if (at >= 0) names_from_tail(v + at + 1, names);
        static char texts[WAGONS][KEPT_ROOM];                           // 19: the kept texts' tail, behind the names' (the GUI thread only)
        int kat = at >= 0 ? kept_at(v, n, host) : -1;
        if (kat >= 0) kept_from_tail(v, n, kat, texts);
        ag_amount[CI(host, slot)] = (u8)gain_from_tail(v, n, at);          // R36: the member's amount, 0 when it has none (before the texts' room)
        chain_from_values(host, slot, v, at >= 0 ? names : 0, kat >= 0 ? texts : 0);
        if (n >= CHAIN_INTS_V2 + 2 && v[CHAIN_INTS_V2] == LFOFX_TAG) {
            int pick = v[CHAIN_INTS_V2 + 1];
            lfo_fx_pick[CI(host, slot)] = (u8)(pick >= 0 && pick <= WAGONS ? pick : 0);
            if (n >= CHAIN_INTS_V2 + 4 && v[CHAIN_INTS_V2 + 2] == LFOMIDI_TAG) {
                int packed = v[CHAIN_INTS_V2 + 3];
                for (int i = 0; i < MIDI_DESTS; ++i) {
                    int one = (packed >> (4 * i)) & 15;
                    lfo_midi_pick[CI(host, slot)][i] = (u8)(one <= WAGONS ? one : 0);
                }
                if (host == 0 && n >= LFO4_AT + 1 + LFO4_MIN && v[LFO4_AT] == LFO4_TAG) {
                    int more[LFO4_INTS];
                    int have = n - (LFO4_AT + 1);
                    for (int i = 0; i < LFO4_INTS; ++i) more[i] = i < have ? v[LFO4_AT + 1 + i] : -1;
                    if (&op1f_lfo4_store_load) op1f_lfo4_store_load((int)slot, more);
                    else lfo4_keep(slot, more);                         // J5f: the LFO unit is away: the instrument's four are carried for the slot
                    lfos = 1;
                }
            }
        }
        known[CI(host, slot)] = 1;
    } else {
        known[CI(host, slot)] = 0;                                          // the reconcile below: chain_defaults
        ag_amount[CI(host, slot)] = 0;                                      // R36: an instrument with none of this unit's integers: no autogain
    }
    if (host == 0 && !lfos && !&op1f_lfo4_store_load) lfo4_drop(slot);  // J5f: the LFO unit is away and the instrument brings no LFOs of ours: nothing is carried for the slot
    if (host == 0 && !lfos && &op1f_lfo4_store_load) {                  // the LFO page as stock alone has it: the sound's own LFO on the blue knob, the three others empty, the knobs' own order
        int plain[LFO4_INTS];
        for (int i = 0; i < LFO4_INTS; ++i) plain[i] = 0;
        plain[1] = 1;                                                   // the first wagon is not emptied (under the lamp the kind's sign alone counts)
        plain[LFO4_MIN] = -1;
        op1f_lfo4_store_load((int)slot, plain);
    }
    mark_dirty(host);
    if (instrument_lines < 60) {
        ++instrument_lines;
        STOCK_LOG(3, LOG_FILE, 31, "chain instrument: %s s%u: %s (%d integers); its LFOs: %s", host_word(host), slot,
                  own ? "the file's own train" : "none in the file, the instrument's one effect on the blue wagon", n,
                  host ? "stock's" : (lfos ? "the file's four" : "the instrument's one, on the blue knob"));
    }
}

// R6c: a load's tell whose document's effect the slot does not hold yet: the firmware's apply of that document is
// still to come (a sampler sound's sample is loaded between the list's put and its apply), and it writes the slot in
// its own order. The chain has taken the document into its model and writes nothing to the slot. Said, the first 24.
static u32 tell_waits, tell_lines;
static void tell_wait(int host, u32 slot, int dt, int applied) {
    ++tell_waits;
    if (tell_lines >= 24) return;
    ++tell_lines;
    STOCK_LOG(3, LOG_FILE, 46, "chain instrument: %s s%u: the document's %s is not the slot's effect yet (%s): the slot is left to the firmware's apply; %u in all",
              host_word(host), slot, fx_name(dt), fx_name(applied), tell_waits);
}

// The record's document against the chain. Run after stock applied a document to the slot (the hooks), when the
// module first sees a slot and when the slot's type word changes under the module. The type the chain was last
// reconciled with tells a stale document re-applied (the chain stands, its mirror written back) from a browser
// pick or a preset loaded (the mirror takes the document's effect). R6c: `told` at a load's tell
// (op1f_chain_instrument), where the slot is not written while the firmware's apply is to come (tell_wait).
static void master_reconcile(const char* why);
static void reconcile(int host, u32 slot, const char* why, int told = 0) {
    if (!file_loaded) load_file();
    if (host == MASTER_HOST) { master_reconcile(why); return; }          // 20
    instrument_event(host, slot);                                    // I9: a new instrument on this sound key brings its own chain, or none
    void* doc = (void*)(patch_record(host, slot) + 8);
    int dt = doc_fx_type(doc);
    int applied = slot_type(host, slot);
    const char* action;
    if (!known[CI(host, slot)]) {
        chain_defaults(host, slot, doc, dt);
        known[CI(host, slot)] = 1;
        action = "defaults";
    } else if (dt == doc_type[CI(host, slot)]) {                         // the document the chain knows: the chain stands
        action = "stands";
        ++st.restores;
    } else {                                                         // another effect in the document: the mirror takes it
        int m = mirror[CI(host, slot)];
        Wagon* mw = &wagons[CI(host, slot)][m];
        remember(host, slot, m, mw);
        rack_name[CI(host, slot)][m][0] = 0;                             // R5: the document brought an effect: a pack's wished on the first wagon is let go
        kept_drop(host, slot, m);                                    // 19: and its text
        slot_pack_words[CI(host, slot)] = 0;                         // R38: the slot holds the document's effect's words (mirror_held)
        left_wait[CI(host, slot)] = 0;                               // R38: a pick of another effect (sound_left_train)
        mw->type = dt;
        mw->coupled = doc_fx_active(doc);
        document_owed[CI(host, slot)] = (switch_owed[CI(host, slot)] || document_owed[CI(host, slot)]) && !mw->coupled ? (u8)(m + 1) : 0;   // 17: the empty wagon's "off" still stands in it, from pick to pick
        switch_owed[CI(host, slot)] = 0;                             // 17: the document's switch
        if (dt >= 0) doc_fx_params(doc, mw->params); else for (int i = 0; i < PARAMS; ++i) mw->params[i] = 0;
        dedupe(host, slot, m, dt);
        doc_type[CI(host, slot)] = dt;
        mark_dirty(host);
        action = "adopts";
        ++st.adopts;
    }
    initialised[CI(host, slot)] = 1;
    if (told && dt != applied) tell_wait(host, slot, dt, applied);  // R6c: the firmware's apply writes the slot from this document
    else mirror_push(host, slot);                                    // the slot holds the mirrored wagon
    if (st.current_slot[host] == (int)slot) st.current_slot[host] = -1;    // the live instances follow at the next frame
    ++st.reconciles;
    if (st.diag_lines < 40) {
        ++st.diag_lines;
        STOCK_LOG(3, LOG_FILE, 6, "chain reconcile: %s s%u (%s): doc %s, applied %s -> %s; mirror %d order %d%d%d%d: %s, %s, %s, %s",
                  host_word(host), slot, why, fx_name(dt), fx_name(applied), action,
                  mirror[CI(host, slot)], knob_at(host, slot, 0), knob_at(host, slot, 1), knob_at(host, slot, 2), knob_at(host, slot, 3),
                  fx_name(wagons[CI(host, slot)][0].type), fx_name(wagons[CI(host, slot)][1].type), fx_name(wagons[CI(host, slot)][2].type), fx_name(wagons[CI(host, slot)][3].type));
    }
}

// The vtable word 0x8401e90c (H1): a preset job's apply (load a preset by step); it changes the record and applies
// it through the record's own virtual below, so this wrapper only reconciles once more. Kept as H1 left it.
extern "C" void op1f_fx_patch_apply(void* descriptor) asm("op1f_fx_patch_apply");
extern "C" void op1f_fx_patch_apply(void* descriptor) {
    u32 slot = *(u32*)((u8*)descriptor + 4) & 7u;
    int host = *((u8*)descriptor + 8) ? 1 : 0;
    STOCK_PATCH_APPLY(descriptor);
    reconcile(host, slot, "job");
}

// The records' apply virtual (vtable + 0x10; the words 0x8401f894 and 0x8401f870, H1b): every application of a
// record's document to its slot passes here: the boot's applies of all sixteen records (1.8 s in, after the slots
// files are loaded and the documents rebuilt), the slot switch, the browser's pick, the preset jobs.
static void sound_left_train(int host, u32 slot);
static void record_applied(int host, void* record) {
    u32 slot = *(u32*)((u8*)record + 4) & 7u;
    ((ApplyFn)(host ? STOCK_APPLY_DRUM : STOCK_APPLY_SYNTH))(record);
    applied_at[CI(host, slot)] = st.frames + 1u;                     // R38: a pick of the unit's list passes here (left_frame)
    if (left_wait[CI(host, slot)] && !mirror_in_train(host, slot)) sound_left_train(host, slot);   // R38: the pick after the ride of "train" ended: the list's pick stands (the slot's words, the apply's)
    reconcile(host, slot, "apply");
}

extern "C" void op1f_fx_apply_synth(void* record) asm("op1f_fx_apply_synth");
extern "C" void op1f_fx_apply_synth(void* record) { record_applied(0, record); }

extern "C" void op1f_fx_apply_drum(void* record) asm("op1f_fx_apply_drum");
extern "C" void op1f_fx_apply_drum(void* record) { record_applied(1, record); }

// A slot the module has not seen: once its record holds a document, or after five seconds, the chain is reconciled
// with it.
// 20: the master's chain against the master's effect as the unit holds it (its type word, its eight words, its on
// byte): the master has no record or document, so the type the chain last put there or took from there stands for the
// document's. Run at the first frame, when the type word changes under the chain (the master's list, a pack, MIDI), and
// when the master's ride of "train" begins (the base puts back under it the effect the list opened on). Unknown (no
// chain in the file): the master's effect on the blue wagon, the three others empty. The same type: the chain stands,
// its first wagon taking the unit's words and switch (mirror_push). Another type: the first wagon takes it, the effect
// it carried remembered; but at the first look of a start, with the master on the train, the file's first wagon is put
// back onto the master: the unit writes the master's settings at its own moments (a mode key, a pick in its list), so
// a first wagon changed on the train just before the unit went off may be missing there, and the chain file, written
// half a second after any change of the train, has it.
static void master_reconcile(const char* why) {
    const int host = MASTER_HOST;
    u32 ci = CI(host, 0);
    int t = slot_type(host, 0);
    const char* action;
    if (!known[ci]) {
        for (int k = 0; k < WAGONS; ++k) {
            rack_name[ci][k][0] = 0;
            kept_drop(host, 0, k);                                           // 20: nor its text
            Wagon* w = &wagons[ci][k];
            w->type = NONE;
            w->coupled = 1;
            for (int i = 0; i < PARAMS; ++i) w->params[i] = 0;
        }
        int knobs[WAGONS] = { 0, 1, 2, 3 };
        set_order(host, 0, knobs);
        mirror[ci] = 0;
        Wagon* first = &wagons[ci][0];
        first->type = t;
        first->coupled = RD8(HOST[host].fx_active) ? 1 : 0;
        if (t >= 0) slot_read_params(host, 0, first->params);
        doc_type[ci] = t;
        known[ci] = 1;
        action = "defaults";
    } else if (t == doc_type[ci]) {
        action = "stands";
        ++st.restores;
    } else if (!initialised[ci] && place_rides(host, 0)) {
        action = "puts the file's first wagon back";
        ++st.restores;
    } else {
        int m = mirror[ci];
        Wagon* mw = &wagons[ci][m];
        remember(host, 0, m, mw);
        rack_name[ci][m][0] = 0;
        kept_drop(host, 0, m);                                               // 20: and its text
        mw->type = t;
        mw->coupled = RD8(HOST[host].fx_active) ? 1 : 0;
        if (t >= 0) slot_read_params(host, 0, mw->params); else for (int i = 0; i < PARAMS; ++i) mw->params[i] = 0;
        dedupe(host, 0, m, t);
        doc_type[ci] = t;
        mark_dirty(host);
        action = "adopts";
        ++st.adopts;
    }
    initialised[ci] = 1;
    mirror_push(host, 0);
    if (st.current_slot[host] == 0) st.current_slot[host] = -1;           // the live instances follow at the next frame
    ++st.reconciles;
    if (st.diag_lines < 40) {
        ++st.diag_lines;
        STOCK_LOG(3, LOG_FILE, 6, "chain reconcile: master (%s): the master's %s -> %s; mirror %d order %d%d%d%d: %s, %s, %s, %s; %s",
                  why, fx_name(t), action, mirror[ci], knob_at(host, 0, 0), knob_at(host, 0, 1), knob_at(host, 0, 2), knob_at(host, 0, 3),
                  wagon_word(host, 0, 0), wagon_word(host, 0, 1), wagon_word(host, 0, 2), wagon_word(host, 0, 3), place_rides(host, 0) ? "on the train" : "a plain effect");
    }
}

// R38: the master taken off "train" (a pick in its list) with a pack's effect on its first wagon: that wagon becomes the
// unit's effect it stands on, with its words, coupled as the master's switch now says (the list's pick switches it on),
// as fx train 24 reads such a file; its rack ends. A pick of another effect changes the type word after: reconcile.
static void master_left_train() {
    const int host = MASTER_HOST;
    u32 ci = CI(host, 0);
    int m = mirror[ci];
    if (!rack_name[ci][m][0]) return;
    Wagon* w = &wagons[ci][m];
    rack_name[ci][m][0] = 0;
    kept_drop(host, 0, m);
    mirror_live(host, 0);
    slot_pack_words[ci] = 0;                                                     // R38: the unit's effect's own words now
    if (w->type >= 0 && slot_type(host, 0) == w->type) w->coupled = RD8(HOST[host].fx_active) ? 1 : 0;
    mark_dirty(host);
    STOCK_LOG(3, LOG_FILE, 53, "chain master: off the train: its first wagon (knob %d) now the unit's %s, %s", m, fx_name(w->type), w->coupled ? "coupled" : "uncoupled");
}

// R38: a sound's place taken off "train" by a pick in the unit's list (of an effect of the unit's or another pack's)
// with a pack's effect on its first wagon: that wagon becomes what the unit now holds, as the master's does
// (master_left_train): the unit's effect it stands on, with the slot's words and switch where the slot has that type;
// its rack ends. So the list's pick stands: fx train 24's frame would take the name for a wish and ride that effect again. A
// pick of another effect changes the type after (reconcile). Only for a pick (left_frame): a ride of "train" ended
// otherwise keeps the wagon as it is (left_wait), and one begun again plays it as before.
static u8 ride_ended[INSTRUMENTS];                                                   // bit s: the sound's slot s left "train" at this frame (rides_frame)
enum { PICK_FRAMES = REST_FRAMES };                                                  // R38: an apply this close before a ride's end was its pick
static const Op1fRackEntry* rack_entry_of_id(u32 id) {
    for (u32 i = 0; id && i < rack_entry_count; ++i) {
        const Op1fRackEntry* e = rack_entry(i);
        if (e && e->id == id) return e;
    }
    return 0;
}
static void sound_left_train(int host, u32 slot) {
    u32 ci = CI(host, slot);
    int m = mirror[ci];
    left_wait[ci] = 0;
    if (!rack_name[ci][m][0]) return;
    // R38: the place that now rides that very effect (picked in the unit's list: the base's ride, asked here and not
    // from mirror_ride_id, which the last rack_frame left at 0 while the place rode "train") keeps its name and text
    const Op1fRackEntry* now = rack_entry_of_id(op1f_rack_at(&op1f_card_fx_train, place_of(host, slot)));
    if (now && name_same(rack_name_of(now), rack_name[ci][m])) return;
    Wagon* w = &wagons[ci][m];
    rack_name[ci][m][0] = 0;
    kept_drop(host, slot, m);
    if (st.current_slot[host] == (int)slot) mirror_live(host, slot);            // the audio thread meets the unit's object from now on
    if (w->type >= 0 && slot_type(host, slot) == w->type) {
        slot_read_params(host, slot, w->params);
        w->coupled = RD8(HOST[host].fx_active + slot) ? 1 : 0;
    }
    slot_pack_words[ci] = 0;                                                     // the unit's effect's own words now (mirror_held)
    mark_dirty(host);
    STOCK_LOG(3, LOG_FILE, 72, "chain train: %s s%u off the train: its first wagon (knob %d) now the unit's %s, %s", host_word(host), slot, m, fx_name(w->type), w->coupled ? "coupled" : "uncoupled");
}

// R38: once a frame, the sounds' places that left "train" with a pack's effect on the first wagon: an apply of the slot
// just before the ride's end (the unit's list applies its pick before our frame sees the ride end) is its pick; else
// the wagon waits as it is (left_wait) until a pick (record_applied: the unit's own effect, also one of the same type;
// op1f_rack_at not 0: another pack's effect) or a ride of "train" again, which plays it as before.
static void left_frame() {
    for (int h = 0; h < INSTRUMENTS; ++h) {
        u32 ended = ride_ended[h];
        ride_ended[h] = 0;
        for (u32 s = 0; s < (u32)SLOTS; ++s) {
            u32 ci = CI(h, s);
            if (!initialised[ci] || !known[ci]) continue;
            int named = rack_name[ci][mirror[ci]][0] != 0;
            if (((ended >> s) & 1u) && named && !mirror_in_train(h, s)) {
                if (applied_at[ci] && st.frames + 1u - applied_at[ci] <= (u32)PICK_FRAMES) sound_left_train(h, s);
                else left_wait[ci] = 1;
                continue;
            }
            if (!left_wait[ci]) continue;
            if (mirror_in_train(h, s) || !named) { left_wait[ci] = 0; continue; }
            if (op1f_rack_at(&op1f_card_fx_train, place_of(h, s)) != 0) sound_left_train(h, s);
        }
    }
}

static void init_slot(int host, u32 slot) {
    if (host == MASTER_HOST) { reconcile(host, 0, "init"); ++st.inits; return; }   // 20: the master's words are there from the start
    void* doc = (void*)(patch_record(host, slot) + 8);
    if (STOCK_JSON_HAS(doc, FX_TYPE_KEY) || st.frames > (u32)INIT_WAIT_FRAMES) {
        reconcile(host, slot, "init");
        ++st.inits;
    }
}

// I9: the slot's integers for an instrument's file, as save_file writes them for the slot (the chain's 48, the two
// pairs of the LFOs' effect wagons, then the tag 98 and the LFO unit's integers when the sound has more than stock's
// one LFO). 0 for a slot the module does not know and for one that is as stock alone has it: the lamp on the blue
// knob, the knobs' own order, nothing on the three other wagons, no LFO aimed at a wagon of its choice, no added LFO.
extern "C" int op1f_chain_slot_values(int host, int slot, int* out) {
    if ((host != 0 && host != 1) || slot < 0 || slot >= SLOTS || !known[CI(host, slot)]) return 0;
    int values[CHAIN_INTS_V2];
    chain_values(host, (u32)slot, values, 0);
    char names[WAGONS][RACK_NAME];
    int named = chain_names(host, (u32)slot, names, 0);                 // R5: a pack's wagon (its ride is the base's, kept with the sound)
    int tail[4] = { (int)LFOFX_TAG, (int)lfo_fx_pick[CI(host, slot)], (int)LFOMIDI_TAG, 0 };
    for (int i = 0; i < MIDI_DESTS; ++i) tail[3] |= (int)lfo_midi_pick[CI(host, slot)][i] << (4 * i);
    int more[LFO4_INTS];
    int have = host != 0 ? 0 : (&op1f_lfo4_store_save ? op1f_lfo4_store_save(slot, more) : lfo4_carried((u32)slot, more));   // J5f: what was read, while the LFO unit is away
    int plain = !have && tail[1] == 0 && tail[3] == 0 && mirror[CI(host, slot)] == 0;
    for (int p = 0; p < WAGONS; ++p) if (knob_at(host, (u32)slot, p) != p) plain = 0;
    for (int k = 1; k < WAGONS; ++k) if (wagons[CI(host, slot)][k].type >= 0) plain = 0;
    int amount = (int)ag_amount[CI(host, slot)];                        // R36: read once; a gain tail, behind a names' tail (four empty names when it has none)
    if (named || amount) plain = 0;
    if (plain) return 0;
    int n = 0;
    for (int i = 0; i < CHAIN_INTS_V2; ++i) out[n++] = values[i];
    for (int i = 0; i < 4; ++i) out[n++] = tail[i];
    if (have) {
        out[n++] = (int)LFO4_TAG;
        for (int i = 0; i < LFO4_INTS; ++i) out[n++] = more[i];
    }
    if (named || amount) {                                              // R5: the tag 99 and the names, behind every other block
        names_tail(names, out + n);
        n += RACK_INTS;
        int kn = kept_tail(host, (u32)slot, out + n);                   // 19: the tag 100 and the kept texts (the room keeps n within OP1F_PATCH_INTS)
        n += kn;
        n += ag_tail_fit(host, (u32)slot, amount, kn, out + n);         // R36: the tag 102 and the amount, when the room holds it behind the texts
    }
    return n;
}

// I9: the slot's record against its chain once more, asked by Build I's patch unit for an instrument stock did not apply.
extern "C" void op1f_chain_instrument(int host, int slot) {
    if ((host != 0 && host != 1) || slot < 0 || slot >= SLOTS) return;
    reconcile(host, (u32)slot, "instrument", 1);                     // R6c: a load's tell: the slot is the firmware's apply's to write
}

// ---------------------------------------------------------------- the frame

// The page's view of the chain (H2): Build H's train page unit dresses the train screen from it every frame.
extern "C" void op1f_chain_view(int host, Op1fChainView* out) {
    u32 slot = gui_slot(host);
    out->open = st.train_open[host];
    out->known = initialised[CI(host, slot)];
    out->slot = (int)slot;
    for (int p = 0; p < WAGONS; ++p) out->order[p] = knob_at(host, slot, p);
    for (int k = 0; k < WAGONS; ++k) {
        const Wagon* w = &wagons[CI(host, slot)][k];
        out->type[k] = w->type;
        out->coupled[k] = w->coupled;
    }
    out->mirror = mirror[CI(host, slot)];
    int stand = browse_knob[host];                                              // 20: a turn's stand shows as the refusal, as long as it lasts
    if (stand >= 0 && browse_slot[host] != slot) stand = -1;
    out->full = (int)st.frames < st.flash_until[host] || stand >= 0;
    out->refused_knob = stand >= 0 ? stand : out->full ? st.refused_knob[host] : -1;
    out->refused_type = stand >= 0 ? browse_type[host] : out->full ? st.refused_type[host] : -1;
    u32 cost = chain_cost(host, slot, -1, NONE, -1);
    out->cost_percent = unit_room() ? (int)percent_down(per_mille(cost)) : (int)udiv(cost * 100u, ceiling_of(host));   // 33: a share of the whole block under a base that measures the unit's room
    out->turn_knob = st.turn_frame[host] ? st.turn_knob[host] : -1;
    out->turn_age = st.turn_frame[host] ? (int)st.frames - st.turn_frame[host] : 0x7fffffff;
    out->turn_move = st.turn_move[host];
    out->bypassed = bypass_mask[CI(host, slot)] != 0;
    out->peak = bus_peak[host];                                                // the audio thread's maximum since the last frame
    bus_peak[host] = 0;
}

// 20: what the page shows of a turn's stand (browse_knob, above): the knob, or -1; the effect's name; the words that say
// why, in percent of the ceiling (what it needs rounded up, what the rest of the train leaves it rounded down, so the
// first is always the larger). From the frame function. 33: under a base that measures the unit's room, in percent of
// the whole block, the second what the unit has free and the wagon's own figure (room_left).
struct Op1fTrainStand { int knob; const char* name; char why[32]; };
extern "C" void op1f_train_stand(int host, Op1fTrainStand* out) asm("op1f_train_stand");
extern "C" void op1f_train_stand(int host, Op1fTrainStand* out) {
    out->knob = -1;
    out->name = 0;
    out->why[0] = 0;
    if (host < 0 || host >= HOSTS) return;
    int knob = browse_knob[host];
    if (knob < 0 || knob >= WAGONS || browse_slot[host] != gui_slot(host)) return;
    u32 ceiling = ceiling_of(host);
    char* p = put_text(out->why, "needs ");
    if (unit_room()) p = put_u32(p, percent_up(browse_net[host]));   // 33: shares of the whole block: the net need, the unit's free (PERFS's FREE)
    else p = put_u32(p, udiv(browse_need[host] * 100u + ceiling - 1u, ceiling));
    p = put_text(p, "%, ");
    if (unit_room()) p = put_u32(p, percent_down(browse_free[host]));
    else p = put_u32(p, udiv(browse_left[host] * 100u, ceiling));
    p = put_text(p, "% free");
    *p = 0;
    out->name = order_name(browse_item[host]);
    out->knob = knob;
}

extern "C" int op1f_chain_train_open(int host) {
    return (host >= 0 && host < HOSTS) ? st.train_open[host] : 0;
}

// R5: what the train's page is told of the packs' effects on the slot on the screen (fx train 14's train unit, which
// holds the same structure), beside op1f_chain_view: per knob the name of the pack's effect its wagon carries (the
// first wagon's ride included), or 0 for one of the unit's own; whether that effect's pack is away (the wagon is
// silent); the pack's effect a refused pick named, or 0. From the frame function (the display thread).
// 26: and the picture that effect offers for its wagon (module/op1f_wagon_art.h: its ask's table 184 bytes or more, the
// picture's address at +180), held to the header's limits; 0 for none, for a pack away or a picture out of the limits:
// the wagon is then drawn as the effect it stands on, as before. Read from the entry the name was found by: no search more.
struct Op1fChainRacks { const char* name[4]; int away[4]; const char* refused; const Op1fWagonArt* art[4]; };
static const Op1fWagonArt* rack_art(const Op1fRackEntry* e) {
    if (e == 0 || e->effect->head.bytes < (u32)OP1F_EFFECT_WAGON_BYTES) return 0;
    const Op1fWagonArt* a = *(const Op1fWagonArt* const*)((const char*)e->effect + OP1F_WAGON_ART_AT);
    if (a == 0 || a->bytes < (u32)OP1F_WAGON_ART_BYTES || a->width == 0 || a->width > OP1F_WAGON_ART_WIDE || a->height == 0 ||
        a->height > OP1F_WAGON_ART_TALL || a->count < 2 || a->count > 256 || a->colours == 0 || a->pixels == 0 ||
        a->x < -8 || a->x > 72 || a->y < 80 || a->y > 144) return 0;
    return a;
}
extern "C" void op1f_chain_racks(int host, Op1fChainRacks* out) asm("op1f_chain_racks");
extern "C" void op1f_chain_racks(int host, Op1fChainRacks* out) {
    for (int k = 0; k < WAGONS; ++k) { out->name[k] = 0; out->away[k] = 0; out->art[k] = 0; }
    out->refused = 0;
    if (host < 0 || host >= HOSTS) return;
    u32 slot = gui_slot(host);
    for (int k = 0; k < WAGONS; ++k) {
        if (wagons[CI(host, slot)][k].type < 0) continue;
        const char* name = cargo_name(host, slot, k);
        const Op1fRackEntry* e = rack_find(name);
        out->name[k] = name;
        out->away[k] = name && !e;
        if (name && !out->away[k] && rk.no_room[host][k]) out->away[k] = 1;   // 20: refused by the base: silent, as a pack away is
        if (!out->away[k]) out->art[k] = rack_art(e);                          // 26
    }
    if ((int)st.frames < st.flash_until[host] && rk.refused_name[host][0]) out->refused = rk.refused_name[host];
}

// R5: the name of value `index` (0 to 3) of the pack's effect a wagon of the slot on the screen carries, for the LFO
// page's name over the knob: "" past the effect's values; 0 for a wagon of the unit's own, the first wagon (the base
// names a ride's values), or a pack away. The display thread.
extern "C" const char* op1f_chain_rack_value(int host, int knob, int index) asm("op1f_chain_rack_value");
extern "C" const char* op1f_chain_rack_value(int host, int knob, int index) {
    if ((host != 0 && host != 1) || knob < 0 || knob >= WAGONS || index < 0) return 0;
    u32 slot = gui_slot(host);
    if (knob == mirror[CI(host, slot)] || wagons[CI(host, slot)][knob].type < 0) return 0;
    const Op1fRackEntry* e = rack_find(rack_name[CI(host, slot)][knob]);
    if (e == 0) return 0;
    u32 i = (u32)index & 3u;
    return i < e->effect->count ? e->effect->params[i].name : "";
}

// R5: once a frame for each instrument's slot on the screen: the first wagon's ride as the base has it (op1f_rack_at,
// kept for the key thread), and each other wagon's pack's effect made ready at its place (op1f_rack_ready, a few
// comparisons when nothing changed): its id for the audio thread, or silence while its pack is away, while its memory
// is made ready, or where the base refuses it; each said once, at its change.
// 19: before the ready, the place each wagon's pack's effect plays for told to the base (op1f_rack_place) whenever the
// wagon at that `which` changes (its place, or the effect it carries: a start, another sound on the screen, a train or
// a wagon loaded), and OP1F_PLACE_NONE once that `which` carries none (the first wagon, an empty one, the unit's own);
// part 2: with the wagon's kept text, a change of which is a change of the wagon too (told again). A refusal (the
// base's places full, a name it does not take, not now) counts as not told (hp.refused): the same is told again
// PLACE_RETRY_FRAMES frames on until the base takes it, at once when it changes. Said on the log at the first calls,
// at a refusal (once while the answer stays the same) and when one refused is taken.
// 20: what was told is kept by `which` (rack_which: the synth and the drum share 0 to 3, the master has 4 to 7), so that
// a switch between a synth and a drum sound is a change of the wagon at each of 0 to 3: the newly playing chain's place,
// effect and kept text are told before its ready (rack_frame tells only the playing instrument's and the master's).
static void place_told(int host, int k, u32 place, const char* name, const char* text) {
    u32 which = rack_which(host, k);
    u32 told = place == (u32)OP1F_PLACE_NONE ? 0u : place + 1u;
    if (!told) text = "";
    int same = hp.told[which] == told && (told == 0 || (name_same(hp.told_name[which], name) && text_equal(told_kept[which], text)));
    int was = hp.refused[which];
    if (same && (!was || st.frames - hp.refused_at[which] < (u32)PLACE_RETRY_FRAMES)) return;
    int answer = op1f_rack_place(&op1f_card_fx_train, which, place, text[0] ? text : 0);
    hp.told[which] = told;                                              // what was asked; told only while hp.refused is 0
    name_put(hp.told_name[which], told ? name : "");
    text_put(told_kept[which], text);
    hp.refused[which] = answer;
    hp.refused_at[which] = st.frames;
    ++hp.place_calls;
    if (answer != 0) ++hp.place_refusals;
    int say = answer != 0 ? (!same || answer != was) : (hp.place_lines < 8u || was != 0);
    if (hp.place_lines < (u32)RACK_LINES && say) {
        ++hp.place_lines;
        STOCK_LOG(3, LOG_FILE, 61, "chain hosted: %s knob %d (which %u) plays '%s' for place %d (0-7 synth, 8-15 drum, 16 master, -1 none), its kept text %d bytes, answer %d", host_word(host),
                  k, which, told ? name : "", told ? (int)place : -1, text_len(text), answer);
    }
}

// 19: the wagon's kept text as the base has it now (op1f_rack_kept, once a frame for each `which` told a place): a
// changed text is kept on the wagon of the place it plays for, while the wagon still carries the effect the instance
// was made ready for, and the file is written; "{}" (no member left) is none. OP1F_NOT_HERE (an effect that does not
// declare wagons, or no instance yet) and 0 (unchanged) are nothing. A text that would pass the room is not kept: said
// once (the base answers a text once, at its change), and the wagon keeps the text it had. 20: `name` the effect the
// instance was made ready for (the Live's, or for kept_left the one told).
static char kept_in[KEPT_ROOM];
static void kept_frame(int host, u32 slot, int k, const char* name) {
    u32 which = rack_which(host, k);                                    // 20
    int got = op1f_rack_kept(&op1f_card_fx_train, which, kept_in, (u32)sizeof kept_in);
    if (got == 0 || got == OP1F_NOT_HERE) return;
    ++kp.answers;
    if (got > 0 && got <= KEPT_BYTES) kept_in[got] = 0;
    if (got < 0 || got > KEPT_BYTES || text_len(kept_in) != got || !kept_fine(kept_in, got)) {
        ++kp.odd;
        if (kp.odd_lines < (u32)KEPT_LINES) {
            ++kp.odd_lines;
            STOCK_LOG(2, LOG_FILE, 62, "chain kept: %s s%u knob %d '%s': the base's kept text is not one this train keeps (answer %d): not kept", host_word(host), slot, k, name, got);
        }
        return;
    }
    if (wagons[CI(host, slot)][k].type < 0 || !name_same(rack_name[CI(host, slot)][k], name)) return;   // the wagon carries another effect now: its text went with the pick
    const char* text = (got == 2) ? "" : kept_in;                       // "{}": none
    text_put(told_kept[which], text);                                   // the base holds it: not handed back
    if (text_equal(kept_of(host, slot, k), text)) return;
    int used = 1 + WAGONS;
    for (int j = 0; j < WAGONS; ++j) used += kept_words(j == k ? text : kept_of(host, slot, j));
    if (used > kept_room(host, slot)) {
        ++kp.refused;
        if (kp.refused_lines < (u32)KEPT_LINES) {
            ++kp.refused_lines;
            STOCK_LOG(2, LOG_FILE, 63, "chain kept: %s s%u knob %d '%s': its kept text of %d bytes would pass the room of the sound's own integers (%d of %d for the texts): not kept, the wagon keeps its %d bytes",
                      host_word(host), slot, k, name, got, used, kept_room(host, slot), text_len(kept_of(host, slot, k)));
        }
        return;
    }
    text_put(kept_text[CI(host, slot)][k], text);
    name_put(kept_name[CI(host, slot)][k], text[0] ? name : "");     // the name as checked (the frame's own): a pick on the key thread since leaves it another effect's
    ++kp.stored;
    if (kp.stored_lines < (u32)KEPT_LINES) {
        ++kp.stored_lines;
        STOCK_LOG(3, LOG_FILE, 64, "chain kept: %s s%u knob %d '%s': its kept text of %d bytes kept with the wagon", host_word(host), slot, k, name, text_len(text));
    }
    mark_dirty(host);
}

// 19: the texts of a train or a sound loaded that passed the room (chain_from_values, on any thread), said here.
static void kept_lines() {
    u32 now = kp.load_refused;
    if (now == kp.load_said) return;
    kp.load_said = now;
    if (kp.load_lines >= (u32)KEPT_LINES) return;
    ++kp.load_lines;
    STOCK_LOG(2, LOG_FILE, 65, "chain kept: %u kept text(s) of a train or a sound loaded would pass the room of the sound's own integers: not kept", now);
}

// 20: a switch of the sound that plays (the other instrument's, or another of the same): the `which` was last told the
// place of another chain, and a text its effect wrote since that chain's last frame is one the base would drop when told
// this chain's place and text (a text not the same). Read first and kept on the wagon of the place told, for the effect
// it was told for (kept_frame); none while the base refused it. The master's `which` never changes place.
static void kept_left(int host, u32 slot, int k) {
    u32 which = rack_which(host, k);
    u32 told = hp.told[which];
    if (told == 0 || told == place_of(host, slot) + 1u || told > (u32)PLACES || hp.refused[which]) return;
    kept_frame((int)((told - 1u) / (u32)SLOTS), (told - 1u) % (u32)SLOTS, k, hp.told_name[which]);
}

// 34: the place of wagon `k` given another go: the wagon was coupled again since the base switched its effect off.
static void back_again(int host, u32 slot, int k) {
    back_off[host][k] = BACK_NONE;
    u32 which = rack_which(host, k);
    int answer = op1f_rack_again(&op1f_card_fx_train, which);
    if (back_lines >= (u32)BACK_LINES) return;
    ++back_lines;
    STOCK_LOG(3, LOG_FILE, 82, "chain back: %s s%u knob %d coupled again: '%s' given another go at the train's place %u (answer %d)",
              host_word(host), slot, k, live[host][k].rack_name, which, answer);
}

// 34: before the base is asked for the effect `id` at the place of wagon `k` of the slot on the screen (rack_frame, a
// base with the mark, its pack here): what was remembered of another effect forgotten; a sound's first wagon whose on
// byte the unit's own key switched on again taken as coupled, as the frame's follow takes it for a wagon of the unit's;
// a wagon found off and coupled since (a hold, a load, that key) has its place given another go first, so that it is
// asked and runs again, where the place's record is its own (the last ask was answered 0 or OP1F_NOT_HERE for this
// effect: back_seen); else back_after gives it behind this frame's answer.
static void back_before(int host, u32 slot, int k, u32 id) {
    Wagon* w = &wagons[CI(host, slot)][k];
    if (back_off[host][k] && back_id[host][k] != id) back_off[host][k] = BACK_NONE;
    if (!back_off[host][k]) return;
    if (!w->coupled && k == mirror[CI(host, slot)] && host < INSTRUMENTS && RD8(HOST[host].fx_active + slot)) {   // the unit's key, its coupling
        w->coupled = 1;
        mark_dirty(host);
    }
    if (!w->coupled || back_seen[host][k] != id) return;
    if (op1f_rack_off(&op1f_card_fx_train, rack_which(host, k)) != 1) { back_off[host][k] = BACK_NONE; return; }   // switched on again meanwhile: nothing owed
    back_again(host, slot, k);
}

// 34: after an ask answered 0 or OP1F_NOT_HERE for the effect `id` (`off`: op1f_rack_off answered 1 then). Off: a
// coupled wagon uncoupled as a hold does it (a sound's first wagon: its on byte and its document off; couple), and
// remembered as the base's with the frame (back_hold); one coupled since whose go back_before could not give, given it
// now (the effect is silent this frame: the ask answered OP1F_NOT_HERE or the base runs nothing off); an uncoupled one
// only remembered. On: a wagon the base had uncoupled, still uncoupled and its pick landed (PERFS brought its effect
// back), coupled again as a hold does it; either way nothing remembered any more.
static void back_after(int host, u32 slot, int k, u32 id, int off) {
    Wagon* w = &wagons[CI(host, slot)][k];
    int act = 0;
    if (off) {
        if (w->coupled && back_off[host][k] && back_id[host][k] == id) { back_again(host, slot, k); return; }
        if (w->coupled) {
            couple(host, slot, k, 0);
            mark_dirty(host);
            back_off[host][k] = BACK_BASE;
            back_frame[host][k] = st.frames;
            act = 1;
        } else if (!back_off[host][k]) back_off[host][k] = BACK_SEEN;
        back_id[host][k] = id;
    } else {
        if (back_off[host][k] == BACK_BASE && !w->coupled && name_same(rack_name[CI(host, slot)][k], live[host][k].rack_name)) {
            couple(host, slot, k, 1);
            mark_dirty(host);
            act = 2;
        }
        back_off[host][k] = BACK_NONE;
    }
    if (!act || back_lines >= (u32)BACK_LINES) return;
    ++back_lines;
    if (act == 1) STOCK_LOG(2, LOG_FILE, 83, "chain back: %s s%u knob %d '%s' switched off by the base at the train's place %u: the wagon uncoupled, a hold couples it again",
                            host_word(host), slot, k, live[host][k].rack_name, rack_which(host, k));
    else STOCK_LOG(2, LOG_FILE, 84, "chain back: %s s%u knob %d '%s' switched on again by the base at the train's place %u: the wagon coupled again",
                   host_word(host), slot, k, live[host][k].rack_name, rack_which(host, k));
}

// 34: a hold landing in the frame the base uncoupled its wagon (the hold loop runs after rack_frame and
// would read an uncoupled wagon, so a coupling) was meant to uncouple it: it stands as the owner's uncoupling, nothing
// coupled, and the switch-off is no longer the base's own to bring back (BACK_SEEN: a coupling still gives the go).
static int back_hold(int host, int k) {
    if (back_off[host][k] != BACK_BASE || back_frame[host][k] != st.frames) return 0;
    back_off[host][k] = BACK_SEEN;
    return 1;
}

// 20 [A]: the master's place too; and the synth's and the drum's wagons share their places (rack_which): those of the
// instrument that does not play are kept silent, and made ready when it plays. 20: and told their place (place_told)
// only while it plays: the other instrument tells the base nothing at the `which` it shares.
static void rack_frame(int host, u32 slot) {
    u32 id = op1f_rack_at(&op1f_card_fx_train, place_of(host, slot));
    mirror_ride_id[host] = place_rides(host, slot) ? 0u : id;              // R14: the base answers the train's own layer while the place rides it: no pack's effect
    mirror_ride_slot[host] = slot;
    int playing = host == MASTER_HOST || (int)RD32(MODE_AUDIO) == host;    // 20
    for (int k = 0; k < WAGONS; ++k) {
        Live* l = &live[host][k];
        u32 which = rack_which(host, k);                                    // 20
        rk.no_room[host][k] = 0;                                            // 20
        if (playing) kept_left(host, slot, k);                              // 20: before this chain's place is told at the `which`
        if ((k == mirror[CI(host, slot)] && !mirror_in_train(host, slot)) || !l->rack_name[0]) {   // R38: the first wagon's Live in the train is a rack's as another wagon's (mirror_live)
            back_off[host][k] = BACK_NONE;                                  // 34: no effect of this wagon's asked at its place
            back_seen[host][k] = 0;
            if (playing) place_told(host, k, (u32)OP1F_PLACE_NONE, "", ""); // 20: the playing instrument's alone
            continue;
        }
        const Op1fRackEntry* e = rack_find(l->rack_name);
        u32 want = RACK_SILENT;
        int how = 1;                                                        // 1 its pack away, 0 ready, else the base's answer
        int back = e && playing && rack_back();                             // 34: the base says what it switched off (a sound's first wagon too, here only while the train's; not a pack away)
        if (!back) { back_off[host][k] = BACK_NONE; back_seen[host][k] = 0; }
        if (e && !playing) {                                                // 20: the other instrument's place
            if (l->rack != want) l->rack = want;
            continue;
        }
        if (playing) {
            // 19: the wagon's kept text, for the effect the Live is made for; while a pick waits for the knob's rest (the
            // wagon carries another effect, the Live still runs the one of before) the text the base holds, so the instance
            // that still plays is told no change (the base drops its text at the ready of the next effect); 20: that text
            // only where the base holds it for this place (after a switch of instrument it is the other's: none)
            u32 place = place_of(host, slot);
            const char* text = name_same(rack_name[CI(host, slot)][k], l->rack_name) ? kept_of(host, slot, k) : hp.told[which] == place + 1u ? told_kept[which] : "";
            place_told(host, k, e ? place : (u32)OP1F_PLACE_NONE, l->rack_name, text);   // 19: before the ready (none while its pack is away)
        }
        if (e) {
            if (back) back_before(host, slot, k, e->id);                    // 34: coupled since the base switched it off: its go before the ask
            how = op1f_rack_ready(&op1f_card_fx_train, which, e->id);
            if (how == 0) want = e->id;
            l->tails = (e->effect->head.flags & (u32)OP1F_EFFECT_TAILS) ? 1u : 0u;
            if (hp.told[which] && !hp.refused[which]) kept_frame(host, slot, k, l->rack_name);   // 19: what the effect's pack wrote for the wagon (none while the base refuses its place)
        }
        // 34: op1f_rack_off answers for the record the place holds now, which op1f_rack_ready moves to this
        // wagon's effect only when it answers 0 or OP1F_NOT_HERE (the synth's and the drum's wagons share the place)
        int asked = back && (how == 0 || how == OP1F_NOT_HERE);
        int off = asked && op1f_rack_off(&op1f_card_fx_train, which) == 1;  // 34: switched off by the base at this place
        if (back) back_seen[host][k] = asked ? e->id : 0u;
        if (asked) back_after(host, slot, k, e->id, off);
        // 20: the base will not make it ready (its blocks of working memory for the session used up, or its runs inside
        // packs; or another answer): the wagon plays nothing until a restart, and the page draws it so (op1f_chain_racks);
        // 34: but one the base switched off and says so is a wagon uncoupled, drawn as one (back_after)
        if (e && how != 0 && how != OP1F_NOT_NOW && !off) rk.no_room[host][k] = (how == OP1F_FAILED || how == OP1F_TOO_LARGE) ? 1 : 2;
        if (l->rack != want) l->rack = want;
        if (how == OP1F_NOT_NOW) continue;                                  // its memory is being made ready: said by the base
        if (off) {                                                          // 34: said by back_after; the next answer said again
            rk.said_how[host][k] = how;
            name_put(rk.said[host][k], l->rack_name);
            continue;
        }
        if (rk.said_how[host][k] == how && name_same(rk.said[host][k], l->rack_name)) continue;
        rk.said_how[host][k] = how;
        name_put(rk.said[host][k], l->rack_name);
        if (rk.silent_lines >= (u32)RACK_LINES) continue;
        ++rk.silent_lines;
        if (how == 0) STOCK_LOG(3, LOG_FILE, 43, "chain rack: %s s%u knob %d plays '%s' at the train's place %u, entry %u", host_word(host), slot, k, l->rack_name, rack_which(host, k), want);
        else if (how == 1) STOCK_LOG(2, LOG_FILE, 44, "chain rack: %s s%u knob %d: the pack of '%s' is not here: the wagon is silent, kept as it is", host_word(host), slot, k, l->rack_name);
        else STOCK_LOG(2, LOG_FILE, 45, "chain rack: %s s%u knob %d: the base did not make '%s' ready (answer %d%s): the wagon is silent, and drawn so", host_word(host), slot, k, l->rack_name, how,
                       how == OP1F_FAILED || how == OP1F_TOO_LARGE ? ", no room: a restart frees the base's blocks" : "");
    }
    kept_lines();                                                           // 19: from the frame only
}

// The slot's wagons' instances made anew, at a change of slot (a push that waits dropped) and, R14, when a ride of
// "train" begins at the slot on the screen (its extra wagons were kept as they were while it did not ride: no old tail
// plays, a pack's effect is told fresh). No block runs them meanwhile (chain_ready).
static void make_live(int host, u32 slot, int drop_push) {
    chain_ready[host] = 0;
    for (int k = 0; k < WAGONS; ++k) { held_off[host][k] = 0; held_down[host][k] = 0; back_off[host][k] = BACK_NONE; back_seen[host][k] = 0; }   // 32: built anew: no guard's hold; 34: nor the base's switch-off remembered
    for (int k = 0; k < WAGONS; ++k) {
        Wagon* w = &wagons[CI(host, slot)][k];
        if (k == mirror[CI(host, slot)] && mirror_carries(host, slot)) {      // R38: a pack's effect in the train: its rack at once (no block runs meanwhile), not a Live left empty until the knob's rest
            build_rack(host, k, w->type, rack_name[CI(host, slot)][k]);
            st.pending_type[host][k] = NONE;
            continue;
        }
        if (k == mirror[CI(host, slot)]) { live[host][k].obj = 0; live[host][k].rack = 0; live[host][k].rack_name[0] = 0; live[host][k].type = NONE; st.pending_type[host][k] = NONE; continue; }
        build_wagon(host, k, w, rack_name[CI(host, slot)][k]);                   // R5: a pack's effect, or the wagon's own object
        for (int i = 0; i < PARAMS; ++i) live[host][k].ctx[i] = w->params[i];
        st.pending_type[host][k] = w->type;
    }
    if (drop_push) st.push_pending[host] = 0;
    chain_ready[host] = 1;
}

// 20: a turn's stand on an effect over the ceiling, said once in the log: what it needs, and what each other wagon
// counts against the ceiling (the first wagon no less than what runs there), so that a unit's log shows the sum.
// 32: in fewer words, the wagons' counts by knob, no names (the line within the logger's limit).
static void stand_log(int host, u32 slot) {
    static u32 said, lines;
    int knob = browse_knob[host];
    if (knob < 0 || browse_stands == said) return;
    said = browse_stands;
    if (lines >= 32u) return;
    ++lines;
    u32 c[WAGONS];
    for (int k = 0; k < WAGONS; ++k) c[k] = k == knob ? 0u : wagon_cost(host, slot, k, 1);
    STOCK_LOG(3, LOG_FILE, 48, "chain stand: %s s%u knob %d on '%s', %s %u: knobs 0-3 count %u %u %u %u (first %d), leave %u of %u",
              host_word(host), slot, knob, order_name(browse_item[host]), browse_declared[host] ? "declared" : "measured", browse_need[host], c[0], c[1], c[2], c[3],   // 32
              mirror[CI(host, slot)], browse_left[host], unit_room() ? 1000u : ceiling_of(host));   // 33: per mille of a block under a base that measures the unit's room
}

static void frame_host(int host) {
    u32 slot = gui_slot(host);
    u32 began = host < INSTRUMENTS ? ride_began[host] : 0u;                 // R14: the slots whose ride of "train" began at this frame (rides_frame); 19: the master's is master_ride_began's
    if (host < INSTRUMENTS) ride_began[host] = 0;
    if (!initialised[CI(host, slot)]) init_slot(host, slot);
    if (!initialised[CI(host, slot)]) return;                                   // the record not loaded yet: stock's producer runs as stock's (chain_ready stays 0)
    if (browse_knob[host] >= 0 && (!st.train_open[host] || browse_slot[host] != slot || ls.open[host])) browse_end(host);   // 20: the stand's page is gone
    stand_log(host, slot);
    // a new current slot: its chain goes live
    if (st.current_slot[host] != (int)slot) {
        if (st.current_slot[host] >= 0) switch_leave(host, (u32)st.current_slot[host]);   // 17
        st.current_slot[host] = (int)slot;
        make_live(host, slot, 1);
    } else if ((began >> slot) & 1u) {
        make_live(host, slot, 0);                                           // R14: a ride begun at the slot on the screen: its extra wagons start clean
    }
    int m = mirror[CI(host, slot)];
    Wagon* mw = &wagons[CI(host, slot)][m];
    // the mirror's own pick, after the knob's rest
    if (st.push_pending[host] && (int)st.frames - st.pending_since[host][m] >= REST_FRAMES) {
        st.push_pending[host] = 0;
        mirror_push(host, slot);
    }
    if (!st.push_pending[host]) {                                           // R5: the first wagon's wish given or held; what the unit's pick set put back
        wish_frame(host, slot);
        restore_frame(host, slot);
        mirror_live(host, slot);                                            // R38: its pack's effect in the train a rack's Live (or none): a ride begun or ended, a slot made live

        m = mirror[CI(host, slot)];
        mw = &wagons[CI(host, slot)][m];
    }
    // the mirrored wagon follows stock's slot (the knobs on the effect page, a toggle); another effect in the slot
    // word means a document applied behind the module's back: reconcile
    if (!st.push_pending[host]) {
        int stock_type = slot_type(host, slot);
        if (stock_type != stock_type_seen[CI(host, slot)]) {
            stock_type_seen[CI(host, slot)] = stock_type;
            if (stock_type != mw->type) {
                ++st.mirror_syncs;
                reconcile(host, slot, "type word");
            }
        }
        m = mirror[CI(host, slot)];
        mw = &wagons[CI(host, slot)][m];
        if (mw->type >= 0 && slot_type(host, slot) == mw->type) {
            u32 current[PARAMS];
            slot_read_params(host, slot, current);
            int changed = 0;
            for (int i = 0; i < PARAMS; ++i) if (current[i] != mw->params[i]) changed = 1;
            if (changed) {                                                              // H6c: counted; one soon after a document write is something rewriting the block under the module
                ++st.param_follows;
                int early = st.doc_writes && st.ms - st.doc_ms < 2000u;
                if (early) ++st.early_follows;
                if (early && st.param_lines < 24) {
                    ++st.param_lines;
                    STOCK_LOG(3, LOG_FILE, 23, "chain params: %s s%u knob %d %s: the slot's block changed %u ms after a document write: %d %d %d %d -> %d %d %d %d",
                              host_word(host), slot, m, fx_name(mw->type), st.ms - st.doc_ms,
                              int_of(mw->params[0]), int_of(mw->params[1]), int_of(mw->params[2]), int_of(mw->params[3]),
                              int_of(current[0]), int_of(current[1]), int_of(current[2]), int_of(current[3]));
                }
                for (int i = 0; i < PARAMS; ++i) mw->params[i] = current[i];
                mark_dirty(host);
            }
            int active = RD8(HOST[host].fx_active + slot) ? 1 : 0;
            if (active != mw->coupled && !rack_name[CI(host, slot)][m][0]) {            // H3b: logged, the one path besides the hold and the bypass that moves a wagon (R5: not a wish held off: its coupling is kept)
                ++st.follows;
                STOCK_LOG(3, LOG_FILE, 9, "chain follow: %s s%u knob %d fx_active %d under the module, the wagon %s", host_word(host), slot, m, active, mw->coupled ? "coupled" : "uncoupled");
                mw->coupled = active;
                mark_dirty(host);
            }
            document_give(host, slot, m);                                       // 17: whenever the switch is found on
        }
    }
    // the other wagons' picks after the knob's rest (R5: a pack's effect put on or taken off a wagon, or another one)
    for (int k = 0; k < WAGONS; ++k) {
        if (k == m) continue;
        int type = st.pending_type[host][k];
        const char* name = rack_name[CI(host, slot)][k];
        if ((type != live[host][k].type || !name_same(name, live[host][k].rack_name)) && (int)st.frames - st.pending_since[host][k] >= REST_FRAMES) {
            if (name[0] && type >= 0) build_rack(host, k, type, name);
            else build_live(host, k, type);
            for (int i = 0; i < PARAMS; ++i) live[host][k].ctx[i] = wagons[CI(host, slot)][k].params[i];
        }
    }
    rack_frame(host, slot);                                                 // R5: the packs' effects made ready at the wagons' places
    // the holds (R14: while the train page is up)
    for (int k = 0; k < WAGONS; ++k) {
        if (st.train_open[host] && st.pressed[host][k] && st.hold_armed[host][k] && !st.acted[host][k] && (int)st.ms - st.press_ms[host][k] >= HOLD_MS) {
            st.acted[host][k] = 1;
            if (st.press_shift[host][k]) reset_params(host, k);
            else {
                ++st.holds;
                int wanted = !wagons[CI(host, slot)][k].coupled;
                if (wanted && back_hold(host, k)) wanted = 0;                  // 34: uncoupled by the base in this frame: the hold, meant to uncouple, stands
                set_coupled(host, k, wanted);
                int coupled = wagons[CI(host, slot)][k].coupled;                       // 17: as it stands: a coupling over the ceiling is refused
                int gap = st.press_ms[host][k] - st.last_turn_ms[host][k];         // H3b: every hold logged with the turn before it, for the read-out (H4b: in ms)
                STOCK_LOG(3, LOG_FILE, 8, "chain hold: knob %d %s, the last turn %d ms before the press", k,
                          coupled ? "coupled" : wanted ? (unit_room() ? "refused, over the unit's room" : "refused, over the ceiling") : "uncoupled", gap > 99999 ? 99999 : gap);   // 33
            }
        }
    }
    // the save, a moment after the last change (the whole file)
    if (st.dirty[host] && (int)st.frames - st.dirty_since[host] >= SAVE_DELAY_FRAMES) save_pending();
}

// Q1: what the periodic lines state, as one number for the gate (build_q_quiet.h): the wagons, their coupling and
// what is built for them, the counts of events (the knob turns on the effect and LFO pages among them, which this
// unit has counted since H6h), the presets' list. Not what the lines measure (cycles a block, the time of a period:
// those differ at every period by themselves), but for the frame rate's eighth, which moves when a page becomes
// heavy (58 frames a second at rest, 26 to 29 on the UFOs' page while playing).
static u32 lines_signature(u32 rate_whole) {
    u32 s = quiet_start();
    for (int host = 0; host < HOSTS; ++host) {
        u32 slot = gui_slot(host);
        s = quiet_mix(s, slot);
        s = quiet_mix(s, (u32)mirror[CI(host, slot)]);
        for (int i = 0; i < WAGONS; ++i) s = quiet_mix(s, (u32)knob_at(host, slot, i));
        for (int k = 0; k < WAGONS; ++k) {
            const Wagon* w = &wagons[CI(host, slot)][k];
            s = quiet_mix(s, (u32)w->type);
            s = quiet_mix(s, w->coupled ? 1u : 0u);
            s = quiet_mix(s, live[host][k].obj != 0 ? 1u : 0u);
            const char* name = cargo_name(host, slot, k);                       // R5: a pack's effect, and whether it plays
            for (int c = 0; name && c < RACK_NAME && name[c]; ++c) s = quiet_mix(s, (u32)(u8)name[c]);
            s = quiet_mix(s, live[host][k].rack);
        }
        s = quiet_mix(s, (u32)chain_ready[host]);
        s = quiet_mix(s, (u32)doc_type[CI(host, slot)]);
        s = quiet_mix(s, ls.open[host] ? 1u : 0u);
        s = quiet_mix(s, (u32)ls.cursor[host]);
        s = quiet_mix(s, (u32)ls.loaded_slot[host]);
    }
    s = quiet_mix(s, st.picks); s = quiet_mix(s, st.moves); s = quiet_mix(s, st.taps); s = quiet_mix(s, st.holds); s = quiet_mix(s, st.randoms);
    s = quiet_mix(s, st.resets); s = quiet_mix(s, st.refusals); s = quiet_mix(s, st.saves); s = quiet_mix(s, st.loads); s = quiet_mix(s, st.adopts);
    s = quiet_mix(s, st.restores); s = quiet_mix(s, st.reconciles); s = quiet_mix(s, st.builds); s = quiet_mix(s, st.page_opens); s = quiet_mix(s, st.train_opens);
    s = quiet_mix(s, st.mirror_syncs); s = quiet_mix(s, st.inits); s = quiet_mix(s, st.swallowed); s = quiet_mix(s, st.bypasses); s = quiet_mix(s, st.turn_presses);
    s = quiet_mix(s, st.follows);
    s = quiet_mix(s, (u32)presets.count); s = quiet_mix(s, ls.opens); s = quiet_mix(s, ls.saves); s = quiet_mix(s, ls.loads); s = quiet_mix(s, ls.deletes);
    s = quiet_mix(s, ls.renames); s = quiet_mix(s, ls.scans); s = quiet_mix(s, ls.rereads); s = quiet_mix(s, ls.writes); s = quiet_mix(s, ls.migrated);
    s = quiet_mix(s, st.ghosts); s = quiet_mix(s, st.clamps); s = quiet_mix(s, ls.mirror_moves);
    s = quiet_mix(s, st.doc_writes); s = quiet_mix(s, st.param_follows); s = quiet_mix(s, st.early_follows);
    s = quiet_mix(s, st.knob_turns);
    s = quiet_mix(s, rk.builds); s = quiet_mix(s, rk.rides); s = quiet_mix(s, rk.converts); s = quiet_mix(s, rk.hold_offs);   // R5
    s = quiet_mix(s, rate_whole >> 3);
    return s;
}

// R36: a level or a gain, log2 x 65536 (`level` 1: of a follower against AG_FULL), as tenths of a dB with its sign.
static char* ag_put_db(char* p, int log2, int level) {
    if (level && log2 == 0) return put_text(p, "silence");
    int l = level ? log2 - 30 * 65536 : log2;
    int t = ((l >> 4) * 3853) >> 18;                           // 6.0206 dB an octave, in tenths
    if (t < 0) { *p++ = '-'; t = -t; }
    u32 whole = udiv((u32)t, 10u);
    p = put_u32(p, whole);
    *p++ = '.';
    p = put_u32(p, (u32)t - whole * 10u);
    return put_text(p, " dB");
}

// R36: at the periodic lines' period (PRINT_FRAMES, and the power popup's `why`), through a gate of its own
// (build_q_quiet.h: the signature the place and the amount, the activity the blocks that passed the activity gate):
// while the place on the screen (the master's while its train is up) rides "train" with an amount, the followers, the
// gain and the counts of the period.
static QuietGate ag_quiet;
static void ag_line(int why) {
    int host, place;
    u32 slot;
    if (st.train_open[MASTER_HOST]) { host = MASTER_HOST; slot = 0; place = MASTER_PLACE; }
    else {
        place = op1f_train_place();
        if (place < 0) return;
        host = host_of_place(place);
        slot = (u32)place & 7u;
    }
    u32 blocks = ag_blocks[host], held = ag_held[host], active = ag_active[host], no_stage = ag_no_stage;
    if (!why) {                                                // the period's counts (the popup's line reads them as they stand)
        ag_blocks[host] = 0; ag_held[host] = 0; ag_active[host] = 0;
        if (host == MASTER_HOST) ag_no_stage = 0;
    }
    int amount = (int)ag_amount[CI(host, slot)];
    if (!amount || !place_rides(host, slot)) return;
    u32 sig = quiet_mix(quiet_mix(quiet_start(), (u32)place), (u32)amount);
    if (!why && !quiet_period(&ag_quiet, sig, active != 0)) return;
    int entry = ag[host].entry, leaving = ag[host].exit, gain = ag[host].gain;
    char text[200];
    char* p = put_text(text, "train gain: ");
    p = put_text(p, host_word(host));
    p = put_text(p, " s");
    p = put_u32(p, slot);
    p = put_text(p, " at ");
    p = put_u32(p, (u32)amount);
    p = put_text(p, "%: in ");
    p = ag_put_db(p, ag_log2((u32)entry), 1);
    p = put_text(p, ", out ");
    p = ag_put_db(p, ag_log2((u32)leaving), 1);
    p = put_text(p, ", gain ");
    p = ag_put_db(p, gain, 0);
    p = put_text(p, ", held ");
    p = put_u32(p, held);
    p = put_text(p, " of ");
    p = put_u32(p, blocks);
    p = put_text(p, " blocks, ");
    p = put_u32(p, active);
    p = put_text(p, " active");
    if (host == MASTER_HOST) { p = put_text(p, ", "); p = put_u32(p, no_stage); p = put_text(p, " without the stage"); }
    *p = 0;
    STOCK_LOG(3, LOG_FILE, 70, "%s", text);
}

// The periodic lines. Q1: the wagons' and the section's statistics are read and cleared at every call as before;
// the lines go to the log when the gate says so (`why` is the power popup's reason when the frame call asks for the
// lines out of turn, else 0 and the gate is asked: a change in what the lines state, synth voices sounding, the two
// periods after either, the first three of the start, or five minutes without a line).
static void print_lines(int why) {
    u32 clock_frames = st.frames - st.frames_at_clock, clock_ms = st.ms - st.ms_at_clock;      // H4b: the frame rate over the period
    u32 rate10 = udiv(clock_frames * 10000u, clock_ms), rate_whole = udiv(rate10, 10u);
    st.frames_at_clock = st.frames;
    st.ms_at_clock = st.ms;
    if (!why) why = quiet_period(&st.quiet, lines_signature(rate_whole), &op1f_fx_voices && op1f_fx_voices != 0);
    int speak = why != 0;
    for (int host = 0; host < HOSTS; ++host) {
        u32 slot = gui_slot(host);
        int aimed = lfo_fx_knob_of(host, slot);
        if (host >= INSTRUMENTS) {                                             // 20: the master has no LFO
        } else if (lfo_type_word(host, slot) == (u32)LFO_TYPE_MIDI) {                 // I4: the midi LFO's four destinations this period, while one of them turned another wagon than the lamp's
            if ((lfofx_turned[host] || lfofx_idle[host]) && lfofx_period_lines < (u32)LFOFX_PERIOD_LINES) {
                ++lfofx_period_lines;
                u32 turned = lfofx_turned[host], idle = lfofx_idle[host], stock = lfofx_stock[host];
                lfofx_turned[host] = 0;
                lfofx_idle[host] = 0;
                u32 object = RD32(LFO_FX_OBJECT[host]);
                const u32* b = lfo_block_of(host, slot);
                STOCK_LOG(3, LOG_FILE, 33, "lfo fx: %s s%u midi: destinations %d %d %d %d on knobs %d %d %d %d, lamp on knob %d: %u wagon turns, %u parked or not built, %u blocks stock's way; object class %08x",
                          host_word(host), slot, int_of(b[4]), int_of(b[5]), int_of(b[6]), int_of(b[7]),
                          lfo_midi_knob_of(host, slot, 0), lfo_midi_knob_of(host, slot, 1), lfo_midi_knob_of(host, slot, 2), lfo_midi_knob_of(host, slot, 3),
                          (int)mirror[CI(host, slot)], turned, idle, stock, object ? RD32(object) : 0u);
            }
        } else if ((lfofx_turned[host] || lfofx_idle[host] || (aimed != mirror[CI(host, slot)] && lfofx_stock[host])) && lfofx_period_lines < (u32)LFOFX_PERIOD_LINES) {   // I2: the stock LFO's effect destination this period, while another wagon than the lamp's is chosen (the first sixty-four lines)
            ++lfofx_period_lines;
            u32 turned = lfofx_turned[host], idle = lfofx_idle[host], stock = lfofx_stock[host];
            lfofx_turned[host] = 0;
            lfofx_idle[host] = 0;
            u32 object = RD32(LFO_FX_OBJECT[host]);
            STOCK_LOG(3, LOG_FILE, 32, "lfo fx: %s s%u aims at knob %d (%s), choice %d, lamp on knob %d: %u blocks turned, %u parked or not built, %u stock's way; lfo type %u, destination %d, object class %08x",
                      host_word(host), slot, aimed, fx_name(wagons[CI(host, slot)][aimed].type), (int)lfo_fx_pick[CI(host, slot)], (int)mirror[CI(host, slot)], turned, idle, stock,
                      lfo_type_word(host, slot), int_of(lfo_block_of(host, slot)[LFO_DEST_WORD]), object ? RD32(object) : 0u);
        }
        lfofx_stock[host] = 0;
        char* p = put_text(st.line, host == MASTER_HOST ? (place_rides(host, 0) ? "chain master (on train): s" : "chain master: s") : host ? "chain drum: s" : "chain synth: s");
        p = put_u32(p, slot);
        p = put_text(p, " m");
        p = put_u32(p, mirror[CI(host, slot)]);
        p = put_text(p, " order ");
        for (int i = 0; i < WAGONS; ++i) p = put_u32(p, (u32)knob_at(host, slot, i));
        for (int k = 0; k < WAGONS; ++k) {
            const Wagon* w = &wagons[CI(host, slot)][k];
            p = put_text(p, " | k");
            p = put_u32(p, (u32)k);
            *p++ = ' ';
            p = put_text(p, wagon_word(host, slot, k));                     // R5: a pack's effect by its name
            p = put_text(p, w->coupled ? " on" : " off");
            volatile Stat* s = &wagon_stat[host][k];
            u32 count = s->count, sum = s->sum, max = s->max;
            s->sum = 0; s->count = 0; s->max = 0;
            if (count) {
                *p++ = ' ';
                p = put_u32(p, udiv(sum, count));
                *p++ = '/';
                p = put_u32(p, max);
            }
        }
        *p = 0;
        if (speak) STOCK_LOG(3, LOG_FILE, 1 + host, "%s", st.line);
        if (host == MASTER_HOST) {                                             // 20: the master's two parts this period
            if (speak) STOCK_LOG(3, LOG_FILE, 50, "chain master runs: %u before its effect, %u after it, %u with the wagons before it after it (no stage); the riding places 0x%05x",
                                 master_stat.before, master_stat.after, master_stat.no_stage, op1f_train_rides);
            master_stat.before = 0; master_stat.after = 0; master_stat.no_stage = 0;
        }
        volatile Stat* c = &chain_stat[host];
        u32 count = c->count, sum = c->sum, max = c->max;
        c->sum = 0; c->count = 0; c->max = 0;
        u32 runs = rk.runs[host], refused = rk.refused[host];               // R5: the packs' effects' runs this period, the audio thread's counts
        rk.runs[host] = 0;
        rk.refused[host] = 0;
        if (count && speak)
            STOCK_LOG(3, LOG_FILE, 3 + host, "chain %s section: %u/%u cycles x%u, ready %d, live %d%d%d%d, doc type %d; packs' effects %u run(s), %u not taken",
                      host_word(host), udiv(sum, count), max, count, chain_ready[host],
                      live[host][0].obj != 0, live[host][1].obj != 0, live[host][2].obj != 0, live[host][3].obj != 0, doc_type[CI(host, slot)], runs, refused);
    }
    if (!speak) return;
    STOCK_LOG(3, LOG_FILE, 5, "chain: %u picks, %u moves, %u taps, %u holds, %u randoms, %u resets, %u refused, %u saves, %u loads, %u adopts, %u stands, %u reconciles, %u builds, %u pages, %u trains, %u syncs, %u inits, %u swallowed, %u bypasses, %u turn presses, %u follows",
              st.picks, st.moves, st.taps, st.holds, st.randoms, st.resets, st.refusals, st.saves, st.loads, st.adopts, st.restores, st.reconciles, st.builds, st.page_opens, st.train_opens, st.mirror_syncs, st.inits, st.swallowed, st.bypasses, st.turn_presses, st.follows);
    STOCK_LOG(3, LOG_FILE, 18, "presets: %d slots used, %u opens, %u saves, %u loads, %u deletes, %u renames, %u scans, %u files read, %u written, %u migrated; synth list %s cursor %d loaded slot %d; drum list %s cursor %d loaded slot %d",
              presets.count, ls.opens, ls.saves, ls.loads, ls.deletes, ls.renames, ls.scans, ls.rereads, ls.writes, ls.migrated, ls.open[0] ? "open" : "closed", ls.cursor[0], ls.loaded_slot[0], ls.open[1] ? "open" : "closed", ls.cursor[1], ls.loaded_slot[1]);
    // H6j: a line of their own, which the logger would cut off the line above at its 260 characters: the values' counts,
    // the ghosts taken as empty, the parameters held, the mirror's moves (R2: the disk mode's folders are the base's
    // business, and their counts no longer stand here)
    STOCK_LOG(3, LOG_FILE, 30, "presets values: %u ghost delays taken as empty, %u parameters held to their range, %u mirror moves",
              st.ghosts, st.clamps, ls.mirror_moves);
    // H4b: the frame rate over the period, for the read-out (the hold no longer depends on it)
    STOCK_LOG(3, LOG_FILE, 13, "chain clock: %u frames in %u ms, %u.%u a second; the hold %d ms, the clean window %d ms; %u documents written, %u param follows (%u within 2 s of a write)",
              clock_frames, clock_ms, rate_whole, rate10 - rate_whole * 10u, (int)HOLD_MS, (int)CLEAN_MS, st.doc_writes, st.param_follows, st.early_follows);
    if (st.saves)                                                  // 22: how the saves went
        STOCK_LOG(3, LOG_FILE, 68, "chain file: %u saves: %u written as text (the last %u bytes), %u held the text already, %u by the firmware's writer, %u failed; the longest %u cycles",
                  st.saves, sv.texts, sv.bytes, sv.same, sv.firmware, sv.failures, sv.cycles_most);
    if (st.quiet.silent_before)                                    // Q1: how long the lines were held back, and what brought them out
        STOCK_LOG(3, LOG_FILE, 35, "chain quiet: these lines after %u periods without (%s); %u periods printed and %u not since the start",
                  st.quiet.silent_before, quiet_why(why), st.quiet.spoken, st.quiet.skipped);
}

// H4: the eight private regions, one block of C heap 0 at the first frame (B0a's allocator; heap 0 is stock's own
// heap, 1.4 MiB of its 32 MiB in use); refused, the H1 rule stays and a level-1 line says so.
static void allocate_regions() {
    u32 bytes = (u32)REGION_BYTES * (u32)REGION_COUNT + (u32)REGION_ALIGN;
    region_pool = (u8*)STOCK_HEAP_MALLOC(REGION_HEAP, bytes);
    if (region_pool == 0) {
        STOCK_LOG(1, LOG_FILE, 11, "chain regions: heap %d refused %u bytes: one wagon per effect type, as before H4", (int)REGION_HEAP, bytes);
        return;
    }
    u32 base = ((u32)region_pool + REGION_ALIGN - 1u) & ~(u32)(REGION_ALIGN - 1);
    for (int h = 0; h < INSTRUMENTS; ++h)
        for (int k = 0; k < WAGONS; ++k) live[h][k].region = (u8*)(base + (u32)REGION_BYTES * (u32)(h * WAGONS + k));
    regions_ready = 1;
    STOCK_LOG(3, LOG_FILE, 12, "chain regions: %d x %u bytes at %08x (heap %d block %08x): the same effect may ride on several wagons", (int)REGION_COUNT, (u32)REGION_BYTES, base, (int)REGION_HEAP, (u32)region_pool);
}

// 20: the master's four regions, a block of their own, so that a refusal leaves the instruments' trains as they were;
// refused, the master's train keeps the H1 rule (one wagon of each type that keeps state outside its object).
static void allocate_master_regions() {
    u32 bytes = (u32)REGION_BYTES * (u32)WAGONS + (u32)REGION_ALIGN;
    master_pool = (u8*)STOCK_HEAP_MALLOC(REGION_HEAP, bytes);
    if (master_pool == 0) {
        STOCK_LOG(1, LOG_FILE, 51, "chain regions: heap %d refused the master's %u bytes: one wagon per effect type on the master", (int)REGION_HEAP, bytes);
        return;
    }
    u32 base = ((u32)master_pool + REGION_ALIGN - 1u) & ~(u32)(REGION_ALIGN - 1);
    for (int k = 0; k < WAGONS; ++k) live[MASTER_HOST][k].region = (u8*)(base + (u32)REGION_BYTES * (u32)k);
    master_regions_ready = 1;
    STOCK_LOG(3, LOG_FILE, 52, "chain regions: the master's %d x %u bytes at %08x (heap %d block %08x)", (int)WAGONS, (u32)REGION_BYTES, base, (int)REGION_HEAP, (u32)master_pool);
}

// ---------------------------------------------------------------- R14: the rides and the starts

// The places that ride "train", once a frame from op1f_riding (it walks the cards), for the key thread and the audio
// thread. A ride begun or ended marks its host's file to be written, so that the flag reaches the file at a ride's end
// (lfo 12's PC test found that fault); a place that begins to ride lets its flag follow its ride again.
// 20: the master's bit too (16), the stage's being called, and a ride of the master begun, for the frame.
static volatile u32 master_ride_began;
static u32 master_ride_ended;                                     // R38: the master's ride of "train" ended at this frame
static void rides_frame() {
    u32 rides = op1f_riding(&op1f_card_fx_train, (unsigned)TRAIN_ASK);
    // 20: the stage's answer. P62: asked only while the master rides "train": its one reader, op1f_train_master_run (the
    // audio thread), returns before reading it unless place_rides(MASTER_HOST, 0), which is op1f_train_rides' bit 16;
    // set here before that word is published, so a ride that begins finds it current
    if ((rides >> MASTER_PLACE) & 1u) {
        master_stage_ok = op1f_stage(&op1f_card_fx_train, TRAIN_STAGE_ASK) ? 1u : 0u;
        asm volatile("" ::: "memory");
    }
    u32 turned = (rides ^ op1f_train_rides) & ((1u << PLACES) - 1u);
    if ((((rides & ~op1f_train_rides) >> MASTER_PLACE) & 1u) != 0) master_ride_began = 1;   // 20
    if ((((op1f_train_rides & ~rides) >> MASTER_PLACE) & 1u) != 0) master_ride_ended = 1;   // R38
    op1f_train_rides = rides;
    for (int p = 0; p < PLACES; ++p) {
        if (!((turned >> p) & 1u)) continue;
        int host = p >> 3;
        if ((rides >> p) & 1u) {
            rd.no_flag[p] = 0;
            ride_began[host] = (u8)(ride_began[host] | (1u << (p & 7)));   // frame_host makes the extra wagons anew where it is the slot on the screen
        } else if (host < INSTRUMENTS) ride_ended[host] = (u8)(ride_ended[host] | (1u << (p & 7)));   // R38: sound_left_train, at this frame
        if (!file_loaded || !known[CI(host, p & 7)]) continue;         // the base's rides at the start, before the file is read: nothing to write (a write now would put empty chains over the file)
        st.dirty[host] = 1;                                        // not mark_dirty: the chain did not change, the presets' lamp stays
        st.dirty_since[host] = (int)st.frames;
    }
}

static void ride_line(int place, const char* what, int answer) {
    if (rd.lines >= (u32)RIDE_LINES) return;
    ++rd.lines;
    STOCK_LOG(3, LOG_FILE, 47, "chain train: %s s%u: the ride a load asked for %s (answer %d, %u frames after it was due; %u started, %u given up, %u on another effect)",
              place >= (int)OP1F_PLACE_DRUM ? "drum" : "synth", (u32)place & 7u, what, answer, st.frames - rd.first_due[place], rd.started, rd.given_up, rd.others);
}

// A place whose ride the input unit's frame should start now (op1f_layer_start), or -1: due, its frame come, not
// riding yet (a riding place's due is dropped: the base's member may have started it). The walk starts after the
// place it answered last, so that one place answered OP1F_NOT_NOW holds no other back. A place that rides another
// pack's effect (op1f_rack_at) is not started: it plays that effect as saved, and its flag is written.
extern "C" int op1f_train_ride_due() asm("op1f_train_ride_due");
extern "C" int op1f_train_ride_due() {
    for (int i = 0; i < PLACES; ++i) {
        int p = (int)((rd.next + (u32)i) & (u32)(PLACES - 1));
        if (!rd.due[p]) continue;
        int host = p >> 3;
        if (place_rides(host, (u32)p & 7u)) { rd.due[p] = 0; continue; }
        if ((i32)(st.frames - rd.due_at[p]) < 0) continue;
        if (op1f_rack_at(&op1f_card_fx_train, (u32)p) != 0) {
            rd.due[p] = 0;
            ++rd.others;
            ride_line(p, "not made: the place rides another pack's effect", 0);
            st.dirty[host] = 1;                                    // its flag reaches the file
            st.dirty_since[host] = (int)st.frames;
            continue;
        }
        rd.next = (u32)(p + 1) & (u32)(PLACES - 1);
        return p;
    }
    return -1;
}

// op1f_layer_start's answer for that place: 0 it rides; OP1F_NOT_NOW due again at the next frame, until
// RIDE_TRY_FRAMES frames after it was first due; anything else given up (no flag until the place rides or loads again).
extern "C" void op1f_train_ride_answer(int place, int answer) asm("op1f_train_ride_answer");
extern "C" void op1f_train_ride_answer(int place, int answer) {
    if (!valid_place(place) || !rd.due[place]) return;
    if (answer == 0) {
        rd.due[place] = 0;
        ++rd.started;
        ride_line(place, "started", answer);
        return;
    }
    if (answer == OP1F_NOT_NOW && st.frames - rd.first_due[place] < (u32)RIDE_TRY_FRAMES) {
        rd.due_at[place] = st.frames;                              // due at the next walk, the next frame's (whether the input unit's frame asks before or after the chain's frame counts)
        return;
    }
    rd.due[place] = 0;
    rd.no_flag[place] = 1;
    ++rd.given_up;
    ride_line(place, "given up", answer);
}

#ifdef OP1F_FX_TRAIN_LIVE_FAST
// FM3: once the base has handed the ask `live` over (fast memory, cleared), the Lives are copied there and the pointer
// moved, with interrupts masked, so that no block meets half of each. A unit's instance built in a Live's own buffer
// is not carried over (its object may point into itself): it is unpublished there and built again in the new place by
// this frame's frame_host (its type NONE against the wagon's pending type), its state cleared as at any build. A block
// given in ordinary memory leaves everything where it is.
enum { LIVE_ASK = 4 };
static int live_moved;
static void live_move_frame() {
    if (live_moved) return;
    Live* to = (Live*)op1f_memory(&op1f_card_fx_train, (unsigned)LIVE_ASK);
    if (to == 0) return;
    live_moved = 1;
    u32 at = (u32)to;
    if (at < ((u32)0x803u << 16) || at >= ((u32)0x810u << 16)) {   // the chip's memory packs are given, 0x0803.... to 0x080f.... (written as shifts: no address for the port's map)
        STOCK_LOG(3, LOG_FILE, 81, "chain: the live state stays in the pack's own memory: the block given is ordinary memory at 0x%08x", at);
        return;
    }
    unsigned was = op1f_mask();
    const u32* from = (const u32*)live_home;
    u32* into = (u32*)to;
    for (u32 i = 0; i < (u32)(sizeof(live_home) / 4); ++i) into[i] = from[i];
    for (int h = 0; h < HOSTS; ++h)
        for (int k = 0; k < WAGONS; ++k) {
            Live* n = &to[h * WAGONS + k];
            u32 obj = (u32)n->obj;
            u32 b0 = (u32)&live_home[h][k].buf[0][0];
            if (obj >= b0 && obj < b0 + (u32)sizeof(live_home[h][k].buf)) { n->obj = 0; n->type = NONE; n->kind = STATE_NONE; }
        }
    live_where = (Live (*)[WAGONS])to;
    op1f_unmask(was);
    STOCK_LOG(3, LOG_FILE, 80, "chain: the live state is in fast memory at 0x%08x, %u bytes", at, (u32)sizeof(live_home));
}
#endif

extern "C" void op1f_chain_frame(u16* fb) asm("op1f_chain_frame");
extern "C" void op1f_chain_frame(u16* fb) {
    rides_frame();                                                 // R14: the places that ride "train", first
    rd.in_frame = 1;
    if (st.frames == 0) {
        allocate_regions();                                        // H4: before any instance is built
        allocate_master_regions();                                 // 20
        for (int h = 0; h < HOSTS; ++h) {
            st.current_slot[h] = -1;
            for (int k = 0; k < WAGONS; ++k) st.last_turn_ms[h][k] = -100000;     // H3b: no turn yet
            ls.loaded_slot[h] = -1;                                 // H5
        }
        ls.pending_delete_slot = -1;
        ls.flash_slot = -1;
        ls.save_slot = -1;
    }
    ++st.frames;
#ifdef OP1F_FX_TRAIN_LIVE_FAST
    live_move_frame();                                             // FM3: before frame_host builds again what the move left unpublished
#endif
    if (rack_entries == 0) {                                       // R5: the base's list of every registered effect (the same from its first frame on); p62: asked until given, then kept (level-8.md: "a pointer to the base's static registry, unchanged from boot onward"), ~2,100 cycles a frame saved
        unsigned count = 0;
        const Op1fRackEntry* list = op1f_rack_list(&op1f_card_fx_train, &count);
        rack_entry_count = list ? count : 0u;
        rack_entries = list;
    }
    u32 now = cycles();                                            // H4b: the clock, whatever the frame rate
    if (st.frames > 1) {
        st.cycle_acc += now - st.last_cycles;
        while (st.cycle_acc >= (u32)CYCLES_PER_MS) { st.cycle_acc -= (u32)CYCLES_PER_MS; ++st.ms; }
    }
    st.last_cycles = now;
    for (int h = 0; h < HOSTS; ++h)
        for (u32 s = 0; s < (h == MASTER_HOST ? 1u : (u32)SLOTS); ++s) if (!initialised[CI(h, s)]) init_slot(h, s);
    room_watch();                                                  // 33: the wagons' figures when the unit's free was last measured
    measures_frame();                                              // 32: the measures kept over a restart: read once the list is known, written when due
    gauge_frame();                                              // 32: the packs' effects' windows folded, then a train over its ceiling
    guard_frame();
    order_fazer = RD8(FAZER_SHOWN) ? 1u : 0u;                      // 21: what the picker's order needs of the frame, read where R6b made its table (order_build)
    if (master_ride_ended) {                                       // R38: the master taken off the train
        master_ride_ended = 0;
        if (initialised[CI(MASTER_HOST, 0)] && !place_rides(MASTER_HOST, 0)) master_left_train();
    }
    left_frame();                                                  // R38: the sounds taken off the train by a pick (no ride of it due: a load's keeps its name)
    if (master_ride_began && initialised[CI(MASTER_HOST, 0)]) {    // 20: the master put on the train: its first wagon is the effect under the layer
        master_ride_began = 0;
        reconcile(MASTER_HOST, 0, "the ride began");
        u32 mode = RD32(BASE_MODE);
        if (mode == (u32)MODE_LIST || mode == (u32)MODE_MIXER) st.train_open[MASTER_HOST] = 1;   // picked in the master's list: the train shows when the list closes
    }
    for (int host = 0; host < HOSTS; ++host) {                     // R14: the train page's record is op1f_train_up's (fx train 17 ended it here at a change of mode or GONE_FRAMES frames away)
        if (host == MASTER_HOST) {                                 // 20: the master's train is open while its page shows over the mixer: closed in another mode, at a plain pick in its list, or when the mixer has shown no page of this pack for GONE_FRAMES frames
            u32 mode = RD32(BASE_MODE);
            int away = st.train_open[host] && mode == (u32)MODE_MIXER && &op1f_train_seen != 0 && op1f_train_seen(host) == TRAIN_SEEN_NONE;
            if (away) ++master_away_frames; else master_away_frames = 0;
            if (st.train_open[host] && ((mode != (u32)MODE_MIXER && mode != (u32)MODE_LIST) || !place_rides(host, 0) || master_away_frames >= (int)GONE_FRAMES)) {
                st.train_open[host] = 0;
                master_away_frames = 0;
                presets_leave(host);
            }
        }
        frame_host(host);
        list_frame(host);                                          // H5: the T3 hold, the red hold, the flash
    }
    (void)fb;                                                      // H2: nothing is painted over the frame; the train is the GUI's own screen (Build H's train page unit)
    if (RD8(POWER_POPUP_SHOWN) != 0) save_pending();               // the countdown popup is on the frame: save now
    probes_frame();                                                // H6i: the knobs that rested say what they reached (off since H6j)
    if (&op1f_lfopage_frame) op1f_lfopage_frame();                 // I2: the value LFO's page, its wagon marker (Build I's LFO page unit)
    if (&op1f_lfo4_frame) op1f_lfo4_frame();                       // I5: the second LFO's log lines (build_i_lfo4.cpp)
    if (&op1f_lfopresets_frame) op1f_lfopresets_frame();           // I8: the LFO presets' list: the hold of shift + T4, the red hold, the flash (Build I's LFO presets unit)
    if (&op1f_patch_frame) op1f_patch_frame();                     // I9: an instrument loaded from a file that stock did not apply, and that unit's counts (Build I's patch unit)
    rows_frame();                                                  // H6j: the descriptor rows, once
    r2_lines();                                                    // R2: what a shut store did not write
    if (quiet_popup(&st.quiet, RD8(POWER_POPUP_SHOWN) != 0)) { print_lines(QUIET_WHY_POPUP); ag_line(QUIET_WHY_POPUP); }   // Q1: the lines once more before the unit is off
    if (--st.print_countdown <= 0) {
        st.print_countdown = PRINT_FRAMES;
        print_lines(0);                                            // Q1: printed when the gate says so (build_q_quiet.h)
        ag_line(0);                                                // R36: the autogain's line, at the same period, through its own gate
    }
    rd.in_frame = 0;
}

// ---------------------------------------------------------------- I6: what the LFO unit (build_i_lfo4.cpp) asks of this one

// The millisecond clock of the frame call (H4b), for its holds.
extern "C" u32 op1f_chain_ms() asm("op1f_chain_ms");
extern "C" u32 op1f_chain_ms() { return st.ms; }

// J5h: this unit has read its file, so what that file holds for the LFO unit is handed over. The LFOs' own file
// (J5h's unit for the LFOs without the effect train) holds its copy against this unit's only after that.
extern "C" int op1f_chain_file_loaded() asm("op1f_chain_file_loaded");
extern "C" int op1f_chain_file_loaded() { return file_loaded; }

// The chain file is written a moment after the last change (the LFO unit's store rides in it).
extern "C" void op1f_chain_touch(int host) asm("op1f_chain_touch");
extern "C" void op1f_chain_touch(int host) {
    if (host != 0 && host != 1) return;
    st.dirty[host] = 1;                                         // not mark_dirty: the effect chain did not change, the presets list keeps its lamp
    st.dirty_since[host] = (int)st.frames;
}

// The effect train leaves the screen: the LFO train takes its place on T4.
extern "C" void op1f_chain_close_train(int host) asm("op1f_chain_close_train");
extern "C" void op1f_chain_close_train(int host) { if (host == 0 || host == 1) st.train_open[host] = 0; }

// The effect wagon stock's slot LFO turns (I2) and its midi kind's four (I4): read, or written when the lamp of the
// LFO train moves and another LFO becomes stock's.
extern "C" void op1f_chain_lfo_picks(int host, u32 slot, int write, u8* pick, u8* midi) asm("op1f_chain_lfo_picks");
extern "C" void op1f_chain_lfo_picks(int host, u32 slot, int write, u8* pick, u8* midi) {
    if ((host != 0 && host != 1) || slot >= (u32)SLOTS) return;
    if (write) {
        lfo_fx_pick[CI(host, slot)] = (u8)(*pick <= WAGONS ? *pick : 0);
        for (int i = 0; i < MIDI_DESTS; ++i) lfo_midi_pick[CI(host, slot)][i] = (u8)(midi[i] <= WAGONS ? midi[i] : 0);
    } else {
        *pick = lfo_fx_pick[CI(host, slot)];
        for (int i = 0; i < MIDI_DESTS; ++i) midi[i] = lfo_midi_pick[CI(host, slot)][i];
    }
}

// I8: the knob (0..3) of the effect wagon a choice turns now: the chosen one while it carries an effect, else the
// one under the effect train's lamp (extra_knob_of, the rule the fx side runs by). An LFO preset writes this knob
// in place of a choice of 0, so it does not depend on where the lamp stood when it was saved. R14: while the place
// does not ride "train", the first wagon's (op1f_lfofx_extra's gate), the choice kept for the next ride.
extern "C" int op1f_chain_lfo_knob(int host, u32 slot, int pick) asm("op1f_chain_lfo_knob");
extern "C" int op1f_chain_lfo_knob(int host, u32 slot, int pick) {
    if ((host != 0 && host != 1) || slot >= (u32)SLOTS) return 0;
    return place_rides(host, slot) ? extra_knob_of(host, slot, pick) : mirror[CI(host, slot)];
}
