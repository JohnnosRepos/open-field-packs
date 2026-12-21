// tape automation 13 to 15 (open-field-packs issues 58 and 67): what tape automation offers other packs, interface 3.
// Version 15 (interface 3): a level runs 0 to 200, 100 the track as recorded and 200 twice the signal (up to 14: 0 to
// 99, 99 as recorded); the page says the scale in two members after version 13's, `recorded` and `most`.
// For a pack that redraws the tape screen (a theme): read the level page tape automation paints while the TAPE key is
// held (since version 14 from half a second into the hold, or a knob's use: below), draw it in your own style, and
// tell tape automation to leave its own drawing out for that frame.
//
// Copy this file into your pack and include it. Every name is taken weak (__attribute__((weak))), so your pack still
// loads without tape automation, or with version 12 and older, which offer none of them: check a name is not 0 before
// calling it, as open-field's docs/packs.md says ("Names: how packs find each other"):
//
//     if (&op1f_tape_auto_page != 0) { ... }
//
// Rely on the names alone: do not list tape automation in your recipe's works_with, whose interface number would leave
// your pack out beside another version.
//
// All four run on the display thread: call them from your frame function or from a late function (base 61), never
// from an input, audio or other function. None of them logs, keeps anything of yours or touches the tape's file. The
// first three only read. The values are those of tape automation's own frame function: it runs before yours when your
// pack file's name sorts after "tape automation.pack" (themes.pack does), so you read this frame's; a pack file whose
// name sorts before it reads the frame before's. The `frame` member says which. Places on the screen follow the base's
// tape view (its op1f_tape_view): op1f_tape_auto_page reads it anew, so a pack that says the tape view's rows or time
// itself calls op1f_tape_auto_page after saying it, then op1f_tape_auto_column.
//
// The level page: the TAPE key held on the tape screen (no pack's page over it), on a track tape automation covers
// (tracks 1 to 4, all eight with 8 tracks 17 or newer), and the firmware's undo/redo popup not up; since version 14
// only once the key has been held half a second, or from the frame in which, during the hold, the blue, grey or red
// knob was turned or the red knob pressed (with shift or not), so that the key held a moment to pick a track does not
// flash it (a turn of the ochre knob, the second, does not bring it up); then up until the key comes up (version 13: from the
// key's first frame). It shows the selected track's level line between columns 40 and 452 (tape automation's own
// page: rows 36, level 200, to 135, level 0, about two levels a row, a dotted guide at row 85, level 100), a square
// on each of the track's marks in view (lit for every mark within `reach` of the head and for the mark in hand), the
// head's line and a square where it crosses the line, the big number (three digits from 100) with the fade under it
// or CLEAR?, FULL in a ride on a full table, and NEEDS BASE 56 at the top right when the unit offers no way for the
// marks to change the sound (`needs`).
#ifndef BUILD_R41_LEVELS_EXPORTS_H
#define BUILD_R41_LEVELS_EXPORTS_H

// The page as tape automation would paint it in this frame. Version 13's is 56 bytes, version 15's 64 (`recorded` and
// `most` added); a later version may add members after these, never move them. Give room for 64 bytes or more: a
// `bytes` answered under 64 then says version 13 or 14, whose levels run 0 to 99, 99 the track as recorded.
typedef struct Op1fTapeAutoPage {
    unsigned int bytes;     // in: the room you give (sizeof); out: the bytes filled, the smaller of yours and ours
    unsigned int frame;     // the frame (Op1fFrame's frame) these values are of
    unsigned int up;        // 1: the level page is up (above), whether or not a pack draws it in tape automation's place;
                            // since version 14 from half a second into the hold, or from a knob's use in it (above)
    unsigned int track;     // the selected track, 0 to 7 (tracks 1 to 8)
    unsigned int number;    // the big number, 0 to 200 (100 the track as recorded): the level the mark in hand or the
                            // mark at the head goes to; with neither, the level at the head
    int fade;               // the fade under the number: 0 CUT, 1 1/4 BEAT, 2 1/2 BEAT, 3 1 BEAT, 4 2 BEATS, 5 1 BAR,
                            // 6 2 BARS, 7 4 BARS, 8 8 BARS, 9 16 BARS; -1 none (no mark in hand nor at the head)
    int mark;               // the mark the number and the fade are of, as an index into op1f_tape_auto_marks's list of
                            // the selected track; -1 none. Its square is lit
    unsigned int clear;     // 1: CLEAR? stands in the fade's place (shift + red pressed once, the clear armed)
    unsigned int full;      // 1: FULL beside the number (a ride on, the tape's marks at 120 or more of 128)
    unsigned int riding;    // 1: a ride on the selected track (the tape playing, red turned with TAPE held)
    unsigned int level8;    // the line's level at the head x 256, 0 to 51,200 (200 x 256): where the head's square sits
    unsigned int head;      // the tape's head, in frames (44,100 a second) from the tape's start
    unsigned int reach;     // frames: a mark this close to the head, either way, is at the head (its square lit; the
                            // nearest one gives the number when no mark is in hand)
    unsigned int needs;     // 1: NEEDS BASE 56 shows: neither 8 tracks 16+ nor base 56+ offers a way for the marks to
                            // change the sound (0 before tape automation's first frame)
    unsigned int recorded;  // version 15: the level of the track as recorded, 100 (a track with no mark plays at it)
    unsigned int most;      // version 15: the highest level, 200 (twice the signal)
} Op1fTapeAutoPage;

