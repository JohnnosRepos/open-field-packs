// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// Step R44, the pack 8 tracks (version 16): the tape tracks' levels from any number of packs at once. Before it one
// pack at a time shaped them, through the duck's names (op1f_duck_block_gains, op1f_duck_gain),
// which the loader gives to one pack only; those names keep working as before, and this way runs beside them.
//
// What a pack does to use it (the whole contract; nothing here is fitted to one pack):
//   * It declares the name op1f_track_gain_join weak, so that it still loads where 8 tracks does not run (the name is
//     0 there), and calls it through that name once, with a function of its own: from its frame function (the display
//     thread) is the usual place; any thread but the audio thread will do. op1f_track_gain_join(fn) answers 1 when fn
//     is on the list (joined now, or already), 0 when fn is 0 or the list is full (JOINS functions). There is no
//     leave: a pack with nothing to say leaves its gains full.
//   * 8 tracks calls fn(gains) on the audio thread once every block of 64 samples while the tape moves, before the
//     firmware reads the tape's block (on a stopped tape the firmware reads no block, and nothing is called; the
//     sidechain's notes, sidechain/build_r4b_duck.cpp, G2e): gains[0..7] are tracks 1 to 8, Q31, each 0x7fffffff (full,
//     as recorded) on entry. fn writes the gain it wants for a track in this block, from 0 (silent) to 0x7fffffff; one below 0 counts
//     as 0. A gain never raises a track. Every function is handed the same eight words, set full again before each call.
//   * In fn the audio thread's rules hold: no line logged, no float, no / or % but by powers of two, no 64-bit
//     arithmetic, no call of the base, of the firmware or of a runtime, no wait; a few hundred cycles at most. It reads
//     its own words (single words, where another thread writes them) and writes gains[0..7], nothing else of 8
//     tracks'. It keeps no pointer to gains past its return.
//   * 8 tracks multiplies the joined functions' gains, in the order they joined, into one gain per track; then tracks
//     1 to 4's into their hold-to-solo words, after the duck has multiplied its own in (the firmware's tape driver sets
//     those words full, or 0 for a track soloed out, every block, and its block read multiplies them into the tracks'
//     ramped gains), and tracks 5 to 8's into their gain in 8 tracks' mixer (8 tracks/build_b_play.cpp,
//     ext_gain_targets: volume, mute, the duck, this, the solo), which ramps to it within the block. A full gain is
//     multiplied into nothing: with no function joined, or every gain full, every word is 8 tracks 14's bit for bit.
//   * What is heard changes, and the album, which records what is heard; never what is recorded, lifted or dropped:
//     those read and write the tape's own data, which these gains never touch.
//
// The list: a joiner writes the function first and the count after, one word each, inside op1f_mask's section (so two
// joiners on two threads cannot take the same place); the audio thread reads the count once a block, then the
// functions below it, so it never sees a place not yet written. Nothing is ever taken off the list.
//
// Threads: op1f_track_gain_join on any thread but the audio thread; op1f_track_gains_block on the audio thread, from
// 8 tracks' read_block wrapper (8 tracks/build_b_play.cpp), which also reads op1f_track_gain in the same block.
// Freestanding: nothing is divided, nothing of a runtime is called. Compiled for the PC with OP1F_HOST (for tests
// this tree does not hold).
//
// The pack 8 tracks, version 25: a second list, whose gains may also raise a track above its recorded
// level, up to just under four times (+12 dB). The list above stays as it is, and gains can only lower there.
//
// What a pack does to use it (the whole contract; nothing here is fitted to one pack):
//   * It declares the name op1f_track_gain4_join weak and calls it as op1f_track_gain_join above: on any thread but
//     the audio thread, with a function of its own; the same answers (1 when fn is on the list, joined now or
//     already; 0 when fn is 0 or the list is full), a list of its own of JOINS functions, no leave. A pack hands its
//     function to one of the two lists, never both: to this one where 8 tracks offers it (the name not 0), else to
//     op1f_track_gain_join.
//   * 8 tracks calls fn(gains) on the audio thread once every block of 64 samples while the tape moves, after the
//     first list's functions and before the firmware reads the tape's block: gains[0..7] are tracks 1 to 8 in Q3.29,
//     each 0x20000000 (the track as recorded) on entry, set so again before each call. fn writes the gain it wants
//     for a track in this block, from 0 (silent) to 0x7fffffff (just under four times); one below 0 counts as 0.
//     The audio thread's rules above hold for fn, word for word.
//   * 8 tracks multiplies these functions' gains, in the order they joined, into one gain per track in Q3.29
//     (saturating at 0x7fffffff), then that with the first list's product: the track's whole gain. The part at or
//     under 0x20000000 goes where the first list's product goes (tracks 1 to 4: into their hold-to-solo words; tracks
//     5 to 8: into their gain in 8 tracks' mixer); the part above is the track's raise, which 8 tracks applies to
//     what the firmware has already made of the track, after its volume, pan, mute, solo and the lowering gains:
//       - tracks 1 to 4: right after the firmware's block read, in the frames the read wrote into each track's window
//         buffer, before they are played: each word becomes word x raise, saturating at full scale, ramped from the
//         last block's raise to this block's in the order the frames are played (forward or in reverse, as the tape
//         runs) across 64, 32 or 16 of them, the longest not over the frames the block moves over (16 below that),
//         then this block's;
//       - tracks 5 to 8: each sample after the track's gains in the mixer and before its peak, its share and the
//         sums: sample x raise, saturating, ramped from the last block's raise to this block's across the 64 samples.
//     A track whose raise is none in this block and in the last is not touched at all.
//   * What is heard changes, and the album with it; never what is recorded, lifted or dropped (as above).
//   * For a reader, beside op1f_track_gain (the part at or under full, Q31): op1f_track_gain4[0..7], each track's
//     whole gain in Q3.29 (0x20000000 while no function joined either list), written in the same place.
//   * With no function on this list every word written and every sample is 8 tracks 24's bit for bit.
//
// The raise as the block's other functions read it (8 tracks/build_b_play.cpp): op1f_track_raise[t] this block's,
// op1f_track_raise_was[t] the last block's, Q3.29, 0x20000000 for none; op1f_track_raised, bit t: track t + 1 raised
// in this block or the last. Written here only, on the audio thread, before the firmware's block read.

