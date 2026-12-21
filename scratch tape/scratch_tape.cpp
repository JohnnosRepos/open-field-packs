// The pack `scratch tape`, version 1, for OS 1.7.3 under the base whose mark is op1f_tape_asks_1: each tape can have one
// scratch tape of its own, a short tap of the TAPE key away. The tapes are loaded, made, named, deleted and hidden by
// the base (the names beside op1f_tape_asks_1 in build_r6e_card.h); this file decides when.
//
// What the owner meets:
//   a tap of TAPE on the tape screen (SHORTCUT: TAP, or DOUBLE for two taps): from a tape to its scratch, made empty at
//     the first tap; from the scratch back to its tape. No free place: the box NO ROOM FOR A SCRATCH TAPE;
//   the word SCRATCH in ochre under the track number while the scratch is the tape loaded, and in the tape list;
//   the list shows a scratch only while it is the one loaded; a tape deleted takes its scratch with it.
//
// What is kept, one member `scratch_tape` in each tape's own file: a master {"id":N,"in":S}, its scratch
// {"of":N,"at":P,"in":S}. The numbers behind "at" (the master's) and "in" (the tape's own) are rows: 0 to 7 the unit's
// places, 8 to 23 the tapes the pack vtape adds. A copy of a tape stands in another row than the one its value names: it
// is an ordinary tape, with no scratch, never hidden nor deleted. `null`, or no value: an ordinary tape. N is 1 to 2^30.
//
// How it is built:
//   the brain (brain_ functions, struct Brain): every decision. It is told what happened (a tap, a load with the loaded
//     tape's value, a place read, an ask's answer and state, a set's answer) and says what to do next (brain_next: an
//     Order). It calls nothing of the base, and it decides nothing before all eight places were read since the last
//     load told, disk mode or ask;
//   the hands (scratch_tape_frame): carry the orders out, one after the other, and tell the brain the answers;
//   the input function (the key thread; a note's key may come on the audio thread): counts taps in one word, no more;
//   the paint: a late function (base 61), so that a pack that repaints the tape screen does not cover it.
//
// The order that keeps a bond through a switch or a power cut:
//   1. the master's id is set, and the pack waits until the base says the tape's values were written into the tape's
//      document (OP1F_KEPT_SAVED), SAVE_MOST ms at most; the base's ask waits for that writer too, and the eject writes
//      the document into the file;
//   2. only then is the new tape asked for, made under its own label;
//   3. its value is set in the very frame its load is told. A cut before it reaches the file leaves an empty
//      tape with no value: an ordinary one, shown in the list. It is never taken for the scratch by its label: a tape of
//      the owner's own may carry that label, and a scratch is deleted with its master.
// A tape is deleted only after a place that held master N was seen empty while the pack runs, N being in no other place,
// and after the scratch's own file was read again in the frame of the ask.
//
// Written straight for OS 1.7.3. The only addresses of the firmware here are four file functions, for two small files of
// the pack vtape's that say which of its tapes stands in its place (rows_read). Nothing is divided.

#include "build_r6e_card.h"

typedef unsigned int u32;
typedef int i32;
typedef unsigned char u8;

extern "C" const Op1fCard op1f_card_scratch_tape OP1F_NAMED("op1f_card_scratch_tape");

// ---- the base's names for tapes asked for by a pack, taken weak under names of this file's own, so that they
// stand beside the header's when it has them: on a base without the mark every one is 0 and the pack does nothing.

enum { ASK_LOAD = 1, ASK_NEW = 2, ASK_DELETE = 3, ASK_LABEL = 4 };          // OP1F_TAPE_LOAD and the rest
enum { ASK_FOLLOW = 1, ASK_KEEP_UNDO = 2 };
enum { ASK_REFUSED = 1, ASK_BUSY = 2 };
enum { ST_NONE = 0, ST_WAITING = 1, ST_DONE = 2, ST_UNIT_BUSY = -1, ST_NO_ROOM = -2, ST_GONE = -3, ST_FAILED = -4, ST_DISK_FULL = -5 };
struct TapeAsk { u32 bytes, what, place, flags; char label[16]; };          // Op1fTapeAsk, 32 bytes
static_assert(sizeof(TapeAsk) == 32, "the base's record of an ask");

extern "C" const unsigned tape_asks_1 OP1F_NAMED("op1f_tape_asks_1") __attribute__((weak));
extern "C" int tape_ask(const Op1fCard* card, const TapeAsk* ask) OP1F_NAMED("op1f_tape_ask") __attribute__((weak));
extern "C" int tape_ask_state(const Op1fCard* card, unsigned* place) OP1F_NAMED("op1f_tape_ask_state") __attribute__((weak));
extern "C" void tape_ask_end(const Op1fCard* card) OP1F_NAMED("op1f_tape_ask_end") __attribute__((weak));
extern "C" int tape_hide(const Op1fCard* card, unsigned places) OP1F_NAMED("op1f_tape_hide") __attribute__((weak));
extern "C" void tape_aside_say(const Op1fCard* card, int aside) OP1F_NAMED("op1f_tape_aside_say") __attribute__((weak));
extern "C" int tape_list(unsigned* place) OP1F_NAMED("op1f_tape_list") __attribute__((weak));
extern "C" int tape_undo_room(const Op1fCard* card, void* buffer, unsigned bytes) OP1F_NAMED("op1f_tape_undo_room") __attribute__((weak));
// Every key down and knob turn that reaches the base, counted before the first pack sees it: a key another pack took.
extern "C" unsigned input_events(void) OP1F_NAMED("op1f_input_events") __attribute__((weak));
// The sign that the pack vtape (more tapes in one of the eight places) runs: its directory of pictures, the one name its
// file offers (version 8's; its card is not offered). The loader joins a weak name once every pack that runs is known,
// so the order of the files does not matter. Only the address is looked at.
extern "C" const unsigned vtape_art OP1F_NAMED("op1f_art_vtape") __attribute__((weak));
// Names of earlier bases (61, 71, 79), weak too: the loader leaves a pack out for a strong name nobody offers.
extern "C" int op1f_tape_place(const Op1fCard* card, unsigned place, const char* key, Op1fTapePlace* out, char* text, unsigned room)
    OP1F_NAMED("op1f_tape_place") __attribute__((weak));
extern "C" int op1f_tape_now(Op1fTapeNow* now) OP1F_NAMED("op1f_tape_now") __attribute__((weak));
extern "C" int op1f_late_join(const Op1fCard* card, Op1fLateFn fn) OP1F_NAMED("op1f_late_join") __attribute__((weak));
extern "C" int op1f_option(const Op1fCard* card, unsigned option) OP1F_NAMED("op1f_option") __attribute__((weak));
extern "C" void* op1f_memory(const Op1fCard* card, unsigned ask) OP1F_NAMED("op1f_memory") __attribute__((weak));

#ifndef TAPE_ASKS                       // the PC's harness answers for the mark itself
#define TAPE_ASKS (&tape_asks_1 != 0 && &tape_ask != 0 && &op1f_tape_place != 0 && &op1f_tape_now != 0 && &op1f_late_join != 0)
#endif

#ifndef INPUT_EVENTS
#define INPUT_EVENTS (&input_events != 0)
#endif
#ifndef VTAPE_RUNS
#define VTAPE_RUNS (&vtape_art != 0)
// The unit's own file functions, as open-field's base calls them (module/build_r2_folders.cpp): for the two small files
// of vtape's below alone. Read on the display thread; nothing of another pack's is ever written.
typedef int (*FileSizeFn)(const char* path);
typedef int (*FileOpenFn)(const char* path, const char* mode);
typedef int (*FileReadFn)(void* buffer, int size, int count, int descriptor);
typedef int (*FileCloseFn)(int descriptor);
#define FILE_SIZE ((FileSizeFn)0x8c051f9cu)
#define FILE_OPEN ((FileOpenFn)0x8fcba988u)
#define FILE_READ ((FileReadFn)0x8fcba954u)
#define FILE_CLOSE ((FileCloseFn)0x8fcba8acu)
#endif

#define LOG "packs/scratch tape/scratch_tape.cpp"
#define KEY "scratch_tape"

enum { PLACES = 8, NOWHERE = 8, LABEL = 16, TEXT = 48, VALUE_ROOM = 256 };
enum { ID_MOST = 1 << 30 };
enum { FRAME_LEVEL_4 = 40, INPUT_LEVEL_2 = 36, MODE_TAPE = 2, SCREEN_TAPE = 27, KEY_TAPE = 4, KEYS = 72 };
enum { UNDO_ASK = 2, UNDO_BYTES = 512 * 1024 };                              // the recipe's third ask: two whole histories with the part of `8 tracks`
enum { TAP_MOST = 300, DOUBLE_MOST = 400, HELD_MOST = 20000 };              // ms: a tap's length; between two taps; a key held longer than this missed its up
enum { TAP_WAITS = 1000,                // a tap waits this long for the eight places to be read, then is dropped
       SAVE_MOST = 1500,                // the wait for the master's id to be written
       ASK_AGAIN = 150, ASK_MOST = 3000, // a busy base or unit is asked again every so often (each has its line in the log), for so long
       ASK_LOST = 20000,                // an ask that never ends
       REST = 500, REST_TRIES = 20,     // an order of the pack's own that was refused is tried again
       LIST_ROUND = 500,                // the places read again this often while the tape list shows
       PLACE_TRIES = 8, POPUP_MS = 1600,
       SHUT_REST = 50 };                // no tape open: asked again this often

// ---- the brain ------------------------------------------------------------------------------------------------------

// What a tape is by its value. PLAIN: no value at all. CLEARED: null, or a value this version cannot read. UNKNOWN: its
// file could not be read.
// STRAY: a value in another row than the one it names: a copy (vtape's are told as plain loads).
enum { PLAIN = 0, CLEARED = 1, MASTER = 2, SCRATCH = 3, UNKNOWN = 4, STRAY = 5 };
struct Known { u32 there, kind, id, at, in; char label[LABEL]; };      // at, in: rows, NO_ROW for none

