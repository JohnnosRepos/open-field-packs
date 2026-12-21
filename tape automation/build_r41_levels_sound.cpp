// The pack tape automation (`levels` until version 8): its audio-thread unit. Each block it turns the tape's place
// into a gain for each of the eight tape tracks (build_r41_levels_marks.cpp's levels_level8_fast, levels_level8's answer
// found faster, and levels_gain on the table levels_live names).
//
// Version 4: the gains go through 8 tracks 16's join (its 8 tracks/build_r44_track_gains.cpp, whose head
// comment is the contract), beside the sidechain's duck, so that levels and sidechain run together:
//
//   * levels_sound_join, on the display thread (levels_frame calls it once, at its first frame), hands 8 tracks the
//     function levels_track_gains through op1f_track_gain_join, which it declares weak: without 8 tracks 16 or later
//     the name is 0, the pack loads all the same, nothing is joined and the marks change no sound;
//   * 8 tracks calls levels_track_gains on the audio thread once every block of 64 samples while the tape moves,
//     before the firmware reads the block, with eight words set full (Q31, 0x7fffffff); it writes this block's gain of
//     each track there, from the tape's place, and nothing else of 8 tracks'. 8 tracks multiplies them into tracks
//     1-4's hold-to-solo words and tracks 5-8's mixer gains, after the duck's (a full gain changes nothing).
//
// Version 10: the sound without 8 tracks too, through base 56's join of the stock four tracks' gains
// (op1f_tape_gain_join(card, fn), its mark op1f_tape_gain_1): it takes the pack's own card first (levels_sound_join is
// handed it by the page), then the function, and answers 1 when the function is on its list (now or already), 0 when
// the card or the function is 0 or its list of 8 is full. The function's contract is 8 tracks' (eight words, Q31, full
// on entry, every 64-sample block while the tape moves), of which the base multiplies words 1 to 4 into the stock
// hold-to-solo words and reads nothing of words 5 to 8. 8 tracks' join keeps its one argument, op1f_track_gain_join(fn).
// levels_sound_join takes 8 tracks' name where it is offered, exactly as version 9; only where it is absent, it looks
// for the base's mark and then joins the base's; never both (8 tracks' offered but full, the base's is not tried). The
// same function, levels_track_gains, goes to either. All three names are taken weak: the pack loads on any base, with or without 8 tracks. Its answer says which
// (build_r41_levels.h's LEVELS_JOIN_*): 0 neither offered, 1 joined 8 tracks', 2 joined the base's, 3 8 tracks'
// offered but full, 4 the base's offered but full.
//
// Versions 1 to 3 stood in sidechain's place: they defined the names 8 tracks calls for the duck (op1f_duck_block_gains,
// op1f_duck_gain), which the loader gives to one pack only, so sidechain was left out while levels ran, and they wrote
// the hold-to-solo words themselves. This version defines none of the duck's names and never touches those words.
//
// Version 15: levels from 0 to 200, 100 the track as recorded, 200 twice the signal. A level above 100 is
// heard only through a join that can raise a track: 8 tracks 25's op1f_track_gain4_join (all eight tracks) where it is
// offered, else, with no 8 tracks, the base's op1f_tape_gain4_join (its mark op1f_tape_gain4_1; tracks 1 to 4). Their
// function, levels_track_gains4, writes levels_gain29's whole gain, Q3.29 (0x20000000 as recorded); the contract is
// the elder joins' with those words (8 tracks/build_r44_track_gains.cpp). Where neither is offered, levels_sound_join
// takes the elder joins as version 14 did, with levels_track_gains, whose Q31 gains stop at the track as recorded: a
// level above 100 is heard there as 100. All six names are taken weak.
//
// Written straight for OS 1.7.3. Audio thread (levels_track_gains, levels_track_gains4): nothing logged, no floats, nothing divided, no
// 64-bit arithmetic, no call of the base, the firmware or a runtime (it calls the marks unit's levels_level8_fast and
// levels_gain, this pack's own plain code). Its worst case, 128 marks: for each of the 8 tracks a binary search of at
// most 8 turns and, inside a fade, a divide of 16 turns (versions 1 to 3 read the whole table for each track, 8 x 128
// turns, and divided in 32); a track before the first mark's or after the last's costs two looks, an empty table one.

#include "build_r41_levels.h"

typedef int i32;
typedef unsigned int u32;

// Where our code meets OS 1.7.3:
#define POSITION64 (*(volatile i32*)0x11905a18u)       // the tape's place, in 1/64 frames

static const u32 FRAMES_MOST = LEVELS_TICKS * LEVELS_TICK;   // a place at or past this is held to 0

// What the audio thread and the display thread share (build_r41_levels.h). All zero: count 0, no marks, full level.
LevelsTable levels_tables[2];
volatile unsigned int levels_live;
volatile unsigned int levels_blocks;
volatile int levels_gain_now[LEVELS_TRACKS];
volatile unsigned int levels_frame_now;

