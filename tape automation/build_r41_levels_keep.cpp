// The pack tape automation (`levels` until version 8), version 2: its keeping unit. The marks are kept in the
// tape's own file as the member levels_marks, through the base's level 7 (open-field's docs/level-7.md), on the
// display thread:
//
//   * levels_changed (the keeps ask's `changed`; the base calls it on the display thread, before the frame
//     functions) notes what the base tells of the tape in two single words and calls nothing;
//   * levels_keep_frame (levels_frame calls it once a frame, before the knobs) takes a tape the base told of: its
//     marks read into the table the audio thread does not read, which is then made live; then, while no hold is on,
//     it hands the page's changes to the base, which writes them at the unit's next save of the tape. Every line on
//     the log is written from here: 32 routine lines at most a start, and 8 rare ones (the base saying no) besides;
//   * levels_keep_note (the page calls it after each change it makes live) marks the live table as due.
//
// A load hands nothing over, only a change of the marks does. The base answers "no file" for a tape with no member,
// and also for a member it did not take from the file (a fraction, an exponent, a number past 32 bits, a text over
// 2,048 bytes, the tape's 4 KiB room for pack values full: its take_from in build_r6b_keeps.cpp): an empty list handed
// over then would write over the marks kept there at the next save. So such a tape starts empty and its
// member stays in the file as it is until a mark is changed on it. The price is docs/level-7.md's rare race: a save
// cut by a tape switch may leave the tape before's member in the new tape's file, and it stays there until a mark is
// changed on that tape (the base logs it when it happens). Nor is a table handed over that is the same as the tape's
// (as taken at its load, or as last handed over): a hold that puts a mark and drops it again writes nothing, so a
// member the base did not take, or one read only in part, stays as it is until the marks really change.
//
// The base's answers: "not now" (a tape switched to and not told yet, or a call from elsewhere) waits for the next
// frame, nothing said; no room in the tape's file (or a text the base refuses) is said and tried again at the next
// change; any other refusal switches the keeping off for this start: the live table is made empty then, and again at
// every load told later, so marks that can no longer be kept never play on another tape.
//
// Written straight for OS 1.7.3. No floats, nothing divided, no 64-bit arithmetic, no call of a runtime; the text is
// a static buffer, never on the stack.

#include "build_r6e_card.h"
#include "build_r41_levels.h"

typedef int i32;
typedef unsigned int u32;

enum { LINES_MOST = 32, RARE_MOST = 8 };               // lines on the log a start: routine ones, and the base's refusals
static const char LOG_FILE[] = "op1f/levels_keep.cpp";
// The loads of the tape. The base tells the start's tape as OP1F_KEPT_LOADED (build_r6b_keeps.cpp), never
// OP1F_KEPT_START: that one is taken as a load all the same, should a base tell it.
static const u32 LOADS = (1u << OP1F_KEPT_LOADED) | (1u << OP1F_KEPT_MADE) | (1u << OP1F_KEPT_START);

static_assert(OP1F_VALUE_MOST >= LEVELS_TEXT_MOST, "the longest text of the marks fits a value");

// The pack's own card, written by tools/pack_build.py from its recipe.
extern "C" const Op1fCard op1f_card_levels OP1F_NAMED("op1f_card_tape_automation");

// Written by levels_changed only, taken by levels_keep_frame: single words.
static volatile u32 told;                              // 1 << how, for each `how` told of the tape since the last frame
static volatile u32 last_load;                         // the later of the loads told: OP1F_KEPT_LOADED, _MADE or _START

// levels_keep_frame's own, and levels_keep_note's `due`: all on the display thread.
static struct {
    u32 off;                                           // the base said no for good: nothing kept, this start
    u32 tape;                                          // a tape was taken: the live table is its marks
    u32 waits;                                         // a load told and not taken yet (the base said not now): its `how`
    u32 due;                                           // the live table changed since the base last took it
    u32 known;                                         // the base holds our marks for the tape: `held` of them (0: it
    u32 held;                                          //   holds none, and a member the file had is left as it was)
    u32 saved_said;                                    // its write into the tape's file was said (once for each content)
    u32 lines, rare;                                   // routine and rare lines written this start
} keep;