// Which of the 24 rows stand behind the eight places, read from vtape's own two files before each round (vtape offers no
// call for it yet). The place `slot` is the one its tapes take turns in; `lib` the one there now: 0 the place's own tape
// (row `slot`), 1 to 16 a tape of its library (rows 8 to 23). `used`: the bit of each of the 17 that is a tape. `bad`: the
// files are there and not understood, or a switch of vtape's was cut and is still to be done again: then nothing is taken
// for a copy, nothing is deleted and no bond begun.
enum { ROWS = 24, NO_ROW = 99, LIBRARY = 16, LIB_ENTRY = 24, LIB_BYTES = 4 + 17 * LIB_ENTRY + 4 };
struct Rows { u32 bad, slot, lib, used; };
// What each row's tape was found to be since the start: the id of the master it is, NOBODY for any other tape, UNSEEN when
// not read yet. ODD over the id: a master's value naming another row, in a tape vtape holds: a copy, or moved there.
enum { UNSEEN = 0u, ODD = 0x80000000u, NOBODY = 0xffffffffu };

enum { DO_NOTHING = 0, DO_READ = 1, DO_CHECK = 2, DO_SET = 3, DO_ASK = 4, DO_HIDE = 5, DO_POPUP = 6, DO_LOOK = 7 };
enum { POPUP_NO_ROOM = 1, POPUP_NO_MASTER = 2, POPUP_DISK_FULL = 3, POPUP_AWAY = 4, POPUP_NOT_READ = 5 };
struct Order { u32 what, place, ask, flags, bits, popup; char label[LABEL]; char text[TEXT]; };

enum { IDLE = 0, SAVING = 1, ASKING = 2, WAITING = 3 };                     // the step
enum { FOR_SCRATCH = 1, FOR_MASTER = 2, FOR_NEW = 3, FOR_DELETE = 4, FOR_LABEL = 5, FOR_AWAY = 6 };   // what an ask is for
enum { SET_NOTHING = 0, SET_CLEAR = 1, SET_ID = 2, SET_OF = 3, SET_HERE = 4 };            // a value to set on the loaded tape

struct Brain {
    Known read[PLACES];                 // the places as the last round read them
    Known cur;                          // the loaded tape (its label only in read[here])
    u32 here;                           // its place, NOWHERE when none of the eight says it is the one
    u32 next, whole, doubt, fails;      // the round: the place read next, all read, a place not readable, tries at it
    u32 round_ms;
    u32 held[ROWS];                     // what each row's tape is, as read since the start
    u32 look, looked;                   // the round: the row of a tape vtape holds to be read next, the bits of those tried
    u32 unsure;                         // a master in another row than its value names, and whether it is a copy cannot be told yet
    u32 doom[PLACES];                   // a scratch whose master N was deleted: N, at the scratch's place
    u32 foreign;                        // a load the pack did not ask for, not yet looked at
    u32 left_kind, left_id, left_place; // the loaded tape at the last round
    u32 home;                           // the id of a master to load, the unit having loaded its scratch by itself (or 0)
    u32 hide, hide_said, hide_ms;       // the hidden places wanted, told to the base, and when last tried
    u32 tap, tap_ms;
    u32 over, over_ms;                  // a switch was done, and when: a tap begun before it is dropped
    u32 mark_at;                        // the loaded tape's place for the mark in the list: the last round's, none after a load
    u32 relabel;                        // the scratch was loaded by a tap: its label looked at once
    u32 set, set_id, set_at, set_in;    // the value to set
    u32 step, step_ms, why, checked;    // the ask under way
    u32 ask_ms, asked;                  // the last try and whether there was one
    u32 new_id, new_at;                 // NEW: the master's id and place
    u32 made;                           // the last load told was a tape just made
    u32 saved;                          // the tape's values written since the id was set
    u32 rest_ms, rests;                 // the pack's own orders rest after a refusal
    u32 popup;
    u32 aside, aside_off;               // the loaded tape stands beside another, or does not any more: to be said
    u32 seed;
    u32 vtape;                          // the pack vtape runs: a tape may be away from its place
    Rows rows;                          // as read before this round
    Order ask;
};

static void copy_label(char* to, const char* from) {
    u32 i = 0;
    for (; i + 1u < (u32)LABEL && from[i]; ++i) to[i] = from[i];
    for (; i < (u32)LABEL; ++i) to[i] = 0;
}

static u32 same_label(const char* a, const char* b) {
    for (u32 i = 0; i < (u32)LABEL; ++i) {
        if (a[i] != b[i]) return 0;
        if (a[i] == 0) return 1;
    }
    return 1;
}

// 1 when a label has the form the pack gives (five signs at most and " scratch", or "scratch"): another one is the
// owner's own name for the scratch, and stays.
static u32 packs_label(const char* label) {
    const char* tail = " scratch";
    u32 n = 0, t = 8;
    while (n + 1u < (u32)LABEL && label[n]) ++n;
    if (n > 5u + t || n + 1u < t) return 0;
    for (u32 i = 1; i <= (n < t ? n : t); ++i)
        if (label[n - i] != tail[t - i]) return 0;
    return 1;
}

// The scratch's label: the master's, cut from its front to five signs, and " scratch" (`2026-336#01`: `36#01 scratch`):
// thirteen signs, as many as the tape list shows whole. A master that was a scratch itself gives its own name, not
// `ratch scratch`.
static void scratch_label(const char* master, char* out) {
    const char* tail = " scratch";
    u32 n = 0, at = 0;
    if (packs_label(master)) {
        copy_label(out, master);
        return;
    }
    while (n + 1u < (u32)LABEL && master[n]) ++n;
    u32 from = n > 5u ? n - 5u : 0u;
    if (from)                                                              // cut: not beginning with what joined it
        while (from < n && (master[from] == '-' || master[from] == ' ' || master[from] == '_' || master[from] == '.')) ++from;
    for (u32 i = from; i < n; ++i) out[at++] = master[i] >= ' ' && master[i] <= '~' ? master[i] : '-';     // the base takes plain signs only
    for (u32 i = at ? 0u : 1u; tail[i]; ++i) out[at++] = tail[i];
    for (; at < (u32)LABEL; ++at) out[at] = 0;
}

static u32 put_word(char* out, u32 at, const char* word) {
    for (u32 i = 0; word[i]; ++i) out[at++] = word[i];
    return at;
}

static const u32 POWERS[10] = { 1000000000u, 100000000u, 10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u, 1u };

static u32 put_number(char* out, u32 at, u32 n) {
    u32 begun = 0;
    for (u32 i = 0; i < 10u; ++i) {
        u32 digit = 0;
        while (n >= POWERS[i]) { n -= POWERS[i]; ++digit; }
        if (digit || begun || i == 9u) { out[at++] = (char)('0' + digit); begun = 1; }
    }
    return at;
}

// One whole number above 0 behind a ':' at text[i], or 0 (none, or past ID_MOST). `zero` gets 1 for a plain 0.
static u32 number_at(const char* text, u32 i, u32 n, u32* zero) {
    while (i < n && text[i] == ' ') ++i;
    u32 value = 0, digits = 0;
    for (; i < n && text[i] >= '0' && text[i] <= '9'; ++i) {
        if (++digits > 10u || value > 107374182u) return 0;                // over 2^30 at the next digit
        value = value * 10u + (u32)(text[i] - '0');
    }
    *zero = digits != 0 && value == 0 ? 1u : 0u;
    return value <= (u32)ID_MOST ? value : 0u;
}

// A value's text into what the tape is. Members this version does not know are passed over.
static void parse(const char* text, i32 bytes, Known* k) {
    k->kind = PLAIN;
    k->id = 0;
    k->at = k->in = NO_ROW;
    if (bytes <= 0) return;
    k->kind = CLEARED;
    u32 n = (u32)bytes, depth = 0, id = 0, of = 0;
    for (u32 i = 0; i < n; ++i) {
        char c = text[i];
        if (c == '{' || c == '[') { ++depth; continue; }
        if (c == '}' || c == ']') { if (depth) --depth; continue; }
        if (c != '"') continue;
        u32 from = ++i;
        while (i < n && text[i] != '"') i += text[i] == '\\' ? 2u : 1u;
        if (depth != 1u || i != from + 2u || i + 1u >= n || text[i + 1u] != ':') continue;
        u32 zero = 0, value = number_at(text, i + 2u, n, &zero);
        if (text[from] == 'i' && text[from + 1u] == 'd') id = value;
        else if (text[from] == 'o' && text[from + 1u] == 'f') of = value;
        else if (zero || (value > 0 && value < (u32)ROWS)) {
            if (text[from] == 'a' && text[from + 1u] == 't') k->at = value;
            else if (text[from] == 'i' && text[from + 1u] == 'n') k->in = value;
        }
    }
    if (of) { k->kind = SCRATCH; k->id = of; }
    else if (id) { k->kind = MASTER; k->id = id; }
}

static void brain_start(Brain* b) {
    u8* bytes = (u8*)b;
    for (u32 i = 0; i < sizeof(Brain); ++i) ((volatile u8*)bytes)[i] = 0;
    b->here = b->left_place = b->mark_at = b->rows.slot = NOWHERE;
}

static void round_want(Brain* b) {
    b->next = b->whole = b->doubt = b->fails = b->looked = b->unsure = 0;
    b->look = NO_ROW;
    b->here = NOWHERE;
}

// The row of the tape in a place.
static u32 row_of(const Brain* b, u32 place) { return b->rows.lib && place == b->rows.slot ? (u32)PLACES - 1u + b->rows.lib : place; }

// vtape's number of a row's tape, 0 to 16; NO_ROW for a row that is one of the unit's other places.
static u32 number_of(const Brain* b, u32 row) {
    if (b->rows.slot >= (u32)PLACES || row >= (u32)ROWS) return NO_ROW;
    return row == b->rows.slot ? 0u : row >= (u32)PLACES ? row - (u32)PLACES + 1u : (u32)NO_ROW;
}

// 1 when a row's tape is one vtape holds beside its place: there, and in none of the eight places now.
static u32 row_kept(const Brain* b, u32 row) {
    u32 n = number_of(b, row);
    return n != (u32)NO_ROW && n != b->rows.lib ? b->rows.used >> n & 1u : 0u;
}