typedef unsigned int u32;
typedef int i32;

#ifndef OP1F_NAMED
#ifdef OP1F_HOST
#define OP1F_NAMED(x)
#else
#define OP1F_NAMED(x) asm(x)
#endif
#endif

enum {
    TRACKS = 8,                 // tracks 1 to 8, gains[0..7]
    STOCK_TRACKS = 4,           // tracks 1 to 4: the firmware's, through their hold-to-solo words
    JOINS = 8                   // how many functions may join
};

static const i32 FULL = 0x7fffffff;
static const i32 UNITY = 0x20000000;                     // 8 tracks 25: the track as recorded, in Q3.29

typedef void (*TrackGainFn)(i32* gains);

#ifdef OP1F_HOST
extern "C" volatile i32 mock_solo_words[STOCK_TRACKS];   // the PC run's stand-ins for stock's words and the base's mask
extern "C" unsigned mock_mask();
extern "C" void mock_unmask(unsigned was);
#define SOLO_WORDS mock_solo_words
#define MASK mock_mask
#define UNMASK mock_unmask
static inline i32 mult_t(i32 a, i32 b) {                  // the fraction multiply, truncated, for gains 0 to full
    return (i32)(((long long)a * (long long)b) >> 31);
}
static inline i32 shl2_s(i32 a) {                         // the shift left by 2, saturating
    long long v = (long long)a * 4;
    return v > 0x7fffffffLL ? 0x7fffffff : v < -0x80000000LL ? (i32)0x80000000u : (i32)v;
}
#else
#define SOLO_WORDS ((volatile i32*)0x11905aa8u)           // tracks 1-4's hold-to-solo words, Q31
extern "C" unsigned op1f_mask() OP1F_NAMED("op1f_mask");  // the base's (level 3): interrupts held, the earlier state answered
extern "C" void op1f_unmask(unsigned was) OP1F_NAMED("op1f_unmask");
#define MASK op1f_mask
#define UNMASK op1f_unmask
static inline i32 mult_t(i32 a, i32 b) {                  // R = Ra * Rb (T): fraction multiply, truncated, as build_b_play.cpp's
    i32 r;
    asm("%0 = %1 * %2 (T);" : "=d"(r) : "d"(a), "d"(b));
    return r;
}
static inline i32 shl2_s(i32 a) {                         // R = Ra << 2 (S): the shift left by 2, saturating
    i32 r;
    asm("%0 = %1 << 2 (S);" : "=d"(r) : "d"(a));
    return r;
}
#endif

