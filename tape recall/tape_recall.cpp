// The pack `tape recall`, version 9, for OS 1.7.3 under the base whose mark is op1f_sounds_2: two parts behind one card
// (tape_recall_card.s, written from recipe.json by tools/pack_build.py card):
//   save_mod.cpp     save mod 4 by Reverdy-Carrasco (MIT, its notice at its top), adopted on 2026-12-06: the mixer's
//                    pages 2 to 4, the master effect, M1 and M2 and the tape's speed, kept with each tape as the member
//                    save_mod
//   tape_sounds.cpp  tape sounds 2: each tape's sixteen synth and drum sounds while PER TAPE is on, the tape's id kept
//                    as the member tape_sounds, the other tapes' sets in the hidden folder "tape sounds"
// The card's one keeps ask lists both keys (the base takes one keeps ask a card). The three sources are compiled each
// on its own, since the parts' helpers share names; they meet through the functions below and the card.
// Version 9: a tape that stands beside another one (base 83, op1f_tape_aside) keeps the sounds and the master settings
// that play: the answer both parts go by is tape_recall_aside below. On a base before 83 the pack is version 8.

#include "build_r6e_card.h"

extern "C" void save_mod_part_frame(const Op1fFrame* now) OP1F_NAMED("save_mod_part_frame");
extern "C" void save_mod_part_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("save_mod_part_changed");
extern "C" void tape_sounds_part_frame(const Op1fFrame* now) OP1F_NAMED("tape_sounds_part_frame");
extern "C" void tape_sounds_part_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("tape_sounds_part_changed");
extern "C" unsigned tape_sounds_part_landing(unsigned* landed, unsigned* newest) OP1F_NAMED("tape_sounds_part_landing");
extern "C" unsigned tape_recall_aside(void) OP1F_NAMED("tape_recall_aside");
extern "C" unsigned tape_recall_asides(void) OP1F_NAMED("tape_recall_asides");

extern "C" const Op1fCard op1f_card_tape_recall OP1F_NAMED("op1f_card_tape_recall");

// Base 61's late paint call, as weak names: on base 58 to 60 their addresses are 0 and the note is painted from the
// frame function.
extern "C" const char op1f_late_1 OP1F_NAMED("op1f_late_1") __attribute__((weak));
extern "C" int op1f_late_join(const Op1fCard* card, Op1fLateFn fn) OP1F_NAMED("op1f_late_join") __attribute__((weak));

// Base 83's word that the tape loaded now stands beside another one, as a weak name: on an older base its address is 0.
extern "C" int op1f_tape_aside(void) OP1F_NAMED("op1f_tape_aside") __attribute__((weak));
extern "C" int op1f_tape_place(const Op1fCard* card, unsigned place, const char* key, Op1fTapePlace* out, char* text, unsigned room)
    OP1F_NAMED("op1f_tape_place") __attribute__((weak));  // base 79: called on base 83 alone

enum { ASIDE_NO = 0, ASIDE_YES = 1, ASIDE_WAIT = 2, PLACES = 8, ID_ROOM = 96 };

static volatile unsigned aside_load;   // a tape load told since the last frame that took the base's answer
static unsigned aside, aside_place, aside_met;

enum {
    FRAME_BYTES_LEAST = 36,         // under it both parts return (save mod wants 40 bytes, tape sounds 36)
    FRAME_BYTES_CANVAS = 40,        // the frame's canvas (level 4)
    SLOTS = 16,
    NOTE_X = 382, NOTE_W = 72, NOTE_H = 17,  // the note's black box, top right
    WORD_X = 384, WORD_Y = 1,       // "sounds"
    MARK_X = 384, MARK_STEP = 4, MARK_GAP = 4, MARK_W = 3,   // sound i at MARK_X + 4 i, the drum's four pixels further
    LANDED_Y = 10, LANDED_H = 5,    // a sound landed: a box
    WAIT_Y = 14, WAIT_H = 1,        // a sound waiting: a dash at the marks' foot
    BLACK = 0x0000, GREY = 0xA534, GREY_LIGHT = 0xCE98, RED = 0xE142, GREY_DARK = 0x5B2E
};

static unsigned note_late;             // 0 not asked yet, 1 joined to the late call, 2 painted from the frame function