// The member's text as read, or to be set: the base's longest value and its zero.
static char keep_text[OP1F_VALUE_MOST + 1];
// The tape's marks as text, as taken at its load (an empty table's "[1]" when none were taken) or as last handed over:
// what a hand-over is held to, so that marks that did not change are never handed over. Always levels_text's own
// writing, never the member as read (version 15: format 1 while every level is 0 to 98 or 100, else format 2): a
// member written by versions 2 to 14 is read into the table and stays in the file as it is until a mark is changed.
static char keep_base[LEVELS_TEXT_MOST + 1];

// The card's `changed`. Only the tape counts; calls nothing.
extern "C" void levels_changed(unsigned int where, unsigned int which, unsigned int how) OP1F_NAMED("levels_changed");
extern "C" void levels_changed(unsigned int where, unsigned int which, unsigned int how) {
    if (where != (u32)OP1F_KEEP_TAPE || which != 0 || how > 31u) return;
    told = told | (1u << how);
    if ((LOADS >> how) & 1u) last_load = how;          // of two loads in one frame, the later counts
}

void levels_keep_note(void) {
    keep.due = 1;
}

// 1 when a routine line may still be written this start (and it is counted), else 0.
static u32 may_say() {
    if (keep.lines >= (u32)LINES_MOST) return 0;
    keep.lines = keep.lines + 1u;
    return 1;
}

// The same for a rare line: the base saying no.
static u32 may_say_rare() {
    if (keep.rare >= (u32)RARE_MOST) return 0;
    keep.rare = keep.rare + 1u;
    return 1;
}

// What the base told, in words for the lines.
static const char* load_words(u32 how) {
    if (how == (u32)OP1F_KEPT_MADE) return "a new tape or a copy";
    if (how == (u32)OP1F_KEPT_START) return "the tape at the start";
    return "a tape loaded";
}

// An empty table made live: the one the audio thread does not read, cleared, then switched to.
static void clear_live(u32 beat) {
    LevelsTable* table = &levels_tables[(levels_live & 1u) ^ 1u];
    levels_clear(table, beat);
    levels_live = table == &levels_tables[1] ? 1u : 0u;
}

// The tape the base told of, read into the table the audio thread does not read, which is then made live. Hands
// nothing over. Answers 1 when the live table was replaced (also by an empty one when the base says no for good), 0
// while the base says not now (the load waits for the next frame).
static u32 take_tape(u32 beat) {
    i32 got = op1f_value_get(&op1f_card_levels, OP1F_KEEP_TAPE, 0, LEVELS_KEY, keep_text, (u32)sizeof keep_text);
    if (got == OP1F_NOT_NOW) return 0;                 // asked again at the next frame, nothing said
    u32 how = keep.waits;
    keep.waits = 0;
    keep.due = 0;                                      // what was due of the tape before is never handed to this one
    if (got < 0 && got != OP1F_NO_FILE) {
        keep.off = 1;
        clear_live(beat);
        if (may_say_rare())
            op1f_log(3, LOG_FILE, 1, "levels: the base does not hand over the tape's marks (answer %d): keeping is off until the next start, the marks cleared", got);
        return 1;
    }
    keep.tape = 1;
    keep.saved_said = 0;
    keep.known = 0;
    keep.held = 0;
    if (got == OP1F_NO_FILE) {                         // no member, or one the base did not take: left as it is
        clear_live(beat);
        levels_text(&levels_tables[levels_live & 1u], keep_base, (i32)sizeof keep_base);
        if (may_say()) op1f_log(3, LOG_FILE, 2, "levels: %s: the base holds no marks for this tape: none taken, nothing written", load_words(how));
        return 1;
    }
    if (got > OP1F_VALUE_MOST) got = OP1F_VALUE_MOST;
    keep_text[OP1F_VALUE_MOST] = 0;
    LevelsTable* table = &levels_tables[(levels_live & 1u) ^ 1u];
    i32 taken = levels_read(table, keep_text, got, beat);
    levels_live = table == &levels_tables[1] ? 1u : 0u;
    levels_text(table, keep_base, (i32)sizeof keep_base);   // what was taken, as we would write it
    if (taken >= 0) {
        keep.known = 1;
        keep.held = (u32)taken;
        if (may_say()) op1f_log(3, LOG_FILE, 3, "levels: %s: %u marks taken from it", load_words(how), (u32)taken);
    } else if (may_say()) {                            // left as it is until a mark is changed on this tape
        if (taken == LEVELS_READ_OTHER)
            op1f_log(3, LOG_FILE, 4, "levels: %s: its member levels_marks is of another format: none taken, the member left as it is until a mark is changed", load_words(how));
        else
            op1f_log(3, LOG_FILE, 5, "levels: %s: its member levels_marks could not be read (damaged): none taken, the member left as it is until a mark is changed", load_words(how));
    }
    return 1;
}