// 1 when a row has a tape. The tape in vtape's place leaves it by vtape's hand alone, its files told first.
static u32 row_there(const Brain* b, u32 row) {
    u32 n = number_of(b, row);
    if (n == (u32)NO_ROW) return row < (u32)PLACES ? b->read[row].there : 0u;
    if (n != b->rows.lib) return b->rows.used >> n & 1u;
    return b->read[b->rows.slot].there || (b->vtape && n != 0) ? 1u : 0u;
}

// The place of master `id`; NOWHERE when none of the eight is it.
static u32 master_place(const Brain* b, u32 id) {
    if (id == 0) return NOWHERE;
    for (u32 i = 0; i < (u32)PLACES; ++i)
        if (b->read[i].kind == (u32)MASTER && b->read[i].id == id) return i;
    return NOWHERE;
}

// Where master `id` is: IN one of the eight places, KEPT by vtape, GONE, or MAYBE there: what would tell cannot be read.
enum { GONE = 0, MAYBE = 1, KEPT = 2, IN = 3 };
static u32 master_where(const Brain* b, u32 id) {
    if (master_place(b, id) != (u32)NOWHERE || (b->cur.kind == (u32)MASTER && b->cur.id == id)) return IN;
    if (b->rows.bad) return MAYBE;
    u32 where = GONE;
    for (u32 row = 0; row < (u32)ROWS; ++row) {
        if (!row_kept(b, row)) continue;
        if (b->held[row] == id) return KEPT;
        if (b->held[row] == (u32)UNSEEN || b->held[row] == (id | (u32)ODD)) where = MAYBE;
    }
    for (u32 i = 0; i < (u32)PLACES; ++i)
        if (b->read[i].there && b->read[i].kind == (u32)UNKNOWN) where = MAYBE;
    return where;
}

// The place of the scratch of master `id`: the first. Two can be (one made while vtape held the other away): then neither
// is hidden nor deleted (scratch_only).
static u32 scratch_place(const Brain* b, u32 id) {
    for (u32 i = 0; i < (u32)PLACES; ++i)
        if (b->read[i].kind == (u32)SCRATCH && b->read[i].id == id) return i;
    return NOWHERE;
}

static u32 scratch_only(const Brain* b, u32 id) {
    u32 at = NOWHERE;
    for (u32 i = 0; i < (u32)PLACES; ++i)
        if (b->read[i].kind == (u32)SCRATCH && b->read[i].id == id) {
            if (at != (u32)NOWHERE) return NOWHERE;
            at = i;
        }
    return at;
}

// The places hidden in the tape list (B 6): a scratch that is not loaded and whose master is in one of the eight places, or
// is a tape vtape holds; one about to be deleted stays hidden. Any other shows, so that none is lost out of sight; while
// vtape's files are not understood, those hidden before stay so.
static void hide_count(Brain* b) {
    u32 bits = 0;
    for (u32 i = 0; i < (u32)PLACES; ++i) {
        const Known* k = &b->read[i];
        if (!k->there || k->kind != (u32)SCRATCH || i == b->here || scratch_only(b, k->id) != i) continue;
        u32 where = master_where(b, k->id);
        if (where == (u32)IN || b->doom[i] == k->id || (where == (u32)KEPT && b->vtape) || (b->rows.bad && (b->hide_said >> i & 1u))) bits |= 1u << i;
    }
    b->hide = bits;
}

static void want_set(Brain* b, u32 what, u32 id, u32 at) {
    b->set = what;
    b->set_id = id;
    b->set_at = at;
}

// The masters in another row than their value names: a copy while the original is there (in the eight, or held by vtape),
// and then an ordinary tape; else the master itself, moved by the computer in the disk mode. Of two such, the first.
static void copies_find(Brain* b) {
    if (b->rows.bad) return;
    for (u32 i = 0; i < (u32)PLACES; ++i) {
        Known* k = &b->read[i];
        if (k->kind != (u32)MASTER || k->in == row_of(b, i)) continue;
        u32 copy = 0, unsure = 0;
        if (row_kept(b, k->in)) {
            copy = b->held[k->in] == k->id ? 1u : 0u;
            unsure = b->held[k->in] == (u32)UNSEEN || b->held[k->in] == (k->id | (u32)ODD) ? 1u : 0u;
        }
        for (u32 j = 0; j < (u32)PLACES; ++j) {
            const Known* o = &b->read[j];
            if (j == i || !o->there) continue;
            if (o->kind == (u32)MASTER && o->id == k->id && (j < i || o->in == row_of(b, j))) copy = 1;
            if (o->kind == (u32)UNKNOWN && row_of(b, j) == k->in) unsure = 1;
        }
        if (copy) k->kind = STRAY;
        else if (unsure) { k->kind = UNKNOWN; b->doubt = b->unsure = 1; }
    }
}

// The row of a tape vtape holds that must be read before the round can end: the one a master's value names, to tell a copy
// from the master; the ones that may be the master of a scratch, the row its value names first. NO_ROW for none.
static u32 look_next(const Brain* b) {
    if (b->rows.bad || b->rows.slot >= (u32)PLACES) return NO_ROW;
    for (u32 i = 0; i < (u32)PLACES; ++i) {
        const Known* k = &b->read[i];
        u32 row = k->kind == (u32)MASTER && k->in != row_of(b, i) ? k->in : k->kind == (u32)SCRATCH && master_where(b, k->id) == (u32)MAYBE ? k->at : (u32)NO_ROW;
        if (row_kept(b, row) && b->held[row] == (u32)UNSEEN && !(b->looked >> row & 1u)) return row;
        if (k->kind != (u32)SCRATCH || row == (u32)NO_ROW) continue;
        for (row = 0; row < (u32)ROWS; ++row)
            if (row_kept(b, row) && b->held[row] == (u32)UNSEEN && !(b->looked >> row & 1u)) return row;
    }
    return NO_ROW;
}

// The tape of a row is no more: where it was a master, and that master stands nowhere else, its scratch goes too.
static void row_gone(Brain* b, u32 row, u32 ms) {
    u32 id = b->held[row];
    b->held[row] = UNSEEN;
    if (id == (u32)UNSEEN || (id & (u32)ODD) != 0 || master_where(b, id) != (u32)GONE) return;
    u32 s = scratch_only(b, id);
    if (s == (u32)NOWHERE) return;
    b->doom[s] = id;
    b->rest_ms = ms;
    b->rests = 0;
}

// Every place read: what follows from it.
static void brain_digest(Brain* b, u32 ms) {
    b->whole = 1;
    b->round_ms = ms;
    copies_find(b);
    if (b->here < (u32)PLACES) {
        b->cur.kind = b->read[b->here].kind;
        b->cur.id = b->read[b->here].id;
        b->cur.at = b->read[b->here].at;
    }
    if (b->foreign) {
        b->foreign = 0;
        if (b->here < (u32)PLACES && (b->hide_said >> b->here & 1u) != 0 && b->cur.kind == (u32)SCRATCH)
            b->home = b->cur.id;                                           // a hidden scratch the unit chose by itself
        else if (b->left_kind == (u32)SCRATCH && b->left_place < (u32)PLACES && !b->read[b->left_place].there && b->cur.kind != (u32)SCRATCH)
            b->home = b->left_id;                                          // the loaded scratch was deleted
    }
    // What each row holds now, and what is no more. After a round with a place that could not be read, a row found empty keeps
    // what it held: the next whole round decides on it.
    if (!b->rows.bad) {
        for (u32 i = 0; i < (u32)PLACES; ++i)
            if (b->read[i].there && b->read[i].kind != (u32)UNKNOWN) b->held[row_of(b, i)] = b->read[i].kind == (u32)MASTER ? b->read[i].id : (u32)NOBODY;
        for (u32 row = 0; row < (u32)ROWS && !b->doubt; ++row)
            if (b->held[row] != (u32)UNSEEN && !row_there(b, row)) row_gone(b, row, ms);
    }
    u32 others = 0;
    for (u32 i = 0; i < (u32)PLACES; ++i) {
        if (b->read[i].there && i != b->here) ++others;
        if (b->doom[i] && (b->read[i].kind != (u32)SCRATCH || b->read[i].id != b->doom[i] || master_where(b, b->doom[i]) >= (u32)KEPT))
            b->doom[i] = 0;
    }
    if (b->here < (u32)PLACES && !b->set) {
        u32 here = b->here;
        if (b->doom[here] && !others && !b->doubt) want_set(b, SET_CLEAR, 0, 0);    // the only tape left: an ordinary one
        if (b->cur.kind == (u32)STRAY) want_set(b, SET_CLEAR, 0, 0);            // a copy: an ordinary tape
        if (b->cur.kind == (u32)MASTER && !b->rows.bad && !b->doubt && b->read[here].in != row_of(b, here)) {    // moved: its value names its row again
            want_set(b, SET_HERE, b->cur.id, 0);
            b->set_in = row_of(b, here);
        }
        // Its master is in none of the eight places (deleted before the last start, or while the pack was away) nor held by
        // vtape: an ordinary tape, so that its sounds are its own again.
        if (b->cur.kind == (u32)SCRATCH && !b->doom[here] && !b->doubt && master_where(b, b->cur.id) == (u32)GONE)
            want_set(b, SET_CLEAR, 0, 0);
    }
    b->left_kind = b->cur.kind;
    b->left_id = b->cur.id;
    b->left_place = b->mark_at = b->here;
    hide_count(b);
}

// A tape load told, with the loaded tape's value. `made`: a tape just made, new or a copy.
static void brain_load_told(Brain* b, u32 made, const char* text, i32 bytes) {
    u32 ours = b->step == (u32)WAITING && b->why <= (u32)FOR_NEW;
    parse(text, bytes, &b->cur);
    b->made = made;
    b->set = SET_NOTHING;                                                  // it was the tape left's
    b->aside = b->aside_off = 0;
    b->mark_at = NOWHERE;
    if (!ours) {
        b->foreign = 1;
        b->tap = 0;
        b->relabel = 0;
        if (b->step != (u32)WAITING) b->step = IDLE;
        if (made && b->cur.kind >= (u32)MASTER) want_set(b, SET_CLEAR, 0, 0);       // a copy: of a master or of a scratch
    }
    if (b->cur.kind == (u32)SCRATCH && !b->set) b->aside = 1;
    round_want(b);
}

