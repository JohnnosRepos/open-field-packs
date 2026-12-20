// The sounds part of the pack `tape recall` (until 2026-12-06 the pack `tape sounds`, version 2), for OS 1.7.3 under
// base 58, the base whose mark is op1f_sounds_2 (level 7). Each tape gets an id N, kept with the tape as the member tape_sounds of its file ({"id":N,"version":1}). While
// the setting PER TAPE is on (the unit's settings, under PACKS; on from the start), the sixteen sounds of the synth and
// drum slots belong to one tape, the owner, and live where the unit keeps its sounds. Every other tape's set lies in
// the pack's hidden folder as t<N>/: synth_slots.json, drum_slots.json and the recordings synth_K.raw, drum_K.raw,
// with a marker t<N>.set beside the folder once the set is whole. A switch moves files, never copies them in the
// frame: the owner's two set files written, its recordings given into its folder by rename, then the loaded tape's
// sixteen loaded with their recordings taken by rename (or, for a tape with no set of its own, the owner's copied back
// through the base's op1f_sound_load). A switch is journaled in state_a.txt and state_b.txt (below) before its
// first rename, and a start finishes it.
//
// It uses the base's calls alone (op1f_sound_load for version 1's files; base 58's op1f_sound_set_save,
// op1f_sound_give and op1f_sound_set_load; the tape's value, the setting, the folder's files; for the tidy base 79's
// op1f_tape_place, op1f_folders, op1f_list_in, op1f_remove_folder and names <sub>/<file>) and
// names no place of the firmware but the file calls of the tidy's look (tape recall 8). Everything happens in the frame function, on the display thread, at most one call
// that writes on a file a frame (a set save, a marker written or removed, a file removed, or one write of the journal;
// or four gives), so that the long ones stand alone in their frames (a drum set save took 87 to 135 ms on an emulated
// unit with the unit's timing, a journal write about 4); `changed` only records bits. Its own state
// is the journal, two files of the same folder written in turn, state_a.txt and state_b.txt, each one line:
//   3 <seq> <owner> <next> <copy_to> <copy_from> <seen> <fresh> <fresh_was> <step> <from> <to> <src> <how> <given> <owed> <guard> <check>
// seq: one more at each write (the newer valid file counts); check: a hash of seq and the fifteen words between.
// owner: the id whose sounds the slots hold (0 nobody); next: the next id to give; copy_to, copy_from: a tape just
// copied and the id of its original; seen: the id of the last tape read; fresh, fresh_was: an id just given and what
// the tape read before it (version 1's words). The switch: step (0 none, 1 SAVE, 2 GIVE, 3 LOAD), from (the tape
// whose sounds leave the slots), to (the tape they go to, 0 nobody), src (where LOAD takes them from), how (0 not
// decided, 1 its own set taken, 2 a set copied by the jobs, 3 version 1's files) and given (the slots of the step's
// gives done). owed: the owner's slots whose own sound was not taken by its LOAD (asked again; no switch away
// before). guard: after a start that found no valid journal, the ids below it are not given the slots unless their
// set is marked. Every write is made twice (the second into the other file) before the step's next call.
// Version 1's state.txt (and version 2's) is read whenever neither journal file is valid, then removed once the journal is on disk twice. At most one
// journal write a frame. given: in GIVE the slots given, in LOAD the slots done (taken, copied, or loaded by his own hand).
//
// All of the pack's mutable state is in `ts`, whose all-zero value is its state at power-on.
//
// Since tape recall 5 (2026-12-06) this is one part of the pack `tape recall`: its card is that pack's
// (op1f_card_tape_recall, tape_recall.cpp), whose frame and changed functions call tape_sounds_part_frame and
// tape_sounds_part_changed below. The key tape_sounds and the folder are as in tape sounds 2; the setting PER TAPE is
// kept by the base under the pack's name, now tape recall's (on from the start).
//
// Tape recall 7 adds the tidy (below, "the tidy"): once a start, on base 79 (the marks op1f_tapes_1 and
// op1f_sub_folders_1, taken as weak names), the sets of ids that no tape on the unit holds and the journal does not
// name are removed (a deleted tape's set was never removed before). On an older base the pack is tape recall 6.
//
// Tape recall 8: a set is removed only when no other file on the unit names its id either. A pack may hold tapes beside
// the unit's eight places, as files of its own; version 7 took their sets for a deleted tape's ("the look", below).
//
// Tape recall 9 (base 83): a tape that stands beside another one (tape_recall_aside, tape_recall.cpp) is no tape to this
// part: no id read, given or set, no switch. `tape` stays the last ordinary tape loaded, the one whose sounds play or are
// on their way, so that a switch under way ends for that tape, the setting PER TAPE turned on or off counts for it, the
// way back to it is no switch and the way to a third tape is one from the owner. A start on such a tape takes it from
// the journal (`seen`). Once it stands aside no more while loaded, it is read as if just loaded.

#include "build_r6e_card.h"

typedef unsigned int u32;

// Base 58's calls (level 7, mark op1f_sounds_2) are declared in its header, and required: under a base without the
// mark the loader leaves the pack out. The pack tests for that part of the base by the mark alone (read in the frame),
// never by a base's number.
#if defined(OP1F_HOST)
// For the part's PC test alone, which reads the mark through a pointer of its own and names the take flag by its
// earlier name.
extern "C" const unsigned op1f_sounds_2;
enum { SOUND_TAKE_FILE = OP1F_SOUND_TAKE_FILE };
#endif

// Base 79's tapes on the unit and sub folders, as weak names: on an older base the marks' addresses are 0 and none of
// these is called (the tidy is left out).
extern "C" const unsigned op1f_tapes_1 OP1F_NAMED("op1f_tapes_1") __attribute__((weak));
extern "C" const unsigned op1f_sub_folders_1 OP1F_NAMED("op1f_sub_folders_1") __attribute__((weak));
extern "C" int op1f_tape_place(const Op1fCard* card, unsigned place, const char* key, Op1fTapePlace* out, char* text, unsigned room)
    OP1F_NAMED("op1f_tape_place") __attribute__((weak));
extern "C" int op1f_folders(const Op1fCard* card, unsigned folder, char* names, unsigned room) OP1F_NAMED("op1f_folders") __attribute__((weak));
extern "C" int op1f_list_in(const Op1fCard* card, unsigned folder, const char* sub, char* names, unsigned room) OP1F_NAMED("op1f_list_in")
    __attribute__((weak));
extern "C" int op1f_remove_folder(const Op1fCard* card, unsigned folder, const char* sub) OP1F_NAMED("op1f_remove_folder") __attribute__((weak));

// The look's calls on files that are not the pack's own (the base's file calls answer for a pack's own folders alone):
// the firmware's, each as open-field's base meets it (module/build_r2_folders.cpp, module/build_b68_read_part.cpp). They
// only list and read.
#if !defined(OP1F_HOST)                                   // the part's PC test defines its own
typedef void* (*DirOpenFn)(const char* path);             // 0 when the folder cannot be opened
typedef const char* (*DirNextFn)(void* dir);              // an entry, its name at DIR_NAME_AT; 0 at the end
typedef int (*DirCloseFn)(void* dir);
typedef int (*IsFolderFn)(const char* path);              // not 0 for a path that opens as a folder
typedef int (*FileSizeFn)(const char* path);              // -1 when there is no file
typedef int (*FileOpenFn)(const char* path, const char* mode);   // a descriptor, negative on a failure
typedef int (*FileSeekFn)(int descriptor, u32 low, u32 high, int from);   // from 0 the start: the new place's low word
typedef int (*FileReadFn)(void* buffer, int size, int count, int descriptor);   // the count read
typedef int (*FileCloseFn)(int descriptor);
#define LOOK_DIR_OPEN ((DirOpenFn)0x8c051e28u)
#define LOOK_DIR_NEXT ((DirNextFn)0x8c0a4bd0u)
#define LOOK_DIR_CLOSE ((DirCloseFn)0x8c0a57d4u)
#define LOOK_IS_FOLDER ((IsFolderFn)0x8c052054u)
#define LOOK_FILE_SIZE ((FileSizeFn)0x8c051f9cu)
#define LOOK_FILE_OPEN ((FileOpenFn)0x8fc8a9d8u)
#define LOOK_FILE_SEEK ((FileSeekFn)0x8c0a3630u)
#define LOOK_FILE_READ ((FileReadFn)0x8fc8a9a8u)
#define LOOK_FILE_CLOSE ((FileCloseFn)0x8fc8a994u)
#define LOOK_READ_MODE ((const char*)0x848daec0u)         // the firmware's own "rb", which its open compares the mode with
#endif

static const char LOG_FILE[] = "packs/tape_sounds.cpp";
static const char KEPT[] = "tape_sounds";                 // the member of the tape's file (the keeps ask's key)
static const char STATE_FILE[] = "state.txt";             // versions 1 and 2: read once, then removed
static const char* const JOURNAL[2] = { "state_a.txt", "state_b.txt" };

extern "C" const Op1fCard op1f_card_tape_recall OP1F_NAMED("op1f_card_tape_recall");
extern "C" unsigned tape_recall_aside(void) OP1F_NAMED("tape_recall_aside");   // tape_recall.cpp: 0 in any frame of a base before 83

enum {
    FOLDER = 0,                 // the card's one folder, hidden
    OPTION_PER_TAPE = 0,        // the options ask's one option
    FRAME_BYTES = 36,           // what the frame must hand: `disk` (level 3)
    SETTLE_MS = 3000,           // no step before this, after the first frame (the disk mode's time left out)
    LATE_MS = 60000,            // a line once after this; SAVE with PER TAPE off given up; LOAD's wait ended
    LINES_MOST = 64,            // lines a start
    SLOTS = 16,                 // 0 to 7 the synth slots, 8 to 15 the drum slots
    ALL_SLOTS = 0xffff,
    GIVES_A_FRAME = 4,          // renames a frame (GIVE): all sixteen sounds in about nine seconds on a unit
    TEXT_ROOM = 96,             // the tape's value
    FILE_ROOM = 240,            // a journal line: eighteen words
    WORDS = 15,                 // the journal's words between seq and check
    V2_WORDS = 12,              // version 2's state.txt
    V1_WORDS = 9,               // version 1's
    RETAKE_MS = 10000,          // an owed slot's TAKE asked again after this
    RETAKE_TRIES = 3,           // asks queued and never told before an owed slot is dropped
    SAID_ROOM = 160,            // the slots of a line
    SAID_MOST = 60,             // where that list stops, so that a line stays under 220 characters
    NAME_ROOM = 32,             // t, ten digits, /, synth_slots, the end
    PROBE_ROOM = 16,            // a marker's text, and what a read of the decision takes
    LIST_ROOM = 32768,          // the folder's names, read when state.txt is missing
    FAULTS_SAID = 4,
    STATE_VERSION = 3,
    KEPT_VERSION = 1,
    ID_MOST = 0x7fffffff,       // a value's whole numbers are 32-bit signed
    CLEAN_NAMES = 32,           // version 1's names of a tape: sixteen .json and sixteen .raw
    TIDY_MS = 10000,            // the tidy not before this (live)
    PLACES = 8,                 // the unit's tape places
    TIDY_MOST = 64,             // sets removed at most a start
    JOURNAL_IDS = 11,           // journal_ids()
    USED_ROOM = 24,             // the ids in use: eight places and the journal's eleven
    PATH_MOST = 80,             // base 79: a name with a sub folder
    PATH_ROOM = 96,
    // The look (tape recall 8). ts.list in three parts: the names of the folder looked through, the folders still to
    // look through, the piece of a file just read.
    LOOK_NAMES = 16384,
    LOOK_FOLDERS = 8192,
    LOOK_PIECE = LIST_ROOM - LOOK_NAMES - LOOK_FOLDERS,
    LOOK_OVER = 256,            // a piece begins this far before the last one's end: a value is whole in one of them
    LOOK_PATH = 320,            // a path: a name on the disk has at most 255 characters
    LOOK_A_FRAME = 8,           // names passed over a frame (a folder listed or a piece read ends the frame)
    LOOK_LARGE = 1 << 20,       // a file not named .json is read up to this size
    DIR_NAME_AT = 11
};
static_assert((int)LOOK_PIECE == 8192 && (int)LOOK_OVER > (int)TEXT_ROOM + 64, "the look's parts of ts.list");

// The tidy's phases, and the parts of a set's removal.
enum { TIDY_WAIT = 0, TIDY_READ = 1, TIDY_FOLDERS = 2, TIDY_FILES = 3, TIDY_LOOK = 4, TIDY_REMOVE = 5, TIDY_DONE = 6 };
enum { PART_MARK = 0, PART_LIST = 1, PART_NAMES = 2, PART_V1 = 3, PART_FOLDER = 4 };
enum { HAS_FOLDER = 1, HAS_MARK = 2 };

enum { STEP_NONE = 0, STEP_SAVE = 1, STEP_GIVE = 2, STEP_LOAD = 3 };
enum { HOW_NONE = 0, HOW_TAKE = 1, HOW_COPY = 2, HOW_V1 = 3 };

