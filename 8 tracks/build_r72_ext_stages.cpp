// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// Step R72, the pack 8 tracks: a stage for each tape track, from any number of packs at once, the way
// op1f_tape_gain_join (the base's, module/build_b56_tape_gain.cpp) takes the tracks' levels: each pack joins with its
// own card and a function, and 8 tracks times every call and switches off a stage that takes too long.
//
// What a pack does to use it (the whole contract; nothing here is fitted to one pack):
//   * It declares the name op1f_ext_stage_join weak, so that it still loads where 8 tracks does not run (the name is
//     0 there), and calls it through that name once, with its own card and a function of its own: from its frame
//     function (the display thread) is the usual place; any thread but the audio thread will do.
//     op1f_ext_stage_join(card, fn) answers 1 when fn is on the list (joined now, or already), 0 when card or fn is
//     0 or the list is full (JOINS functions). There is no leave: a pack with nothing to do returns at once.
//   * 8 tracks calls fn(shares) on the audio thread once every block of 64 samples, inside the tape mixer's call
//     (op1f_mixer_ext, build_b_play.cpp), after it has made tracks 5 to 8 and before it adds them into the sums. That
//     call only runs while the tape moves: with the tape stopped, no stage runs.
//       - shares is op1f_ext_share itself: tracks 5 to 8, 128 words each (64 left, then 64 right, Q31), each track's
//         share after its strip and the tape level; zeros for a track that added nothing. fn changes them in place.
//       - The tape's sums hold tracks 1 to 4 only, and tracks 1 to 4 still stand in the firmware's own per-track
//         buffers, after their strip and the tape level. fn may change those too; then it adds what it changed into
//         the sums itself.
//     Every joined function is called in turn, in the order they joined, on the same shares: each one gets what the
//     one before it left. 8 tracks then adds the four shares into the sums, track 5 first. So op1f_ext_share stays
//     exactly what went into the sums, the stages included, and a track whose stage still sounds (an echo's tail
//     after the track went quiet) counts as adding that block: its op1f_ext_share_at moves on.
//   * In fn the audio thread's rules hold: no line logged, no float, no / or % but by powers of two, no 64-bit
//     arithmetic, no call of the base, of the firmware or of a runtime, no wait. It keeps no pointer to shares past
//     its return.
//   * The time. The loader does not count a stage's cycles: they fall inside the tape mixer's call, the unit's own
//     tape. So 8 tracks times each call itself, from just before it to just after it, in the processor's cycles
//     (CYCLES, as the base times its stages; whatever interrupts the unit served meanwhile is included). A call that
//     takes more than STAGE_CYCLES_OFF (290,000, the base's own OP1F_STAGE_CYCLES_OFF) switches its stage off until
//     the next start: it is not called again, tracks 5 to 8 play on without it (the stages after it still run), and
//     8 tracks' frame says so on the log by its pack's name, once. What that call left in the shares stays: the
//     block is not done again.
//   * With no function joined, 8 tracks adds tracks 5 to 8 as 21 does, bit for bit.
//
// What other packs may read (declared weak, read on any thread, written only here):
//   * op1f_ext_stage_joins: how many functions joined; places 0 to that count - 1 below are written.
//   * op1f_ext_stage_card[k]: the card of the pack whose function joined at place k (its name at card->name).
//   * op1f_ext_stage_cycles[k]: the cycles of place k's call in the last block it was called in, 0 before its first.
//   * op1f_ext_stage_most[k]: the most cycles one call of place k took since the start.
//   * op1f_ext_stage_off: bit k set when place k was switched off (and is no longer called).
//   They stand beside op1f_ext_share (build_b_play.cpp): a block's numbers are written as its stages run, before the
//   shares go into the sums.
//
// The list: a joiner writes the card and the function first and the count after, one word each, inside op1f_mask's
// section (so two joiners on two threads cannot take the same place); the audio thread reads the count once a block,
// then the functions below it, so it never sees a place not yet written. Nothing is ever taken off the list.
//
// Threads: op1f_ext_stage_join on any thread but the audio thread; op1f_ext_stages_block on the audio thread, from
// op1f_mixer_ext; op1f_ext_stages_frame on the display thread, from 8 tracks' frame (build_r4b_8_tracks_frame.cpp):
// the log lines, which the other two may not write. Freestanding: nothing is divided, nothing of a runtime is called.

#include "build_r1_card.h"

typedef unsigned int u32;
typedef int i32;
typedef void (*LogFn)(int level, const char* file, int line, const char* format, ...);

enum {
    JOINS = 8,                  // how many functions may join
    STAGE_CYCLES_OFF = 290000   // a call longer than this switches its stage off (the base's OP1F_STAGE_CYCLES_OFF)
};

typedef void (*ExtStageFn)(i32* shares);

#ifdef OP1F_HOST
extern "C" unsigned mock_mask();
extern "C" void mock_unmask(unsigned was);
extern "C" u32 mock_cycles();
extern "C" void mock_log(int level, const char* file, int line, const char* format, ...);
#define MASK mock_mask
#define UNMASK mock_unmask
#define STOCK_LOG mock_log
static inline u32 cycles() { return mock_cycles(); }
#else
extern "C" unsigned op1f_mask() OP1F_NAMED("op1f_mask");  // the base's (level 3): interrupts held, the earlier state answered
extern "C" void op1f_unmask(unsigned was) OP1F_NAMED("op1f_unmask");
#define MASK op1f_mask
#define UNMASK op1f_unmask
#define STOCK_LOG ((LogFn)0x8c053a20u)                    // log(level, file, line, fmt, ...), as 8 tracks' frame calls it
static inline u32 cycles() {                              // the processor's cycle counter, low word (wraps: differences hold)
    u32 c;
    __asm__ volatile("%0 = CYCLES;" : "=d"(c));
    return c;
}
#endif

