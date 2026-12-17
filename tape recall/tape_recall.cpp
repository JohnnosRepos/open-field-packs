// The pack `tape recall`, version 7, for OS 1.7.3 under the base whose mark is op1f_sounds_2: two parts behind one card
// (tape_recall_card.s, written from recipe.json by tools/pack_build.py card):
//   save_mod.cpp     save mod 4 by Reverdy-Carrasco (MIT, its notice at its top), adopted on 2026-12-06: the mixer's
//                    pages 2 to 4, the master effect, M1 and M2 and the tape's speed, kept with each tape as the member
//                    save_mod
//   tape_sounds.cpp  tape sounds 2: each tape's sixteen synth and drum sounds while PER TAPE is on, the tape's id kept
//                    as the member tape_sounds, the other tapes' sets in the hidden folder "tape sounds"
// The card's one keeps ask lists both keys (the base takes one keeps ask a card). The three sources are compiled each
// on its own, since the parts' helpers share names; they meet through the five functions below and the card.

#include "build_r6e_card.h"

extern "C" void save_mod_part_frame(const Op1fFrame* now) OP1F_NAMED("save_mod_part_frame");
extern "C" void save_mod_part_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("save_mod_part_changed");
extern "C" void tape_sounds_part_frame(const Op1fFrame* now) OP1F_NAMED("tape_sounds_part_frame");
extern "C" void tape_sounds_part_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("tape_sounds_part_changed");
extern "C" unsigned tape_sounds_part_landing(unsigned* landed, unsigned* newest) OP1F_NAMED("tape_sounds_part_landing");

extern "C" const Op1fCard op1f_card_tape_recall OP1F_NAMED("op1f_card_tape_recall");

// Base 61's late paint call, as weak names: on base 58 to 60 their addresses are 0 and the note is painted from the
// frame function.
extern "C" const char op1f_late_1 OP1F_NAMED("op1f_late_1") __attribute__((weak));
extern "C" int op1f_late_join(const Op1fCard* card, Op1fLateFn fn) OP1F_NAMED("op1f_late_join") __attribute__((weak));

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

// The card's frame function: nothing when neither part has anything to do, then save mod's part, then tape sounds',
// then the note (joined to the late call once, where the base has it; else painted here).
extern "C" void tape_recall_frame(const Op1fFrame* now) OP1F_NAMED("tape_recall_frame");
extern "C" void tape_recall_frame(const Op1fFrame* now) {
    if (!now || now->bytes < (unsigned)FRAME_BYTES_LEAST) return;
    save_mod_part_frame(now);
    tape_sounds_part_frame(now);
    if (!note_late) note_late = &op1f_late_1 != 0 && &op1f_late_join != 0 && op1f_late_join(&op1f_card_tape_recall, tape_recall_late) == 1 ? 1u : 2u;
    if (note_late == 2u) note_paint(now);
}

// The keeps ask's `changed`: told to both parts, each taking what is its own.
extern "C" void tape_recall_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("tape_recall_changed");
extern "C" void tape_recall_changed(unsigned where, unsigned which, unsigned how) {
    save_mod_part_changed(where, which, how);
    tape_sounds_part_changed(where, which, how);
}
