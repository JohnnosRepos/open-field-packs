// The pack tape automation (`levels` until version 8): the marks themselves (contract in build_r41_levels.h). Plain
// C++ with no state of its own: every function works on the table it is given, so the same text runs on the unit and
// on the PC (for tests this tree does not hold). No division but by shifts, no 64-bit arithmetic, no floats, no library
// calls: nothing of a runtime is linked on the unit.
#include "build_r41_levels.h"

// Version 15: the level runs to LEVELS_MOST, so a level x 256 goes to 51,200 (25,344 up to 14). Every
// product below is held to 32 bits unsigned with that: a fade's line multiplies a gap under 2^16 (51,200 from the
// unit's marks, 65,535 for any field) by done under 2^16, under 2^32; from8 (unsigned short) takes 51,200.
#define LEVELS_RECORDED8 (LEVELS_RECORDED * 256u)   // the track as recorded, x 256: no mark, and before the first
#define LEVELS_MOST8 (LEVELS_MOST * 256u)           // the highest level, x 256
#define LEVELS_BEAT0 22050u                 // the beat taken when none is known (120 beats a minute at 44,100 Hz)
#define LEVELS_BEAT_MOST 0x00ffffffu        // a beat longer than this is held to it, so the longest fade fits 32 bits

// n divided by d (d above 0), by shifting and subtracting: the unit has no divide instruction for this.
static unsigned int levels_divide(unsigned int n, unsigned int d)
{
    unsigned int q = 0, r = 0;
    for (int bit = 31; bit >= 0; bit--) {
        r = (r << 1) | ((n >> bit) & 1u);
        if (r >= d) {
            r -= d;
            q |= 1u << bit;
        }
    }
    return q;
}

// One mark copied field by field (a struct assignment may become a call to memcpy, which the unit does not have).
static void levels_copy(LevelsMark* to, const LevelsMark* from)
{
    to->at = from->at;
    to->fade = from->fade;
    to->from8 = from->from8;
    to->track = from->track;
    to->level = from->level;
    to->step = from->step;
    to->spare[0] = 0;
    to->spare[1] = 0;
    to->spare[2] = 0;
}

// The frames a fade step takes: step 0 one tick (a cut without a click), then a quarter beat doubled step by step.
static unsigned int levels_fade(unsigned int beat, unsigned int step)
{
    if (beat == 0)
        beat = LEVELS_BEAT0;
    if (beat > LEVELS_BEAT_MOST)
        beat = LEVELS_BEAT_MOST;
    if (step == 0)
        return LEVELS_TICK;
    unsigned int frames = (beat >> 2) << (step - 1);
    return frames < LEVELS_TICK ? LEVELS_TICK : frames;
}

// The level x 256 one mark gives at a frame at or after its place: inside its change a straight line from from8 to
// its level, after it the level. Both distances are scaled down together until the product fits 32 bits.
static unsigned int levels_mark_level8(const LevelsMark* mark, unsigned int frame)
{
    unsigned int to = (unsigned int)mark->level * 256u;
    unsigned int from = mark->from8;
    unsigned int done = frame - mark->at;
    unsigned int fade = mark->fade;
    if (done >= fade || fade == 0)
        return to;
    while (fade > 0xffffu) {                // the gap is under 2^16, so done under 2^16 keeps the product under 2^32
        fade >>= 1;
        done >>= 1;
    }
    if (to >= from)
        return from + levels_divide((to - from) * done, fade);
    return from - levels_divide((from - to) * done, fade);
}

void levels_clear(LevelsTable* table, unsigned int beat)
{
    table->count = 0;
    table->beat = beat ? beat : LEVELS_BEAT0;
}

void levels_derive(LevelsTable* table, unsigned int beat)
{
    table->beat = beat ? beat : LEVELS_BEAT0;
    for (unsigned int i = 0; i < table->count; i++) {
        LevelsMark* mark = &table->marks[i];
        mark->fade = levels_fade(table->beat, mark->step);
        // A track's first mark starts from the track as recorded; a later one from where the mark before it has got
        // to by then (the marks are sorted and no two share a tick, so that is the one just before it in the table).
        if (i == 0 || table->marks[i - 1].track != mark->track)
            mark->from8 = (unsigned short)LEVELS_RECORDED8;
        else
            mark->from8 = (unsigned short)levels_mark_level8(&table->marks[i - 1], mark->at);
    }
}