static void round_ends(Brain* b, u32 ms) {
    b->look = look_next(b);
    if (b->look == (u32)NO_ROW) brain_digest(b, ms);
}

// One place read: op1f_tape_place's answer. Answers nothing new for OP1F_NOT_NOW (asked again at the next frame).
static void brain_place(Brain* b, i32 got, const Op1fTapePlace* place, const char* text, u32 ms) {
    if (b->whole || b->next >= (u32)PLACES || got == (i32)OP1F_NOT_NOW) return;
    Known* k = &b->read[b->next];
    if (got < 0 && got != (i32)OP1F_BAD_VALUE) {
        if (++b->fails < (u32)PLACE_TRIES) return;
        k->there = 1;
        k->kind = UNKNOWN;
        k->id = 0;
        k->at = k->in = NO_ROW;
        copy_label(k->label, place->label);
        b->doubt = 1;
    } else {
        k->there = got >= 0 && place->there ? 1u : 0u;
        parse(text, k->there ? got : 0, k);
        if (k->kind == (u32)SCRATCH && !b->rows.bad && k->in != row_of(b, b->next)) k->kind = STRAY;   // a master: copies_find
        copy_label(k->label, place->label);
    }
    if (k->there && place->loaded) b->here = b->next;
    b->fails = 0;
    if (++b->next == (u32)PLACES) round_ends(b, ms);
}

// A tape vtape holds was read: the value in its own file. `got`: below 0, it could not be read.
static void brain_looked(Brain* b, u32 row, i32 got, const char* text, u32 ms) {
    if (b->whole || b->next < (u32)PLACES || row >= (u32)ROWS) return;
    b->looked |= 1u << row;
    if (got >= 0) {
        Known k;
        parse(text, got, &k);
        b->held[row] = k.kind != (u32)MASTER ? (u32)NOBODY : k.in == row ? k.id : k.id | (u32)ODD;
    }
    round_ends(b, ms);
}

// A tap that began at `began`. None is kept for after a switch (B 9).
static void brain_tap(Brain* b, u32 began, u32 ms) {
    if (b->step != (u32)IDLE && (b->why <= (u32)FOR_NEW || b->why == (u32)FOR_AWAY)) return;
    if (b->over && (i32)(began - b->over_ms) <= 0) return;
    if (b->set == (u32)SET_ID || b->home) return;
    b->tap = 1;
    b->tap_ms = ms;
}

static void ask_begin(Brain* b, u32 why, u32 what, u32 place, u32 flags, u32 ms) {
    b->step = ASKING;
    b->step_ms = ms;
    b->why = why;
    b->checked = b->asked = 0;
    b->ask.ask = what;
    b->ask.place = place;
    b->ask.flags = flags;
    for (u32 i = 0; i < (u32)LABEL; ++i) ((volatile char*)b->ask.label)[i] = 0;
}

static void ask_new(Brain* b, u32 step, u32 ms) {
    ask_begin(b, FOR_NEW, ASK_NEW, 0, 0, ms);
    b->step = step;
    b->new_id = b->cur.id;
    b->new_at = row_of(b, b->here);
    if (b->here < (u32)PLACES) scratch_label(b->read[b->here].label, b->ask.label);
    else scratch_label("", b->ask.label);
}

// An id unlike every one found in the eight places: mixed from the clock and the label, for a library tape of vtape's
// that is away may hold one too.
static u32 id_new(const Brain* b, u32 ms) {
    u32 x = b->seed ^ ms * 2654435761u ^ (b->here + 1u) << 24;
    if (b->here < (u32)PLACES)
        for (u32 i = 0; b->read[b->here].label[i]; ++i) x = (x ^ (u8)b->read[b->here].label[i]) * 16777619u;
    for (;;) {
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;
        x += 0x9e3779b9u;
        u32 id = (x >> 2 & (u32)(ID_MOST - 1)) + 1u, used = 0;
        for (u32 i = 0; i < (u32)PLACES; ++i) used |= b->read[i].id == id ? 1u : 0u;
        if (!used) return id;
    }
}

// The tap, with every place known.
static void tap_take(Brain* b, u32 ms) {
    b->tap = 0;
    if (b->cur.kind == (u32)UNKNOWN) return;
    if (b->cur.kind == (u32)SCRATCH) {
        u32 master = master_place(b, b->cur.id);
        if (master == (u32)NOWHERE) b->popup = b->vtape && master_where(b, b->cur.id) == (u32)KEPT ? POPUP_AWAY : POPUP_NO_MASTER;
        else ask_begin(b, FOR_MASTER, ASK_LOAD, master, 0, ms);
        return;
    }
    u32 s = NOWHERE;
    u32 elsewhere = b->rows.bad && b->cur.kind == (u32)MASTER && b->here < (u32)PLACES && b->read[b->here].in != row_of(b, b->here) ? 1u : 0u;     // a copy perhaps
    if (b->cur.kind == (u32)MASTER && !elsewhere) s = scratch_place(b, b->cur.id);
    if (s != (u32)NOWHERE) {
        ask_begin(b, FOR_SCRATCH, ASK_LOAD, s, ASK_FOLLOW, ms);
        b->relabel = 1;
        return;
    }
    if (b->rows.bad && (b->vtape || elsewhere)) { b->popup = POPUP_NOT_READ; return; }    // which row this is cannot be told: no bond begun
    u32 room = 0;
    for (u32 i = 0; i < (u32)PLACES; ++i) room |= b->read[i].there ? 0u : 1u;
    if (!room) { b->popup = POPUP_NO_ROOM; return; }
    if (b->cur.kind == (u32)MASTER) ask_new(b, ASKING, ms);
    else {                                                                 // then the wait, then NEW (brain_set_answer)
        want_set(b, SET_ID, id_new(b, ms), 0);
        b->set_in = row_of(b, b->here);
    }
}

// What to do next; DO_NOTHING when nothing is. `list`: the tape list shows.
static u32 brain_next(Brain* b, u32 ms, u32 list, Order* o) {
    o->what = DO_NOTHING;
    if (b->set) {
        u32 at = 0;
        if (b->set == (u32)SET_CLEAR) at = put_word(o->text, 0, "null");
        else {
            at = put_word(o->text, 0, b->set == (u32)SET_OF ? "{\"of\":" : "{\"id\":");
            at = put_number(o->text, at, b->set_id);
            if (b->set == (u32)SET_OF) {
                at = put_word(o->text, at, ",\"at\":");
                at = put_number(o->text, at, b->set_at);
            }
            at = put_word(o->text, at, ",\"in\":");
            at = put_number(o->text, at, b->set_in);
            at = put_word(o->text, at, "}");
        }
        o->text[at] = 0;
        return o->what = DO_SET;
    }
    if (b->popup) {
        o->popup = b->popup;
        b->popup = 0;
        return o->what = DO_POPUP;
    }
    if (b->whole && b->hide != b->hide_said && ms - b->hide_ms >= (u32)ASK_AGAIN) {
        b->hide_ms = ms;
        o->bits = b->hide;
        return o->what = DO_HIDE;
    }
    if (b->step == (u32)WAITING) return DO_NOTHING;
    if (b->step == (u32)SAVING) {
        if (!b->saved && ms - b->step_ms < (u32)SAVE_MOST) return DO_NOTHING;
        b->step = ASKING;
        b->step_ms = ms;
    }
    if (b->step == (u32)IDLE) {
        if (b->tap && ms - b->tap_ms > (u32)TAP_WAITS) b->tap = 0;
        if (!b->whole && b->next >= (u32)PLACES) {
            o->place = b->look;
            return o->what = DO_LOOK;
        }
        if (!b->whole) {
            o->place = b->next;
            return o->what = DO_READ;
        }
        u32 rested = (i32)(ms - b->rest_ms) >= 0 ? 1u : 0u;
        u32 away = NOWHERE;                                                // the master of the loaded scratch was deleted: another tape is
        if (b->here < (u32)PLACES && b->doom[b->here])                     // loaded at once, so that nothing more is recorded on a tape about
            for (u32 i = (u32)PLACES; i-- > 0;)                            // to go; a tape the list shows before a hidden one
                if (b->read[i].there && i != b->here && !b->doom[i] && (away == (u32)NOWHERE || !(b->hide >> i & 1u) || (b->hide >> away & 1u))) away = i;
        if (away != (u32)NOWHERE) {
            if (rested) ask_begin(b, FOR_AWAY, ASK_LOAD, away, 0, ms);
            b->tap = 0;
        } else if (b->home && rested) {
            u32 master = master_place(b, b->home);
            if (master == (u32)NOWHERE || master == b->here) b->home = 0;
            else ask_begin(b, FOR_MASTER, ASK_LOAD, master, 0, ms);
        } else if (b->tap) {
            tap_take(b, ms);
            if (b->step == (u32)IDLE) return b->popup || b->set ? brain_next(b, ms, list, o) : (u32)DO_NOTHING;
        } else if (b->relabel) {
            b->relabel = 0;
            u32 master = b->cur.kind == (u32)SCRATCH ? master_place(b, b->cur.id) : (u32)NOWHERE;
            if (master < (u32)PLACES && b->here < (u32)PLACES) {
                char label[LABEL];
                scratch_label(b->read[master].label, label);
                if (packs_label(b->read[b->here].label) && !same_label(label, b->read[b->here].label)) {
                    ask_begin(b, FOR_LABEL, ASK_LABEL, b->here, 0, ms);
                    copy_label(b->ask.label, label);
                }
            }
        } else if (rested) {
            for (u32 i = 0; i < (u32)PLACES && b->step == (u32)IDLE; ++i)
                if (b->doom[i] && i != b->here) ask_begin(b, FOR_DELETE, ASK_DELETE, i, 0, ms);
        }
        if (b->step == (u32)IDLE) {
            if (list ? ms - b->round_ms >= (u32)LIST_ROUND : b->unsure && ms - b->round_ms >= 2u * (u32)LIST_ROUND) round_want(b);
            return DO_NOTHING;
        }
    }
    if (b->asked && ms - b->ask_ms < (u32)ASK_AGAIN) return DO_NOTHING;     // ASKING, and it was busy
    o->place = b->ask.place;
    if (b->why == (u32)FOR_DELETE && !b->checked) return o->what = DO_CHECK;
    o->ask = b->ask.ask;
    o->flags = b->ask.flags;
    copy_label(o->label, b->ask.label);
    return o->what = DO_ASK;
}