static inline i32 mult4(i32 a, i32 b) {                   // 8 tracks 25: Q3.29 x Q3.29, 0 to 0x7fffffff, saturating
    return shl2_s(mult_t(a, b));
}

static TrackGainFn volatile joined[JOINS];                // the joined functions, in the order they joined
extern "C" volatile u32 op1f_track_gain_joins OP1F_NAMED("op1f_track_gain_joins");   // how many: written after the function
volatile u32 op1f_track_gain_joins;
extern "C" u32 op1f_track_gain_refused OP1F_NAMED("op1f_track_gain_refused");        // joins answered 0 (a full list, or no function)
u32 op1f_track_gain_refused;
extern "C" u32 op1f_track_gain_blocks OP1F_NAMED("op1f_track_gain_blocks");          // blocks in which the joined functions ran (audio thread)
u32 op1f_track_gain_blocks;
// This block's gain of each track, the joined functions' product, Q31; full while none joined. build_b_play.cpp
// multiplies tracks 5 to 8's into their mixer gain; tracks 1 to 4's are for a reader (the solo words carry them).
extern "C" i32 op1f_track_gain[TRACKS] OP1F_NAMED("op1f_track_gain");
i32 op1f_track_gain[TRACKS] = { FULL, FULL, FULL, FULL, FULL, FULL, FULL, FULL };
static i32 asked[TRACKS];                                 // the eight words a joined function is handed, full before each call

// 8 tracks 25: the second list, its words as the first list's, and the raise (the head's last paragraphs).
static TrackGainFn volatile joined4[JOINS];
extern "C" volatile u32 op1f_track_gain4_joins OP1F_NAMED("op1f_track_gain4_joins");
volatile u32 op1f_track_gain4_joins;
extern "C" u32 op1f_track_gain4_refused OP1F_NAMED("op1f_track_gain4_refused");
u32 op1f_track_gain4_refused;
extern "C" i32 op1f_track_gain4[TRACKS] OP1F_NAMED("op1f_track_gain4");                // each track's whole gain, Q3.29
i32 op1f_track_gain4[TRACKS] = { UNITY, UNITY, UNITY, UNITY, UNITY, UNITY, UNITY, UNITY };
extern "C" i32 op1f_track_raise[TRACKS] OP1F_NAMED("op1f_track_raise");                // this block's raise, Q3.29
i32 op1f_track_raise[TRACKS] = { UNITY, UNITY, UNITY, UNITY, UNITY, UNITY, UNITY, UNITY };
extern "C" i32 op1f_track_raise_was[TRACKS] OP1F_NAMED("op1f_track_raise_was");        // the last block's
i32 op1f_track_raise_was[TRACKS] = { UNITY, UNITY, UNITY, UNITY, UNITY, UNITY, UNITY, UNITY };
extern "C" u32 op1f_track_raised OP1F_NAMED("op1f_track_raised");                      // bit t: raised this block or the last
u32 op1f_track_raised;

// A pack's function joins the list (any thread but the audio thread). 1: on the list; 0: none given, or the list full.
extern "C" int op1f_track_gain_join(TrackGainFn fn) OP1F_NAMED("op1f_track_gain_join");
extern "C" int op1f_track_gain_join(TrackGainFn fn) {
    int answer = 0;
    unsigned was = MASK();
    if (fn) {
        u32 count = op1f_track_gain_joins;
        answer = 1;
        u32 k = 0;
        while (k < count && joined[k] != fn) ++k;
        if (k == count) {                                  // a new one: the function first, then the count
            if (count < (u32)JOINS) {
                joined[count] = fn;
                op1f_track_gain_joins = count + 1;
            } else {
                answer = 0;
            }
        }
    }
    if (!answer) ++op1f_track_gain_refused;
    UNMASK(was);
    return answer;
}