int levels_find(const LevelsTable* table, int track, unsigned int frame, unsigned int reach)
{
    int best = -1;
    unsigned int best_gap = 0;
    for (unsigned int i = 0; i < table->count; i++) {
        const LevelsMark* mark = &table->marks[i];
        if (mark->track != track)
            continue;
        unsigned int gap = mark->at > frame ? mark->at - frame : frame - mark->at;
        if (gap <= reach && (best < 0 || gap < best_gap)) {
            best = (int)i;
            best_gap = gap;
        }
    }
    return best;
}

// Where a mark of this track on this place belongs in the sorted table; -1 when the track has a mark there already.
static int levels_slot(const LevelsTable* table, unsigned int track, unsigned int at)
{
    unsigned int i = 0;
    while (i < table->count && (table->marks[i].track < track || (table->marks[i].track == track && table->marks[i].at < at)))
        i++;
    if (i < table->count && table->marks[i].track == track && table->marks[i].at == at)
        return -1;
    return (int)i;
}

// A mark sorted into the table, nothing derived; its index or -1 (full, or the tick taken).
static int levels_insert(LevelsTable* table, unsigned int track, unsigned int tick, unsigned int level, unsigned int step)
{
    if (table->count >= LEVELS_MARKS)
        return -1;
    unsigned int at = tick * LEVELS_TICK;
    int slot = levels_slot(table, track, at);
    if (slot < 0)
        return -1;
    for (unsigned int i = table->count; i > (unsigned int)slot; i--)
        levels_copy(&table->marks[i], &table->marks[i - 1]);
    LevelsMark* mark = &table->marks[slot];
    mark->at = at;
    mark->fade = LEVELS_TICK;
    mark->from8 = (unsigned short)LEVELS_RECORDED8;
    mark->track = (unsigned char)track;
    mark->level = (unsigned char)level;
    mark->step = (unsigned char)step;
    mark->spare[0] = 0;
    mark->spare[1] = 0;
    mark->spare[2] = 0;
    table->count++;
    return slot;
}

static unsigned int levels_hold_level(int level)
{
    return level < 0 ? 0u : level > LEVELS_MOST ? (unsigned int)LEVELS_MOST : (unsigned int)level;
}

static unsigned int levels_hold_step(int step)
{
    return step < 0 ? 0u : step >= LEVELS_STEPS ? (unsigned int)(LEVELS_STEPS - 1) : (unsigned int)step;
}

int levels_put(LevelsTable* table, int track, unsigned int frame, int level, int step)
{
    if (track < 0 || track >= LEVELS_TRACKS)
        return -1;
    // The nearest tick, written so a frame near the top of 32 bits cannot wrap.
    unsigned int tick = (frame >> 9) + ((frame >> 8) & 1u);
    if (tick >= LEVELS_TICKS)
        return -1;
    int index = levels_insert(table, (unsigned int)track, tick, levels_hold_level(level), levels_hold_step(step));
    if (index >= 0)
        levels_derive(table, table->beat);
    return index;
}

void levels_set(LevelsTable* table, int index, int level, int step)
{
    if (index < 0 || (unsigned int)index >= table->count)
        return;
    table->marks[index].level = (unsigned char)levels_hold_level(level);
    table->marks[index].step = (unsigned char)levels_hold_step(step);
    levels_derive(table, table->beat);
}

void levels_drop(LevelsTable* table, int index)
{
    if (index < 0 || (unsigned int)index >= table->count)
        return;
    for (unsigned int i = (unsigned int)index; i + 1 < table->count; i++)
        levels_copy(&table->marks[i], &table->marks[i + 1]);
    table->count--;
    levels_derive(table, table->beat);
}

// Version 12 (step R72): the marks of other tracks moved down over the track's, in their order.
unsigned int levels_drop_track(LevelsTable* table, int track)
{
    unsigned int kept = 0, taken = 0;
    for (unsigned int i = 0; i < table->count; i++) {
        if (table->marks[i].track == track) {
            taken++;
            continue;
        }
        if (kept != i)
            levels_copy(&table->marks[kept], &table->marks[i]);
        kept++;
    }
    table->count = kept;
    levels_derive(table, table->beat);
    return taken;
}