// The ask ended without being done. The pack's own orders (home, a delete) are tried again after a rest.
static void ask_fails(Brain* b, u32 ms) {
    b->step = IDLE;
    b->relabel = 0;
    round_want(b);
    if (b->why != (u32)FOR_DELETE && b->why != (u32)FOR_AWAY && !b->home) return;
    b->rest_ms = ms + (u32)REST;
    if (++b->rests < (u32)REST_TRIES) return;
    b->rests = b->home = 0;
    for (u32 i = 0; i < (u32)PLACES; ++i) b->doom[i] = 0;
}

// The place of a delete read again right before it: the same scratch still, and the delete goes on; else the round anew.
static void brain_checked(Brain* b, i32 got, const Op1fTapePlace* place, const char* text) {
    if (got == (i32)OP1F_NOT_NOW) return;
    Known k;
    parse(text, got, &k);
    u32 at = b->ask.place;
    if (b->rows.bad || (b->rows.lib && at == b->rows.slot)) k.kind = UNKNOWN;                // never the place vtape has a tape of its own in
    if (place->there && !place->loaded && k.kind == (u32)SCRATCH && k.in == row_of(b, at) && k.id == b->doom[at] && k.id != 0) { b->checked = 1; return; }
    b->step = IDLE;
    b->doom[at] = 0;
    round_want(b);
}

static void brain_set_answer(Brain* b, i32 answer, u32 ms) {
    if (answer == (i32)OP1F_NOT_NOW) return;                                // at the next frame; a load coming drops it
    u32 what = b->set;
    b->set = SET_NOTHING;
    if (answer != 0) return;
    Known* k = b->here < (u32)PLACES ? &b->read[b->here] : &b->cur;
    k->kind = b->cur.kind = what == (u32)SET_CLEAR ? (u32)CLEARED : what == (u32)SET_OF ? (u32)SCRATCH : (u32)MASTER;
    k->id = b->cur.id = what == (u32)SET_CLEAR ? 0u : b->set_id;
    k->at = b->cur.at = what == (u32)SET_OF ? b->set_at : (u32)NO_ROW;
    k->in = b->cur.in = what != (u32)SET_CLEAR ? b->set_in : (u32)NO_ROW;
    if (b->here < (u32)PLACES) {
        if (!b->rows.bad) b->held[row_of(b, b->here)] = k->kind == (u32)MASTER ? b->set_id : (u32)NOBODY;
        if (what != (u32)SET_OF) b->doom[b->here] = 0;
    }
    b->left_kind = b->cur.kind;
    b->left_id = b->cur.id;
    if (what == (u32)SET_OF) b->aside = 1;
    if (what == (u32)SET_CLEAR) b->aside_off = 1;                           // an ordinary tape from now on, while it stays loaded
    if (what == (u32)SET_ID) {
        b->saved = 0;
        ask_new(b, SAVING, ms);
    }
    if (b->whole) hide_count(b);
}

static void brain_ask_answer(Brain* b, i32 answer, u32 ms) {
    b->asked = 1;
    b->ask_ms = ms;
    b->checked = 0;                                                         // a delete asked again is looked at again
    if (answer == 0) { b->step = WAITING; return; }
    if (answer != (i32)ASK_BUSY || ms - b->step_ms > (u32)ASK_MOST) ask_fails(b, ms);
}

// The state of the ask under way. Answers 1 when it is over: the hands let the base know (op1f_tape_ask_end).
static u32 brain_ask_state(Brain* b, i32 state, u32 place, u32 ms) {
    if (b->step != (u32)WAITING) return 0;
    if (state == (i32)ST_WAITING && ms - b->step_ms < (u32)ASK_LOST) return 0;
    if (state == (i32)ST_UNIT_BUSY && ms - b->step_ms <= (u32)ASK_MOST) {   // nothing changed: asked again
        b->step = ASKING;
        return 1;
    }
    if (state == (i32)ST_DONE) {
        b->step = IDLE;
        b->rests = 0;
        if (b->why <= (u32)FOR_NEW) { b->over = 1; b->over_ms = ms; }
        if (b->why == (u32)FOR_MASTER) b->home = 0;
        if (b->why == (u32)FOR_NEW && b->made && b->cur.kind == (u32)PLAIN && place < (u32)PLACES) { want_set(b, SET_OF, b->new_id, b->new_at); b->set_in = row_of(b, place); }
        if (b->why == (u32)FOR_DELETE) b->doom[b->ask.place] = 0;
        if (b->why == (u32)FOR_LABEL) copy_label(b->read[b->ask.place].label, b->ask.label);
        else round_want(b);
        return 1;
    }
    if (state == (i32)ST_NO_ROOM) b->popup = POPUP_NO_ROOM;
    if (state == (i32)ST_DISK_FULL && b->why <= (u32)FOR_NEW && !b->home) b->popup = POPUP_DISK_FULL;
    ask_fails(b, ms);
    return 1;
}

// ---- the input (the key thread; a note's key may come on the audio thread) ----------------------------------------------

// Taps of TAPE: the low half counts every tap, the high half the taps that were the second of two. Written by the key
// thread alone (TAPE is a key of its own), read by the frame.
static volatile u32 taps;
static volatile u32 tap_open, tap_second, tap_down_ms, tap_track, tap_up_ms, tap_before;
static volatile u32 tap_events;                     // the base's count of events at the last down of TAPE, that down in it
static volatile u32 held_ms[KEYS];                  // a key down: the clock (never 0); 0 up
static volatile u32 input_shut = 1;                 // said by the frame: the tape list or the disk mode is up, or no base part

static u32 events_now() { return INPUT_EVENTS ? input_events() : 0u; }

static void key_between() {                         // another key or a knob: no tap, and no first of two
    tap_open = 0;
    tap_before = 0;
}

extern "C" int scratch_tape_input(const Op1fInput* e) OP1F_NAMED("scratch_tape_input");
extern "C" int scratch_tape_input(const Op1fInput* e) {
    if (e->bytes < (u32)INPUT_LEVEL_2 || input_shut == 1u) return 0;
    if (e->what == (u32)OP1F_TURN) { key_between(); return 0; }
    if (e->key >= (u32)KEYS) { key_between(); return 0; }
    u32 ms = op1f_ms(), key = e->key;
    if (e->what == (u32)OP1F_UP) {
        held_ms[key] = 0;
        if (key != (u32)KEY_TAPE) return 0;
        if (!tap_open) return 0;
        tap_open = 0;
        Op1fTapeNow now;
        now.bytes = sizeof now;
        u32 track = op1f_tape_now(&now) == 0 ? now.track : 0u;
        // Another pack may have taken a key or a knob meanwhile: the base's count says so; on a base without it, only the
        // selected track does (TAPE held with T1 to T4).
        if (ms - tap_down_ms >= (u32)TAP_MOST || events_now() != tap_events || track != tap_track || e->shift || e->mode != (u32)MODE_TAPE) { tap_before = 0; return 0; }
        u32 second = tap_second;
        taps = (taps & 0xffff0000u) + (second << 16) + (((taps & 0xffffu) + 1u) & 0xffffu);
        tap_before = second ? 0u : 1u;
        tap_up_ms = ms;
        return 0;
    }
    if (e->mode != (u32)MODE_TAPE) { key_between(); return 0; }              // no key watched in the other modes
    if (key == (u32)KEY_TAPE) {
        u32 other = 0;
        for (u32 i = 0; i < (u32)KEYS; ++i) {
            u32 since = held_ms[i];
            if (since && i != (u32)KEY_TAPE && ms - since < (u32)HELD_MOST) other = 1;
        }
        u32 good = e->what == (u32)OP1F_DOWN && !e->shift && !other && input_shut == 0 && e->mode == (u32)MODE_TAPE && e->screen == (u32)SCREEN_TAPE && !e->mine;
        u32 events = events_now();
        tap_second = good && tap_before && ms - tap_up_ms <= (u32)DOUBLE_MOST && (!INPUT_EVENTS || events == tap_events + 1u) ? 1u : 0u;
        tap_before = 0;
        tap_events = events;
        tap_down_ms = ms;
        Op1fTapeNow now;
        now.bytes = sizeof now;
        tap_track = op1f_tape_now(&now) == 0 ? now.track : 0u;
        tap_open = good;
    } else key_between();
    held_ms[key] = ms ? ms : 1u;
    return OP1F_SEEN;                               // the unit and the other packs get the key; its up comes back here
}

// ---- the hands (the display thread) --------------------------------------------------------------------------------------

static Brain brain;
static struct {
    u32 begun, off, load, made, frame_ms, disk, list, row, taps_done, joined, popup, popup_ms, refused, room_asked, room, rows_ms, shut, shut_ms;
} hand;

extern "C" void scratch_tape_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("scratch_tape_changed");
extern "C" void scratch_tape_changed(unsigned where, unsigned which, unsigned how) {
    (void)which;
    if (where != (unsigned)OP1F_KEEP_TAPE || hand.off) return;
    if (how == (unsigned)OP1F_KEPT_SAVED) brain.saved = 1;
    if (how != (unsigned)OP1F_KEPT_LOADED && how != (unsigned)OP1F_KEPT_MADE) return;
    hand.load = 1;
    hand.made = how == (unsigned)OP1F_KEPT_MADE ? 1u : 0u;
    // A scratch the pack asked for: said before any pack's frame function asks. Every other load waits for its value.
    if (TAPE_ASKS && brain.step == (u32)WAITING && (brain.why == (u32)FOR_SCRATCH || brain.why == (u32)FOR_NEW)) tape_aside_say(&op1f_card_scratch_tape, 1);
}