static struct {
    volatile u32 told;                          // tape_sounds_part_changed's bits for the tape (1 << how)
    volatile u32 last_load;                     // the later tape load told: OP1F_KEPT_LOADED or OP1F_KEPT_MADE
    volatile u32 loaded;                        // slots told OP1F_KEPT_LOADED (bit i: synth i, drum i - 8)
    volatile u32 picked[2];                     // per instrument the slot last told loaded or its engine changed, + 1
    u32 started, last_ms, last_disk;            // the frames seen
    u32 live;                                   // ms since the first frame, the disk mode's time left out
    u32 state_read, said_read, said_list;       // state.txt read (after the settle); a read or list fault said once
    u32 owner, next, copy_to, copy_from, seen, fresh, fresh_was, step, from, to, src, how, given, owed, guard;   // the journal's words
    u32 put[WORDS], put_version;                // the words as the newer journal file holds them (version 3 once written)
    u32 seq, turn, echo;                        // the newer file's seq, the file to write next, the other file behind
    u32 write_failed, wrote, gave, filed;       // in this frame: a write failed (again at the next), one landed, gives made, another write
    u32 old_state, retaking, retake_at, retake_asked, said_guard;   // state.txt to remove; owed slots asked again
    u32 retake_tries[SLOTS];                    // per owed slot: its asks queued and not told
    u32 tape;                                   // the id of the tape loaded (one aside: of the last ordinary one), 0 not known yet
    u32 was, aside, said_aside;                 // the tape known before the last load told; the tape loaded stands aside
    u32 first_read;                             // the first tape read since the start is done
    u32 load_waits;                             // a tape load told, its value not read yet: 1 loaded, 2 made
    u32 set_waits, set_id, set_new;             // the tape's value to set, its id, a new id (state.txt written first)
    u32 setting;                                // PER TAPE as last taken: 0 not looked at yet, 1 off, 2 on
    u32 instrument;                             // the instrument last shown: 0 synth, 1 drum
    u32 resumed;                                // the step running was read from state.txt at this start
    u32 begun, part, mask, fall, waiting, bad;  // the step: begun, its part, slots not done, fallen back, queued, refused
    u32 step_start, step_frames, late_said;     // its first frame (live), its frames, its late line said
    u32 good, none, refused, fallen, taken, his, probe_at, probe_tape;   // counts; the decision's reads and their tape
    int answers[SLOTS];
    u32 order[SLOTS], ordered;
    u32 clean_id, clean_at, cleaned, said_clean;
    u32 lines, said_get, said_set, said_probe, state_faults, mark_faults;
    char text[TEXT_ROOM];                       // the tape's value
    char file[FILE_ROOM];                       // state.txt's line
    char said[SAID_ROOM];
    char probe[PROBE_ROOM];
    char list[LIST_ROOM];
    u32 note_on, note_at, note_tape, note_done, note_landed, note_newest;   // tape_sounds_part_landing's: newest slot + 1
    // The tidy (tape recall 7): its phase; phase 1's next place, places holding a tape, loaded, the largest id, the tape
    // loaded; the ids in use; the sets to remove (id, HAS_ bits, version 1's files: bit 2 slot + 1 for .raw), names
    // past the 64, names left alone; the removal's set, part, round, names left of the folder's list and where.
    u32 tidy, tidy_place, tidy_there, tidy_loaded, tidy_most, tidy_tape;
    u32 used[USED_ROOM], used_n;
    u32 tidy_ids[TIDY_MOST], tidy_has[TIDY_MOST], tidy_v1[TIDY_MOST], tidy_n, tidy_over, tidy_left, said_left;
    u32 tidy_at, tidy_part, tidy_round, tidy_names, tidy_name_at;
    u32 tidy_removed, tidy_failed, tidy_mark, tidy_sets, tidy_files;   // this set's files removed, not removed, its marker; all
    // The look (tape recall 8): the pass (0 the .json files, 1 the others); the folder's place among those to look
    // through and where they end; names left of the folder's and where; the file being read (its size, 0 none) and the
    // next piece's place; files read, sets kept for a file that names their tape; the path.
    u32 look_pass, look_folder, look_folders, look_names, look_name_at, look_size, look_at, look_files, look_kept;
    char look_path[LOOK_PATH];
} ts;

// ---------------------------------------------------------------- small helpers (no library)

static int may_say() {
    if (ts.lines >= (u32)LINES_MOST) return 0;
    ++ts.lines;
    return 1;
}

// The tidy sent back to its first phase (a step begun, a tape load told, the disk mode): nothing it read is carried
// over; once done for this start it stays done.
static void tidy_back() {
    if (ts.tidy != (u32)TIDY_DONE) ts.tidy = TIDY_WAIT;
}

static u32 put_text(char* out, u32 at, const char* text) {
    while (*text) out[at++] = *text++;
    return at;
}

static const u32 TENS[10] = { 1000000000u, 100000000u, 10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u, 1u };

// A whole number in decimal, by subtracting the powers of ten.
static u32 put_number(char* out, u32 at, u32 n) {
    u32 begun = 0;
    for (u32 k = 0; k < 10u; ++k) {
        u32 digit = 0;
        while (n >= TENS[k]) {
            n -= TENS[k];
            ++digit;
        }
        if (digit || begun || k == 9u) {
            out[at++] = (char)('0' + digit);
            begun = 1;
        }
    }
    return at;
}

// The digits at p as a whole number into *out; answers what follows them, or 0 for no digit or a number past 32 bits.
static const char* take_number(const char* p, u32* out) {
    if (*p < '0' || *p > '9') return 0;
    u32 v = 0;
    while (*p >= '0' && *p <= '9') {
        if (v > 429496728u) return 0;
        v = v * 10u + (u32)(*p - '0');
        ++p;
    }
    *out = v;
    return p;
}

static const char* skip(const char* p) {
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    return p;
}

static int same(const char* a, u32 n, const char* word) {
    for (u32 i = 0; i < n; ++i)
        if (!word[i] || word[i] != a[i]) return 0;
    return word[n] == 0;
}

static u32 count_bits(u32 mask) {
    u32 n = 0;
    for (u32 i = 0; i < (u32)SLOTS; ++i)
        if (mask & (1u << i)) ++n;
    return n;
}

static unsigned kind_of(u32 i) {
    return i >= 8u ? (unsigned)OP1F_KEEP_DRUM : (unsigned)OP1F_KEEP_SYNTH;
}

// ---------------------------------------------------------------- names

// t<id>/synth_slots or t<id>/drum_slots: a tape's set file (the base adds .json).
static void set_name(char* out, u32 id, u32 drum) {
    out[0] = 't';
    u32 at = put_number(out, 1, id);
    out[at++] = '/';
    at = put_text(out, at, drum ? "drum_slots" : "synth_slots");
    out[at] = 0;
}

// t<id>/synth_K or t<id>/drum_K: a recording of a tape's set (the base adds .raw), slot i 0 to 15.
static void recording_name(char* out, u32 id, u32 i) {
    out[0] = 't';
    u32 at = put_number(out, 1, id);
    out[at++] = '/';
    at = put_text(out, at, i >= 8u ? "drum_" : "synth_");
    out[at++] = (char)('0' + (i & 7u));
    out[at] = 0;
}

// t<id>.set: the marker of a whole set.
static void mark_name(char* out, u32 id) {
    out[0] = 't';
    u32 at = put_number(out, 1, id);
    at = put_text(out, at, ".set");
    out[at] = 0;
}

// Version 1's names: t<id>-sK, t<id>-dK, and `end` (".json", ".raw" or nothing).
static void v1_name(char* out, u32 id, u32 i, const char* end) {
    out[0] = 't';
    u32 at = put_number(out, 1, id);
    out[at++] = '-';
    out[at++] = i >= 8u ? 'd' : 's';
    out[at++] = (char)('0' + (i & 7u));
    at = put_text(out, at, end);
    out[at] = 0;
}

// The slots of `mask` for a line: " (s3:-1 d0:-6)" with their last answers, or " (s3 d0)", or nothing.
static const char* slots_text(u32 mask, u32 with_answers) {
    u32 at = 0;
    for (u32 i = 0; i < (u32)SLOTS; ++i) {
        if (!(mask & (1u << i))) continue;
        if (at > (u32)SAID_MOST) {
            at = put_text(ts.said, at, " ...");
            break;
        }
        ts.said[at++] = ' ';
        if (at == 1u) ts.said[at++] = '(';
        ts.said[at++] = i >= 8u ? 'd' : 's';
        ts.said[at++] = (char)('0' + (i & 7u));
        if (!with_answers) continue;
        int a = ts.answers[i];
        ts.said[at++] = ':';
        if (a < 0) {
            ts.said[at++] = '-';
            a = -a;
        }
        at = put_number(ts.said, at, (u32)a);
    }
    if (at) ts.said[at++] = ')';
    ts.said[at] = 0;
    return ts.said;
}

// ---------------------------------------------------------------- the journal

static void state_words(u32* w) {
    w[0] = ts.owner;
    w[1] = ts.next;
    w[2] = ts.copy_to;
    w[3] = ts.copy_from;
    w[4] = ts.seen;
    w[5] = ts.fresh;
    w[6] = ts.fresh_was;
    w[7] = ts.step;
    w[8] = ts.from;
    w[9] = ts.to;
    w[10] = ts.src;
    w[11] = ts.how;
    w[12] = ts.given;
    w[13] = ts.owed;
    w[14] = ts.guard;
}

static void words_state(const u32* w) {
    ts.owner = w[0];
    ts.next = w[1];
    ts.copy_to = w[2];
    ts.copy_from = w[3];
    ts.seen = w[4];
    ts.fresh = w[5];
    ts.fresh_was = w[6];
    ts.step = w[7];
    ts.from = w[8];
    ts.to = w[9];
    ts.src = w[10];
    ts.how = w[11];
    ts.given = w[12];
    ts.owed = w[13];
    ts.guard = w[14];
}

// The check of a journal line: FNV-1a over the bytes of seq and the fifteen words.
static u32 words_check(u32 seq, const u32* w) {
    u32 h = 2166136261u;
    for (u32 k = 0; k <= (u32)WORDS; ++k) {
        u32 v = k == 0u ? seq : w[k - 1u];
        for (u32 b = 0; b < 4u; ++b) {
            h = (h ^ (v & 255u)) * 16777619u;
            v >>= 8;
        }
    }
    return h;
}

// 1 when a word differs from what the newer journal file holds (or none was written yet at this version).
static int state_dirty() {
    if (ts.put_version != (u32)STATE_VERSION) return 1;
    u32 w[WORDS];
    state_words(w);
    for (u32 k = 0; k < (u32)WORDS; ++k)
        if (w[k] != ts.put[k]) return 1;
    return 0;
}

// 1 while the journal is not on disk twice: a word changed, or the other file one write behind.
static int state_open() {
    return state_dirty() || ts.echo;
}

// The journal written when it is to be, into the file not holding the newer line, with seq one more: a change of
// words, then the same words again into the other file (the echo). Until op1f_write answers its size, tried again at
// each frame (once a frame after a fault; the first few faults said). At most one write a frame, never in a frame
// that made gives or another write (may_file): what waits for the journal (a step's call, a new id set) waits a frame more.
static void state_flush() {
    if (ts.write_failed || ts.gave || ts.filed || ts.wrote) return;
    u32 dirty = state_dirty() ? 1u : 0u;
    if (!dirty && !ts.echo) return;
    u32 w[WORDS];
    state_words(w);
    u32 seq = ts.seq + 1u;
    char* t = ts.file;
    u32 at = put_number(t, 0, (u32)STATE_VERSION);
    t[at++] = ' ';
    at = put_number(t, at, seq);
    for (u32 k = 0; k < (u32)WORDS; ++k) {
        t[at++] = ' ';
        at = put_number(t, at, w[k]);
    }
    t[at++] = ' ';
    at = put_number(t, at, words_check(seq, w));
    t[at++] = '\n';
    int answer = op1f_write(&op1f_card_tape_recall, (unsigned)FOLDER, JOURNAL[ts.turn & 1u], t, at);
    if (answer == (int)at) {
        state_words(ts.put);
        ts.put_version = (u32)STATE_VERSION;
        ts.seq = seq;
        ts.turn ^= 1u;
        ts.echo = dirty;                                  // a change: the other file is one behind until the echo
        ts.wrote = 1;
        return;
    }
    ts.write_failed = 1;
    if (++ts.state_faults <= (u32)FAULTS_SAID && may_say())
        op1f_log(2, LOG_FILE, 20, "tape sounds: %s not written (answer %d), again at the next frame: owner %u, step %u from %u to %u (source %u, how %u)",
                 JOURNAL[ts.turn & 1u], answer, w[0], w[7], w[8], w[9], w[10], w[11]);
}

// 1 when a call that writes on a file (a set save, a marker written or removed, a file removed) may be made in this
// frame, which it then has alone: the journal goes first while it is not on disk twice, and none is made in a frame
// that wrote the journal, made gives or another such call; the journal waits for the next frame after it.
static int may_file() {
    if (state_open()) {
        state_flush();
        return 0;
    }
    if (ts.wrote || ts.gave || ts.filed) return 0;
    ts.filed = 1;
    return 1;
}