int levels_idle(const LevelsTable* table, int index)
{
    if (index < 0 || (unsigned int)index >= table->count)
        return 0;
    return (unsigned int)table->marks[index].level * 256u == table->marks[index].from8 ? 1 : 0;
}

unsigned int levels_level8(const LevelsTable* table, int track, unsigned int frame)
{
    // The newest mark of the track at or before the frame is the only one that counts: its from8 carries the rest.
    const LevelsMark* newest = 0;
    for (unsigned int i = 0; i < table->count; i++) {
        const LevelsMark* mark = &table->marks[i];
        if (mark->track == track && mark->at <= frame)
            newest = mark;
    }
    if (!newest)
        return LEVELS_RECORDED8;
    return levels_mark_level8(newest, frame);
}

// Version 4, for the audio thread: n divided by d for a fade's line alone, where d is 1 to 0xffff and the quotient is
// under 2^16 (n under d x 2^16), so 16 turns give it exactly where levels_divide takes 32. In levels_mark_level8's line
// both hold: the fade is scaled to 0xffff at most, done to no more than the fade, and |to - from| is under 2^16 (51,200
// at most from the unit's marks), so n stays under 2^32.
static unsigned int levels_divide16(unsigned int n, unsigned int d)
{
    unsigned int q = 0;
    for (int bit = 15; bit >= 0; bit--) {
        unsigned int part = d << bit;
        if (n >= part) {
            n -= part;
            q |= 1u << bit;
        }
    }
    return q;
}

// levels_mark_level8 with the 16-turn divide: the same level, step for step.
static unsigned int levels_mark_level8_16(const LevelsMark* mark, unsigned int frame)
{
    unsigned int to = (unsigned int)mark->level * 256u;
    unsigned int from = mark->from8;
    unsigned int done = frame - mark->at;
    unsigned int fade = mark->fade;
    if (done >= fade || fade == 0)
        return to;
    while (fade > 0xffffu) {
        fade >>= 1;
        done >>= 1;
    }
    if (to >= from)
        return from + levels_divide16((to - from) * done, fade);
    return from - levels_divide16((from - to) * done, fade);
}

unsigned int levels_level8_fast(const LevelsTable* table, int track, unsigned int frame)
{
    unsigned int count = table->count;
    if (count > LEVELS_MARKS)
        count = LEVELS_MARKS;
    // No mark of the track when the table is empty or the track lies before its first mark's or after its last's.
    if (count == 0 || (int)table->marks[0].track > track || (int)table->marks[count - 1].track < track)
        return LEVELS_RECORDED8;
    // The table is sorted by track, then by at: after the search, lo is the first mark past (track, frame), so the one
    // before it is the newest of the track at or before the frame, when it is of the track. At most 8 turns for 128.
    unsigned int lo = 0, hi = count;
    while (lo < hi) {
        unsigned int mid = (lo + hi) >> 1;
        const LevelsMark* mark = &table->marks[mid];
        if ((int)mark->track < track || ((int)mark->track == track && mark->at <= frame))
            lo = mid + 1;
        else
            hi = mid;
    }
    if (lo == 0 || (int)table->marks[lo - 1].track != track)
        return LEVELS_RECORDED8;
    return levels_mark_level8_16(&table->marks[lo - 1], frame);
}

int levels_gain(unsigned int level8)
{
    if (level8 >= LEVELS_RECORDED8)
        return 0x7fffffff;
    // (level8 squared) / 256 x 838 (2^31 exactly would be x 838.86 at 100 x 256): the top of this (level8 = 100 x 256
    // - 1) is 2,145,112,400, just under 2^31 - 1. level8 squared is under 2^30 here.
    return (int)(((level8 * level8) >> 8) * 838u);
}

// Version 15: the line above the track as recorded is (level8 - 25,600) x 2^29 / 25,600, taken as x 167,772 (2^32 /
// 25,600 = 167,772.16, so a gap under 25,600 times it stays under 2^32) and >> 3: at most 512 under the line, never
// over, and 0x40000000 exactly at LEVELS_MOST x 256 by the hold.
#define LEVELS_LINE 167772u
static_assert(LEVELS_MOST8 - LEVELS_RECORDED8 == 25600u, "LEVELS_LINE is 2^32 over the gap between the two levels");