static const char* why_word(u32 why) {
    return why == (u32)FOR_SCRATCH ? "to the scratch" : why == (u32)FOR_MASTER ? "back to the master" : why == (u32)FOR_NEW ? "a scratch made"
         : why == (u32)FOR_AWAY ? "away from the scratch of a deleted master" : why == (u32)FOR_DELETE ? "the deleted master's scratch deleted" : "the scratch's label";
}

static void order_set(const Order* o, u32 ms) {
    u32 what = brain.set;
    i32 answer = op1f_value_set(&op1f_card_scratch_tape, OP1F_KEEP_TAPE, 0, KEY, o->text);
    if (answer == (i32)OP1F_NOT_NOW) return;
    op1f_log(answer ? 1 : 3, LOG, 2, "scratch tape: the loaded tape's value set to %s%s (%d)", o->text,
             answer ? ": REFUSED" : what == (u32)SET_CLEAR ? ", an ordinary tape" : "", answer);
    brain_set_answer(&brain, answer, ms);
}

static void order_ask(const Order* o, u32 ms) {
    TapeAsk ask;
    ask.bytes = sizeof ask;
    ask.what = o->ask;
    ask.place = o->place;
    ask.flags = o->flags | (hand.room && (o->ask == (u32)ASK_LOAD || o->ask == (u32)ASK_NEW) ? (u32)ASK_KEEP_UNDO : 0u);
    copy_label(ask.label, o->label);
    i32 answer = tape_ask(&op1f_card_scratch_tape, &ask);
    brain_ask_answer(&brain, answer, ms);
    if (answer != 0 && brain.step == (u32)IDLE)
        op1f_log(2, LOG, 3, "scratch tape: %s: the base did not take it (%s), place %u", why_word(brain.why), answer == (i32)ASK_BUSY ? "busy" : "refused", o->place + 1u);
}

// What the tape list shows, the base's word: 0 not up, 1 its rows, 2 a name being typed, 3 a delete being asked.
static u32 list_now(u32* row) {
    unsigned place = NOWHERE;
    i32 up = &tape_list != 0 ? tape_list(&place) : 0;
    *row = place;
    return up > 0 ? (u32)up : 0u;
}

// vtape's files (its version 8): cur.bin, 16 bytes: a mark, the slot, the tape in it, a sum; lib.bin: a mark, 17 entries of
// 24 bytes (the first byte not 0: a tape), a sum. vtape writes both before the load they belong to is begun, each under
// another name and then renamed, so each is read whole, the old one or the new one. They stay, and stay true, while vtape
// is off the unit: the tape in its place is still the one cur.bin names.
static u32 file_sum(const u8* p, u32 bytes) {
    u32 sum = 0x9e3779b9u;
    for (u32 i = 0; i < bytes; ++i) sum = (sum << 5 | sum >> 27) ^ (p[i] + 0x7f4a7c15u + i);
    return sum;
}

static u32 file_take(const char* path, u32* words, u32 bytes, u32 mark) {   // 1 read and whole, 0 not there, 2 not understood
    i32 size = FILE_SIZE(path);
    if (size < 0) return 0;
    if ((u32)size != bytes) return 2;
    i32 file = FILE_OPEN(path, "rb");
    if (file < 0) return 2;
    i32 got = FILE_READ(words, 1, (i32)bytes, file);
    FILE_CLOSE(file);
    return got == (i32)bytes && words[0] == mark && words[bytes / 4u - 1u] == file_sum((const u8*)words, bytes - 4u) ? 1u : 2u;
}

static void rows_read(Rows* r) {
    static u32 lib[LIB_BYTES / 4];
    u32 cur[4], seen = r->slot < (u32)PLACES || r->bad ? 1u : 0u, was = r->bad;
    r->bad = r->lib = r->used = 0;
    // A switch of vtape's begun and not ended (after a cut it does it again some seconds after the next start). Looked for
    // first: where it is not there, any switch since the last look shows in cur.bin.
    u32 switching = FILE_SIZE("user/pf/vtape/sw.bin") >= 0 ? 1u : 0u;
    u32 got = file_take("user/pf/vtape/cur.bin", cur, sizeof cur, 0x43545656u);
    if (got == 0 && !(seen && VTAPE_RUNS)) { r->slot = NOWHERE; return; }   // no vtape here, or it has added no tape yet
    if (got == 1u && cur[1] < (u32)PLACES && cur[2] <= (u32)LIBRARY) {
        u32 list = file_take("user/pf/vtape/lib.bin", lib, LIB_BYTES, 0x324c5456u);
        r->slot = cur[1];
        r->lib = cur[2];
        if (list == 1u)
            for (u32 n = 0; n <= (u32)LIBRARY; ++n) r->used |= (lib[1u + n * (LIB_ENTRY / 4u)] & 0xffu) ? 1u << n : 0u;
        else if (list == 0 && cur[2] == 0) r->used = 1;                     // before its first tape: the place's own alone
        else r->bad = 1;
    } else r->bad = 1;
    if (!r->bad && switching) { r->bad = 1; return; }
    if (r->bad && !was) op1f_log(2, LOG, 7, "scratch tape: the pack vtape's files are not understood: no new scratch, none deleted until they are");
}

// The pack's value in the document of a tape vtape holds (its t00.json to t16.json), read a piece at a time: the bytes of
// the value in `text`, 0 when the document has none, -1 when it cannot be read.
static i32 kept_value(u32 n, char* text, u32 room) {
    static char piece[512];
    static const char name[] = "\"" KEY "\":";
    char path[] = "user/pf/vtape/t00.json";
    path[15] = (char)('0' + (n >= 10u ? 1u : 0u));
    path[16] = (char)('0' + (n >= 10u ? n - 10u : n));
    i32 left = FILE_SIZE(path);
    if (left <= 0) return -1;
    i32 file = FILE_OPEN(path, "rb");
    if (file < 0) return -1;
    u32 met = 0, at = 0, depth = 0, ended = 0;
    while (left > 0 && !ended) {
        i32 want = left < (i32)sizeof piece ? left : (i32)sizeof piece;
        if (FILE_READ(piece, 1, want, file) != want) { left = -1; break; }
        left -= want;
        for (i32 i = 0; i < want && !ended; ++i) {
            char c = piece[i];
            if (met + 1u < sizeof name) { met = c == name[met] ? met + 1u : c == name[0] ? 1u : 0u; continue; }
            if (c == '{' || c == '[') ++depth;
            if (depth == 0 && (c == ',' || c == '}')) { ended = 1; break; }
            if (at + 1u >= room) { at = 1; text[0] = 'n'; ended = 1; break; }        // too long to be ours to read
            text[at++] = c;
            if ((c == '}' || c == ']') && --depth == 0) ended = 1;
        }
    }
    FILE_CLOSE(file);
    text[at] = 0;
    return left < 0 ? -1 : (i32)at;
}

static u32 rows_same(const Rows* a, const Rows* b) { return a->bad == b->bad && a->slot == b->slot && a->lib == b->lib && a->used == b->used; }

static void hands(const Op1fFrame* now) {
    u32 ms = now->ms;
    Brain* b = &brain;
    char text[VALUE_ROOM];
    if (hand.load) {
        i32 got = op1f_value_get(&op1f_card_scratch_tape, OP1F_KEEP_TAPE, 0, KEY, text, sizeof text);
        if (got == (i32)OP1F_NOT_NOW) return;       // the next frame tells the load first
        if (got == (i32)OP1F_TOO_LARGE) { text[0] = 'n'; got = 1; }                 // a value there, not ours to read
        if (got < 0 && got != (i32)OP1F_NO_FILE && !hand.refused) {
            hand.refused = 1;
            op1f_log(1, LOG, 4, "scratch tape: the base does not keep its value %s (%d): another pack has the name", KEY, got);
        }
        hand.load = 0;
        brain_load_told(b, hand.made, text, got);
    }
    if (b->step == (u32)WAITING) {
        unsigned place = NOWHERE;
        i32 state = tape_ask_state(&op1f_card_scratch_tape, &place);
        u32 why = b->why;
        if (brain_ask_state(b, state, place, ms)) {
            tape_ask_end(&op1f_card_scratch_tape);
            if (b->step != (u32)ASKING)
                op1f_log(state == (i32)ST_DONE ? 3 : 2, LOG, 5, "scratch tape: %s, place %u: %s (%d) after %u ms", why_word(why), place + 1u,
                         state == (i32)ST_DONE ? "done" : "NOT done", state, ms - b->step_ms);
        }
    }
    if (now->disk) {
        hand.disk = 1;
        b->tap = 0;
        return;
    }
    if (hand.disk) {                                // the computer may have changed any tape
        hand.disk = 0;
        if (b->step != (u32)WAITING) b->step = IDLE;
        round_want(b);
    }
    u32 list = list_now(&hand.row);
    if (hand.list && !list && b->step == (u32)IDLE) round_want(b);
    hand.list = list;

    u32 seen = taps, side = &op1f_option != 0 && op1f_option(&op1f_card_scratch_tape, 0) == 1 ? 16u : 0u;
    u32 tapped = ((seen ^ hand.taps_done) >> side & 0xffffu) != 0 ? 1u : 0u;
    hand.taps_done = seen;
    if (tapped && !list) {
        Op1fTapeNow tape;
        tape.bytes = sizeof tape;
        if (op1f_tape_now(&tape) == 0 && !(tape.flags & (u32)OP1F_TAPE_RECORDS)) brain_tap(b, tap_down_ms, ms);
    }
    if (b->rows.bad && b->whole && b->step == (u32)IDLE && ms - hand.rows_ms >= 1000u) {     // understood again: all read anew
        Rows now_rows = b->rows;
        hand.rows_ms = ms;
        rows_read(&now_rows);
        if (!now_rows.bad) round_want(b);
    }
    for (u32 turn = 0; turn < 4u; ++turn) {
        Order o;
        u32 what = brain_next(b, ms, list, &o);
        if (what == (u32)DO_NOTHING) break;
        if (what == (u32)DO_READ || what == (u32)DO_CHECK) {
            if (o.place == 0 && what == (u32)DO_READ) {
                if (hand.shut && ms - hand.shut_ms < (u32)SHUT_REST) break;            // no tape open (vtape copies one, say): the disk left alone
                rows_read(&b->rows);
            }
            Op1fTapePlace place;
            i32 got = op1f_tape_place(&op1f_card_scratch_tape, o.place, KEY, &place, text, sizeof text);
            if (o.place == 0 && what == (u32)DO_READ) { hand.shut = got == (i32)OP1F_NOT_NOW ? 1u : 0u; hand.shut_ms = ms; }
            if (got == (i32)OP1F_TOO_LARGE) { text[0] = 'n'; got = 1; }
            if (what == (u32)DO_CHECK || o.place + 1u == (u32)PLACES) {                // vtape may change the tape in its place with another of
                Rows now_rows = b->rows;                                               // the eight loaded, and nothing is told before its end
                rows_read(&now_rows);
                u32 check = what == (u32)DO_CHECK ? 1u : 0u;
                if (!rows_same(&b->rows, &now_rows) || (check && now_rows.bad)) {
                    if (check) { b->step = IDLE; b->rest_ms = ms + (u32)REST; }
                    round_want(b);
                    break;
                }
            }
            if (what == (u32)DO_READ) { brain_place(b, got, &place, text, ms); break; }       // one place a frame
            brain_checked(b, got, &place, text);
            if (got == (i32)OP1F_NOT_NOW) break;
        } else if (what == (u32)DO_LOOK) {
            Rows now_rows = b->rows;
            i32 got = kept_value(number_of(b, o.place), text, sizeof text);
            rows_read(&now_rows);
            if (now_rows.bad || !rows_same(&b->rows, &now_rows)) round_want(b);         // vtape changed something meanwhile
            else brain_looked(b, o.place, got, text, ms);
            break;
        } else if (what == (u32)DO_SET) { order_set(&o, ms); if (b->set) break; }
        else if (what == (u32)DO_ASK) { order_ask(&o, ms); break; }
        else if (what == (u32)DO_HIDE) { if (tape_hide(&op1f_card_scratch_tape, o.bits)) b->hide_said = o.bits; }
        else if (what == (u32)DO_POPUP) {
            hand.popup = o.popup;
            hand.popup_ms = ms;
            op1f_log(3, LOG, 6, "scratch tape: %s", o.popup == (u32)POPUP_NO_ROOM ? "no room for a scratch tape: eight tapes" : o.popup == (u32)POPUP_DISK_FULL ? "no switch: the disk is nearly full" : o.popup == (u32)POPUP_AWAY ? "its master is a tape vtape holds: to be loaded from the list" : o.popup == (u32)POPUP_NOT_READ ? "no new scratch while the files of vtape are not understood" : "no master tape found for this scratch");
        }
    }
    if (b->aside_off) {
        b->aside_off = 0;
        tape_aside_say(&op1f_card_scratch_tape, 0);
    }
    if (b->aside) {
        b->aside = 0;
        tape_aside_say(&op1f_card_scratch_tape, 1);
    }
}