// A line of state.txt ("1" and nine words or "2" and twelve) or of a journal file ("3", seq, fifteen words, check),
// and an end: the words into w (seq into *seq); answers the version, 0 when not in order or its check fails.
static u32 state_parse(const char* p, u32* w, u32* seq) {
    u32 version = 0;
    p = skip(p);
    p = take_number(p, &version);
    if (!p || version < 1u || version > 3u) return 0;
    u32 n = version == 1u ? (u32)V1_WORDS : version == 2u ? (u32)V2_WORDS : (u32)WORDS + 2u;
    u32 v[WORDS + 2u];
    for (u32 k = 0; k < n; ++k) {
        if (*p != ' ') return 0;
        while (*p == ' ') ++p;
        p = take_number(p, &v[k]);
        if (!p) return 0;
    }
    p = skip(p);
    if (*p != 0) return 0;
    if (version == 1u) {
        for (u32 k = 0; k < n; ++k) w[k] = v[k];
        return w[3] != 0 ? 1u : 0u;
    }
    if (version == 2u) {
        for (u32 k = 0; k < (u32)WORDS; ++k) w[k] = k < n ? v[k] : 0u;
        return w[1] != 0 && w[7] <= (u32)STEP_LOAD && w[11] <= (u32)HOW_V1 ? 2u : 0u;
    }
    *seq = v[0];
    for (u32 k = 0; k < (u32)WORDS; ++k) w[k] = v[k + 1u];
    if (v[WORDS + 1u] != words_check(v[0], w)) return 0;
    return w[1] != 0 && w[7] <= (u32)STEP_LOAD && w[11] <= (u32)HOW_V1 && w[12] <= (u32)ALL_SLOTS && w[13] <= (u32)ALL_SLOTS ? 3u : 0u;
}

// A journal file read: 1 valid (words and seq out), 0 missing (*missing 1) or not in order, -1 not known now.
static int journal_read(u32 f, u32* w, u32* seq, u32* missing) {
    int got = op1f_read(&op1f_card_tape_recall, (unsigned)FOLDER, JOURNAL[f], ts.file, (unsigned)FILE_ROOM - 1u);
    *missing = got == OP1F_NO_FILE ? 1u : 0u;
    if (got == OP1F_NO_FILE || got == OP1F_TOO_LARGE) return 0;
    if (got < 0) {
        if (!ts.said_read) {
            ts.said_read = 1;
            if (may_say()) op1f_log(2, LOG_FILE, 13, "tape sounds: %s not read (answer %d): again at the next frame", JOURNAL[f], got);
        }
        return -1;
    }
    ts.file[got] = 0;
    return state_parse(ts.file, w, seq) == 3u ? 1 : 0;
}

// Once, after the settle: 1 when done. The two journal files read, the newer valid one taken. Neither there: version
// 1's or 2's state.txt taken in (written as the journal at the end of the frame, then removed). Nothing valid: next is
// 1 + the largest N of the folder's names t<N>-... (version 1) and t<N>.set (the markers), 1 for none, and the guard
// set to it. Any other answer of a read, and a list that fails, are tried again at the next frame (a line once).
static int state_read() {
    u32 wa[WORDS], wb[WORDS], sa = 0, sb = 0, ma = 0, mb = 0;
    int a = journal_read(0, wa, &sa, &ma);
    if (a < 0) return 0;
    int b = journal_read(1, wb, &sb, &mb);
    if (b < 0) return 0;
    ts.old_state = 1;                                     // state.txt removed once a start, after the journal landed
    if (a > 0 || b > 0) {
        u32 newer = a > 0 && (b <= 0 || sa > sb) ? 0u : 1u;
        const u32* w = newer ? wb : wa;
        const u32* o = newer ? wa : wb;
        words_state(w);
        state_words(ts.put);
        ts.put_version = (u32)STATE_VERSION;
        ts.seq = newer ? sb : sa;
        ts.turn = newer ^ 1u;
        ts.echo = 0;
        if (a <= 0 || b <= 0) ts.echo = 1;                // the other file not valid: written again before a call
        else
            for (u32 k = 0; k < (u32)WORDS; ++k)
                if (o[k] != w[k]) ts.echo = 1;
        ts.resumed = ts.step ? 1u : 0u;
        if (may_say())
            op1f_log(3, LOG_FILE, 10, "tape sounds: %s (seq %u): owner %u, next %u, copy %u of %u, seen %u, step %u from %u to %u (source %u, how %u, given %x), owed %x, guard %u",
                     JOURNAL[newer], ts.seq, w[0], w[1], w[2], w[3], w[4], w[7], w[8], w[9], w[10], w[11], w[12], w[13], w[14]);
        return 1;
    }
    u32 w[WORDS];
    int got = OP1F_NO_FILE;
    {                                                     // no valid journal: the older versions' state.txt, the authority until the journal is on disk twice
        got = op1f_read(&op1f_card_tape_recall, (unsigned)FOLDER, STATE_FILE, ts.file, (unsigned)FILE_ROOM - 1u);
        if (got >= 0) {
            ts.file[got] = 0;
            u32 seq = 0;
            u32 version = state_parse(ts.file, w, &seq);
            if (version == 2u) {
                words_state(w);
                ts.given = ts.owed = ts.guard = 0;
                ts.put_version = 2u;                      // written as the journal at the end of this frame
                ts.resumed = ts.step ? 1u : 0u;
                if (may_say())
                    op1f_log(3, LOG_FILE, 16, "tape sounds: state.txt of version 2: owner %u, next %u, step %u from %u to %u (source %u, how %u): taken into the journal",
                             w[0], w[1], w[7], w[8], w[9], w[10], w[11]);
                return 1;
            }
            if (version == 1u) {                          // version 1's line: owner load_to load_from next copy_to copy_from seen fresh fresh_was
                ts.owner = w[0];
                ts.next = w[3];
                ts.copy_to = w[4];
                ts.copy_from = w[5];
                ts.seen = w[6];
                ts.fresh = w[7];
                ts.fresh_was = w[8];
                ts.step = 0;
                ts.from = ts.to = ts.src = ts.how = 0;
                ts.given = ts.owed = ts.guard = 0;
                if (w[1]) {                               // a version-1 load cut short: made again from its files
                    ts.step = STEP_LOAD;
                    ts.to = w[1];
                    ts.src = w[2];
                    ts.how = HOW_V1;
                    ts.owner = w[1];
                    ts.resumed = 1;
                }
                ts.put_version = 1u;                      // written as the journal at the end of this frame
                if (may_say())
                    op1f_log(3, LOG_FILE, 15, "tape sounds: state.txt of version 1: owner %u, load %u from %u, next %u: taken into the journal", w[0], w[1], w[2], w[3]);
                return 1;
            }
        } else if (got != OP1F_NO_FILE && got != OP1F_TOO_LARGE) {
            if (!ts.said_read) {
                ts.said_read = 1;
                if (may_say()) op1f_log(2, LOG_FILE, 13, "tape sounds: state.txt not read (answer %d): again at the next frame", got);
            }
            return 0;
        }
    }
    int names = op1f_list(&op1f_card_tape_recall, (unsigned)FOLDER, ts.list, (unsigned)LIST_ROOM);
    if (names < 0) {
        if (!ts.said_list) {
            ts.said_list = 1;
            if (may_say()) op1f_log(2, LOG_FILE, 14, "tape sounds: the folder not listed (answer %d): again at the next frame", names);
        }
        return 0;
    }
    u32 most = 0, ours = 0;
    const char* p = ts.list;
    for (int k = 0; k < names; ++k) {
        u32 v = 0;
        const char* q = p[0] == 't' ? take_number(p + 1, &v) : 0;
        if (q && (*q == '-' || same(q, 4, ".set")) && v > most && v < (u32)ID_MOST) most = v;
        if ((q && same(q, 4, ".set")) || same(p, 11, JOURNAL[0]) || same(p, 11, JOURNAL[1])) ours = 1;   // a set folder may lie beside
        while (*p) ++p;
        ++p;
    }
    ts.owner = ts.copy_to = ts.copy_from = ts.seen = ts.fresh = ts.fresh_was = 0;
    ts.step = ts.from = ts.to = ts.src = ts.how = ts.given = ts.owed = 0;
    ts.next = most + 1u;
    ts.guard = ours ? ts.next : 0u;                       // the tapes known before: their folders may hold what plays nowhere
    ts.put_version = 0;                                   // written at the end of this frame
    if (!ours) {                                          // a first start or a reinstall: tapes with ids served as tapes without a set
        if (may_say()) op1f_log(3, LOG_FILE, 11, "tape sounds: no journal and no marker: next id %u (the folder lists %d names)", ts.next, names);
    } else if (may_say()) {
        op1f_log(2, LOG_FILE, 12, "tape sounds: no valid journal (state_a %s, state_b %s): next id %u (the folder lists %d names); a tape below id %u gets the slots only from its marked set",
                 ma ? "missing" : "damaged", mb ? "missing" : "damaged", ts.next, names, ts.guard);
    }
    return 1;
}

// ---------------------------------------------------------------- the tape's id (version 1's, unchanged)

// The keeps ask's `changed`: the tape's loads and saves; a synth or drum slot told loaded (the end of a load) or its
// engine changed (outside LOAD: the owner on that slot, the guess of the slot in use).
extern "C" void tape_sounds_part_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("tape_sounds_part_changed");
extern "C" void tape_sounds_part_changed(unsigned where, unsigned which, unsigned how) {
    if (how > 31u) return;
    if (where == (unsigned)OP1F_KEEP_TAPE) {
        if (which != 0) return;
        ts.told |= 1u << how;                             // OP1F_KEPT_SAVED among them
        if (how == (unsigned)OP1F_KEPT_LOADED || how == (unsigned)OP1F_KEPT_MADE) ts.last_load = how;   // of two loads in one frame, the later counts
        return;
    }
    if ((where != (unsigned)OP1F_KEEP_SYNTH && where != (unsigned)OP1F_KEEP_DRUM) || which > 7u) return;
    u32 drum = where == (unsigned)OP1F_KEEP_DRUM ? 1u : 0u;
    if (how == (unsigned)OP1F_KEPT_LOADED) ts.loaded |= 1u << (which + (drum ? 8u : 0u));
    if ((how == (unsigned)OP1F_KEPT_LOADED || how == (unsigned)OP1F_KEPT_ENGINE) && ts.step != (u32)STEP_LOAD) ts.picked[drum] = which + 1u;
}

// The id out of the value's text {"id":N,"version":1} (members in any order, others of whole numbers left alone): N,
// or 0 when the text is no such value.
static u32 read_id(const char* t) {
    u32 id = 0, version = (u32)KEPT_VERSION;
    const char* p = skip(t);
    if (*p != '{') return 0;
    p = skip(p + 1);
    if (*p == '}') return 0;
    for (;;) {
        if (*p != '"') return 0;
        const char* name = ++p;
        while (*p && *p != '"') ++p;
        if (*p != '"') return 0;
        u32 n = (u32)(p - name);
        p = skip(p + 1);
        if (*p != ':') return 0;
        p = skip(p + 1);
        u32 v = 0;
        p = take_number(p, &v);
        if (!p || *p == '.' || *p == 'e' || *p == 'E') return 0;
        if (same(name, n, "id")) id = v;
        else if (same(name, n, "version")) version = v;
        p = skip(p);
        if (*p == ',') {
            p = skip(p + 1);
            continue;
        }
        if (*p != '}' || *skip(p + 1) != 0) return 0;
        break;
    }
    if (version != (u32)KEPT_VERSION || id > (u32)ID_MOST) return 0;
    return id;
}

static void text_value(u32 id) {
    u32 at = put_text(ts.text, 0, "{\"id\":");
    at = put_number(ts.text, at, id);
    at = put_text(ts.text, at, ",\"version\":1}");
    ts.text[at] = 0;
}

