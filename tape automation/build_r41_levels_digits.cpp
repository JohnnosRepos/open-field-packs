// The pack tape automation (`levels` until version 8), version 3: the big level number in thin digits, the size
// and weight of the stock mixer screen's level numbers, in place of the base's 5 x 7 letters. On the display thread,
// from the frame function only (the base's paint helpers refuse any other caller).
//
// The digits are drawn by us, line by line, with the base's op1f_paint_line and a pen 2 pixels wide: nothing of the
// firmware's pictures is read or copied. Each digit is a few strokes on a box 42 pixels wide and 52 tall (the pen's
// top-left point runs from 0 to 40 across and 0 to 50 down, its ink one pixel more), as straight lines and arcs. An
// arc is walked in steps of 15 degrees on a circle of a whole radius, with the cosines below (x 1024), so the unit
// needs no table of points and no float. The 1 is a single upright line; every digit is followed by a gap of 6
// pixels, so two digits of the mixer's stand 48 pixels apart, as on its screen (the sizes were measured on copies of
// the screen).
//
// Version 15: a level runs to 200, twice the signal; from 100 the number has three digits, drawn the same
// way, and the width of its ink is answered, so that the page fits its black box and FULL to it.
//
// The rules of the pack's units (build_r41_levels.h): no `/` or `%` but by a power of two, no 64-bit arithmetic, no
// float, no runtime call, nothing large on the stack.

#include "build_r6e_card.h"
#include "build_r41_levels.h"

enum { PEN = 2, GAP = 6, WIDE_DIGIT = 42, WIDE_ONE = 2 };   // a digit's ink, and the 1's
enum { MOVE = 200, LINE, ARC, END };   // the strokes' words; a coordinate is 0 to 50, a radius at most 20, an angle 0 to 24

#define M(x, y) MOVE, x, y
#define L(x, y) LINE, x, y
// An arc around (cx, cy) of radius r, from angle a0 to a1 in steps of 15 degrees: 0 points right, 6 down, 12 left,
// 18 up, 24 right again; a1 under a0 walks it the other way. A line joins the pen's place to the arc's first point.
#define A(cx, cy, r, a0, a1) ARC, cx, cy, r, a0, a1
// A loop: a box from y = t to y = b, the full width, its four corners rounded at radius 11.
#define LOOP(t, b) M(0, (t) + 11), A(11, (t) + 11, 11, 12, 18), L(29, t), A(29, (t) + 11, 11, 18, 24), \
                   L(40, (b) - 11), A(29, (b) - 11, 11, 0, 6), L(11, b), A(11, (b) - 11, 11, 6, 12), L(0, (t) + 11)

static const unsigned char STROKES[] = {
    // 0: two half circles of radius 20 joined by straight sides
    M(0, 30), L(0, 20), A(20, 20, 20, 12, 24), L(40, 30), A(20, 30, 20, 0, 12), END,
    // 1: one upright line
    M(0, 0), L(0, 50), END,
    // 2: a rounded cap, a curve into a long slope down to the left, a foot
    M(0, 15), L(0, 12), A(12, 12, 12, 12, 18), L(28, 0), A(28, 12, 12, 18, 24), L(40, 16), A(27, 16, 13, 0, 4),
    L(0, 50), L(40, 50), END,
    // 3: a cap closing into a middle bar, a bowl under it
    M(0, 15), L(0, 12), A(12, 12, 12, 12, 18), L(28, 0), A(28, 12, 12, 18, 24), A(28, 13, 12, 0, 6), L(13, 25),
    M(28, 25), A(28, 37, 12, 18, 24), A(28, 38, 12, 0, 6), L(12, 50), A(12, 38, 12, 6, 12), L(0, 35), END,
    // 4: a slope down to the bar, the bar, the upright
    M(35, 0), L(0, 31), L(0, 33), L(40, 33), M(36, 0), L(36, 50), END,
    // 5: the top bar, the left side, a bowl with a square foot
    M(38, 0), L(0, 0), L(0, 38), A(12, 37, 12, 12, 18), L(28, 25), A(28, 37, 12, 18, 24), L(40, 38),
    A(28, 38, 12, 0, 6), L(0, 50), END,
    // 6: a cap open on the right, the left side down into a loop
    M(40, 14), L(40, 11), A(29, 11, 11, 24, 18), L(11, 0), A(11, 11, 11, 18, 12), L(0, 39), LOOP(25, 50), END,
    // 7: the top bar, a slope down to the left
    M(0, 0), L(40, 0), L(6, 50), END,
    // 8: two loops
    LOOP(0, 25), LOOP(25, 50), END,
    // 9: a loop, a slope down to the left from under it
    LOOP(0, 25), M(32, 25), L(7, 50), END,
};

