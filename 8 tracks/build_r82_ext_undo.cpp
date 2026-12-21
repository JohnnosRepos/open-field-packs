// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// Step R82, the pack 8 tracks (version 23): tracks 5 to 8 go with the undo steps the base keeps while another tape is
// loaded.
//
// A base after base 82 (the mark op1f_tape_asks_1) loads a tape a pack asks for, and with the flag OP1F_TAPE_KEEP_UNDO
// it keeps the unit's undo steps of the tape left and puts them back when that tape is loaded again (the pack `scratch
// tape` asks it so). The unit's undo steps are eight records, each with the tape's map of tracks 1 to 4 and its clips.
// What 8 tracks keeps beside each of them is one table, op1f_ext_records[record] (8 tracks/build_b_storage.cpp): the map
// of tracks 5 to 8, 4 x 969 half-words, 7,752 bytes. The base cannot know it, so the pack says it here: the base calls
// op1f_ext_undo_take for each record of the tape left and op1f_ext_undo_put for each when they go back. The base's
// rules are the ones of its header beside op1f_tape_undo_part (rules 14 to 16 of the tapes asked for by a pack).
//
// Why nothing else has to be kept or told:
//   - the clips of tracks 5 to 8 stand in the unit's own records, which the base keeps (8 tracks/build_k_clips.cpp: the
//     store holds the clips of all eight tracks);
//   - the live record goes back only where it equals what the unit and this pack have just loaded (the base compares it,
//     the pack's table with it): so the chunk cache, the loop's buffers, the lanes, the mixer and the files, which all
//     follow the live record, are right as the load left them;
//   - every other use of the table reads it by the live record's number at that moment (EXT_MAP), and no pointer into it
//     is kept in this pack;
//   - the sums of the chunks (8 tracks/build_k_sums.cpp) are kept by chunk, not by record, and begin anew at each tape
//     load from the tape's file, which names the live record's chunks. A chunk only an undo step holds has no sum then,
//     as one of a tape of before the sums: its next whole read gives it one.
// The chunks of tracks 5 to 8 are marked as held in the unit's own bytes, a bit a record, as the unit marks its own, so
// the flag OP1F_TAPE_UNDO_CHUNKS is said: with it the base keeps a history whose records hold chunks that the unit's
// map does not name.
//
// The names are asked weakly and the record is this pack's own copy of the base's shape: on a base without the part
// nothing here is called, nothing is logged, and 8 tracks does what 22 does.
//
// Threads: op1f_ext_undo_frame on the display thread, from eight_tracks_frame (8 tracks/build_r4b_8_tracks_frame.cpp);
// take and put on the key thread, the tape's lock held, the display thread standing still. They copy by half-words: the
// table is one of half-words and need not lie on 4 bytes. Freestanding: nothing is divided, nothing of a runtime is
// called. The PC runs it with OP1F_HOST beside the storage unit itself (for tests this tree does not hold).

#include "build_r1_card.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef void (*LogFn)(int level, const char* file, int line, const char* format, ...);

enum {
    RECORDS = 8,                                     // the unit's undo records
    TRACKS = 4,                                      // tracks 5 to 8
    CHUNKS = 969,                                    // a track's half-words
    HALF_WORDS = TRACKS * CHUNKS,                    // 3,876: one record's
    EACH = HALF_WORDS * 2,                           // 7,752 bytes
    UNDO_CHUNKS = 1,                                 // the base's OP1F_TAPE_UNDO_CHUNKS
    FRAMES_FIRST = 64,                               // from the first try refused to the next, then twice as many each time
    FRAMES_MOST = 65536                              // up to this: a base that refuses writes a line each time
};