// A tape load told: its value read (OP1F_NOT_NOW: again at the next frame), its id taken, given back (an id cut off
// by the power at the first read since the start) or a new one given.
static void tape_loaded() {
    int got = op1f_value_get(&op1f_card_tape_recall, (unsigned)OP1F_KEEP_TAPE, 0, KEPT, ts.text, (unsigned)TEXT_ROOM);
    if (got == OP1F_NOT_NOW) return;
    u32 made = ts.load_waits == 2u;
    u32 first = !ts.first_read;
    ts.load_waits = 0;
    ts.first_read = 1;
    if (got < 0 && got != OP1F_NO_FILE && got != OP1F_TOO_LARGE) {
        if (!ts.said_get) {
            ts.said_get = 1;
            if (may_say()) op1f_log(2, LOG_FILE, 30, "tape sounds: the tape's id not read (answer %d): its sounds left alone", got);
        }
        return;
    }
    u32 read = got >= 0 ? read_id(ts.text) : 0u;
    if (ts.fresh && read == ts.fresh) {                   // the tape's file holds the id just given
        ts.fresh = 0;
        ts.fresh_was = 0;
    }
    u32 id;
    if (first && !made && ts.fresh && ts.seen == ts.fresh && read == ts.fresh_was) {
        id = ts.fresh;                                    // the power went before the tape's file had its id: given again
        ts.tape = id;
        ts.set_new = 0;
        if (may_say()) op1f_log(3, LOG_FILE, 35, "tape sounds: the tape reads %u, its id %u not yet in its file at the last stop: id %u set again", read, id, id);
    } else if (read && !made) {                           // a tape switched to, with its id
        id = read;
        ts.tape = id;
        if (ts.copy_to && ts.copy_to != id) {             // a copy pair of another tape let go
            ts.copy_to = 0;
            ts.copy_from = 0;
        }
        if (id >= ts.next) {                              // a journal remade from the folder never gives an id a tape has
            if (ts.guard) ts.guard = id + 1u;             // an id not given since the journal was lost stays below the guard
            ts.next = id + 1u;
        }
        ts.set_new = 0;
    } else {                                              // a new id: next + 1, fresh, on disk before the value is set
        id = ts.next;
        ts.next = id + 1u;
        ts.copy_to = 0;
        ts.copy_from = 0;
        if (made && read) {                               // a copy of the tape `read`
            ts.copy_to = id;
            ts.copy_from = read;
        }
        ts.fresh = id;
        ts.fresh_was = read;
        ts.set_new = 1;
        if (may_say()) {
            if (made && read) op1f_log(3, LOG_FILE, 31, "tape sounds: a copy of tape %u: id %u", read, id);
            else if (made) op1f_log(3, LOG_FILE, 32, "tape sounds: a new tape: id %u", id);
            else op1f_log(3, LOG_FILE, 33, "tape sounds: a tape without an id (answer %d): id %u", got, id);
        }
    }
    ts.seen = id;
    ts.set_id = id;
    ts.set_waits = 1;
    state_flush();
}

// The tape's value set after every load (OP1F_NOT_NOW: again at the next frame; another error: said once, the tape's
// id stays as read or 0). A new id waits for state.txt to hold next and fresh.
static void tape_set() {
    if (ts.set_new) {
        state_flush();
        if (state_open()) return;
    }
    text_value(ts.set_id);
    int answer = op1f_value_set(&op1f_card_tape_recall, (unsigned)OP1F_KEEP_TAPE, 0, KEPT, ts.text);
    if (answer == OP1F_NOT_NOW) return;
    ts.set_waits = 0;
    ts.set_new = 0;
    if (answer != 0) {
        if (!ts.said_set) {
            ts.said_set = 1;
            if (may_say()) op1f_log(2, LOG_FILE, 34, "tape sounds: id %u not kept with the tape (answer %d): the tape taken as %u", ts.set_id, answer, ts.tape);
        }
        return;
    }
    ts.tape = ts.set_id;
}

// The tape loaded stands beside another one, `loads` told in this frame or not: nothing is read or set, and `tape` stays
// the last ordinary tape. When that one's id was not read, or not set yet (the base refuses a set while a load is untold:
// what was read may be this tape's value already), or this one was first taken for an ordinary tape (its word came late):
// the tape known before it. At a start: the last tape the journal names.
extern "C" unsigned tape_sounds_part_read(unsigned* id) OP1F_NAMED("tape_sounds_part_read");
static void tape_aside(u32 loads) {
    if (ts.aside && !loads) return;
    tidy_back();
    if (!ts.first_read) {
        unsigned own = 0;
        ts.first_read = 1;
        if (tape_sounds_part_read(&own) && own && own == ts.seen) ts.seen = ts.owner;   // its own, from a start that took it for an ordinary one
        ts.tape = ts.seen;
    } else if (!loads || !ts.tape || ts.set_waits) {
        ts.tape = ts.seen = ts.was;
    }
    ts.load_waits = 0;
    ts.set_waits = 0;
    ts.set_new = 0;
    ts.aside = 1;
    if (ts.said_aside) return;
    ts.said_aside = 1;
    if (may_say())
        op1f_log(3, LOG_FILE, 36, "tape sounds: the tape loaded stands beside another one: nothing stored or given for it, the last tape %u (said once a start)", ts.tape);
}

static void tape_told() {
    u32 bits = ts.told;
    ts.told = 0;
    if (tape_recall_aside()) {
        tape_aside(bits & ((1u << OP1F_KEPT_LOADED) | (1u << OP1F_KEPT_MADE)));
        return;
    }
    if (ts.aside) {                                       // another tape; or, with no load told, the same one, ordinary from now on
        ts.aside = 0;
        bits = (bits & ((1u << OP1F_KEPT_LOADED) | (1u << OP1F_KEPT_MADE))) | 1u << OP1F_KEPT_LOADED;   // a SAVED beside it is the tape aside's
    }
    if ((bits & (1u << OP1F_KEPT_SAVED)) && ts.fresh && ts.tape == ts.fresh && !ts.set_waits) {
        ts.fresh = 0;                                     // the tape's file was written with its id
        ts.fresh_was = 0;
    }
    if (bits & ((1u << OP1F_KEPT_LOADED) | (1u << OP1F_KEPT_MADE))) {
        tidy_back();
        ts.load_waits = ts.last_load == (u32)OP1F_KEPT_MADE ? 2u : 1u;
        ts.set_waits = 0;
        ts.set_new = 0;
        if (ts.tape) ts.was = ts.tape;
        ts.tape = 0;                                      // not known until its value is read
    }
    if (ts.load_waits) tape_loaded();
    if (ts.set_waits) tape_set();
}

// For save_mod.cpp: the ordinary tape loaded, or while one aside is loaded the one whose sounds play (0 not known).
extern "C" unsigned tape_sounds_part_tape(void) OP1F_NAMED("tape_sounds_part_tape");
extern "C" unsigned tape_sounds_part_tape(void) {
    return ts.tape;
}

// For save_mod.cpp: the id the loaded tape's value holds now into *id (0 for none): 1, or 0 when it is not to be had yet.
extern "C" unsigned tape_sounds_part_read(unsigned* id) {
    int got = op1f_value_get(&op1f_card_tape_recall, (unsigned)OP1F_KEEP_TAPE, 0, KEPT, ts.text, (unsigned)TEXT_ROOM);
    if (got == OP1F_NOT_NOW) return 0;
    *id = got >= 0 ? read_id(ts.text) : 0u;
    return 1;
}

// For save_mod.cpp, on base 83: the id the tape of a place of the unit's list holds into *id (0 for none, or a place not to be
// read): 1, or 0 when it is not to be had yet.
extern "C" int tape_sounds_part_at(unsigned place, unsigned* id) OP1F_NAMED("tape_sounds_part_at");
extern "C" int tape_sounds_part_at(unsigned place, unsigned* id) {
    int got = op1f_tape_place(&op1f_card_tape_recall, place, KEPT, 0, ts.text, (unsigned)TEXT_ROOM);
    if (got == OP1F_NOT_NOW) return 0;
    *id = got > 0 ? read_id(ts.text) : 0u;
    return 1;
}

// For save_mod.cpp: t<id>/ into `out`; answers its length (a file of the tape's set folder begins so).
extern "C" unsigned tape_sounds_part_folder(char* out, unsigned id) OP1F_NAMED("tape_sounds_part_folder");
extern "C" unsigned tape_sounds_part_folder(char* out, unsigned id) {
    out[0] = 't';
    u32 at = put_number(out, 1, id);
    out[at++] = '/';
    return at;
}

// ---------------------------------------------------------------- the switch's helpers

static int per_tape_on() {
    return op1f_option(&op1f_card_tape_recall, (unsigned)OPTION_PER_TAPE) != 0;   // below 0 taken as on
}

static u32 late() {
    return ts.live - ts.step_start >= (u32)LATE_MS;
}

static void say_late(const char* what, u32 mask) {
    if (!late() || ts.late_said) return;
    ts.late_said = 1;
    if (may_say())
        op1f_log(2, LOG_FILE, 42, "tape sounds: step %u of the switch from tape %u: %s still waits after 60 s, asked again at each frame%s", ts.step, ts.from,
                 what, slots_text(mask, 1));
}

static void mark_fault(const char* what, u32 id, int answer) {
    if (++ts.mark_faults <= (u32)FAULTS_SAID && may_say())
        op1f_log(2, LOG_FILE, 21, "tape sounds: the marker t%u.set not %s (answer %d), again at the next frame", id, what, answer);
}

// 1 when tape id's marker is off the disk (or was not there).
static int mark_remove(u32 id) {
    char name[NAME_ROOM];
    if (!may_file()) return 0;
    mark_name(name, id);
    int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, name);
    if (answer == 0 || answer == OP1F_NO_FILE) return 1;
    mark_fault("removed", id, answer);
    return 0;
}

// 1 when tape id's marker landed.
static int mark_write(u32 id) {
    char name[NAME_ROOM];
    if (!may_file()) return 0;
    mark_name(name, id);
    u32 at = put_number(ts.probe, 0, id);
    ts.probe[at++] = '\n';
    int answer = op1f_write(&op1f_card_tape_recall, (unsigned)FOLDER, name, ts.probe, at);
    if (answer == (int)at) return 1;
    mark_fault("written", id, answer);
    return 0;
}

// A file of the folder's top there or not: 1 there, 0 not, -1 not known now (again at the next frame, a line once).
static int present(const char* name) {
    int answer = op1f_read(&op1f_card_tape_recall, (unsigned)FOLDER, name, ts.probe, (unsigned)PROBE_ROOM - 1u);
    if (answer >= 0 || answer == OP1F_TOO_LARGE) return 1;
    if (answer == OP1F_NO_FILE) return 0;
    if (!ts.said_probe) {
        ts.said_probe = 1;
        if (may_say()) op1f_log(2, LOG_FILE, 22, "tape sounds: %s not read (answer %d): again at the next frame", name, answer);
    }
    return -1;
}

static void part_next() {
    ++ts.part;
    ts.mask = (u32)ALL_SLOTS;
    ts.probe_at = 0;
}

// The step's words go to state.txt before its first call (phases()).
static void step_to(u32 step) {
    ts.step = step;
    ts.begun = 0;
}

static void step_end() {
    ts.step = STEP_NONE;
    ts.from = ts.to = ts.src = ts.how = ts.given = 0;
    ts.begun = 0;
    ts.resumed = 0;
}

// A tape whose set just became whole: its version-1 files removed when no step runs.
static void clean_later(u32 id) {
    if (ts.clean_id) return;
    ts.clean_id = id;
    ts.clean_at = 0;
    ts.cleaned = 0;
}

// The two set files of tape id, one a frame, each alone in its frame (may_file: the base writes a whole set in one
// call): 1 when both are written.
static int sets_frame(u32 id) {
    char name[NAME_ROOM];
    if ((ts.mask & 3u) && may_file()) {
        u32 d = (ts.mask & 1u) ? 0u : 1u;
        set_name(name, id, d);
        int answer = op1f_sound_set_save(&op1f_card_tape_recall, (unsigned)FOLDER, name, d ? (unsigned)OP1F_KEEP_DRUM : (unsigned)OP1F_KEEP_SYNTH);
        ts.answers[d ? 8u : 0u] = answer;
        if (answer > 0) ts.mask &= ~(1u << d);
    }
    if ((ts.mask & 3u) == 0) return 1;
    say_late("a set file", ((ts.mask & 1u) ? 1u : 0u) | ((ts.mask & 2u) ? 0x100u : 0u));
    return 0;
}

// Gives of the slots in `mask` not yet in `given` into tape id's set, up to four a frame: 1 when every slot is done
// (moved or none). A slot done goes into `given` (the journal), and no gives are made while the journal is not on
// disk twice, nor in a frame that wrote it: a start after a cut gives no slot again whose give the journal holds (a
// sound picked there since would be renamed over the only copy of a recording).
static int gives_frame(u32 id) {
    char name[NAME_ROOM];
    if (!(ts.mask & ~ts.given)) return state_open() ? 0 : 1;
    if (state_open()) {
        state_flush();
        return 0;
    }
    if (ts.wrote || ts.filed) return 0;
    u32 asked = 0;
    for (u32 i = 0; i < (u32)SLOTS && asked < (u32)GIVES_A_FRAME; ++i) {
        u32 b = 1u << i;
        if (!(ts.mask & b) || (ts.given & b)) continue;
        ++asked;
        ts.gave = 1;                                      // no journal write in this frame
        recording_name(name, id, i);
        int answer = op1f_sound_give(&op1f_card_tape_recall, (unsigned)FOLDER, name, kind_of(i), i & 7u);
        if (answer == 0) continue;                        // not now: again at the next frame, nothing said
        ts.answers[i] = answer;
        if (answer > 0) ++ts.good;
        else if (answer == OP1F_NO_FILE) ++ts.none;
        else continue;                                    // refused: again at the next frame, no give-up
        ts.mask &= ~b;
        ts.given |= b;
    }
    if (!(ts.mask & ~ts.given)) return 0;                 // done: the journal holds it before the step goes on
    say_late("a recording to move", ts.mask & ~ts.given);
    return 0;
}

// ---------------------------------------------------------------- the steps