static const char LOG_FILE[] = "../src/main/op1f_ext_stages.cpp";

static ExtStageFn volatile joined[JOINS];                 // the joined functions, in the order they joined
extern "C" const Op1fCard* volatile op1f_ext_stage_card[JOINS] OP1F_NAMED("op1f_ext_stage_card");   // whose function, by place
const Op1fCard* volatile op1f_ext_stage_card[JOINS];
extern "C" volatile u32 op1f_ext_stage_joins OP1F_NAMED("op1f_ext_stage_joins");     // how many: written after the function
volatile u32 op1f_ext_stage_joins;
extern "C" volatile u32 op1f_ext_stage_cycles[JOINS] OP1F_NAMED("op1f_ext_stage_cycles");   // the last call's cycles, by place
volatile u32 op1f_ext_stage_cycles[JOINS];
extern "C" volatile u32 op1f_ext_stage_most[JOINS] OP1F_NAMED("op1f_ext_stage_most");       // the most one call took, by place
volatile u32 op1f_ext_stage_most[JOINS];
extern "C" volatile u32 op1f_ext_stage_off OP1F_NAMED("op1f_ext_stage_off");               // bit k: place k switched off
volatile u32 op1f_ext_stage_off;
extern "C" u32 op1f_ext_stage_refused OP1F_NAMED("op1f_ext_stage_refused");          // joins answered 0 (a full list, or no card or function)
u32 op1f_ext_stage_refused;
extern "C" u32 op1f_ext_stage_blocks OP1F_NAMED("op1f_ext_stage_blocks");            // blocks in which the joined functions ran (audio thread)
u32 op1f_ext_stage_blocks;
static volatile u32 off_cycles[JOINS];                    // the call that switched place k off: its cycles, for the line
static u32 told_joined, told_off, told_full;              // the frame's: places whose join and switch-off were logged, refusals logged

// A pack's function joins the list (any thread but the audio thread). 1: on the list; 0: no card or function given,
// or the list full.
extern "C" int op1f_ext_stage_join(const Op1fCard* card, ExtStageFn fn) OP1F_NAMED("op1f_ext_stage_join");
extern "C" int op1f_ext_stage_join(const Op1fCard* card, ExtStageFn fn) {
    int answer = 0;
    unsigned was = MASK();
    if (card && fn) {
        u32 count = op1f_ext_stage_joins;
        answer = 1;
        u32 k = 0;
        while (k < count && joined[k] != fn) ++k;
        if (k == count) {                                  // a new one: the card and the function first, then the count
            if (count < (u32)JOINS) {
                op1f_ext_stage_card[count] = card;
                joined[count] = fn;
                op1f_ext_stage_joins = count + 1;
            } else {
                answer = 0;
            }
        }
    }
    if (!answer) ++op1f_ext_stage_refused;
    UNMASK(was);
    return answer;
}

// Audio thread, each block, from op1f_mixer_ext: the first count joined functions, in the order they joined, on the
// shares, each call timed; a place switched off is passed over. count is the number op1f_mixer_ext read at the start
// of its call (the functions below it are written).
extern "C" void op1f_ext_stages_block(u32 count, i32* shares) OP1F_NAMED("op1f_ext_stages_block");
extern "C" void op1f_ext_stages_block(u32 count, i32* shares) {
    u32 off = op1f_ext_stage_off;
    for (u32 k = 0; k < count; ++k) {
        if (off & (1u << k)) continue;
        const u32 from = cycles();
        joined[k](shares);
        const u32 took = cycles() - from;
        op1f_ext_stage_cycles[k] = took;
        if (took > op1f_ext_stage_most[k]) op1f_ext_stage_most[k] = took;
        if (took > (u32)STAGE_CYCLES_OFF) {                // too long: never called again until the next start
            off_cycles[k] = took;
            off |= 1u << k;
            op1f_ext_stage_off = off;
        }
    }
    ++op1f_ext_stage_blocks;
}

// The pack's name at place k, closed with a zero (a card's 16 bytes need not hold one), for the line.
static const char* name_of(u32 k, char* out) {
    const Op1fCard* card = op1f_ext_stage_card[k];
    u32 i = 0;
    if (card) for (; i < 16 && card->name[i]; ++i) out[i] = card->name[i];
    if (!i) out[i++] = '?';
    out[i] = 0;
    return out;
}

// Display thread, once a frame, from 8 tracks' frame: a line for each join, each switch-off and the first refusal.
extern "C" void op1f_ext_stages_frame() OP1F_NAMED("op1f_ext_stages_frame");
extern "C" void op1f_ext_stages_frame() {
    char name[17];
    const u32 count = op1f_ext_stage_joins;
    for (u32 k = 0; k < count; ++k) {
        if (!(told_joined & (1u << k))) {
            told_joined |= 1u << k;
            STOCK_LOG(3, LOG_FILE, 1, "ext stage: '%s' joined (%u of %u)", name_of(k, name), k + 1, (u32)JOINS);
        }
    }
    const u32 off = op1f_ext_stage_off & ~told_off;
    for (u32 k = 0; k < (u32)JOINS; ++k) {
        if (!(off & (1u << k))) continue;
        told_off |= 1u << k;
        STOCK_LOG(2, LOG_FILE, 2, "ext stage: '%s' switched off until the next start: one call took %u cycles, more than %u; tracks 5 to 8 play on without it",
                  name_of(k, name), off_cycles[k], (u32)STAGE_CYCLES_OFF);
    }
    if (op1f_ext_stage_refused && !told_full) {
        told_full = 1;
        STOCK_LOG(2, LOG_FILE, 3, "ext stage: a join refused (no card or function, or the list full at %u)", (u32)JOINS);
    }
}