// The base's shape (Op1fTapeUndoPart, 20 bytes).
struct ExtUndoPart {
    unsigned bytes;                                  // sizeof
    unsigned each;                                   // what is kept for one record, a multiple of 4
    void (*take)(unsigned record, void* to);
    void (*put)(unsigned record, const void* from);
    unsigned flags;
};
static_assert(sizeof(void*) != 4 || sizeof(ExtUndoPart) == 20, "the base's part is 20 bytes");
static_assert((EACH & 3) == 0 && EACH == 7752, "a record of tracks 5 to 8 is 7,752 bytes");

extern "C" u16 op1f_ext_records[RECORDS][TRACKS][CHUNKS] OP1F_NAMED("op1f_ext_records");        // 8 tracks/build_b_storage.cpp
extern "C" const Op1fCard op1f_card_8_tracks OP1F_NAMED("op1f_card_8_tracks");                  // 8 tracks/build_r4c_8_tracks_card.s

#ifdef OP1F_HOST
extern "C" void mock_undo_log(int level, const char* file, int line, const char* format, ...);
extern "C" int mock_undo_part_there;                 // the PC run's stand-in for what the linker answers on the unit
extern "C" int op1f_tape_undo_part(const Op1fCard* card, const ExtUndoPart* part);
#define EXT_UNDO_LOG mock_undo_log
static int part_there() { return mock_undo_part_there; }
#else
extern "C" const unsigned __attribute__((weak)) op1f_tape_asks_1 OP1F_NAMED("op1f_tape_asks_1");
extern "C" int __attribute__((weak)) op1f_tape_undo_part(const Op1fCard* card, const ExtUndoPart* part) OP1F_NAMED("op1f_tape_undo_part");
#define EXT_UNDO_LOG ((LogFn)0x8c053a20u)            // log(level, file, line, fmt, ...), as the pack's frame calls it
static int part_there() { return &op1f_tape_asks_1 != 0 && &op1f_tape_undo_part != 0; }
#endif

static const char LOG_FILE[] = "../src/main/op1f_ext_undo.cpp";

// Undo record `record`'s table of tracks 5 to 8, out into `to`.
extern "C" void op1f_ext_undo_take(unsigned record, void* to) OP1F_NAMED("op1f_ext_undo_take");
extern "C" void op1f_ext_undo_take(unsigned record, void* to) {
    if (record >= (u32)RECORDS || to == 0) return;
    const u16* a = op1f_ext_records[record][0];
    u16* b = (u16*)to;
    for (u32 i = 0; i < (u32)HALF_WORDS; ++i) b[i] = a[i];
}

// And back.
extern "C" void op1f_ext_undo_put(unsigned record, const void* from) OP1F_NAMED("op1f_ext_undo_put");
extern "C" void op1f_ext_undo_put(unsigned record, const void* from) {
    if (record >= (u32)RECORDS || from == 0) return;
    const u16* a = (const u16*)from;
    u16* b = op1f_ext_records[record][0];
    for (u32 i = 0; i < (u32)HALF_WORDS; ++i) b[i] = a[i];
}

static const ExtUndoPart PART = { sizeof(ExtUndoPart), EACH, op1f_ext_undo_take, op1f_ext_undo_put, UNDO_CHUNKS };
static u32 held, wait, between;                      // the base holds it; the frames to the next try; from a try to the next

// Once a frame, from eight_tracks_frame: the part said to the base until it holds it, then never again.
extern "C" void op1f_ext_undo_frame() OP1F_NAMED("op1f_ext_undo_frame");
extern "C" void op1f_ext_undo_frame() {
    if (held || !part_there()) return;
    if (wait != 0) { --wait; return; }
    if (op1f_tape_undo_part(&op1f_card_8_tracks, &PART)) {
        held = 1;
        EXT_UNDO_LOG(3, LOG_FILE, 1, "ext undo: tracks 5 to 8 go with the undo steps the base keeps, %u bytes a step", (u32)EACH);
        return;
    }
    if (between < (u32)FRAMES_MOST) between = between ? between * 2 : (u32)FRAMES_FIRST;
    wait = between;                                  // refused, the base's line says why: an ask ran, or others hold the places
}