// 1 when two texts (each ended by a zero) are the same.
static u32 same_text(const char* a, const char* b) {
    u32 i = 0;
    while (a[i] != 0 && a[i] == b[i]) i = i + 1u;
    return a[i] == b[i] ? 1u : 0u;
}

// The live table handed to the base as the tape's member. Answers 1 when the base said no for good and the live
// table was made empty, else 0. Marks that are the same as the tape's (keep_base: as taken at the load, or as last
// handed over) are not handed over: a hold that put a mark and dropped it again changed nothing, and handing the
// table over then would write over a member the base did not take, or one the unit read only in part (found in
// review).
static u32 hand_over(u32 beat) {
    const LevelsTable* live = &levels_tables[levels_live & 1u];
    i32 bytes = levels_text(live, keep_text, (i32)sizeof keep_text);
    if (same_text(keep_text, keep_base)) {
        keep.due = 0;
        return 0;
    }
    i32 answer = op1f_value_set(&op1f_card_levels, OP1F_KEEP_TAPE, 0, LEVELS_KEY, keep_text);
    if (answer == OP1F_NOT_NOW) return 0;              // set at the next frame, nothing said
    if (answer == 0) {
        levels_text(live, keep_base, (i32)sizeof keep_base);
        keep.due = 0;
        keep.known = 1;
        keep.held = live->count;
        keep.saved_said = 0;
        if (may_say()) op1f_log(3, LOG_FILE, 6, "levels: %u marks handed to the tape (%d bytes)", live->count, bytes);
        return 0;
    }
    if (answer == OP1F_TOO_LARGE || answer == OP1F_BAD_VALUE) {
        keep.due = 0;                                  // tried again at the next change
        if (may_say_rare())
            op1f_log(3, LOG_FILE, 7, "levels: no room in the tape's file for %u marks (answer %d): they stay in memory, handed again at the next change", live->count, answer);
        return 0;
    }
    keep.off = 1;
    clear_live(beat);
    if (may_say_rare())
        op1f_log(3, LOG_FILE, 8, "levels: the base does not take the marks for the tape (answer %d): keeping is off until the next start, the marks cleared", answer);
    return 1;
}

unsigned int levels_keep_frame(unsigned int beat, unsigned int holding) {
    u32 bits = told;
    told = 0;
    u32 loads = bits & LOADS;
    if (keep.off) {                                    // nothing kept: a tape switched to starts empty
        if (loads == 0) return 0;
        clear_live(beat);
        if (may_say()) op1f_log(3, LOG_FILE, 9, "levels: %s while keeping is off: the marks cleared, none taken", load_words(last_load));
        return 1;
    }
    // A save told with a load, or while one waits, may be either tape's: nothing said of it.
    if ((bits & (1u << OP1F_KEPT_SAVED)) && loads == 0 && !keep.waits && keep.tape && !keep.saved_said) {
        keep.saved_said = 1;
        if (may_say()) {
            if (keep.known) op1f_log(3, LOG_FILE, 10, "levels: the tape's file written: %u marks in it", keep.held);
            else op1f_log(3, LOG_FILE, 11, "levels: the tape's file written: none of our marks in it, a member it had left as it was");
        }
    }
    if (loads) keep.waits = last_load;                 // nothing is handed while it waits
    u32 replaced = 0;
    if (keep.waits) replaced = take_tape(beat);
    if (!keep.off && keep.tape && !keep.waits && holding == 0 && keep.due) replaced |= hand_over(beat);
    return replaced;
}