// SAVE: tape `from`'s marker off, its two set files written. Ends at once when the tape is `from` again (on); gives up
// after 60 s while PER TAPE is off (nothing given yet).
static void save_frame() {
    if (!per_tape_on() && late()) {
        if (may_say()) op1f_log(2, LOG_FILE, 43, "tape sounds: PER TAPE off and tape %u's set files not written after 60 s: given up, no tape's sounds now, tape %u without a set",
                                ts.from, ts.from);
        ts.owner = 0;
        step_end();
        return;
    }
    if (ts.part == 0) {
        if (!mark_remove(ts.from)) return;
        part_next();
        return;                                           // one call on a file a frame
    }
    if (!sets_frame(ts.from)) return;
    if (per_tape_on() && ts.tape == ts.from) {
        if (may_say()) op1f_log(3, LOG_FILE, 44, "tape sounds: tape %u is loaded again: the switch ends, nothing moved, %u frames", ts.from, ts.step_frames);
        step_end();
        return;
    }
    step_to(STEP_GIVE);
}

// GIVE: tape `from`'s recordings moved into its set, then its marker; then LOAD, not decided.
static void give_frame() {
    if (ts.part == 0) {
        if (!gives_frame(ts.from)) return;
        part_next();
        return;
    }
    if (!mark_write(ts.from)) return;
    if (may_say())
        op1f_log(3, LOG_FILE, 45, "tape sounds: tape %u's sounds kept in t%u/: the two set files, %u recordings moved, %u without, %u frames", ts.from, ts.from,
                 ts.good, ts.none, ts.step_frames);
    clean_later(ts.from);
    ts.to = ts.src = ts.how = ts.given = 0;
    ts.resumed = 0;                                       // LOAD not begun before a cut: nothing of its own to give back
    step_to(STEP_LOAD);
}

// LOAD's decision, one read a frame, from the tape loaded now: 1 when decided (the words set; written before any call).
static int decide_load() {
    u32 a = ts.from;
    const char* why;
    if (!per_tape_on()) {
        ts.to = 0;
        ts.src = a;
        ts.how = HOW_COPY;
        why = "PER TAPE off: no tape's, the sounds copied back";
    } else {
        u32 t = ts.tape;
        if (!t || ts.load_waits || ts.set_waits) return 0;    // the tape loaded not known yet
        if (t != ts.probe_tape) {                             // another tape loaded during the reads: they begin again
            ts.probe_tape = t;
            ts.probe_at = 0;
        }
        u32 s = ts.copy_to && ts.copy_to == t ? ts.copy_from : t;
        char name[NAME_ROOM];
        ts.to = t;
        if (t == a) {
            ts.src = a;
            ts.how = HOW_TAKE;
            why = "the tape left, loaded again: its own set taken back";
        } else if (s == a) {
            ts.src = a;
            ts.how = HOW_COPY;
            why = "a copy of the tape left: the sounds copied back";
        } else {
            int p = 0;
            if (ts.probe_at == 0) {
                mark_name(name, s);
                p = present(name);
                if (p < 0) return 0;
                if (p) {
                    ts.src = s;
                    ts.how = s == t ? (u32)HOW_TAKE : (u32)HOW_COPY;
                    why = s == t ? "its own set, taken" : "a copy: its original's set, copied";
                } else {
                    ts.probe_at = 1;
                    return 0;
                }
            } else {
                v1_name(name, s, ts.probe_at - 1u, ".json");
                p = present(name);
                if (p < 0) return 0;
                if (p) {
                    ts.src = s;
                    ts.how = HOW_V1;
                    why = "version 1's files, copied";
                } else if (++ts.probe_at <= (u32)SLOTS) {
                    return 0;
                } else if (t < ts.guard) {
                    ts.to = 0;                            // its folder may hold what plays nowhere: not taken over
                    ts.src = a;
                    ts.how = HOW_COPY;
                    why = "a tape from before the journal was lost, with no marked set: the sounds copied back, no tape's";
                } else {
                    ts.src = a;
                    ts.how = HOW_COPY;
                    why = "no set of its own (new, never seen, or a copy of a tape without one): the sounds playing copied back as its own";
                }
            }
        }
    }
    ts.owner = ts.to;
    ts.probe_at = 0;
    if (may_say()) op1f_log(3, LOG_FILE, 46, "tape sounds: the slots go to tape %u from tape %u's set (how %u): %s", ts.to, ts.src, ts.how, why);
    return 1;
}

// The order of the loads: the shown instrument's slot in use (guessed), the other's, then the rest from slot 0.
static void make_order() {
    u32 shown = ts.instrument ? 1u : 0u, other = shown ^ 1u, at = 0;
    u32 first = shown * 8u + (ts.picked[shown] ? ts.picked[shown] - 1u : 0u);
    u32 second = other * 8u + (ts.picked[other] ? ts.picked[other] - 1u : 0u);
    ts.order[at++] = first;
    ts.order[at++] = second;
    for (u32 k = 0; k < 8u; ++k)
        if (shown * 8u + k != first) ts.order[at++] = shown * 8u + k;
    for (u32 k = 0; k < 8u; ++k)
        if (other * 8u + k != second) ts.order[at++] = other * 8u + k;
    ts.ordered = 1;
}

// One slot's load asked: from `src` as `how` says, or (fallen back) from tape `from`'s set, copied.
static int load_one(u32 i) {
    char name[NAME_ROOM];
    unsigned kind = kind_of(i), slot = i & 7u;
    ts.loaded &= ~(1u << i);                              // its told bit, from this ask on
    if (ts.fall & (1u << i)) {
        set_name(name, ts.from, i >= 8u);
        return op1f_sound_set_load(&op1f_card_tape_recall, (unsigned)FOLDER, name, kind, slot, 0);
    }
    if (ts.how == (u32)HOW_V1) {
        v1_name(name, ts.src, i, "");
        return op1f_sound_load(&op1f_card_tape_recall, (unsigned)FOLDER, name, kind, slot);
    }
    set_name(name, ts.src, i >= 8u);
    return op1f_sound_set_load(&op1f_card_tape_recall, (unsigned)FOLDER, name, kind, slot, ts.how == (u32)HOW_TAKE ? (unsigned)OP1F_SOUND_TAKE_FILE : 0u);
}

static const char* how_text() {
    return ts.how == (u32)HOW_TAKE ? "taken" : ts.how == (u32)HOW_COPY ? "copied" : "version 1's, copied";
}

// LOAD's slots done: a load of ours told loaded and its job ended, into `given` (the journal), so that a start after
// a cut loads only the slots not done (a TAKE whose file is gone from the set leaves the slot's own file as it is).
static void done_frame() {
    for (u32 i = 0; i < (u32)SLOTS; ++i) {
        u32 b = 1u << i;
        if ((ts.waiting & b) && (ts.loaded & b) && !(ts.given & b) && op1f_sound_busy((int)kind_of(i), (int)(i & 7u)) == 0) ts.given |= b;
    }
}

// LOAD: decided; the set's marker off (TAKE); the slots not done queued in order; their ends waited for. A slot told
// loaded while no load of ours was asked for it is his own load: done, his sound is the tape's for that slot.
static void load_frame() {
    if (!ts.how) {
        if (!decide_load()) return;
        ts.begun = 0;                                     // the decision on disk before the first call
        return;
    }
    if (ts.part == 0) {                                   // the marker of the set taken from (tellings count from phases())
        if (ts.how == (u32)HOW_TAKE) {
            if (!mark_remove(ts.src)) return;
            part_next();
            return;
        }
        part_next();
    }
    done_frame();
    if (ts.part == 1) {                                   // the loads, as many a frame as the queue takes
        if (!ts.ordered) make_order();
        for (u32 k = 0; k < (u32)SLOTS; ++k) {
            u32 i = ts.order[k], b = 1u << i;
            if (!(ts.mask & b)) continue;
            if (ts.given & b) {                           // done before a cut
                ts.mask &= ~b;
                ++ts.taken;
                continue;
            }
            if (ts.loaded & b) {                          // his own load, no load of ours asked: never taken over
                ts.mask &= ~b;
                ts.given |= b;
                ++ts.his;
                continue;
            }
            int answer = load_one(i);
            if (answer == OP1F_NO_FILE && !(ts.fall & b) && ts.from && ts.src != ts.from) {
                ts.fall |= b;                             // nothing of its own there: tape `from`'s sound, copied
                answer = load_one(i);
            }
            if (answer == 0) break;                       // the queue is full: the rest at a later frame, in order
            ts.answers[i] = answer;
            ts.mask &= ~b;
            if (answer > 0) {
                ts.waiting |= b;
                if (ts.fall & b) ++ts.fallen;
                else ++ts.good;
            } else if (answer == OP1F_NO_FILE) {
                ++ts.none;
            } else {
                ++ts.refused;
                ts.bad |= b;
            }
        }
        if (ts.mask) {
            say_late("a load to queue", ts.mask);
            return;
        }
        if (may_say())
            op1f_log(ts.refused ? 2 : 3, LOG_FILE, 47, "tape sounds: tape %u's sounds from t%u/ (%s): %u queued, %u from tape %u's set, %u none of their own, %u refused%s, %u done before, %u his own, %u frames",
                     ts.to, ts.src, how_text(), ts.good, ts.fallen, ts.from, ts.none, ts.refused, slots_text(ts.bad, 1), ts.taken, ts.his, ts.step_frames);
        part_next();
    }
    u32 untold = ts.waiting & ~ts.loaded;
    for (u32 i = 0; i < (u32)SLOTS; ++i)                  // told at the put: the job's renames and writes may follow
        if ((ts.waiting & (1u << i)) && op1f_sound_busy((int)kind_of(i), (int)(i & 7u)) > 0) untold |= 1u << i;
    if (untold && !late()) return;
    // A TAKE not told or refused: the slot keeps the sound before, the tape's own stays in its folder. Owed: asked
    // again after the switch, and no switch away (whose SAVE writes the set file) before it is taken.
    u32 owed = ts.how == (u32)HOW_TAKE ? (untold | ts.bad) & ~ts.fall & ~ts.given : 0u;
    if (may_say()) {
        if (untold)
            op1f_log(2, LOG_FILE, 48, "tape sounds: tape %u's sounds: %u of %u loads not told after 60 s%s: the switch ends", ts.to, count_bits(untold),
                     count_bits(ts.waiting), slots_text(untold, 0));
        else
            op1f_log(3, LOG_FILE, 49, "tape sounds: tape %u's sounds on the slots: %u told loaded, %u frames", ts.to, count_bits(ts.waiting), ts.step_frames);
        if (owed && may_say())
            op1f_log(2, LOG_FILE, 58, "tape sounds: tape %u's own sounds not taken%s: asked again, no switch away until they are", ts.to, slots_text(owed, 0));
    }
    ts.owed = owed;
    ts.retaking = 0;
    ts.retake_asked = 0;
    for (u32 i = 0; i < (u32)SLOTS; ++i) ts.retake_tries[i] = 0;
    ts.owner = ts.to;
    if (ts.copy_to && ts.copy_to == ts.to) {              // the copy pair served
        ts.copy_to = 0;
        ts.copy_from = 0;
    }
    step_end();
}

// The step running, a frame of it: 1 when none runs and the frame goes on to idle().
static int phases() {
    if (!ts.step) return 1;
    if (!ts.begun) {                                      // the step's words on disk before its first call
        state_flush();
        if (state_open()) return 0;                       // and on disk twice: a damaged write leaves them in the other file
        ts.begun = 1;
        ts.part = 0;
        ts.mask = (u32)ALL_SLOTS;
        ts.fall = ts.waiting = ts.bad = 0;
        ts.good = ts.none = ts.refused = ts.fallen = ts.taken = ts.his = ts.probe_at = 0;
        ts.ordered = 0;
        ts.step_start = ts.live;
        ts.step_frames = 0;
        ts.late_said = 0;
        for (u32 i = 0; i < (u32)SLOTS; ++i) ts.answers[i] = 0;
        if (ts.step == (u32)STEP_LOAD && ts.how) ts.loaded = 0;   // LOAD decided: tellings from here on count, once (a
    }                                                     // frame whose file call waits must not clear them again)
    ++ts.step_frames;
    if (ts.step == (u32)STEP_SAVE) save_frame();
    else if (ts.step == (u32)STEP_GIVE) give_frame();
    else if (ts.step == (u32)STEP_LOAD) load_frame();
    else step_end();
    return 0;
}

// ---------------------------------------------------------------- no step running

// A tape's version-1 files removed, one a frame.
static void clean_frame() {
    char name[NAME_ROOM];
    if (!may_file()) return;
    u32 k = ts.clean_at;
    v1_name(name, ts.clean_id, k >> 1, (k & 1u) ? ".raw" : ".json");
    int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, name);
    if (answer == OP1F_NOT_NOW) return;
    if (answer == 0) {
        ++ts.cleaned;
    } else if (answer != OP1F_NO_FILE && !ts.said_clean) {
        ts.said_clean = 1;
        if (may_say()) op1f_log(2, LOG_FILE, 56, "tape sounds: %s not removed (answer %d): left", name, answer);
    }
    if (++ts.clean_at < (u32)CLEAN_NAMES) return;
    if (ts.cleaned && may_say()) op1f_log(3, LOG_FILE, 57, "tape sounds: tape %u's version 1 files removed: %u", ts.clean_id, ts.cleaned);
    ts.clean_id = 0;
    ts.clean_at = 0;
    ts.cleaned = 0;
}