// Where each digit's strokes begin in STROKES: found once, by levels_digits_ready or the first number painted.
static unsigned short start[10];
static unsigned int ready;

// cos(15 k degrees) x 1024 for k = 0 to 23; sin is cos 18 steps on.
static const short COS[24] = { 1024, 989, 887, 724, 512, 265, 0, -265, -512, -724, -887, -989,
                               -1024, -989, -887, -724, -512, -265, 0, 265, 512, 724, 887, 989 };

extern "C" void levels_digits_ready(void) {
    unsigned int at = 0, digit = 0;
    start[0] = 0;
    while (digit < 10u && at < sizeof(STROKES)) {
        unsigned int word = STROKES[at];
        if (word == (unsigned int)END) {
            ++at;
            if (++digit < 10u) start[digit] = (unsigned short)at;
        } else {
            at += word == (unsigned int)ARC ? 6u : 3u;
        }
    }
    ready = 1;
}

// r x a cosine, rounded to the nearest whole the same way on both sides of 0, so that a circle stays symmetric.
static int scaled(int r, int cosine) {
    int v = r * cosine;
    int m = v < 0 ? -v : v;
    m = (m + 512) >> 10;
    return v < 0 ? -m : m;
}

static void strokes(void* canvas, int ox, int oy, const unsigned char* at, unsigned int colour) {
    int x = 0, y = 0;
    for (;;) {
        unsigned int word = *at;
        if (word == (unsigned int)END) return;
        if (word == (unsigned int)MOVE) {
            x = at[1];
            y = at[2];
            at += 3;
            continue;
        }
        if (word == (unsigned int)LINE) {
            int nx = at[1], ny = at[2];
            op1f_paint_line(canvas, ox + x, oy + y, ox + nx, oy + ny, PEN, colour);
            x = nx;
            y = ny;
            at += 3;
            continue;
        }
        int cx = at[1], cy = at[2], r = at[3], a = at[4], last = at[5];
        at += 6;
        for (;;) {
            int k = a >= 24 ? a - 24 : a;
            int s = k + 18 >= 24 ? k - 6 : k + 18;
            int nx = cx + scaled(r, COS[k]), ny = cy + scaled(r, COS[s]);
            if (nx != x || ny != y) op1f_paint_line(canvas, ox + x, oy + y, ox + nx, oy + ny, PEN, colour);
            x = nx;
            y = ny;
            if (a == last) break;
            a += last > a ? 1 : -1;
        }
    }
}

// The number n (held to 0 to LEVELS_MOST), as the mixer shows it, its ink's top-left at (x, y), 52 pixels tall: under
// 100 in two digits (8 is "08"), 90 wide; version 15, from 100 in three ("100" 98 wide, "200" 138). A 1 is 2 wide, so a
// number with one is narrower ("11" 10, "111" 18). Answers the ink's width: from x to its last column, that column in.
// A canvas of 0 paints nothing and answers the width all the same, so that a page can measure the number before it
// paints what stands behind it. From the frame function only, with its canvas.
// One digit at x (painted only on a canvas); answers where the next one stands.
static int digit_at(void* canvas, int x, int y, unsigned int digit, unsigned int colour) {
    if (canvas != 0) strokes(canvas, x, y, STROKES + start[digit], colour);
    return x + (digit == 1u ? (int)WIDE_ONE : (int)WIDE_DIGIT) + (int)GAP;
}

extern "C" int levels_paint_number(void* canvas, int x, int y, unsigned int n, unsigned int colour) {
    if (!ready) levels_digits_ready();
    if (n > (unsigned int)LEVELS_MOST) n = LEVELS_MOST;
    unsigned int hundreds = 0, tens = 0;
    while (n >= 100u) {
        n -= 100u;
        ++hundreds;
    }
    while (n >= 10u) {
        n -= 10u;
        ++tens;
    }
    int left = x;
    if (hundreds != 0u) x = digit_at(canvas, x, y, hundreds, colour);
    x = digit_at(canvas, x, y, tens, colour);
    x = digit_at(canvas, x, y, n, colour);
    return x - (int)GAP - left;
}