int levels_gain29(unsigned int level8)
{
    if (level8 < LEVELS_RECORDED8)
        return levels_gain(level8) >> 2;        // 0 at 0; 536,278,100 at 100 x 256 - 1, under 0x20000000
    if (level8 >= LEVELS_MOST8)
        return 0x40000000;
    return (int)(0x20000000u + (((level8 - LEVELS_RECORDED8) * LEVELS_LINE) >> 3));
}

#define LEVELS_TOP_1 99u                        // format 1's highest level: the track as recorded, read as LEVELS_RECORDED

// Version 15: the format a table is written in. LEVELS_FORMAT_1 while every mark's level can be said in it exactly
// (0 to 98, or LEVELS_RECORDED as its 99), so that versions 2 to 14 read the tape and what they write back reads the
// same here; LEVELS_FORMAT as soon as one mark's level is 99 (format 1's 99 means LEVELS_RECORDED) or above
// LEVELS_RECORDED. An empty table: LEVELS_FORMAT_1, "[1]" as versions 2 to 14 write it.
static int levels_format(const LevelsTable* table)
{
    for (unsigned int i = 0; i < table->count && i < LEVELS_MARKS; i++) {
        unsigned int level = table->marks[i].level;
        if (level >= LEVELS_TOP_1 && level != LEVELS_RECORDED)
            return LEVELS_FORMAT;
    }
    return LEVELS_FORMAT_1;
}

// A mark as its number of this format: LEVELS_FORMAT's tick | track << 15 | step << 18 | level << 22, or
// LEVELS_FORMAT_1's tick | level << 15 | step << 22 | track << 26, LEVELS_RECORDED written there as its 99.
static unsigned int levels_number(const LevelsMark* mark, int format)
{
    unsigned int tick = mark->at >> 9, track = mark->track, step = mark->step, level = mark->level;
    if (format == LEVELS_FORMAT)
        return tick | (track << 15) | (step << 18) | (level << 22);
    if (level == LEVELS_RECORDED)
        level = LEVELS_TOP_1;
    return tick | (level << 15) | (step << 22) | (track << 26);
}

int levels_values(const LevelsTable* table, int* out, int most)
{
    if (most <= 0)
        return 0;
    int format = levels_format(table);
    int n = 0;
    out[n++] = format;
    for (unsigned int i = 0; i < table->count && n < most; i++)
        out[n++] = (int)levels_number(&table->marks[i], format);
    return n;
}

// One number of levels_values's, of this format (LEVELS_FORMAT or LEVELS_FORMAT_1), taken into the table, nothing
// derived: out of range for its format, a doubled tick or a full table, and it is dropped.
static void levels_take_one(LevelsTable* table, unsigned int value, int format)
{
    unsigned int track, step, level;
    if (format == LEVELS_FORMAT) {
        track = (value >> 15) & 0x7u;
        step = (value >> 18) & 0xfu;
        level = (value >> 22) & 0xffu;
        if ((value >> 30) != 0 || level > LEVELS_MOST || step >= LEVELS_STEPS)
            return;                             // out of range: this mark is dropped, the others kept
    } else {
        level = (value >> 15) & 0x7fu;
        step = (value >> 22) & 0xfu;
        track = (value >> 26) & 0x7u;
        if ((value >> 29) != 0 || level > LEVELS_TOP_1 || step >= LEVELS_STEPS)
            return;
        if (level == LEVELS_TOP_1)
            level = LEVELS_RECORDED;            // the top as set and seen stays the track as recorded
    }
    if (table->count >= LEVELS_MARKS)
        return;
    levels_insert(table, track, value & 0x7fffu, level, step);   // a doubled tick: dropped
}

void levels_take(LevelsTable* table, const int* in, int count, unsigned int beat)
{
    levels_clear(table, beat);
    if (count >= 1 && (in[0] == LEVELS_FORMAT || in[0] == LEVELS_FORMAT_1)) {
        for (int i = 1; i < count && table->count < LEVELS_MARKS; i++)
            levels_take_one(table, (unsigned int)in[i], in[0]);
    }
    levels_derive(table, table->beat);
}