static void switch_begin(u32 from) {
    tidy_back();
    ts.from = from;
    ts.to = ts.src = ts.how = ts.given = 0;
    ts.resumed = 0;
    step_to(STEP_SAVE);
}

// The owner's slots whose own sound its LOAD did not take: told loaded (and its job ended) clears a slot; the rest
// asked again with TAKE every 10 s (a line each ask); OP1F_NO_FILE (no set file of that kind left) clears it too. A
// slot whose ask was queued three times and never told is dropped (a line): it keeps what it plays.
static void retake_frame() {
    for (u32 i = 0; i < (u32)SLOTS; ++i) {
        u32 b = 1u << i;
        if ((ts.retaking & b) && (ts.loaded & b) && op1f_sound_busy((int)kind_of(i), (int)(i & 7u)) == 0) {
            ts.retaking &= ~b;
            ts.owed &= ~b;
        }
    }
    if (!ts.owed) {
        if (may_say()) op1f_log(3, LOG_FILE, 59, "tape sounds: tape %u's own sounds all taken", ts.owner);
        return;
    }
    if (ts.retake_asked && ts.live - ts.retake_at < (u32)RETAKE_MS) return;
    u32 dropped = 0;
    for (u32 i = 0; i < (u32)SLOTS; ++i) {               // a round ended: asks queued and still not told
        u32 b = 1u << i;
        if (!(ts.retaking & b)) continue;
        ts.retaking &= ~b;
        if (++ts.retake_tries[i] >= (u32)RETAKE_TRIES) dropped |= b;
    }
    if (dropped) {
        ts.owed &= ~dropped;
        if (may_say())
            op1f_log(2, LOG_FILE, 61, "tape sounds: tape %u's own sounds queued %u times and never told%s: dropped, the slots keep what they play", ts.owner,
                     (u32)RETAKE_TRIES, slots_text(dropped, 0));
        if (!ts.owed) return;
    }
    ts.retake_asked = 1;
    ts.retake_at = ts.live;
    char name[NAME_ROOM];
    for (u32 i = 0; i < (u32)SLOTS; ++i) {
        u32 b = 1u << i;
        if (!(ts.owed & b)) continue;
        ts.loaded &= ~b;
        set_name(name, ts.owner, i >= 8u);
        int answer = op1f_sound_set_load(&op1f_card_tape_recall, (unsigned)FOLDER, name, kind_of(i), i & 7u, (unsigned)OP1F_SOUND_TAKE_FILE);
        ts.answers[i] = answer;
        if (answer > 0) ts.retaking |= b;
        else if (answer == OP1F_NO_FILE) ts.owed &= ~b;
    }
    if (may_say())
        op1f_log(2, LOG_FILE, 60, "tape sounds: tape %u's own sounds asked again with TAKE%s", ts.owner, slots_text(ts.owed, 1));
}

// ---------------------------------------------------------------- the tidy (tape recall 7, base 79)

// Once a start, while nothing else is to do (tidy_ready), the sets of ids no tape on the unit holds and the journal
// does not name are removed: a deleted tape's set (its entry gone from the tape list; its file, which still holds its
// id, is never read). Phase 1 reads the eight places of the unit's tape list, one a frame (OP1F_NOT_NOW: again at the
// next frame; any other error, or a list of other than eight places, stops the tidy for this start; a place holds a
// tape when the base says `there`, by its label in the unit's index): the ids in use are every place's that holds a tape, and
// the journal's own (journal_ids); the place loaded must read the pack's own tape; an id read from `next` on raises
// `next` (and the guard) as tape_loaded() does. Phase 2 lists the sub folders t<N> and the files t<N>.set and version
// 1's t<N>-sK/t<N>-dK (.json, .raw), N as put_number writes it: a set to remove is an id below `next` not in use, at
// most 64 a start; any other name is left alone. Then, when there is a set to remove, the look (tape recall 8, below): a
// set whose id a file on the unit names is kept. Phase 3, a set at a time, each call through may_file(): the marker,
// then each file op1f_list_in lists in t<N>/, then version 1's files, then the folder (one holding entries afterwards
// is listed and emptied once more, then left). A step begun, a tape load told or the disk mode sends the tidy back to
// phase 1 (tidy_back), and so does an id of the journal phase 1 did not take; nothing of the journal changes but
// `next` and the guard, so that a cut leaves the next start to do it again.

static int tidy_base() {
    return &op1f_tapes_1 != 0 && &op1f_sub_folders_1 != 0;
}

static void tidy_stop() {
    ts.tidy = TIDY_DONE;
}

static int tidy_used(u32 id) {
    for (u32 k = 0; k < ts.used_n; ++k)
        if (ts.used[k] == id) return 1;
    return 0;
}

// 1 when id is among the ids in use (0 when there is no room: the tidy then stops).
static int tidy_use(u32 id) {
    if (!id || tidy_used(id)) return 1;
    if (ts.used_n >= (u32)USED_ROOM) return 0;
    ts.used[ts.used_n++] = id;
    return 1;
}

// The journal's own ids: the tape loaded, the owner, the last read, one just given and what its tape read before, a
// copy and its original, a value waiting to be set, the switch's three.
static u32 journal_ids(u32* ids) {
    u32 n = 0;
    ids[n++] = ts.tape;
    ids[n++] = ts.owner;
    ids[n++] = ts.seen;
    ids[n++] = ts.fresh;
    ids[n++] = ts.fresh_was;
    ids[n++] = ts.copy_to;
    ids[n++] = ts.copy_from;
    ids[n++] = ts.set_waits ? ts.set_id : 0u;
    ids[n++] = ts.from;
    ids[n++] = ts.to;
    ids[n++] = ts.src;
    return n;
}

// 1 when nothing else is to do: the first tape read done, no step, nothing owed, no version-1 clean, state.txt gone, no
// tape load or value set waiting, the tape loaded known, 10 s after the start.
static int tidy_ready() {
    return !ts.aside && ts.first_read && !ts.step && !ts.owed && !ts.clean_id && !ts.old_state && !ts.load_waits && !ts.set_waits && ts.tape &&
           ts.live >= (u32)TIDY_MS;
}

// 1 when what phase 1 read no longer holds: another tape loaded, or an id of the journal it did not take.
static int tidy_moved() {
    if (ts.tape != ts.tidy_tape) return 1;
    u32 ids[JOURNAL_IDS];
    u32 n = journal_ids(ids);
    for (u32 k = 0; k < n; ++k)
        if (ids[k] && !tidy_used(ids[k])) return 1;
    return 0;
}

// 1 when a and b are the same text.
static int same_text(const char* a, const char* b) {
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

static u32 look_length(const char* text) {
    u32 n = 0;
    while (text[n]) ++n;
    return n;
}

// The id N of a name that begins t<N>, N as put_number writes it (no leading zero, 1 to ID_MOST), what follows into
// *rest; 0 for any other name.
static u32 name_id(const char* p, const char** rest) {
    if (p[0] != 't' || p[1] < '1' || p[1] > '9') return 0;
    u32 v = 0;
    const char* q = take_number(p + 1, &v);
    if (!q || v > (u32)ID_MOST) return 0;
    *rest = q;
    return v;
}

// Version 1's file of what follows t<N>: -sK or -dK (K 0 to 7) and .json or .raw: its bit (2 slot + 1 for .raw), or -1.
static int v1_bit(const char* rest) {
    if (rest[0] != '-' || (rest[1] != 's' && rest[1] != 'd') || rest[2] < '0' || rest[2] > '7') return -1;
    int slot = (rest[1] == 'd' ? 8 : 0) + (rest[2] - '0');
    if (same_text(rest + 3, ".json")) return slot * 2;
    if (same_text(rest + 3, ".raw")) return slot * 2 + 1;
    return -1;
}

// A set to remove: an id below next that is not in use (one at or above next is left alone and counted).
static void tidy_candidate(u32 id, u32 has, u32 v1) {
    if (tidy_used(id)) return;
    if (id >= ts.next) {
        ++ts.tidy_left;
        return;
    }
    for (u32 k = 0; k < ts.tidy_n; ++k) {
        if (ts.tidy_ids[k] != id) continue;
        ts.tidy_has[k] |= has;
        ts.tidy_v1[k] |= v1;
        return;
    }
    if (ts.tidy_n >= (u32)TIDY_MOST) {
        ++ts.tidy_over;
        return;
    }
    ts.tidy_ids[ts.tidy_n] = id;
    ts.tidy_has[ts.tidy_n] = has;
    ts.tidy_v1[ts.tidy_n] = v1;
    ++ts.tidy_n;
}

static void tidy_begin() {
    ts.tidy = TIDY_READ;
    ts.tidy_place = ts.tidy_there = ts.tidy_loaded = ts.tidy_most = ts.tidy_tape = 0;
    ts.used_n = ts.tidy_n = ts.tidy_over = ts.tidy_left = 0;
    ts.tidy_at = ts.tidy_part = ts.tidy_round = ts.tidy_names = ts.tidy_name_at = 0;
    ts.tidy_removed = ts.tidy_failed = ts.tidy_mark = 0;
    ts.look_files = ts.look_kept = 0;
}

// Phase 1: one place a frame.
static void tidy_read() {
    Op1fTapePlace at;
    char text[TEXT_ROOM];
    u32 p = ts.tidy_place;
    at.places = at.there = at.loaded = 0;
    at.label[0] = 0;
    int got = op1f_tape_place(&op1f_card_tape_recall, p, KEPT, &at, text, (unsigned)TEXT_ROOM - 1u);
    if (got == OP1F_NOT_NOW) return;
    if (got < 0 || got > (int)TEXT_ROOM - 1) {
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 70, "tape sounds: tidy: tape place %u not read (answer %d): no set removed at this start", p, got);
        return;
    }
    if (at.places != (u32)PLACES) {                       // not the tape list the unit keeps: nothing is decided from it
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 80, "tape sounds: tidy: the tape list answers %u places, not %u: no set removed at this start", at.places, (u32)PLACES);
        return;
    }
    if (at.there) {
        u32 id = 0;
        ++ts.tidy_there;
        if (got > 0) {
            text[got] = 0;
            id = read_id(text);
            if (!id) {                                    // not a value of ours: what it names is not known
                tidy_stop();
                if (may_say()) op1f_log(2, LOG_FILE, 71, "tape sounds: tidy: tape place %u holds a value tape recall does not write (%d bytes): no set removed at this start", p, got);
                return;
            }
        }
        if (at.loaded) {
            ++ts.tidy_loaded;
            if (id != ts.tape) {
                tidy_stop();
                if (may_say()) op1f_log(2, LOG_FILE, 72, "tape sounds: tidy: the tape loaded (place %u) reads id %u, not %u: no set removed at this start", p, id, ts.tape);
                return;
            }
        }
        if (id) {
            if (!tidy_use(id)) {
                tidy_stop();
                return;
            }
            if (id > ts.tidy_most) ts.tidy_most = id;
        }
    }
    if (++ts.tidy_place < (u32)PLACES) return;
    if (!ts.tidy_there || !ts.tidy_loaded) {
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 73, "tape sounds: tidy: %u places hold a tape, %u of them loaded: no set removed at this start", ts.tidy_there, ts.tidy_loaded);
        return;
    }
    u32 ids[JOURNAL_IDS];
    u32 n = journal_ids(ids);
    for (u32 k = 0; k < n; ++k)
        if (!tidy_use(ids[k])) {
            tidy_stop();
            return;
        }
    if (ts.tidy_most >= ts.next) {                        // as tape_loaded(): never given again, below the guard if one is set
        if (ts.guard) ts.guard = ts.tidy_most + 1u;
        ts.next = ts.tidy_most + 1u;
        if (may_say()) op1f_log(3, LOG_FILE, 74, "tape sounds: tidy: a tape on the unit holds id %u: next id %u", ts.tidy_most, ts.next);
    }
    ts.tidy_tape = ts.tape;
    ts.tidy = TIDY_FOLDERS;
}

// The look (tape recall 8), between phases 2 and 3 and only when there is a set to remove. A tape finds its sounds by one
// thing, the id in its document (the member tape_sounds). The unit's eight places are read in phase 1, but a pack may
// hold more tapes, each one's document in a file of the pack's own, and nothing tells tape recall of them; a copy of a
// tape made that way even has its original's id. So the files where a pack may keep a tape's document are read, and a
// set whose id one of them names is kept. It is the files that count, not the pack that wrote them: a set is kept also
// while that pack is off the unit or left out of a start.
//
// What is read: the files right in user/ (but tape01.json to tape08.json, the eight places' own: phase 1 read those that
// hold a tape, and a deleted tape's is left behind with its id), and every file under user/pf/, where packs keep theirs
// (but this pack's own folder), however deep. First those named .json, whatever their size, then the others up to 1 MB
// but the recordings (sound_file: a folder of samples would hold the look up for minutes).
// The text is looked through as it lies, not as JSON: the word tape_sounds, a colon, and a value in braces, also where
// the document is a text inside another (its quotes behind a backslash). The look ends early once every set to remove
// has been found to be in use. In doubt nothing is removed at this start (look_stop, a line): a folder not listed or with
// more names than fit, a file not read, gone since its folder was listed or of another size than at its first piece, a
// .json file with nothing in it (caught while it is written), a value of that name that is not one of ours.
//
// A frame lists one folder, or reads one piece of a file (8 KB), or passes over a few names. A tape load told, a step or
// the disk mode sends the tidy back to phase 1, as in every phase: a pack that moves a tape's document does it around a
// tape load.