// 8 tracks 25: a pack's function joins the second list, as op1f_track_gain_join joins the first.
extern "C" int op1f_track_gain4_join(TrackGainFn fn) OP1F_NAMED("op1f_track_gain4_join");
extern "C" int op1f_track_gain4_join(TrackGainFn fn) {
    int answer = 0;
    unsigned was = MASK();
    if (fn) {
        u32 count = op1f_track_gain4_joins;
        answer = 1;
        u32 k = 0;
        while (k < count && joined4[k] != fn) ++k;
        if (k == count) {                                  // a new one: the function first, then the count
            if (count < (u32)JOINS) {
                joined4[count] = fn;
                op1f_track_gain4_joins = count + 1;
            } else {
                answer = 0;
            }
        }
    }
    if (!answer) ++op1f_track_gain4_refused;
    UNMASK(was);
    return answer;
}

// Audio thread, each block, from the read_block wrapper after the duck's gains and before stock's read: every joined
// function's gains multiplied, in the order they joined, into one gain a track; tracks 1-4's into their solo words.
// With no function joined it returns at once, and writes nothing. 8 tracks 25: then the second list's, into the same product
// where it lowers, into the raise where it raises.
extern "C" void op1f_track_gains_block() OP1F_NAMED("op1f_track_gains_block");
extern "C" void op1f_track_gains_block() {
    u32 count = op1f_track_gain_joins;                     // once: the functions below it are written
    u32 count4 = op1f_track_gain4_joins;                   // 8 tracks 25: the second list's, likewise
    if (count == 0 && count4 == 0) return;
    i32 product[TRACKS];
    for (u32 t = 0; t < (u32)TRACKS; ++t) product[t] = FULL;
    for (u32 k = 0; k < count; ++k) {
        TrackGainFn fn = joined[k];
        for (u32 t = 0; t < (u32)TRACKS; ++t) asked[t] = FULL;
        fn(asked);
        for (u32 t = 0; t < (u32)TRACKS; ++t) {
            i32 g = asked[t];
            if (g == FULL) continue;                       // full: nothing to multiply
            if (g < 0) g = 0;
            product[t] = product[t] == FULL ? g : mult_t(product[t], g);
        }
    }
    if (count4 == 0) {                                     // the first list alone: its words as 24 wrote them, and the whole gain
        for (u32 t = 0; t < (u32)TRACKS; ++t) op1f_track_gain4[t] = product[t] == FULL ? UNITY : product[t] >> 2;
    } else {
        i32 product4[TRACKS];
        for (u32 t = 0; t < (u32)TRACKS; ++t) product4[t] = UNITY;
        for (u32 k = 0; k < count4; ++k) {
            TrackGainFn fn = joined4[k];
            for (u32 t = 0; t < (u32)TRACKS; ++t) asked[t] = UNITY;
            fn(asked);
            for (u32 t = 0; t < (u32)TRACKS; ++t) {
                i32 g = asked[t];
                if (g == UNITY) continue;                  // as recorded: nothing to multiply
                if (g < 0) g = 0;
                product4[t] = product4[t] == UNITY ? g : mult4(product4[t], g);
            }
        }
        u32 raised = 0;
        for (u32 t = 0; t < (u32)TRACKS; ++t) {
            i32 g = product4[t];
            i32 p = product[t];
            i32 whole = p == FULL ? g : mult_t(g, p);      // Q3.29 x Q31: the whole gain, Q3.29
            i32 raise = UNITY;
            if (whole > UNITY) {                           // above the recorded level: a raise, and nothing lowers
                raise = whole;
                product[t] = FULL;
            } else if (g < UNITY) {                        // under: the second list's gain as a Q31 one, exactly
                product[t] = p == FULL ? g << 2 : mult_t(p, g << 2);
            } else if (g > UNITY) {                        // raised by one list, lowered by the other, under in all
                product[t] = whole == UNITY ? FULL : whole << 2;
            }                                              // at the recorded level: the first list's product as it is
            op1f_track_gain4[t] = whole;
            i32 was = op1f_track_raise[t];
            op1f_track_raise_was[t] = was;
            op1f_track_raise[t] = raise;
            if (was != UNITY || raise != UNITY) raised |= 1u << t;
        }
        op1f_track_raised = raised;
    }
    for (u32 t = 0; t < (u32)STOCK_TRACKS; ++t) {
        i32 p = product[t];
        if (p == FULL) continue;                           // the word stays as the writer and the duck left it
        i32 w = SOLO_WORDS[t];
        SOLO_WORDS[t] = w == FULL ? p : mult_t(w, p);      // after the duck's: its gain, then these
    }
    for (u32 t = 0; t < (u32)TRACKS; ++t) op1f_track_gain[t] = product[t];
    ++op1f_track_gain_blocks;
}