// 8 tracks 16 (8 tracks/build_r44_track_gains.cpp): optional, so the pack loads without it; 0 there.
extern "C" int __attribute__((weak)) op1f_track_gain_join(void (*fn)(int* gains)) asm("op1f_track_gain_join");
// Version 10: base 56's join and its mark, declared here by the names they link by, the pinned header not having them
// yet; optional, so the pack loads on base 55 and older (0 there).
// Base 56's header gives the card as `const Op1fCard*` (this unit does not include that header).
extern "C" int __attribute__((weak)) op1f_tape_gain_join(const void* card, void (*fn)(int* gains)) asm("op1f_tape_gain_join");
extern "C" const char __attribute__((weak)) levels_tape_gain_mark asm("op1f_tape_gain_1");
// Version 15: the joins that can raise a track, 8 tracks 25's and the base's (its mark first); optional, 0 where absent.
extern "C" int __attribute__((weak)) op1f_track_gain4_join(void (*fn)(int* gains)) asm("op1f_track_gain4_join");
extern "C" int __attribute__((weak)) op1f_tape_gain4_join(const void* card, void (*fn)(int* gains)) asm("op1f_tape_gain4_join");
extern "C" const char __attribute__((weak)) levels_tape_gain4_mark asm("op1f_tape_gain4_1");

// Audio thread, from 8 tracks (or, version 10, the base) once a block while the tape moves: this block's gain of each
// track from the tape's place, into gains[0..7] (each full on entry), and nowhere else of the caller's. Through the
// base, words 5 to 8 are written as the contract allows and read by nobody: tracks 5 to 8 are not played.
extern "C" void levels_track_gains(i32* gains) asm("levels_track_gains");
extern "C" void levels_track_gains(i32* gains) {
    const LevelsTable* table = &levels_tables[levels_live & 1u];
    i32 place = POSITION64;
    u32 frame = place < 0 ? 0u : (u32)place >> 6;
    if (frame >= FRAMES_MOST) frame = 0;
    for (int t = 0; t < LEVELS_TRACKS; ++t) {
        i32 gain = levels_gain(levels_level8_fast(table, t, frame));
        gains[t] = gain;
        levels_gain_now[t] = gain;
    }
    levels_frame_now = frame;
    levels_blocks = levels_blocks + 1u;
}

// Version 15, audio thread, from 8 tracks' or the base's gain4 list once a block while the tape moves: this block's
// whole gain of each track, Q3.29 (0x20000000 as recorded, up to 0x40000000 at level 200), into gains[0..7] (each
// 0x20000000 on entry), and nowhere else of the caller's. levels_gain_now keeps the Q31 part (at most full), as the
// elder function's, for a reader that shows it.
extern "C" void levels_track_gains4(i32* gains) asm("levels_track_gains4");
extern "C" void levels_track_gains4(i32* gains) {
    const LevelsTable* table = &levels_tables[levels_live & 1u];
    i32 place = POSITION64;
    u32 frame = place < 0 ? 0u : (u32)place >> 6;
    if (frame >= FRAMES_MOST) frame = 0;
    for (int t = 0; t < LEVELS_TRACKS; ++t) {
        u32 level8 = levels_level8_fast(table, t, frame);
        gains[t] = levels_gain29(level8);
        levels_gain_now[t] = levels_gain(level8);
    }
    levels_frame_now = frame;
    levels_blocks = levels_blocks + 1u;
}

// Display thread, once: version 15's levels_track_gains4 joined to 8 tracks' gain4 list where its name is offered,
// else to 8 tracks' elder list (levels_track_gains) where that name is, else, with no 8 tracks, to the base's gain4
// list where its mark and name are offered, else to the base's elder one (version 10) where its mark is; with `card`,
// the pack's own card the page hands, for the base's joins alone; one join only, a full list not followed by another.
// Answers which (LEVELS_JOIN_*, build_r41_levels.h).
unsigned int levels_sound_join(const void* card) {
    if (&op1f_track_gain4_join != 0)
        return op1f_track_gain4_join(levels_track_gains4) == 1 ? LEVELS_JOIN_EIGHT4 : LEVELS_JOIN_EIGHT4_FULL;
    if (&op1f_track_gain_join != 0)
        return op1f_track_gain_join(levels_track_gains) == 1 ? LEVELS_JOIN_EIGHT : LEVELS_JOIN_EIGHT_FULL;
    if (&levels_tape_gain4_mark != 0 && &op1f_tape_gain4_join != 0)
        return op1f_tape_gain4_join(card, levels_track_gains4) == 1 ? LEVELS_JOIN_BASE4 : LEVELS_JOIN_BASE4_FULL;
    if (&levels_tape_gain_mark == 0 || &op1f_tape_gain_join == 0) return LEVELS_JOIN_NONE;
    return op1f_tape_gain_join(card, levels_track_gains) == 1 ? LEVELS_JOIN_BASE : LEVELS_JOIN_BASE_FULL;
}