// A mark: on this track, from `at` on, the level goes to `level`, taking `fade` frames. It starts from `from8`, the level
// reached there (a mark that begins while the one before it is still changing starts from where that one got to). The
// line between two corners is straight in these levels: from (at, from8 / 256) to (at + fade, level), then flat at
// `level` up to the next mark's `at`; a next mark inside the fade cuts it there, at its own from8. Before a track's
// first mark the level is 100, the track as recorded. 16 bytes.
typedef struct Op1fTapeAutoMark {
    unsigned int at;        // frames from the tape's start, a multiple of 512
    unsigned int fade;      // frames the change takes, 512 at least (a CUT); follows the tape's tempo
    unsigned short from8;   // the level it starts from x 256, 0 to 51,200
    unsigned char track;    // 0 to 7
    unsigned char level;    // the level it goes to, 0 to 200 (100: the track as recorded, its own level in the mixer;
                            // 200: twice the signal)
    unsigned char step;     // the fade step, 0 CUT to 9 16 BARS (as Op1fTapeAutoPage's fade)
    unsigned char spare[3]; // 0
} Op1fTapeAutoMark;

#define OP1F_TAPE_AUTO_PAGE 1u      // op1f_tape_auto_draw: you draw the level page, tape automation paints none of it
#define OP1F_TAPE_AUTO_NOTCHES 2u   // op1f_tape_auto_draw: you draw the marks on the tracks, tape automation's notches
                                    // are left out

// Taken weak in your pack. tape automation's own page unit defines BUILD_R41_LEVELS_OWN before it includes this file,
// since it defines the four.
#ifdef BUILD_R41_LEVELS_OWN
#define OP1F_TAPE_AUTO_TAKEN
#else
#define OP1F_TAPE_AUTO_TAKEN __attribute__((weak))
#endif

#ifdef __cplusplus
extern "C" {
#endif

// The level page as it would be painted in this frame (the members above). Fills `page` up to the smaller of its
// `bytes` and ours (64 since version 15, 56 in 13 and 14), and sets its `bytes` to what it filled; nothing is filled
// when `page` is 0 or its `bytes` is under 8. Answers `up`.
unsigned int op1f_tape_auto_page(Op1fTapeAutoPage* page) __asm__("op1f_tape_auto_page") OP1F_TAPE_AUTO_TAKEN;

// The marks of a track (0 to 7), in their order on the tape: copies the first `most` into `out` (none when `out` is 0)
// and answers how many the track has, which may be more than `most`. A tape holds 128 marks at most, all its tracks
// together. The marks of tracks 5 to 8 are there without 8 tracks too (kept with the tape, not shown, not heard).
unsigned int op1f_tape_auto_marks(unsigned int track, Op1fTapeAutoMark* out, unsigned int most)
    __asm__("op1f_tape_auto_marks") OP1F_TAPE_AUTO_TAKEN;

// The screen column at which tape automation draws a place on the tape, `at` in tape frames (a mark's `at`, a fade's
// end; not an Op1fFrame's frame): by the tape screen's zoom and the base's tape view as last read (tape automation's
// frame or late function, or op1f_tape_auto_page, whichever came last), as its notches and its page are placed, the
// head at the column the view gives it (240 on the stock screen). Held to 4,096 columns either side of the head's
// column; may lie off the screen.
int op1f_tape_auto_column(unsigned int at) __asm__("op1f_tape_auto_column") OP1F_TAPE_AUTO_TAKEN;

// You draw what `what` names in this frame (OP1F_TAPE_AUTO_PAGE, OP1F_TAPE_AUTO_NOTCHES, or both), so tape automation
// leaves its own out: `frame` is your Op1fFrame's frame. Say it in every frame you draw it. A saying made before tape
// automation paints that frame (your frame function, on base 61 and newer, where it paints from its late function)
// holds for that frame; one made after it painted (base 60 and older, where it paints from its frame function, or
// your late function joined after its own) holds for the next frame instead: then the first frame you say it in still
// shows tape automation's own, which your paint after it covers, and the frame after your last saying still leaves
// its own out. A pack whose file name sorts before "tape automation.pack" always says it before the paint. Answers
// the bits taken; unknown bits are left out. Only its painting changes: the knobs, the marks, the sound and
// op1f_tape_auto_page work as before.
unsigned int op1f_tape_auto_draw(unsigned int what, unsigned int frame) __asm__("op1f_tape_auto_draw") OP1F_TAPE_AUTO_TAKEN;

#ifdef __cplusplus
}
#endif

#endif