static const char LOOK_USER[] = "user";
static const char LOOK_PACKS[] = "user/pf";
static const char LOOK_OWN[] = "user/pf/tape sounds";     // the card's folder: user/pf/ and its place

static void look_stop(const char* why) {
    tidy_stop();
    if (may_say()) op1f_log(2, LOG_FILE, 81, "tape sounds: tidy: %.120s: %s: no set removed at this start", ts.look_path, why);
}

static void look_begin() {
    char* folders = ts.list + LOOK_NAMES;
    ts.look_pass = ts.look_folder = ts.look_names = ts.look_size = 0;
    u32 at = put_text(folders, 0, LOOK_USER);
    folders[at++] = 0;
    at = put_text(folders, at, LOOK_PACKS);
    folders[at++] = 0;
    ts.look_folders = at;
    ts.tidy = TIDY_LOOK;
}

// 1 when `text`, of `length` characters, ends with `end`.
static int ends_with(const char* text, u32 length, const char* end) {
    u32 n = 0;
    while (end[n]) ++n;
    return length >= n && same_text(text + length - n, end);
}

// 1 for the document of one of the unit's eight places, tape01.json to tape08.json.
static int place_file(const char* name) {
    return same(name, 5, "tape0") && name[5] >= '1' && name[5] <= '8' && same_text(name + 6, ".json");
}

// 1 for a recording by its name, in small letters or capitals: never a tape's document.
static int sound_file(const char* name, u32 length) {
    static const char ENDS[][6] = { ".wav", ".aif", ".aiff", ".raw", ".sf2" };
    for (u32 k = 0; k < sizeof ENDS / sizeof ENDS[0]; ++k) {
        u32 n = 0, i = 0;
        while (ENDS[k][n]) ++n;
        if (length < n) continue;
        while (i < n && (name[length - n + i] | 0x20) == (ENDS[k][i] | 0x20)) ++i;
        if (i == n) return 1;
    }
    return 0;
}

// A file names tape `id`: its set, if among those to remove, is kept.
static void look_found(u32 id) {
    for (u32 k = 0; k < ts.tidy_n; ++k) {
        if (ts.tidy_ids[k] != id) continue;
        --ts.tidy_n;
        ts.tidy_ids[k] = ts.tidy_ids[ts.tidy_n];
        ts.tidy_has[k] = ts.tidy_has[ts.tidy_n];
        ts.tidy_v1[k] = ts.tidy_v1[ts.tidy_n];
        ++ts.look_kept;
        return;
    }
}

// 1 for a character that is only the writing of a text inside another: a backslash, or the letter behind one that
// stands for a line's end or a tab.
static int written_so(const char* b, u32 p) {
    return b[p] == '\\' || (p && b[p - 1] == '\\' && (b[p] == 'n' || b[p] == 'r' || b[p] == 't'));
}

// The ids n bytes of a file name (`last`: its end; otherwise a word in the last LOOK_OVER bytes is the next piece's):
// 0 when one of them is not a value of ours.
static int look_piece(const char* b, u32 n, u32 last) {
    for (u32 i = 0; i + sizeof KEPT - 1u <= n; ++i) {
        u32 k = 0;
        while (KEPT[k] && b[i + k] == KEPT[k]) ++k;
        if (KEPT[k]) continue;
        if (!last && i >= n - (u32)LOOK_OVER) return 1;
        u32 p = i + k, seen = 0;
        for (; p < n; ++p) {                              // the key's end, then a colon, then the value's brace
            char c = b[p];
            if (written_so(b, p)) continue;
            if (c == ':' && !seen) seen = 1;
            else if (c != ' ' && c != '\t' && c != '\r' && c != '\n' && (c != '"' || seen)) break;
        }
        if (p >= n) return 0;                             // the text ends in it: a document cut short
        if (!seen || b[p] != '{') continue;               // the word alone: not a tape's value
        char text[TEXT_ROOM];
        u32 at = 0;
        for (; p < n && at < (u32)TEXT_ROOM - 1u; ++p) {
            if (written_so(b, p)) continue;
            text[at++] = b[p];
            if (b[p] == '}') break;
        }
        text[at] = 0;
        u32 id = read_id(text);
        if (!id) return 0;
        look_found(id);
    }
    return 1;
}

// The folder at look_folder listed: its names into ts.list.
static void look_list() {
    const char* folder = ts.list + LOOK_NAMES + ts.look_folder;
    ts.look_path[put_text(ts.look_path, 0, folder)] = 0;
    void* dir = LOOK_DIR_OPEN(folder);
    if (!dir) {
        look_stop("not listed");
        return;
    }
    u32 at = 0, names = 0, whole = 1;
    for (;;) {
        const char* entry = LOOK_DIR_NEXT(dir);
        if (!entry) break;
        const char* name = entry + DIR_NAME_AT;
        if (name[0] == '.' && (name[1] == 0 || (name[1] == '.' && name[2] == 0))) continue;
        u32 n = 0;
        while (name[n]) ++n;
        if (sound_file(name, n)) continue;
        if (at + n + 1u > (u32)LOOK_NAMES) {
            whole = 0;
            break;
        }
        for (u32 k = 0; k <= n; ++k) ts.list[at + k] = name[k];
        at += n + 1u;
        ++names;
    }
    LOOK_DIR_CLOSE(dir);
    if (!whole) {
        look_stop("more names than fit");
        return;
    }
    ts.look_names = names;
    ts.look_name_at = 0;
}

// A piece of the file at look_path read and looked through: 1 when the file is done, 0 when not (or the look stopped).
static int look_read() {
    char* piece = ts.list + LOOK_NAMES + LOOK_FOLDERS;
    u32 left = ts.look_size - ts.look_at;
    u32 want = left < (u32)LOOK_PIECE ? left : (u32)LOOK_PIECE;
    int got = -1;
    if (ts.look_at && LOOK_FILE_SIZE(ts.look_path) != (int)ts.look_size) {
        look_stop("changed while it was read");
        return 0;
    }
    int descriptor = LOOK_FILE_OPEN(ts.look_path, LOOK_READ_MODE);
    if (descriptor >= 0) {
        if (!ts.look_at || LOOK_FILE_SEEK(descriptor, ts.look_at, 0, 0) == (int)ts.look_at) got = LOOK_FILE_READ(piece, 1, (int)want, descriptor);
        LOOK_FILE_CLOSE(descriptor);
    }
    if (got != (int)want) {
        look_stop("not read");
        return 0;
    }
    if (!look_piece(piece, want, want == left ? 1u : 0u)) {
        look_stop("a tape's value tape recall does not write");
        return 0;
    }
    if (want == left) {
        ts.look_size = 0;
        ++ts.look_files;
        return 1;
    }
    ts.look_at += want - (u32)LOOK_OVER;
    return 0;
}

static void tidy_look() {
    char* folders = ts.list + LOOK_NAMES;
    for (u32 turn = 0; turn < (u32)LOOK_A_FRAME; ++turn) {
        if (!ts.tidy_n) {                                 // every set to remove is in use
            ts.tidy = TIDY_REMOVE;
            return;
        }
        if (!ts.look_names) {
            if (ts.look_folder < ts.look_folders) {
                look_list();                              // alone in its frame; its names from the next on
                if (ts.tidy == (u32)TIDY_LOOK && !ts.look_names) ts.look_folder += look_length(folders + ts.look_folder) + 1u;
                return;
            }
            if (ts.look_pass) {                           // everything read: no file names what is left
                ts.tidy = TIDY_REMOVE;
                return;
            }
            ts.look_pass = 1;
            ts.look_folder = 0;
            continue;
        }
        const char* folder = folders + ts.look_folder;
        const char* name = ts.list + ts.look_name_at;
        u32 length = look_length(name), done = 1;
        if (!ts.look_size) {
            u32 at = put_text(ts.look_path, 0, folder);
            if (at + length + 2u > (u32)LOOK_PATH) {
                look_stop("a name too long");
                return;
            }
            ts.look_path[at++] = '/';
            at = put_text(ts.look_path, at, name);
            ts.look_path[at] = 0;
            u32 top = same_text(folder, LOOK_USER) ? 1u : 0u;
            if (LOOK_IS_FOLDER(ts.look_path)) {           // looked through later, but user/'s other folders and the pack's own
                if (!ts.look_pass && !top && !same_text(ts.look_path, LOOK_OWN)) {
                    if (ts.look_folders + at + 1u > (u32)LOOK_FOLDERS) {
                        look_stop("more folders than fit");
                        return;
                    }
                    ts.look_folders = put_text(folders, ts.look_folders, ts.look_path);
                    folders[ts.look_folders++] = 0;
                }
            } else {
                u32 json = ends_with(name, length, ".json") ? 1u : 0u;
                if (json != ts.look_pass && !(top && place_file(name))) {
                    int size = LOOK_FILE_SIZE(ts.look_path);
                    if (size < 0) {
                        look_stop("gone since its folder was listed");
                        return;
                    }
                    if (!size && json) {
                        look_stop("nothing in it");
                        return;
                    }
                    if (size && (json || size <= (int)LOOK_LARGE)) {
                        ts.look_size = (u32)size;
                        ts.look_at = 0;
                    }
                }
            }
        }
        u32 read = ts.look_size;
        if (read) done = look_read() ? 1u : 0u;
        if (ts.tidy != (u32)TIDY_LOOK) return;            // stopped
        if (done) {
            ts.look_name_at += length + 1u;
            if (!--ts.look_names) ts.look_folder += look_length(folder) + 1u;
        }
        if (read) return;                                 // one piece a frame
    }
}

// Phase 2: the sub folders t<N>.
static void tidy_folders() {
    int n = op1f_folders(&op1f_card_tape_recall, (unsigned)FOLDER, ts.list, (unsigned)LIST_ROOM);
    if (n == OP1F_NOT_NOW) return;
    if (n < 0) {
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 75, "tape sounds: tidy: the sub folders not listed (answer %d): no set removed at this start", n);
        return;
    }
    const char* p = ts.list;
    for (int k = 0; k < n; ++k) {
        const char* rest = 0;
        u32 id = name_id(p, &rest);
        if (id && !*rest) tidy_candidate(id, (u32)HAS_FOLDER, 0);
        else ++ts.tidy_left;
        while (*p) ++p;
        ++p;
    }
    ts.tidy = TIDY_FILES;
}

// Phase 2: the markers t<N>.set and version 1's files.
static void tidy_files() {
    int n = op1f_list(&op1f_card_tape_recall, (unsigned)FOLDER, ts.list, (unsigned)LIST_ROOM);
    if (n == OP1F_NOT_NOW) return;
    if (n < 0) {
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 76, "tape sounds: tidy: the folder not listed (answer %d): no set removed at this start", n);
        return;
    }
    const char* p = ts.list;
    for (int k = 0; k < n; ++k) {
        const char* rest = 0;
        u32 id = name_id(p, &rest);
        int bit = id ? v1_bit(rest) : -1;
        if (id && same_text(rest, ".set")) tidy_candidate(id, (u32)HAS_MARK, 0);
        else if (bit >= 0) tidy_candidate(id, 0, 1u << bit);
        else if (!same_text(p, JOURNAL[0]) && !same_text(p, JOURNAL[1]) && !same_text(p, STATE_FILE)) ++ts.tidy_left;
        while (*p) ++p;
        ++p;
    }
    if ((ts.tidy_left || ts.tidy_over) && !ts.said_left) {
        ts.said_left = 1;
        if (may_say())
            op1f_log(3, LOG_FILE, 77, "tape sounds: tidy: %u names left alone (not a set's, or an id from %u on); %u names of sets past the first %u, left for a later start",
                     ts.tidy_left, ts.next, ts.tidy_over, (u32)TIDY_MOST);
    }
    if (ts.tidy_n) look_begin();
    else ts.tidy = TIDY_REMOVE;                           // nothing to remove: the end's line
}

// t<N> into out.
static void sub_name(char* out, u32 id) {
    out[0] = 't';
    out[put_number(out, 1, id)] = 0;
}

// The set at tidy_at done: its line, then the next.
static void tidy_set_done(const char* folder, int answer) {
    u32 id = ts.tidy_ids[ts.tidy_at];
    if (ts.tidy_removed || ts.tidy_mark || folder[0] == 'r') ++ts.tidy_sets;
    ts.tidy_files += ts.tidy_removed;
    if (may_say())
        op1f_log(ts.tidy_failed || folder[0] == 'l' ? 2 : 3, LOG_FILE, 78, "tape sounds: tidy: tape %u's set (no tape holds it): marker %s, %u files removed, %u not, folder %s (answer %d)", id,
                 ts.tidy_mark ? "removed" : "none", ts.tidy_removed, ts.tidy_failed, folder, answer);
    ++ts.tidy_at;
    ts.tidy_part = PART_MARK;
    ts.tidy_round = 0;
    ts.tidy_names = 0;
    ts.tidy_removed = ts.tidy_failed = ts.tidy_mark = 0;
}