// ---- the paint ----------------------------------------------------------------------------------------------------------

// The letters the mark and the two boxes need, drawn from our own straight lines and quarter circles:
// 9 by 10 pixels each, how much of the colour lies over each.
enum { GLYPH_W = 9, GLYPH_H = 10, GLYPH_STEP = 10 };
static const char LETTERS[] = "ACDEFHMNOPRSTUIKL";
static const u8 GLYPHS[17][GLYPH_W * GLYPH_H] = {
    { 0, 0, 0, 13, 141, 21, 0, 0, 0, 0, 0, 18, 199, 255, 216, 28, 0, 0, 0, 28, 210, 223, 66, 219, 224, 36, 0, 43, 222, 211, 28, 0, 23, 210, 231, 46, 128, 236, 19, 0, 0, 0, 17, 236, 128, 128, 231, 64, 64, 64, 64, 64, 231, 128, 128, 255, 255, 255, 255, 255, 255, 255, 128, 128, 227, 32, 32, 32, 32, 32, 227, 128, 128, 228, 0, 0, 0, 0, 0, 223, 128, 51, 120, 0, 0, 0, 0, 0, 113, 53 },   // A
    { 0, 32, 137, 159, 159, 159, 159, 159, 53, 21, 232, 235, 195, 191, 191, 191, 197, 77, 113, 251, 24, 0, 0, 0, 0, 0, 0, 115, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 115, 239, 0, 0, 0, 0, 0, 0, 0, 114, 250, 22, 0, 0, 0, 0, 0, 0, 24, 234, 235, 195, 191, 191, 191, 197, 77, 0, 34, 141, 159, 159, 159, 159, 159, 53 },   // C
    { 51, 150, 143, 143, 143, 147, 134, 31, 0, 128, 249, 207, 207, 207, 207, 235, 233, 21, 128, 223, 0, 0, 0, 0, 24, 249, 113, 128, 223, 0, 0, 0, 0, 0, 223, 128, 128, 223, 0, 0, 0, 0, 0, 223, 128, 128, 223, 0, 0, 0, 0, 0, 223, 128, 128, 223, 0, 0, 0, 0, 0, 223, 128, 128, 223, 0, 0, 0, 0, 21, 249, 114, 128, 249, 207, 207, 207, 207, 235, 234, 24, 51, 150, 143, 143, 143, 147, 141, 34, 0 },   // D
    { 51, 159, 159, 159, 159, 159, 159, 159, 53, 117, 251, 191, 191, 191, 191, 191, 197, 77, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 115, 249, 159, 159, 159, 159, 165, 61, 0, 115, 251, 191, 191, 191, 191, 188, 61, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 117, 251, 191, 191, 191, 191, 191, 197, 77, 51, 159, 159, 159, 159, 159, 159, 159, 53 },   // E
    { 51, 159, 159, 159, 159, 159, 159, 159, 53, 117, 251, 191, 191, 191, 191, 191, 197, 77, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 115, 249, 159, 159, 159, 159, 165, 61, 0, 115, 251, 191, 191, 191, 191, 188, 61, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 117, 239, 0, 0, 0, 0, 0, 0, 0, 51, 120, 0, 0, 0, 0, 0, 0, 0 },   // F
    { 51, 120, 0, 0, 0, 0, 0, 113, 53, 117, 239, 0, 0, 0, 0, 0, 223, 128, 112, 239, 0, 0, 0, 0, 0, 223, 128, 112, 239, 0, 0, 0, 0, 0, 223, 128, 115, 249, 159, 159, 159, 159, 159, 243, 128, 115, 251, 191, 191, 191, 191, 191, 247, 128, 112, 239, 0, 0, 0, 0, 0, 223, 128, 112, 239, 0, 0, 0, 0, 0, 223, 128, 117, 239, 0, 0, 0, 0, 0, 223, 128, 51, 120, 0, 0, 0, 0, 0, 113, 53 },   // H
    { 51, 122, 0, 0, 0, 0, 0, 120, 53, 128, 255, 115, 0, 0, 0, 112, 255, 128, 128, 255, 252, 71, 0, 65, 251, 255, 128, 128, 225, 178, 238, 69, 234, 185, 226, 128, 128, 223, 14, 213, 254, 221, 18, 223, 128, 128, 223, 0, 38, 205, 46, 0, 223, 128, 128, 223, 0, 0, 0, 0, 0, 223, 128, 128, 223, 0, 0, 0, 0, 0, 223, 128, 128, 228, 0, 0, 0, 0, 0, 223, 128, 51, 120, 0, 0, 0, 0, 0, 113, 53 },   // M
    { 51, 120, 0, 0, 0, 0, 0, 113, 53, 128, 255, 104, 0, 0, 0, 0, 238, 117, 128, 255, 250, 68, 0, 0, 0, 239, 112, 128, 224, 166, 238, 39, 0, 0, 239, 112, 128, 223, 9, 200, 218, 18, 0, 239, 112, 128, 223, 0, 24, 225, 190, 6, 239, 112, 128, 223, 0, 0, 48, 243, 153, 239, 112, 128, 223, 0, 0, 0, 79, 252, 255, 112, 128, 228, 0, 0, 0, 0, 118, 255, 117, 51, 120, 0, 0, 0, 0, 0, 120, 53 },   // N
    { 0, 31, 134, 147, 143, 147, 134, 31, 0, 21, 233, 235, 207, 207, 207, 235, 233, 21, 113, 250, 24, 0, 0, 0, 24, 249, 113, 128, 226, 0, 0, 0, 0, 0, 223, 128, 128, 223, 0, 0, 0, 0, 0, 223, 128, 128, 223, 0, 0, 0, 0, 0, 223, 128, 128, 226, 0, 0, 0, 0, 0, 223, 128, 114, 250, 21, 0, 0, 0, 21, 249, 114, 24, 234, 235, 207, 207, 207, 235, 234, 24, 0, 34, 141, 147, 143, 147, 141, 34, 0 },   // O
    { 51, 150, 143, 143, 143, 147, 134, 31, 0, 128, 249, 207, 207, 207, 207, 235, 233, 21, 128, 223, 0, 0, 0, 0, 24, 249, 113, 128, 223, 0, 0, 0, 0, 0, 227, 128, 128, 227, 32, 32, 32, 32, 84, 255, 90, 128, 255, 255, 255, 255, 255, 255, 183, 4, 128, 231, 64, 64, 64, 68, 55, 1, 0, 128, 223, 0, 0, 0, 0, 0, 0, 0, 128, 228, 0, 0, 0, 0, 0, 0, 0, 51, 120, 0, 0, 0, 0, 0, 0, 0 },   // P
    { 51, 150, 143, 143, 143, 147, 134, 31, 0, 128, 249, 207, 207, 207, 207, 235, 233, 21, 128, 223, 0, 0, 0, 0, 24, 249, 113, 128, 223, 0, 0, 0, 0, 0, 227, 128, 128, 227, 32, 32, 32, 32, 84, 255, 90, 128, 255, 255, 255, 255, 255, 255, 183, 4, 128, 231, 64, 67, 201, 254, 103, 1, 0, 128, 223, 0, 0, 11, 185, 240, 63, 0, 128, 228, 0, 0, 0, 6, 168, 247, 77, 51, 120, 0, 0, 0, 0, 2, 121, 53 },   // R
    { 0, 32, 137, 159, 159, 159, 159, 159, 53, 21, 232, 235, 195, 191, 191, 191, 197, 77, 113, 251, 24, 0, 0, 0, 0, 0, 0, 118, 249, 13, 0, 0, 0, 0, 0, 0, 32, 243, 214, 163, 159, 163, 157, 44, 0, 0, 50, 160, 191, 191, 191, 224, 240, 29, 0, 0, 0, 0, 0, 0, 14, 247, 118, 0, 0, 0, 0, 0, 0, 21, 249, 114, 75, 207, 207, 207, 207, 207, 235, 234, 24, 51, 150, 143, 143, 143, 147, 141, 34, 0 },   // S
    { 51, 150, 143, 143, 149, 143, 143, 149, 53, 75, 207, 207, 213, 255, 219, 207, 207, 77, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 37, 255, 63, 0, 0, 0, 0, 0, 0, 12, 141, 12, 0, 0, 0 },   // T
    { 51, 120, 0, 0, 0, 0, 0, 113, 53, 117, 239, 0, 0, 0, 0, 0, 238, 117, 112, 239, 0, 0, 0, 0, 0, 239, 112, 112, 239, 0, 0, 0, 0, 0, 239, 112, 112, 239, 0, 0, 0, 0, 0, 239, 112, 112, 239, 0, 0, 0, 0, 0, 239, 112, 115, 239, 0, 0, 0, 0, 0, 239, 115, 114, 250, 22, 0, 0, 0, 22, 250, 114, 24, 234, 235, 195, 191, 195, 235, 234, 24, 0, 34, 141, 159, 159, 159, 141, 34, 0 },   // U
    { 0, 0, 0, 12, 141, 12, 0, 0, 0, 0, 0, 0, 37, 255, 63, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 32, 255, 64, 0, 0, 0, 0, 0, 0, 37, 255, 63, 0, 0, 0, 0, 0, 0, 12, 141, 12, 0, 0, 0 },   // I
    { 51, 120, 0, 0, 0, 0, 8, 126, 53, 117, 239, 0, 0, 0, 55, 215, 242, 77, 112, 239, 0, 7, 133, 251, 186, 30, 0, 112, 239, 48, 208, 243, 107, 1, 0, 0, 112, 252, 250, 194, 35, 0, 0, 0, 0, 112, 253, 252, 180, 27, 0, 0, 0, 0, 112, 239, 56, 215, 239, 96, 0, 0, 0, 112, 239, 0, 8, 139, 252, 180, 27, 0, 117, 239, 0, 0, 0, 56, 215, 241, 77, 51, 120, 0, 0, 0, 0, 8, 126, 53 },   // K
    { 51, 120, 0, 0, 0, 0, 0, 0, 0, 117, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 112, 239, 0, 0, 0, 0, 0, 0, 0, 117, 251, 191, 191, 191, 191, 191, 197, 77, 51, 159, 159, 159, 159, 159, 159, 159, 53 },   // L
};