// The note "loading sounds" (tape recall 6): from a tape change until the new tape's sixteen sounds have landed, the
// word "sounds" and sixteen marks (eight synth, eight drum), a landed sound a light box, the newest red, one waiting a
// dark dash. Only in a frame that offers a canvas.
static void note_paint(const Op1fFrame* now) {
    if (!now || now->bytes < (unsigned)FRAME_BYTES_CANVAS || !now->canvas) return;
    unsigned landed = 0, newest = SLOTS;
    if (!tape_sounds_part_landing(&landed, &newest)) return;
    void* canvas = now->canvas;
    op1f_paint_box(canvas, NOTE_X, 0, NOTE_W, NOTE_H, BLACK);
    op1f_paint_text(canvas, WORD_X, WORD_Y, "sounds", GREY, 1);
    for (unsigned i = 0; i < (unsigned)SLOTS; ++i) {
        int x = MARK_X + MARK_STEP * (int)i + (i >= 8u ? MARK_GAP : 0);
        if (landed & (1u << i)) op1f_paint_box(canvas, x, LANDED_Y, MARK_W, LANDED_H, i == newest ? RED : GREY_LIGHT);
        else op1f_paint_box(canvas, x, WAIT_Y, MARK_W, WAIT_H, GREY_DARK);
    }
}

// Joined to base 61's late call: called after every pack's frame function, so that no pack's paint covers the note.
static void tape_recall_late(const Op1fFrame* now) {
    note_paint(now);
}

// The base's word, asked once a frame, before both parts. The pack that says it is called before this one in the frame a
// load is told, so the answer of that frame holds for the tape told. Between two loads:
//   1 said later than the load counts from then on;
//   0 with no load told: a pack took the word back, the tape is an ordinary one from now on; or the next load has begun
//     (the base ends the word then, on the key's thread) and is told some frames later: tape_stays tells the two apart;
//   in the disk mode the packs that say it may wait for its end: a load told there with no word yet is ASIDE_WAIT.

// 1 when no load is under way: the base answers for the loaded tape's value, which it does not from a tape's close
// until the next one's load is told. A call a frame: a place of the unit's list, until the loaded one is met; then its value.
static int tape_stays() {
    Op1fTapePlace at;
    char text[ID_ROOM];
    at.loaded = 0;
    int got = op1f_tape_place(&op1f_card_tape_recall, aside_place, aside_met ? "tape_sounds" : 0, &at, text, (unsigned)ID_ROOM);
    unsigned met = aside_met;
    aside_met = at.loaded ? 1u : 0u;
    if (at.loaded) return met && got != OP1F_NOT_NOW ? 1 : 0;
    aside_place = aside_place + 1u < (unsigned)PLACES ? aside_place + 1u : 0u;
    return 0;
}

static void aside_frame(const Op1fFrame* now) {
    if (&op1f_tape_aside == 0) return;
    unsigned says = op1f_tape_aside() ? (unsigned)ASIDE_YES : (unsigned)ASIDE_NO;
    if (says) aside_met = 0;
    if (says || (aside_load && !now->disk)) {
        aside = says;
        aside_load = 0;
    } else if (aside_load) {
        aside = ASIDE_WAIT;
    } else if (aside && tape_stays()) {
        aside = ASIDE_NO;
    }
}

// This frame's answer, for both parts: 0 an ordinary tape, 1 the tape loaded stands beside another one, 2 a load told
// and the answer not to be had yet.
extern "C" unsigned tape_recall_aside(void) {
    return aside;
}

// 1 on a base that knows of tapes beside others.
extern "C" unsigned tape_recall_asides(void) {
    return &op1f_tape_aside != 0 ? 1u : 0u;
}

// The card's frame function: nothing when neither part has anything to do, then save mod's part, then tape sounds',
// then the note (joined to the late call once, where the base has it; else painted here).
extern "C" void tape_recall_frame(const Op1fFrame* now) OP1F_NAMED("tape_recall_frame");
extern "C" void tape_recall_frame(const Op1fFrame* now) {
    if (!now || now->bytes < (unsigned)FRAME_BYTES_LEAST) return;
    aside_frame(now);
    save_mod_part_frame(now);
    tape_sounds_part_frame(now);
    if (!note_late) note_late = &op1f_late_1 != 0 && &op1f_late_join != 0 && op1f_late_join(&op1f_card_tape_recall, tape_recall_late) == 1 ? 1u : 2u;
    if (note_late == 2u) note_paint(now);
}

// The keeps ask's `changed`: told to both parts, each taking what is its own.
extern "C" void tape_recall_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("tape_recall_changed");
extern "C" void tape_recall_changed(unsigned where, unsigned which, unsigned how) {
    if (where == (unsigned)OP1F_KEEP_TAPE && which == 0 && (how == (unsigned)OP1F_KEPT_LOADED || how == (unsigned)OP1F_KEPT_MADE)) aside_load = 1;
    save_mod_part_changed(where, which, how);
    tape_sounds_part_changed(where, which, how);
}