// Phase 3: one call a frame, alone in it.
static void tidy_remove() {
    char name[PATH_ROOM];
    for (;;) {
        if (ts.tidy_at >= ts.tidy_n) {
            tidy_stop();
            if (may_say())
                op1f_log(3, LOG_FILE, 79, "tape sounds: tidy: %u places read, %u ids in use, %u sets removed (%u files), %u kept (a file names their tape; %u files read)", (u32)PLACES,
                         ts.used_n, ts.tidy_sets, ts.tidy_files, ts.look_kept, ts.look_files);
            return;
        }
        u32 c = ts.tidy_at, id = ts.tidy_ids[c];
        if (ts.tidy_part == (u32)PART_MARK) {
            if (!(ts.tidy_has[c] & (u32)HAS_MARK)) {
                ts.tidy_part = PART_LIST;
                continue;
            }
            if (!may_file()) return;
            mark_name(name, id);
            int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, name);
            if (answer == OP1F_NOT_NOW) return;
            if (answer != 0 && answer != OP1F_NO_FILE) {      // the marker stays: its set is left whole
                ts.tidy_has[c] = 0;
                ts.tidy_v1[c] = 0;
                tidy_set_done("left with its marker", answer);
                return;
            }
            ts.tidy_mark = answer == 0 ? 1u : 0u;
            ts.tidy_part = PART_LIST;
            return;
        }
        if (ts.tidy_part == (u32)PART_LIST) {
            if (!(ts.tidy_has[c] & (u32)HAS_FOLDER)) {
                ts.tidy_part = PART_V1;
                continue;
            }
            if (!may_file()) return;
            sub_name(name, id);
            int n = op1f_list_in(&op1f_card_tape_recall, (unsigned)FOLDER, name, ts.list, (unsigned)LIST_ROOM);
            if (n == OP1F_NOT_NOW) return;
            if (n < 0) {                                      // gone (OP1F_NO_FILE), or not listed: the folder left as it is
                if (n != OP1F_NO_FILE) ++ts.tidy_failed;
                ts.tidy_has[c] &= ~(u32)HAS_FOLDER;
                ts.tidy_part = PART_V1;
                return;
            }
            ts.tidy_names = (u32)n;
            ts.tidy_name_at = 0;
            ts.tidy_part = PART_NAMES;
            return;
        }
        if (ts.tidy_part == (u32)PART_NAMES) {
            if (!ts.tidy_names) {
                ts.tidy_part = PART_V1;
                continue;
            }
            const char* f = ts.list + ts.tidy_name_at;
            u32 len = 0;
            while (f[len]) ++len;
            sub_name(name, id);
            u32 at = 0;
            while (name[at]) ++at;
            if (at + 1u + len > (u32)PATH_MOST) {             // past the base's names: left
                ++ts.tidy_failed;
                ts.tidy_name_at += len + 1u;
                --ts.tidy_names;
                continue;
            }
            if (!may_file()) return;
            name[at++] = '/';
            for (u32 k = 0; k <= len; ++k) name[at + k] = f[k];
            int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, name);
            if (answer == OP1F_NOT_NOW) return;
            if (answer == 0) ++ts.tidy_removed;
            else if (answer != OP1F_NO_FILE) ++ts.tidy_failed;
            ts.tidy_name_at += len + 1u;
            --ts.tidy_names;
            return;
        }
        if (ts.tidy_part == (u32)PART_V1) {
            u32 v = ts.tidy_v1[c];
            if (!v) {
                ts.tidy_part = PART_FOLDER;
                continue;
            }
            u32 k = 0;
            while (!(v & (1u << k))) ++k;
            if (!may_file()) return;
            v1_name(name, id, k >> 1, (k & 1u) ? ".raw" : ".json");
            int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, name);
            if (answer == OP1F_NOT_NOW) return;
            if (answer == 0) ++ts.tidy_removed;
            else if (answer != OP1F_NO_FILE) ++ts.tidy_failed;
            ts.tidy_v1[c] &= ~(1u << k);
            return;
        }
        if (!(ts.tidy_has[c] & (u32)HAS_FOLDER)) {             // PART_FOLDER
            tidy_set_done("none", 0);
            continue;
        }
        if (!may_file()) return;
        sub_name(name, id);
        int answer = op1f_remove_folder(&op1f_card_tape_recall, (unsigned)FOLDER, name);
        if (answer == OP1F_NOT_NOW) return;
        if (answer > 0 && !ts.tidy_round) {                   // entries in it still: listed and emptied once more
            ts.tidy_round = 1;
            ts.tidy_part = PART_LIST;
            return;
        }
        tidy_set_done(answer == 0 || answer == OP1F_NO_FILE ? "removed" : "left", answer);
        return;
    }
}

// The tidy's frame, from idle() when it has nothing else to do.
static void tidy_frame() {
    if (ts.tidy == (u32)TIDY_DONE || !tidy_base()) return;
    if (!tidy_ready()) {
        tidy_back();
        return;
    }
    if (ts.tidy == (u32)TIDY_WAIT) tidy_begin();
    if (ts.tidy == (u32)TIDY_READ) {
        tidy_read();
        return;
    }
    if (tidy_moved()) {
        tidy_back();
        return;
    }
    if (ts.tidy == (u32)TIDY_FOLDERS) tidy_folders();
    else if (ts.tidy == (u32)TIDY_FILES) tidy_files();
    else if (ts.tidy == (u32)TIDY_LOOK) tidy_look();
    else tidy_remove();
}

static void idle() {
    if (!ts.first_read) return;                           // nothing before the first tape read since the start
    if (ts.old_state && !state_open()) {                  // the older versions' state.txt, once the journal is on disk twice
        if (!may_file()) return;                          // alone in its frame
        int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, STATE_FILE);
        if (answer == 0 || answer == OP1F_NO_FILE) ts.old_state = 0;
        return;
    }
    if (ts.owed && ts.setting == 2u && !per_tape_on()) {  // PER TAPE turned off always goes through
        if (may_say()) op1f_log(2, LOG_FILE, 62, "tape sounds: PER TAPE turned off: tape %u's own sounds not taken%s left, the slots keep what they play", ts.owner,
                                slots_text(ts.owed, 0));
        ts.owed = 0;
    }
    if (ts.owed) {                                        // before any switch: tape loads wait, then fold in
        retake_frame();
        return;
    }
    u32 on = per_tape_on() ? 1u : 0u;
    if (!ts.setting) {
        ts.setting = on + 1u;                             // the first look: no turn
    } else if (ts.setting != on + 1u) {
        ts.setting = on + 1u;
        if (!on) {
            if (!ts.owner) {
                if (may_say()) op1f_log(3, LOG_FILE, 50, "tape sounds: PER TAPE turned off: the slots belonged to no tape");
                return;
            }
            if (may_say()) op1f_log(3, LOG_FILE, 54, "tape sounds: PER TAPE turned off: tape %u's sounds moved into its set and copied back, then no tape's", ts.owner);
            switch_begin(ts.owner);
            return;
        }
        ts.owner = ts.tape >= ts.guard ? ts.tape : 0u;    // the sounds playing become this tape's: nothing moved
        if (may_say()) op1f_log(3, LOG_FILE, 51, "tape sounds: PER TAPE turned on: the sounds playing are tape %u's (0: the first tape known)", ts.owner);
    }
    if (ts.clean_id) {
        clean_frame();
        return;
    }
    if (!on) {
        tidy_frame();                                     // nothing else to do: the tidy's turn
        return;
    }
    if (!ts.owner) {                                      // nobody's: the sounds playing become the tape's, once known
        if (!ts.tape) {
            tidy_frame();
            return;
        }
        if (ts.tape < ts.guard) {                         // a journal lost: its folder may hold what plays nowhere
            if (!ts.said_guard) {
                ts.said_guard = 1;
                if (may_say()) op1f_log(2, LOG_FILE, 55, "tape sounds: tape %u is from before the journal was lost: the slots stay no tape's until a tape from id %u on", ts.tape, ts.guard);
            }
            tidy_frame();
            return;
        }
        ts.owner = ts.tape;
        if (may_say()) op1f_log(3, LOG_FILE, 52, "tape sounds: the sounds playing are tape %u's", ts.tape);
        return;
    }
    if (!ts.tape || ts.owner == ts.tape) {
        tidy_frame();
        return;
    }
    if (may_say()) op1f_log(3, LOG_FILE, 53, "tape sounds: a switch from tape %u (tape %u loaded)", ts.owner, ts.tape);
    switch_begin(ts.owner);
}

// ---------------------------------------------------------------- the frame

// Nothing while the disk mode is open. The state and the tape's id from the second frame on (the start's tape load
// as soon as the base tells it); the setting and the steps only 3 s after the first frame.
extern "C" void tape_sounds_part_frame(const Op1fFrame* now) OP1F_NAMED("tape_sounds_part_frame");
extern "C" void tape_sounds_part_frame(const Op1fFrame* now) {
    if (!now || now->bytes < (u32)FRAME_BYTES || !op1f_sounds_2) return;   // the base's part by its mark alone
    u32 disk = now->disk ? 1u : 0u;
    if (!ts.started) {
        ts.started = 1;
        ts.last_ms = now->ms;
        ts.last_disk = disk;
        return;
    }
    u32 passed = now->ms - ts.last_ms;
    ts.last_ms = now->ms;
    if (!disk && !ts.last_disk) ts.live += passed;        // the disk mode's time counts toward no limit
    ts.last_disk = disk;
    if (disk) {
        tidy_back();
        return;
    }
    if (now->mode == 0u) ts.instrument = 0;               // the instrument last shown: the loads' order
    else if (now->mode == 1u) ts.instrument = 1;
    ts.write_failed = 0;
    ts.wrote = 0;
    ts.gave = 0;
    ts.filed = 0;
    if (!ts.state_read) {
        if (!state_read()) return;
        ts.state_read = 1;
        ts.was = ts.seen;                                 // the last tape of the sitting before
    }
    tape_told();
    if (ts.live >= (u32)SETTLE_MS && phases()) idle();
    state_flush();
}

// ---------------------------------------------------------------- the note "loading sounds" (tape recall 6)

// For the note tape_recall.cpp paints: 1 while a tape change's sounds are on their way to the slots, from the change
// told until the sixteenth has landed; 0 once all sixteen have, when the switch ends otherwise (the tape loaded is the
// owner's again, LOAD's wait ended), while PER TAPE is off (no switch), in the disk mode, and from 60 s after the change.
// *landed: the slots landed in this switch's LOAD (bit i: synth i, drum i - 8): a load of ours told loaded
// (OP1F_KEPT_LOADED), a slot done (his own load, done before a cut) or one with nothing of its own to load
// (OP1F_NO_FILE); none while a LOAD runs for a tape left since (the next switch's LOAD brings the tape's). *newest: the
// slot that landed last (of several in one frame the later in the loads' order), 16 for none. It reads what the frame
// left: from the display thread, after tape_sounds_part_frame; a second call in the same frame answers the same.
extern "C" unsigned tape_sounds_part_landing(unsigned* landed, unsigned* newest) OP1F_NAMED("tape_sounds_part_landing");
extern "C" unsigned tape_sounds_part_landing(unsigned* landed, unsigned* newest) {
    u32 want = 0;
    if (op1f_sounds_2 && ts.first_read && !ts.last_disk && per_tape_on()) {
        if (ts.step) want = 1;                            // a switch running
        else if (ts.owner) want = ts.tape ? (ts.tape != ts.owner ? 1u : 0u) : (ts.load_waits || ts.set_waits ? 1u : 0u);   // one to begin
    }
    u32 got = 0;
    if (want) {
        if (!ts.note_on || (ts.tape && ts.tape != ts.note_tape)) {   // a change told: the note begins
            ts.note_on = 1;
            ts.note_at = ts.live;
            ts.note_tape = ts.tape;
            ts.note_done = 0;
        }
        if (ts.step == (u32)STEP_LOAD && ts.how && ts.begun && ts.part >= 1u && ts.tape && (!ts.to || ts.to == ts.tape)) {
            for (u32 i = 0; i < (u32)SLOTS; ++i) {
                u32 b = 1u << i;
                if ((ts.given & b) || ((ts.waiting & b) && (ts.loaded & b)) || ts.answers[i] == OP1F_NO_FILE) got |= b;
            }
        }
        u32 fresh = got & ~ts.note_landed;
        for (u32 k = 0; fresh && k < (u32)SLOTS; ++k) {
            u32 i = ts.ordered ? ts.order[k] : k;
            if (fresh & (1u << i)) ts.note_newest = i + 1u;
        }
        if (ts.note_newest && !(got & (1u << (ts.note_newest - 1u)))) ts.note_newest = 0;
        if (got == (u32)ALL_SLOTS) ts.note_done = 1;
    } else {
        ts.note_on = ts.note_done = ts.note_newest = 0;
    }
    ts.note_landed = got;
    if (landed) *landed = got;
    if (newest) *newest = ts.note_newest ? ts.note_newest - 1u : (u32)SLOTS;
    return want && !ts.note_done && ts.live - ts.note_at < (u32)LATE_MS ? 1u : 0u;
}