// The field palette's colours (op-1field's palette.svg): its ochre in the light form the drawing he picked shows.
enum { PALE = OP1F_COLOUR(0xcd, 0xd0, 0xc2), OCHRE = OP1F_COLOUR(0xad, 0x89, 0x59), BROWN = OP1F_COLOUR(0x8a, 0x65, 0x3c), BLACK = 0 };
enum { MARK_X = 1, MARK_Y = 43 };
// In the tape list: one more label under the unit's two of the tape's type (80 by 18 pixels, 20 apart).
enum { LIST_PLAIN = 1 };                                                    // tape_list: its rows, no name being typed, no delete asked
enum { LIST_X = 160, LIST_Y = 168, LIST_W = 80, LIST_H = 18, LIST_R = 4 };

static void word_paint(void* canvas, int x, int y, const char* word, u32 colour) {
    for (; *word; ++word, x += GLYPH_STEP)
        for (u32 i = 0; LETTERS[i]; ++i)
            if (LETTERS[i] == *word) op1f_paint_mask(canvas, x, y, GLYPH_W, GLYPH_H, GLYPHS[i], GLYPH_W, colour);
}

// How far a circle of radius r reaches from its middle, `away` rows off it.
static int reach(int r, int away) {
    int x = 0;
    while ((x + 1) * (x + 1) + away * away <= r * r) ++x;
    return x;
}

static void round_box(void* canvas, int x, int y, int w, int h, int r, u32 colour) {
    for (int i = 0; i < r; ++i) {
        int in = r - reach(r, r - i);
        op1f_paint_box(canvas, x + in, y + i, w - 2 * in, 1, colour);
        op1f_paint_box(canvas, x + in, y + h - 1 - i, w - 2 * in, 1, colour);
    }
    op1f_paint_box(canvas, x, y + r, w, h - 2 * r, colour);
}

static void disc(void* canvas, int x, int y, int r, u32 colour) {
    for (int i = -r; i <= r; ++i) {
        int in = reach(r, i < 0 ? -i : i);
        op1f_paint_box(canvas, x - in, y + i, 2 * in + 1, 1, colour);
    }
}

// The box in the look of the unit's own popups (a light box, a coloured tile with a disc, the words on black).
static void popup_paint(void* canvas, u32 popup) {
    round_box(canvas, 107, 75, 266, 71, 12, PALE);
    round_box(canvas, 113, 80, 60, 61, 7, BROWN);
    round_box(canvas, 177, 80, 191, 61, 7, BLACK);
    disc(canvas, 143, 110, 25, PALE);
    for (int side = -1; side <= 1; side += 2) {                            // two reels and the tape between them
        disc(canvas, 143 + side * 10, 108, 8, BROWN);
        disc(canvas, 143 + side * 10, 108, 6, PALE);
    }
    op1f_paint_box(canvas, 133, 115, 21, 2, BROWN);
    word_paint(canvas, 183, 96, popup == (u32)POPUP_NO_ROOM ? "NO ROOM" : popup == (u32)POPUP_DISK_FULL ? "DISK FULL" : popup == (u32)POPUP_AWAY ? "LOAD ITS MASTER" : popup == (u32)POPUP_NOT_READ ? "NO SCRATCH MADE" : "NO MASTER", PALE);
    word_paint(canvas, 183, 114, popup == (u32)POPUP_NO_ROOM ? "FOR A SCRATCH TAPE" : popup == (u32)POPUP_DISK_FULL ? "FREE SOME ROOM" : popup == (u32)POPUP_AWAY ? "FROM THE LIST" : popup == (u32)POPUP_NOT_READ ? "TAPE LIST NOT READ" : "TAPE FOUND", PALE);
}

static void scratch_tape_late(const Op1fFrame* now) {
    if (hand.popup && now->ms - hand.popup_ms >= (u32)POPUP_MS) hand.popup = 0;
    if (now->bytes < (u32)FRAME_LEVEL_4 || now->canvas == 0 || now->page != 0 || now->disk) return;
    u32 scratch = brain.cur.kind == (u32)SCRATCH && !hand.load && brain.set != (u32)SET_CLEAR ? 1u : 0u;
    if (hand.list) {
        if (scratch && hand.list == (u32)LIST_PLAIN && hand.row < (u32)PLACES && hand.row == brain.mark_at) {   // else the keyboard or the box of a delete stands there
            round_box(now->canvas, LIST_X, LIST_Y, LIST_W, LIST_H, LIST_R, BROWN);
            for (int i = 0; i < 2; ++i) word_paint(now->canvas, LIST_X + 5 + i, LIST_Y + 4, "SCRATCH", BLACK);   // twice, a pixel apart: the bold of the unit's labels
        }
        return;
    }
    if (now->mode != (u32)MODE_TAPE || now->screen != (u32)SCREEN_TAPE) return;
    if (scratch) word_paint(now->canvas, MARK_X, MARK_Y, "SCRATCH", OCHRE);
    if (hand.popup) popup_paint(now->canvas, hand.popup);
}

extern "C" void scratch_tape_frame(const Op1fFrame* now) OP1F_NAMED("scratch_tape_frame");
extern "C" void scratch_tape_frame(const Op1fFrame* now) {
    if (!now || now->bytes < 36u || hand.off) return;
    if (!hand.begun) {
        hand.begun = 1;
        if (!TAPE_ASKS) {
            hand.off = 1;
            op1f_log(2, LOG, 1, "scratch tape: this base does not load tapes for a pack (op1f_tape_asks_1): nothing done; it needs a later base");
            return;
        }
        brain_start(&brain);
        brain.seed = now->frame * 7919u + now->ms;
        brain.vtape = VTAPE_RUNS ? 1u : 0u;
        hand.load = 1;                              // the tape loaded at the start, told or not
        hand.taps_done = taps;
        hand.joined = op1f_late_join(&op1f_card_scratch_tape, scratch_tape_late) == 1 ? 1u : 0u;
        op1f_log(3, LOG, 1, "scratch tape: version 1, a %s of TAPE switches; the mark %s; vtape %s", &op1f_option != 0 && op1f_option(&op1f_card_scratch_tape, 0) == 1 ? "double tap" : "tap",
                 hand.joined ? "painted late" : "NOT painted: the list of late functions is full", brain.vtape ? "runs" : "is not there");
    }
    if (!hand.room_asked && &tape_undo_room != 0 && &op1f_memory != 0) {          // the room for the undo steps of both tapes, lent to the base
        void* room = op1f_memory(&op1f_card_scratch_tape, UNDO_ASK);            // 0 while the base still clears it
        if (room) {
            hand.room_asked = 1;
            hand.room = tape_undo_room(&op1f_card_scratch_tape, room, UNDO_BYTES) == 1 ? 1u : 0u;
            op1f_log(hand.room ? 3 : 2, LOG, 7, "scratch tape: undo %s across a switch", hand.room ? "is kept" : "is NOT kept: the base refused the room");
        }
    }
    hands(now);
    input_shut = hand.list || now->disk ? 2u : 0u;
}