// --------------------------------------------------------------- version 2: the text the tape keeps

static const unsigned int levels_tens[10] = { 1000000000u, 100000000u, 10000000u, 1000000u, 100000u, 10000u, 1000u,
                                              100u, 10u, 1u };

// A whole number at or above 0 written in decimal at out[at], by subtracting powers of ten (nothing divided). Answers
// where the text goes on, or -1 when it would pass `last` (the last byte that may take a digit).
static int levels_put_number(char* out, int at, int last, unsigned int n)
{
    int started = 0;
    for (int k = 0; k < 10; k++) {
        unsigned int digit = 0;
        while (n >= levels_tens[k]) {
            n -= levels_tens[k];
            digit++;
        }
        if (digit == 0 && !started && k < 9)
            continue;
        started = 1;
        if (at > last)
            return -1;
        out[at++] = (char)('0' + digit);
    }
    return at;
}

int levels_text(const LevelsTable* table, char* out, int room)
{
    if (room <= 0)
        return -1;
    out[0] = 0;
    int last = room - 2;                        // the last byte that may hold a character: the zero needs one after it
    int at = 0;
    if (at > last)
        return -1;
    out[at++] = '[';
    int format = levels_format(table);
    for (unsigned int i = 0; i <= table->count && i <= LEVELS_MARKS; i++) {
        unsigned int value = (unsigned int)format;
        if (i > 0) {
            value = levels_number(&table->marks[i - 1], format);
            if (at > last) {
                out[0] = 0;
                return -1;
            }
            out[at++] = ',';
        }
        at = levels_put_number(out, at, last, value);
        if (at < 0) {
            out[0] = 0;
            return -1;
        }
    }
    if (at > last) {
        out[0] = 0;
        return -1;
    }
    out[at++] = ']';
    out[at] = 0;
    return at;
}

static int levels_blank(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

int levels_read(LevelsTable* table, const char* text, int length, unsigned int beat)
{
    levels_clear(table, beat);
    int at = 0;
    while (at < length && levels_blank(text[at]))
        at++;
    int answer = LEVELS_READ_DAMAGED;
    if (at < length && text[at] == '[') {
        at++;
        unsigned int numbers = 0;
        int format = LEVELS_FORMAT;
        for (;;) {
            while (at < length && levels_blank(text[at]))
                at++;
            // A whole number: an optional minus, digits, no fraction or exponent, within 32 bits.
            int negative = 0;
            if (at < length && text[at] == '-') {
                negative = 1;
                at++;
            }
            if (at >= length || text[at] < '0' || text[at] > '9')
                break;
            unsigned int n = 0;
            int bad = text[at] == '0' && at + 1 < length && text[at + 1] >= '0' && text[at + 1] <= '9';   // "05": no JSON
            while (at < length && text[at] >= '0' && text[at] <= '9') {
                unsigned int digit = (unsigned int)(text[at] - '0');
                if (n > 214748364u || (n == 214748364u && digit > (negative ? 8u : 7u)))
                    bad = 1;                    // past 32 bits: no whole number the base keeps
                else
                    n = n * 10u + digit;
                at++;
            }
            if (bad || (at < length && (text[at] == '.' || text[at] == 'e' || text[at] == 'E')))
                break;
            unsigned int value = negative ? 0u - n : n;
            if (numbers == 0) {
                if (value != LEVELS_FORMAT && value != LEVELS_FORMAT_1) {
                    answer = LEVELS_READ_OTHER;
                    break;
                }
                format = (int)value;
            } else {
                levels_take_one(table, value, format);
            }
            numbers++;
            while (at < length && levels_blank(text[at]))
                at++;
            if (at < length && text[at] == ',') {
                at++;
                continue;
            }
            if (at < length && text[at] == ']') {
                at++;
                while (at < length && levels_blank(text[at]))
                    at++;
                if (at >= length || text[at] == 0)
                    answer = (int)table->count;
            }
            break;
        }
    }
    if (answer < 0)
        levels_clear(table, beat);
    levels_derive(table, table->beat);
    return answer;
}
