// The pack tape automation (`levels` until version 8): its display-thread unit. With the TAPE key held on the
// stock tape screen, the red knob shapes a level mark on the selected track at the tape's head, the grey knob its
// fade, a click of the red knob drops it; the marks are painted on the tape screen, and the level line of the
// selected track over it while the key is held (version 14: from half a second into the hold, or a knob's use).
//
//   * levels_input (the card's input) may come on another thread: it only sets its own words and calls nothing but
//     the firmware's move, for the blue knob (version 12); it reads the rest, never writes it;
//   * levels_frame (the card's frame) does the rest: the marks (build_r41_levels_marks.cpp) changed in the table the
//     audio thread does not read, then levels_live written (build_r41_levels.h); the picture; every log line.
//
// Version 2: the marks are kept with the tape, in its own file, through build_r41_levels_keep.cpp. Once a
// frame, before the knobs, levels_keep_frame takes a tape the base told of (the mark in hand is then let go) and hands
// over the page's changes when no hold is on; each change the page makes live is noted to it (levels_keep_note).
//
// Version 3, the ride: with the tape playing and the TAPE key held, the red knob writes the level move as it
// happens (ride, below). With the tape standing still a hold shapes one mark as before.
//
// Version 4: the sound goes through 8 tracks 16's join, beside sidechain (build_r41_levels_sound.cpp). At
// its first frame levels_frame joins once (levels_sound_join) and says how it went in one line. Not joined (no 8 tracks
// 16 or later, or its list full), the marks are still set and kept but change no sound, and the level view says so in
// a small sign at its top right (NEEDS 8 TRACKS 16).
//
// Version 5: the big number, its fade's text and FULL stand on black boxes painted over the level line and
// the squares, so that the line never runs through them (it crossed the number at levels 13 to 65 and the fade's
// text at 0 to 3); the line right of the number and the head's square stay as they were.
//
// Version 6: on the tape screen at rest a mark's notch leans the way its own change goes, from the level
// it starts from (from8, derived) to its level: rising to the right as a slash, falling as a backslash, upright when it
// changes nothing. The number's box begins at the view's left edge, so that no stub of the
// line shows left of it. Rows and columns are still known only to lane_row, column_of and frame_of.
//
// Version 7: where the marks go follows base 55's tape view, the base's one record of where each tape track
// is drawn and how tape time maps to columns, which a pack that moves the tracks says and this page reads once a frame
// (read_view). Nothing said, or on base 54 and older (the view's names are taken weak), every row and column is the
// stock tape screen's, to the pixel (version 8: eight lanes, see below). A band said places a track's marks (lane_band): 2 rows above and below a band under
// 12 rows (the stock look on its 5), a taller band's own rows, the lean growing with the height up to 8 columns; a
// track the view does not show gets none, and nothing is painted outside the tracks' area. The level view stays where
// it is, at the time scale and head said. The reach for the mark near the head is 4 columns at that scale.
//
// Version 8, a mend: 8 tracks draws the eight tracks at once, one lane each, seven rows apart from row 168
// (its own tape picture and clip bars; a clip on track 5 lies on rows 194 to 198 while track 5 is selected, seen on an
// emulated unit with 8 tracks 16), not two banks of four. Since version 1 the page put tracks 5-8 on tracks 1-4's lanes
// and showed one bank only, by the selected track. Now, with nothing said, track k's lane is centred on row 168 + 7k
// (k from 0) whichever track is selected, no bank rule anywhere; without 8 tracks, tracks 5-8 cannot be selected
// (version 10: and are not shown). With rows said by the tape view, as version 7.
//
// Version 10: the sound on a unit without 8 tracks too. At its first frame levels_sound_join takes 8
// tracks' join where its name is offered (all eight tracks, as version 9), else base 56's (tracks 1 to 4), never both;
// its answer (build_r41_levels.h's LEVELS_JOIN_*) is said in one line, which names the join taken or the list found
// full. Tracks 5 to 8 exist only with 8 tracks (its name offered, joined or full: eight_tracks). Without it a track
// word of 4 to 7 (the stock firmware never sets one) sets and rides no mark and shows no level view, and the marks of
// tracks 5 to 8 a tape holds (made with 8 tracks) stay in the table and the tape's file untouched, not shown, not
// played; tracks 1 to 4, with rows not said, stand on the stock tape screen's four bands: base 55's tape view's stock
// answer where there is one, lane_row's on base 54 and older (the same rows). The sign, NEEDS BASE 56, only when
// neither join is offered; a full list gets its line, no sign.
//
// Version 11 (step R68): on a base that offers the late paint call (base 61, its mark op1f_late_1) the picture (the
// marks' notches and the held level view) is painted from a late function, levels_late, which the base calls after
// every pack's frame function, so that a pack later in the file order that repaints the whole tape screen (themes) no
// longer covers it. At its first frame levels_frame joins it once (LATE_JOIN) and says the answer in one line; joined,
// step 6 keeps what the picture needs in the state (the head, the track, the hold, track_here) and paints nothing, and
// levels_late reads the tape view again (what a pack later in the order says in this frame counts) and paints by the
// same checks (picture). On base 60 and older (the names taken weak), or refused, levels_frame paints as version 10.
// And a mend: a mark never paints onto another track's band. lane_band grows a band under 12 rows by up to 2 rows above
// and 2 below only into the free rows between shown tracks' bands (and inside the picture), where version 10 always
// took 2 each side: on base 61's stock bands (7 rows, 1 free row between) a mark took a row of the next band. With 2
// free rows or more between bands (8 tracks' lanes, base 55's stock bands) the rows are version 10's. A second mend:
// on base 61 (its mark op1f_tape_view_2, taken weak) the record's stock time follows the tape screen's zoom, so
// read_view takes the time said or not, and the marks move with the clips; on base 55 to 60 only when said, as before.
// Nothing else changed: marks, sound, files, keys.
//
// Version 12 (step R72), five changes. The firmware's undo and redo (the TAPE key held, the left and right arrows)
// show their popup in the middle of the screen while its countdown (UNDO_POPUP) is above 0; since version 11 the held
// level view was painted over it, now the view is not painted while the popup is up (the notches still are). On base
// 61 the tape view says the time ruler's band (the record's 64 bytes, ruler): the view's black box then reaches down
// to the row above the ruler (stock: row 168, the ruler at 170), so that no reel's arm shows under it, and so does the
// head's grey line; with no ruler said, or one at or above row 149, the box ends at row 147 as in version 11. And the
// clear (clear_step): with the TAPE key held and no ride on, shift and a press of the red knob arm it for 3
// seconds on the selected track, the view saying CLEAR? in the fade's place; a second such press takes away every mark
// of that track (one line). Letting go of the TAPE key, any knob's turn, a plain red press, another track or the 3
// seconds disarm it, nothing changed; a track with no marks arms nothing.
// The jump: with the TAPE key held, each detent of the blue knob moves the tape's head to the next mark of the selected
// track (turned clockwise) or the previous one (the other way); several detents in one turn, as many marks, or the last
// there is. Playing, a turn back skips a mark less than half a second behind the head (PREV_GRACE), so that it does not
// land on the mark just passed. The tape plays on or stays standing; during a scrub, a track not here, no mark that
// way: nothing moves. The move is the firmware's own (STOCK_SET_POSITION), made from levels_input (jump, below). In the next
// frame a ride on ends and the mark in hand is let go (after_jump), so the red knob works on the mark at the new head;
// the knobs wait in that frame and the next (jump_settle): the head may not have moved yet, and a short move forward of
// a standing tape reads as playing for a frame, where a red turn would start a ride that takes marks away.
// And the marks follow the tape screen's zoom on every base: where the time is not taken from the tape view (no record,
// or base 55 to 60 with nothing said), read_view works it out itself from the screen's own words, as base 61 does
// (screen_time); a report: on base 58 a long loop's end being set zoomed the screen out and the marks slid off the clips.
//
// Version 13 (open-field-packs issue 58): four names offered to other packs, interface 2, so that a pack that
// redraws the tape screen (a theme) can draw the level view itself. Their contract is build_r41_levels_exports.h,
// included here with BUILD_R41_LEVELS_OWN; the four are defined at the end of this file. op1f_tape_auto_page reads the
// view as paint_view paints it, through the one readout both use (readout: the number's mark, the number, its fade,
// CLEAR?, FULL, the level at the head), so the two never disagree, after reading the tape view anew (what a pack said
// of it in its frame function counts); op1f_tape_auto_marks copies a track's marks from the live table;
// op1f_tape_auto_column places a place on the tape by column_of. op1f_tape_auto_draw keeps, for each of its two bits,
// the frame it was last said for and whether picture had already run for that frame; picture leaves the level view
// (bit 1) or the notches (bit 2) out in that frame when said before it ran, in the next when said after
// (drawn_elsewhere), from levels_frame and levels_late alike, so that no frame goes unpainted when a pack stops.
// levels_frame keeps, beside what picture paints by, the frame's number and whether it is the tape screen with no
// page over it. The four run on the display thread, log nothing, call nothing but read_view and the marks unit's find
// and level, and change nothing but the view read and the sayings. Nothing else changed: keys, marks, sound, files,
// the plain view's pixels.
//
// Version 14 (open-field-packs issue 67): the level view waits. The TAPE key held to pick a track (with T1
// to T4) no longer flashes the view over the reels. A hold starts at the first frame that sees the key down, its ms
// kept (state.hold_ms); the view is painted, and op1f_tape_auto_page says it up, once the hold has lasted HOLD_MS, or
// at once from the frame in which a knob that acts was used in it: a turn of the blue, grey or red knob (counted apart
// in acts_total; the second knob's turns are passed on, 8 tracks' pan, and do not bring it up), a click of the red
// knob, or shift and a press of it. Once up it stays up until the key comes up; the next hold waits again. Both read
// the one decision (state.paint_held, step 6). Nothing else changed: the knobs act at once as before, the notches,
// the keeping, the lines, the popup's rule, the view's pixels.
//
// Version 15: a level runs from 0 to LEVELS_MOST (200, twice the signal), LEVELS_RECORDED (100) the track
// as recorded, where up to 14 the top was 99, the track as recorded. The red knob and the ride hold a level to 0 to
// 200, by the same turns as before; the level view puts 200 at row 36 and 0 at row 135 as 99 and 0 were (about two
// levels a row) and dots a guide at 100's row, 85; the number has three digits from 100, its black box grows to fit
// them and FULL stands 8 pixels right of them (never past the head's line at column 240). op1f_tape_auto_page says
// the scale in two members after version 13's (interface 3). Nothing else changed.
//
// Written straight for OS 1.7.3. No floats (the tempo's float and the screen's two are read as their bits), nothing
// divided but by a power of two, no 64-bit arithmetic, no call of a runtime.

#include "build_r6e_card.h"
#include "build_r41_levels.h"
// Version 13: what the pack offers other packs; its four names are defined here, so not taken weak.
#define BUILD_R41_LEVELS_OWN
#include "build_r41_levels_exports.h"

typedef int i32;
typedef unsigned int u32;

// Where our code meets OS 1.7.3:
#define TEMPO_BITS (*(volatile u32*)0x8490c8fcu)       // the tape's tempo in beats a minute, a float, read as its bits
#define PLACE64 (*(volatile i32*)0x11905a18u)          // the tape's place, in 1/64 frames
#define TRACK_WORD (*(volatile u32*)0x11905a08u)       // the selected track: 0 to 3 tracks 1-4, 4 to 7 tracks 5-8
// Version 12, found in 1.7.3 itself: the undo/redo popup's countdown in ms; the popup is on the screen while it is above 0.
#define UNDO_POPUP (*(volatile i32*)0x84c9b544u)
// Version 12, the jump: the transport (1 a scrub, 2 playing, 0 standing; no jump during a scrub) and the firmware's
// move of the tape's head, one argument, whole frames from 0 to MOVE_MOST (outside it the firmware stops on an assert
// and does not return: held to it first). The head moves at the next audio block, not at once, and the transport is
// left as it was: playing it plays on, standing it stays standing. A reading of 1.7.3 (the 8 tracks port's map gives
// it for 1.7.0's 0x8f01e4a4).
#define TRANSPORT (*(volatile u32*)0x11905a04u)
typedef void (*SetPositionFn)(i32 position);
#define STOCK_SET_POSITION ((SetPositionFn)0x8f01ff94u)
// Version 12, the zoom: the tape screen's view, read as base 61 reads it (open-field's module/build_r48_tape_view.cpp):
// the time at its centre column in seconds and the scale drawn in pixels a second, two floats read as their bits.
#define TAPE_CENTRE (*(volatile u32*)0x84c9fdbcu)
#define TAPE_SCALE (*(volatile u32*)0x848d9ce4u)

enum { MODE_TAPE = 2, KEY_TAPE = 4, KNOB_BLUE = 0, KNOB_GREY = 2, KNOB_RED = 3, KEY_RED_CLICK = 57 };
enum { TRANSPORT_SCRUB = 1, TRANSPORT_PLAY = 2 };      // version 12: the transport's two words the jump reads
enum { PREV_GRACE = 22050 };                           // version 12: frames, half a second: playing, a turn back skips
                                                       // a mark this close behind the head
enum { MOVE_MOST = 0xF23FA0 };                         // version 12: the last frame the firmware's move takes (6 min)
enum { INPUT_LEVEL_2 = 36, FRAME_LEVEL_1 = 28, FRAME_LEVEL_4 = 40 };
enum { DETENT_SHIFT = 10 };                            // a detent of a knob is 1024
enum { NEAR = 4410 };                                  // frames: 4 columns of the tape screen
// Version 7: the tape view (read_view). The stock scale, 1,102.5 frames a column x 256; the scale said held to these
// (a quarter frame to 32,767 frames a column), so that column_of's sums stay inside 32 bits; a column further than
// FAR_COLUMNS from the head is held there; a band of TALL_BAND rows or more is marked on its own rows.
enum { SCREEN_W = 480, VIEW_BYTES = 60, STOCK_FRAMES256 = 282240, FRAMES256_LEAST = 64, FRAMES256_MOST = 8388607,
       FAR_COLUMNS = 4096, TALL_BAND = 12, LEAN_MOST = 3 };
enum { SCREEN_H = 224, GROW_MOST = 2 };                // version 11: a band under TALL_BAND rows grows into its free
                                                       // rows, up to 2 above and 2 below, inside the picture's rows
enum { RIDE_LEAP = 16384 };                            // frames: a move of the head forward of less than this in one
                                                       // frame (372 ms) is the tape playing; more is a jump
enum { RIDE_CREEP = 128 };                             // frames: a move forward of less than this in one frame is the
                                                       // tape standing: after the stop key the head creeps on by a few
                                                       // frames a frame (seen on an emulated unit); playing it
                                                       // moves about 1,470 a frame at 30 frames a second
enum { RIDE_MOST = 120 };                              // marks in the table (all tracks) at which a ride puts no more
enum { HEAD_X = 240, VIEW_LEFT = 40, VIEW_RIGHT = 452, LEVEL_BASE = 135 };
enum { SIGN_X = 376, SIGN_Y = 25 };                    // version 10: NEEDS BASE 56 (versions 4 to 9: NEEDS 8 TRACKS
                                                       // 16, then 17, from column 352) in the base's letters at size 1,
                                                       // 13 characters, 77 x 7 pixels: columns 376 to 452, rows 25 to
                                                       // 31, the level view's top right, its right edge where it was,
                                                       // above the guide dots of row 34 (the level line runs from row
                                                       // 36 down) and right of the head's line
static const char NEEDS_TEXT[] = "NEEDS BASE 56";
// Version 15: in the same row, its right edge at column 452 as NEEDS_TEXT's: 15 characters, 89 x 7 pixels from column
// 364, shown while the number is above 100 and the join taken is an elder one, which cannot raise a track
// (LEVELS_JOIN_EIGHT, LEVELS_JOIN_BASE).
static const char CAPPED_TEXT[] = "HEARD UP TO 100";
enum { CAPPED_X = 364 };
// Version 5: the black boxes behind the number (two digits at 48 and 96, 42 x 52 each: columns 48 to 137, rows 70 to
// 121), its fade's text (the base's letters at size 2, 8 at most: columns 48 to 141, rows 132 to 145) and FULL
// (columns 146 to 191, rows 108 to 121), each 4 pixels wider all round; the fade's box ends with the view, at row 147.
// Version 6: the number's box from the view's left edge (column 40), where the line left a stub of 4 columns.
// Version 15: from 100 the number has three digits ("100" 98 wide, "200" 138), measured before its box is painted
// (levels_paint_number with no canvas). The number's box reaches BOX_MARGIN past its ink, never less far than up to
// 14 (column 145, which the fade's text needs); FULL stands FULL_GAP right of the ink, never left of column 146, its
// box BOX_MARGIN wider all round but never past the head's line at HEAD_X: for "200", FULL at columns 194 to 239 and
// its box 190 to 239 (no margin on its right), right of the number's box (40 to 189). A number of 90 columns or less
// ("08", "99", "111") is placed as 90: every number under 100 as up to 14, to the pixel.
enum { NUMBER_X = 48, NUMBER_Y = 70, NUMBER_LEAST = 90, BOX_MARGIN = 4, FULL_GAP = 8 };
enum { NUMBER_BOX_X = VIEW_LEFT, NUMBER_BOX_Y = 66, NUMBER_BOX_W = 146 - VIEW_LEFT, NUMBER_BOX_BOTTOM = 126,
       FADE_BOX_BOTTOM = 148 };
enum { FULL_Y = 108, FULL_BOX_Y = 104, FULL_BOX_W = 54, FULL_BOX_H = 22 };
// Version 12: the view's black box from row 19 (21 but its top's two strips) down to VIEW_BOTTOM (the first row not
// painted), or to the row above the ruler said on base 61 when that lies lower (view_bottom); the head's line from row
// HEAD_TOP. VIEW_BYTES_RULER: a record that holds the ruler (base 61's 64 bytes).
enum { VIEW_TOP = 21, VIEW_BOTTOM = 148, HEAD_TOP = 24, VIEW_BYTES_RULER = 64 };
enum { CLEAR_MS = 3000 };                              // version 12: the clear stays armed this long
enum { HOLD_MS = 500 };                                // version 14: a hold this long shows the level view
static const char CLEAR_TEXT[] = "CLEAR?";             // in the fade's text's place, its letters and colour
static const u32 FRAMES_MOST = LEVELS_TICKS * LEVELS_TICK;   // a place at or past this is held to 0

static const char LOG_FILE[] = "op1f/levels_page.cpp";

#define WHITE OP1F_COLOUR(0xff, 0xff, 0xff)
#define BLACK OP1F_COLOUR(0x00, 0x00, 0x00)
#define GUIDE OP1F_COLOUR(0x40, 0x40, 0x40)
#define HEAD_GREY OP1F_COLOUR(0x6e, 0x6e, 0x6e)
static const u32 TRACK_COLOUR[4] = {
    OP1F_COLOUR(0x3c, 0x60, 0x87),                     // blue
    OP1F_COLOUR(0x8a, 0x65, 0x3c),                     // ochre
    OP1F_COLOUR(0xa2, 0xa4, 0xa6),                     // grey
    OP1F_COLOUR(0xe5, 0x28, 0x17),                     // red
};
static const char* const FADE_TEXT[LEVELS_STEPS] = { "CUT", "1/4 BEAT", "1/2 BEAT", "1 BEAT", "2 BEATS", "1 BAR", "2 BARS", "4 BARS", "8 BARS", "16 BARS" };

// The pack's own card, written by tools/pack_build.py from its recipe, which names it after the pack (version 9: tape
// automation).
extern "C" const Op1fCard op1f_card_levels OP1F_NAMED("op1f_card_tape_automation");

// Version 7: base 55's tape view (its header's Op1fTapeView, op1f_tape_view and op1f_tape_view_1), declared here by
// the names it links by, the pinned header not having it yet; taken weak, so that the pack runs on base 54 and older.
struct LevelsTapeTrack { short top, rows; };           // a track's band: its first row, how many rows; 0: not shown
struct LevelsTapeView {
    u32 bytes, rows_said, time_said;                   // 60, 64 on base 61; a part's word 0: the stock screen's, else said
    i32 head, left, right;                             // time: the tape's place's column; the tracks' area
    u32 frames256;                                     // time: tape frames a column x 256
    LevelsTapeTrack track[8];                          // rows: tracks 1 to 8
    LevelsTapeTrack ruler;                             // version 12: base 61's time ruler's band, read only when bytes
                                                       // is 64 or more (stock: row 170, 11 rows)
};
static_assert(sizeof(LevelsTapeTrack) == 4 && OP1F_PLACE_IN(LevelsTapeTrack, rows) == 2 && sizeof(LevelsTapeView) == 64 &&
              OP1F_PLACE_IN(LevelsTapeView, rows_said) == 4 && OP1F_PLACE_IN(LevelsTapeView, time_said) == 8 &&
              OP1F_PLACE_IN(LevelsTapeView, head) == 12 && OP1F_PLACE_IN(LevelsTapeView, left) == 16 &&
              OP1F_PLACE_IN(LevelsTapeView, right) == 20 && OP1F_PLACE_IN(LevelsTapeView, frames256) == 24 &&
              OP1F_PLACE_IN(LevelsTapeView, track) == 28 && OP1F_PLACE_IN(LevelsTapeView, ruler) == 60,
              "base 55's tape view is 60 bytes, base 61's ruler behind them");
extern "C" const char levels_view_mark OP1F_NAMED("op1f_tape_view_1") __attribute__((weak));
extern "C" const LevelsTapeView* levels_view_get(void) OP1F_NAMED("op1f_tape_view") __attribute__((weak));
// The record that holds in this frame, or 0 on a base without it.
#define TAPE_VIEW_NOW (&levels_view_mark != 0 ? levels_view_get() : (const LevelsTapeView*)0)
// Version 11: base 61's second mark of the tape view (op1f_tape_view_2), taken weak: there the record's stock time
// follows the tape screen (read_view takes it said or not).
extern "C" const char levels_view_mark_2 OP1F_NAMED("op1f_tape_view_2") __attribute__((weak));
#define TAPE_VIEW_FOLLOWS (&levels_view_mark_2 != 0)

// Version 11: base 61's late paint call (its header's op1f_late_1, op1f_late_join and Op1fLateFn), declared here by the
// names it links by, taken weak, so that the pack runs on base 60 and older (there it paints from levels_frame).
typedef void (*LevelsLateFn)(const Op1fFrame* now);
extern "C" const char levels_late_mark OP1F_NAMED("op1f_late_1") __attribute__((weak));
extern "C" int levels_late_join(const Op1fCard* card, LevelsLateFn fn) OP1F_NAMED("op1f_late_join") __attribute__((weak));
// The join's answer: 1 joined, 0 refused, -1 on a base without the call (nothing asked).
#define LATE_JOIN(card, fn) (&levels_late_mark != 0 ? levels_late_join(card, fn) : -1)

// Written by the input function only; the frame function reads them. The turns and clicks are running totals: the
// frame function keeps how much of each it has used, so the two threads never write the same word.
static volatile u32 held;                              // 1 while the TAPE key is down in tape mode
static volatile i32 grey_total, red_total;             // the turns of the grey and red knobs while held, 1024 a detent
static volatile u32 clicks_total;                      // clicks of the red knob while held
static volatile u32 clears_total;                      // version 12: shift + presses of the red knob while held
static volatile u32 turns_total;                       // version 12: turns of any knob while held (the clear's end)
static volatile i32 blue_total, blue_used;             // version 12: the blue knob's turns while held, 1024 a detent,
                                                       // and of them the whole detents used, both the input's alone
static volatile u32 jumps_total;                       // version 12: the firmware's moves the input made (the jumps)
static volatile u32 acts_total;                        // version 14: turns of the blue, grey and red knobs while held
                                                       // (the level view shown at once; the second knob's not counted)

// The frame function's own.
static struct {
    u32 started, said_blocks, was_held, full_said;
    u32 joined;                                        // version 4: the join's answer at the first frame (version 10:
                                                       // which join, LEVELS_JOIN_*)
    i32 grey_used, red_used;
    u32 clicks_used;
    u32 have_mark, mark_track, mark_at;                // the hold's mark, by its track and place
    u32 last_head;                                     // the head at the last frame
    u32 riding, ride_track, seen;                      // version 3: a ride on, its track, the head it has taken to
    u32 ride_travel;                                   // the head's move in the ride's last playing frame
    u32 ride_written, ride_dropped, ride_full_said;    // the ride's marks put, marks taken away, its FULL line said
    u32 late;                                          // version 11: 1 when joined to the base's late call (base 61)
    u32 paint_head, paint_track, paint_held, paint_here;   // version 11: what step 6 paints by, kept for levels_late
    u32 clears_used, turns_used;                       // version 12: the clear's presses and the turns used
    u32 clear_armed, clear_track, clear_ms;            // version 12: the clear armed, on that track, at that ms
    u32 jumps_used;                                    // version 12: of jumps_total, the jumps seen (after_jump)
    u32 jump_settle;                                   // version 12: frames left in which the knobs wait after a jump
    u32 paint_frame, paint_screen;                     // version 13: the frame's number (Op1fFrame's frame), and 1
                                                       // when it is the tape screen with no page over it (the exports)
    u32 draw_said[2], draw_frame[2], draw_after[2];    // version 13: op1f_tape_auto_draw's bits 1 and 2 (index 0, 1):
                                                       // said at all, the frame of the latest saying, and 1 when it
                                                       // came after picture had run for that very frame
    u32 pictured, picture_frame;                       // version 13: picture has run, and for which frame
    u32 hold_on, hold_ms, hold_shown;                  // version 14: a hold timed, the ms of its first frame, and 1
                                                       // once its level view is shown (HOLD_MS passed or a knob used)
    u32 acts_used;                                     // version 14: of acts_total, the turns seen
} state;

// Version 7: the tape view as read at this frame (read_view): each part the base's record when a pack said it, else
// the stock tape screen's.
static struct {
    u32 rows, time;                                    // 1: that part said
    u32 bands;                                         // version 10: 1 when top and high hold the record's bands, said
                                                       // or its stock answer (base 55 on)
    i32 head, left, right;                             // time: stock 240, 0, 480
    u32 frames256, near;                               // time; near: frames of 4 columns, a tick at least (stock NEAR)
    i32 top[8], high[8];                               // rows: each track's band
    i32 bottom;                                        // version 12: the first row under the level view's box
} view;

// A key or a knob. Calls nothing but the firmware's move, for the blue knob (version 12); writes only its own words,
// and only reads the rest: the live table, levels_live, state.joined (set once at the first frame), the firmware's
// words.
// Version 12, the jump (the blue knob turned with the TAPE key held): why here, and not in levels_frame. The move is
// made here, on the key thread (the base's header: every turn comes on the firmware's key thread, OP1F_KEY_THREAD), as
// the firmware's own moves are; made from levels_frame it could lose a play press made at that moment. So the move is
// made here, at once, and levels_frame only hears of it (jumps_total, after_jump). The live table read here is whole:
// the display thread writes only the other one, then levels_live, one word.
// The head: the tape's place >> 6, as levels_frame holds it. Whole detents from blue_total, the rest kept for the
// next turn (as take_detents). Clockwise (more than 0): the n-th mark of the selected track after the head (at >
// head), or the last of them when there are fewer; the other way: the n-th before it, at < head standing, at +
// PREV_GRACE <= head playing. None that way, a scrub, a track not here (tracks 5 to 8 without 8 tracks, or before the
// first frame): no move. The turn is taken while the key is held either way, and counted in turns_total.
// Version 14: a turn of the blue, grey or red knob is counted in acts_total too (the level view shown at once); a turn
// of the second knob, passed on, is not.
extern "C" int levels_input(const Op1fInput* e) OP1F_NAMED("levels_input");
extern "C" int levels_input(const Op1fInput* e) {
    if (e->bytes < (u32)INPUT_LEVEL_2) return 0;
    if (e->mode != (u32)MODE_TAPE) { held = 0; return 0; }
    u32 down = (e->what == (u32)OP1F_DOWN || e->what == (u32)OP1F_DOWN_SHIFT) ? 1u : 0u;
    if (e->what != (u32)OP1F_TURN && e->key == (u32)KEY_TAPE) {
        if (down) { held = 1; return OP1F_SEEN; }
        if (e->what == (u32)OP1F_UP) held = 0;
        return 0;
    }
    if (!held) return 0;
    if (e->what == (u32)OP1F_TURN) {
        turns_total = turns_total + 1u;                // version 12: any knob's turn, counted only (the clear's end)
        if (e->key == (u32)KNOB_GREY) { grey_total = grey_total + e->turn; acts_total = acts_total + 1u; return 1; }
        if (e->key == (u32)KNOB_RED) { red_total = red_total + e->turn; acts_total = acts_total + 1u; return 1; }
        if (e->key != (u32)KNOB_BLUE) return 0;
        acts_total = acts_total + 1u;                  // version 14: a knob that acts (above)
        // Version 12, the jump (above).
        blue_total = blue_total + e->turn;
        i32 d = blue_total - blue_used;
        i32 n = d >= 0 ? (d >> DETENT_SHIFT) : -((-d) >> DETENT_SHIFT);
        blue_used = blue_used + (n << DETENT_SHIFT);
        u32 moving = TRANSPORT, track = TRACK_WORD & 7u, joined = state.joined;
        u32 here = track < 4u || joined == (u32)LEVELS_JOIN_EIGHT || joined == (u32)LEVELS_JOIN_EIGHT_FULL
                   || joined == (u32)LEVELS_JOIN_EIGHT4 || joined == (u32)LEVELS_JOIN_EIGHT4_FULL ? 1u : 0u;
        if (n == 0 || moving == (u32)TRANSPORT_SCRUB || !here) return 1;
        i32 place = PLACE64;
        u32 head = place < 0 ? 0u : (u32)place >> 6;
        if (head >= FRAMES_MOST) head = 0;
        const LevelsTable* live = &levels_tables[levels_live & 1u];
        u32 count = live->count < (u32)LEVELS_MARKS ? live->count : (u32)LEVELS_MARKS;
        u32 want = (u32)(n < 0 ? -n : n), found = 0, to = 0;
        if (n > 0) {
            for (u32 i = 0; i < count && found < want; ++i) {           // sorted by track, then by place
                const LevelsMark* m = &live->marks[i];
                if (m->track == track && m->at > head) { to = m->at; ++found; }
            }
        } else {
            u32 grace = moving == (u32)TRANSPORT_PLAY ? (u32)PREV_GRACE : 0u;
            for (u32 i = count; i > 0 && found < want; --i) {
                const LevelsMark* m = &live->marks[i - 1u];
                if (m->track == track && (grace != 0 ? m->at + grace <= head : m->at < head)) { to = m->at; ++found; }
            }
        }
        if (found == 0) return 1;
        if (to > (u32)MOVE_MOST) to = (u32)MOVE_MOST;
        STOCK_SET_POSITION(to);
        jumps_total = jumps_total + 1u;
        return 1;
    }
    if (down && e->key == (u32)KEY_RED_CLICK) {
        if (e->what == (u32)OP1F_DOWN_SHIFT) clears_total = clears_total + 1u;    // version 12: the clear's press
        else clicks_total = clicks_total + 1u;
        return 1;
    }
    return 0;
}

// n / d by shifting and subtracting (as the duck does); d == 0 gives 0.
static u32 udiv(u32 n, u32 d) {
    if (d == 0) return 0;
    u32 q = 0, r = 0;
    for (int i = 31; i >= 0; --i) {
        r = (r << 1) | ((n >> i) & 1u);
        if (r >= d) { r -= d; q |= 1u << i; }
    }
    return q;
}

// Frames a beat from the tape's tempo, in whole numbers as the duck: the tempo x 10 rounded, held to 20.0 - 999.0,
// then 44100 x 60 x 10 divided by it. The float's bits: sign, 8 bits of exponent, 23 of fraction.
static u32 beat_frames() {
    u32 bits = TEMPO_BITS;
    u32 power = (bits >> 23) & 0xffu;
    u32 bpm10;
    if ((bits >> 31) != 0 || power < 127u) {
        bpm10 = 200;                                   // under one beat a minute, or below zero: the lowest
    } else if (power >= 150u) {
        bpm10 = 9990;                                  // far above any tempo
    } else {
        u32 tenfold = ((bits & 0x7fffffu) | 0x800000u) * 10u;         // under 2^28
        u32 shift = 150u - power;                                      // 1 to 23
        bpm10 = ((tenfold >> (shift - 1u)) + 1u) >> 1;                 // rounded to the nearest
    }
    if (bpm10 < 200u) bpm10 = 200u;
    if (bpm10 > 9990u) bpm10 = 9990u;
    return udiv(26460000u, bpm10);
}

// The row a track's lane is centred on in the tape screen. Version 8: every track its own, seven rows apart from row
// 168, all eight shown whichever track is selected, as 8 tracks draws them (before it, tracks 5-8 were put on tracks
// 1-4's lanes and shown only while one of them was selected).
static int lane_row(u32 track) {
    return 168 + 7 * (int)(track & 7u);
}

// Version 7: the tape view read, once a frame, before anything is placed. A part not said (or no view: base 54 and
// older) keeps the stock tape screen's numbers; a time scale said is held to FRAMES256_LEAST - FRAMES256_MOST, its
// area to the screen and its head to FAR_COLUMNS off it, so that no sum below passes 32 bits.
// Version 10: the bands are read whether said or not (not said, the record's stock answer: tracks 1 to 4 on the stock
// tape screen's four bands, tracks 5 to 8 rows 0), for lane_band without 8 tracks.
// Version 11, a mend: on base 61 on (TAPE_VIEW_FOLLOWS) the record's stock time is the tape screen's own, read from it
// each frame (its zoom, where the tape's place is drawn), so its time is taken when said or not; on base 55 to 60 only
// when said (their stock time was a constant 40 columns a second at column 240).
// Version 12: on base 61 (TAPE_VIEW_FOLLOWS, a record of 64 bytes or more) the time ruler's band, said or stock, sets
// the level view's bottom: the row above the ruler when that lies under row 148, else row 148 as before (view.bottom,
// the first row not painted); a ruler of rows 0, or none (base 60 and older), leaves 148.
// Version 12, the zoom on every base: when the time is not taken from the record (no record, a record under 60
// bytes, or base 55 to 60 with the time not said), it is the tape screen's own, worked out here from its three words
// as base 61 works it out (screen_time), held as a time said is (take_time), the tracks' area the whole screen; a word
// out of range: the stock numbers, as before. A time said by a pack still wins, and base 61's record (its stock time
// is the same sum, done by the base) is taken as in version 11.

// Version 12: the tape screen's own time, copied from base 61 (open-field's module/build_r48_tape_view.cpp,
// screen_time and the helpers below, at 5db0b99; only the record it wrote turned into two answers, and its names for
// numbers this page already has: FAR_COLUMNS its HEAD_FAR, HEAD_X its HEAD_STOCK). From the time at the screen's
// centre column (seconds, a float), the scale drawn (pixels a second, a float) and the tape's place (1/64 frames): a
// time t is drawn at x = 239.5 + (t - centre) x scale. The head = the column nearest 239.5 + (place - centre) x scale,
// a half going up and so does up to 1/32 of a column under it (a view settled on the place reads 240 however the
// centre's float rounds); frames256 = 44,100 x 256 / scale, to the nearest. A word not a number in range (NaN,
// infinite, negative, a scale outside 1 to 1000 px/s, a centre outside 0 to 400 s), a head further than 4096 columns
// from column 0, or a frames256 outside 256 to 2^23 - 1: answers 0, else 1 with *head and *frames256.
static const u32 FRAMES256_SECOND = 11289600u;      // 44,100 frames a second x 256
static const u32 PLACE_SECOND = 2822400u;           // the place word's units a second: 44,100 x 64
static const u32 PLACE_BIAS = PLACE_SECOND >> 5;    // the head's rounding goes up from 1/32 of a column under a half
static const u32 SCREEN_FRAMES256_LEAST = 256u;     // base 61's least: a frame a column
// The floats' bits at the edges taken (IEEE-754 single; a positive float's bits order as its value does).
static const u32 FLOAT_1 = 0x3f800000u, FLOAT_400 = 0x43c80000u, FLOAT_1000 = 0x447a0000u, FLOAT_MINUS_0 = 0x80000000u;

// A number in two words, for the products past 32 bits.
struct Wide { u32 hi, lo; };

// a x b, by 16-bit halves: every partial product and sum inside 32 bits.
static Wide wide_mul(u32 a, u32 b) {
    u32 al = a & 0xffffu, ah = a >> 16, bl = b & 0xffffu, bh = b >> 16;
    u32 ll = al * bl, lh = al * bh, hl = ah * bl, hh = ah * bh;
    u32 mid = (ll >> 16) + (lh & 0xffffu) + (hl & 0xffffu);       // under 3 x 2^16
    Wide w;
    w.lo = (mid << 16) | (ll & 0xffffu);
    w.hi = hh + (lh >> 16) + (hl >> 16) + (mid >> 16);
    return w;
}

// w + b, and w - b for w >= b: the carry and the borrow by hand.
static Wide wide_add(Wide w, u32 b) {
    u32 lo = w.lo + b;
    w.hi += lo < b ? 1u : 0u;
    w.lo = lo;
    return w;
}
static Wide wide_sub(Wide w, u32 b) {
    w.hi -= w.lo < b ? 1u : 0u;
    w.lo -= b;
    return w;
}

// w >> n, rounded down.
static Wide wide_shr(Wide w, u32 n) {
    if (n >= 64u) { w.hi = 0; w.lo = 0; }
    else if (n >= 32u) { w.lo = w.hi >> (n - 32u); w.hi = 0; }
    else if (n > 0u) { w.lo = (w.lo >> n) | (w.hi << (32u - n)); w.hi >>= n; }
    return w;
}

enum { ROUND_DOWN, ROUND_UP, ROUND_NEAREST };

// w / d, d 1 to 2^31 - 1, rounded down, up, or to the nearest (a half up): the high word is the remainder to start
// from, the low word's bits are streamed through it one at a time. 0xffffffff when the quotient does not fit in 32
// bits.
static u32 wide_div(Wide w, u32 d, u32 round) {
    if (d == 0 || w.hi >= d) return 0xffffffffu;
    u32 r = w.hi, q = 0;
    for (int i = 31; i >= 0; --i) {
        r = (r << 1) | ((w.lo >> i) & 1u);                         // under 2d, so under 2^32
        q <<= 1;
        if (r >= d) { r -= d; q |= 1u; }
    }
    u32 up = round == ROUND_UP ? r != 0 : round == ROUND_NEAREST ? r >= d - r : 0;    // r >= d - r: 2r >= d
    if (up && q != 0xffffffffu) ++q;
    return q;
}

static u32 screen_time(i32* head, u32* frames256) {
    u32 centre = TAPE_CENTRE, scale = TAPE_SCALE, place = (u32)PLACE64;
    if (centre == FLOAT_MINUS_0) centre = 0;
    if (centre > FLOAT_400) return 0;                  // negative (the sign bit), NaN, infinite or past 400 s
    if (scale < FLOAT_1 || scale > FLOAT_1000) return 0;
    // The centre in the place's units, rounded down: its mantissa (24 bits) x 2,822,400 / 2^(150 - exponent); a
    // subnormal centre is 0. Under 400 x 2,822,400, so one word.
    u32 at = 0, ec = centre >> 23;
    if (ec != 0) at = wide_shr(wide_mul((centre & 0x7fffffu) | 0x800000u, PLACE_SECOND), 150u - ec).lo;
    // The scale: its mantissa ms (24 bits) / 2^k pixels a second, k = 150 - exponent, 14 to 23 for 1 to 1000.
    u32 k = 150u - (scale >> 23), ms = (scale & 0x7fffffu) | 0x800000u;
    // The head: 240 + floor(x + 1/32), x = (place - centre) x scale columns. With a = |x| x 2,822,400 (the place's
    // distance from the centre x scale, the product's 56 bits shifted by k: under 2^42) and BIAS = 2,822,400 / 32: a
    // place at or after the centre, 240 + (a + BIAS) / 2,822,400 rounded down; before it, 240 when a <= BIAS, else
    // 240 - (a - BIAS) / 2,822,400 rounded up.
    u32 ahead = place >= at, d = ahead ? place - at : at - place;
    Wide a = wide_shr(wide_mul(d, ms), k);
    u32 c = 0;
    if (ahead) c = wide_div(wide_add(a, PLACE_BIAS), PLACE_SECOND, ROUND_DOWN);
    else if (a.hi != 0 || a.lo > PLACE_BIAS) c = wide_div(wide_sub(a, PLACE_BIAS), PLACE_SECOND, ROUND_UP);
    if (ahead ? c > (u32)(FAR_COLUMNS - HEAD_X) : c > (u32)(FAR_COLUMNS + HEAD_X)) return 0;
    // frames256: 11,289,600 x 2^k / ms, to the nearest (the dividend's high word under 2^15, the divisor 2^23 or more).
    u32 f = wide_div(wide_mul(FRAMES256_SECOND, 1u << k), ms, ROUND_NEAREST);
    if (f < SCREEN_FRAMES256_LEAST || f > (u32)FRAMES256_MOST) return 0;
    *head = ahead ? HEAD_X + (i32)c : HEAD_X - (i32)c;
    *frames256 = f;
    return 1;
}

// A time taken (said, base 61's record, or version 12's screen_time): its scale held to FRAMES256_LEAST -
// FRAMES256_MOST, its area to the screen and its head to FAR_COLUMNS off it, so that no sum below passes 32 bits.
static void take_time(u32 f, i32 head, i32 left, i32 right) {
    if (f < (u32)FRAMES256_LEAST) f = (u32)FRAMES256_LEAST;
    if (f > (u32)FRAMES256_MOST) f = (u32)FRAMES256_MOST;
    view.time = 1;
    view.frames256 = f;
    view.near = f >> 6;                                // 4 columns: 4 x frames256 / 256
    if (view.near < LEVELS_TICK) view.near = LEVELS_TICK;
    view.head = head < -FAR_COLUMNS ? -FAR_COLUMNS : head > FAR_COLUMNS ? FAR_COLUMNS : head;
    view.left = left < 0 ? 0 : left;
    view.right = right > SCREEN_W ? SCREEN_W : right;
}

static void read_view() {
    const LevelsTapeView* v = TAPE_VIEW_NOW;
    view.rows = 0;
    view.time = 0;
    view.bands = 0;
    view.head = HEAD_X;
    view.left = 0;
    view.right = SCREEN_W;
    view.frames256 = STOCK_FRAMES256;
    view.near = NEAR;
    view.bottom = VIEW_BOTTOM;
    u32 taken = 0;
    if (v != 0 && v->bytes >= (u32)VIEW_BYTES) {
        if (v->bytes >= (u32)VIEW_BYTES_RULER && TAPE_VIEW_FOLLOWS && v->ruler.rows > 0 && v->ruler.top - 1 > VIEW_BOTTOM)
            view.bottom = v->ruler.top - 1;
        view.bands = 1;
        for (u32 t = 0; t < 8u; ++t) {
            view.top[t] = v->track[t].top;
            view.high[t] = v->track[t].rows;
        }
        if (v->rows_said != 0) view.rows = 1;
        if ((v->time_said != 0 || TAPE_VIEW_FOLLOWS) && v->frames256 != 0 && v->right > v->left) {
            take_time(v->frames256, v->head, v->left, v->right);
            taken = 1;
        }
    }
    i32 head = HEAD_X;
    u32 f = STOCK_FRAMES256;
    if (!taken && screen_time(&head, &f)) take_time(f, head, 0, SCREEN_W);     // version 12: the screen's own time
}

// Version 10: 8 tracks is on the unit when its join's name is offered (the join answered joined or full): only then do
// tracks 5 to 8 exist. Version 15: either of its two joins (LEVELS_JOIN_IS_EIGHT).
static u32 eight_tracks() {
    return LEVELS_JOIN_IS_EIGHT(state.joined) ? 1u : 0u;
}

// Version 7: the rows of a track's marks on the tape screen: answers how many and sets *top to the first, 0 when the
// track is not shown. Rows not said: the stock lane, 9 rows on lane_row's centre (version 8: all eight tracks, whichever
// is selected). Said: a band under TALL_BAND rows with 2 rows above and below it (the stock look on a band of 5), a
// taller one its own rows; rows 0, not shown. Version 10, without 8 tracks: tracks 5 to 8 not shown, said or not;
// tracks 1 to 4, rows not said, on the record's stock bands by the rule for said ones (base 55 on: top rows 166, 173,
// 180, 187, 5 rows each, which it makes lane_row's 9 rows from lane_row - 4), else (base 54 and older) on lane_row's.
// Version 11, a mend: a band under TALL_BAND rows grows by up to GROW_MOST rows above and up to GROW_MOST below, but
// only into free rows: never onto another shown track's band (on_other_band), nor past the picture's rows 0 to 223.
// Bands with GROW_MOST free rows or more between them (8 tracks' and base 55's: 5 rows, 2 free) give the rows of
// version 10; base 61's stock bands (7 rows, 1 free) give track 1 rows 185 to 194, tracks 2 and 3 a row each side,
// track 4 a row above and two below. A band of TALL_BAND rows or more: its own rows, as before.
static u32 on_other_band(int row, u32 track, u32 eight) {
    for (u32 t = 0; t < 8u; ++t) {
        if (t == (track & 7u) || (!eight && t >= 4u) || view.high[t] <= 0) continue;   // not shown: no band
        if (row >= view.top[t] && row < view.top[t] + view.high[t]) return 1;
    }
    return 0;
}
static int lane_band(u32 track, int* top) {
    u32 eight = eight_tracks();
    if (!eight && (track & 7u) >= 4u) return 0;
    if (!view.rows && (eight || !view.bands)) {
        *top = lane_row(track) - 4;
        return 9;
    }
    int first = view.top[track & 7u], rows = view.high[track & 7u];
    if (rows <= 0) return 0;
    if (rows < TALL_BAND) {
        int up = 0, down = 0;
        while (up < GROW_MOST && first - up - 1 >= 0 && !on_other_band(first - up - 1, track, eight)) ++up;
        while (down < GROW_MOST && first + rows + down < SCREEN_H && !on_other_band(first + rows + down, track, eight))
            ++down;
        *top = first - up;
        return rows + up + down;
    }
    *top = first;
    return rows;
}

// The screen's column of a frame. Stock: 40 columns a second, the head at column 240 (2 / 2205 of a column a frame).
// Version 7, a time scale said: the view's head + (frame - head) x 256 / frames256, rounded, by udiv twice (the whole
// frames256 in the distance first, then the rest x 256, which stays under 2^31 with frames256 under 2^23); a column
// further than FAR_COLUMNS from the head is held there.
static int column_of(u32 frame, u32 head) {
    u32 d = frame >= head ? frame - head : head - frame;
    if (d >= FRAMES_MOST) d = FRAMES_MOST - 1u;
    int c;
    if (!view.time) {
        c = (int)((((d >> 4) * 951u) + 32768u) >> 16);
        return frame >= head ? HEAD_X + c : HEAD_X - c;
    }
    u32 f = view.frames256, whole = udiv(d, f);
    if (whole >= (u32)(FAR_COLUMNS >> 8)) c = FAR_COLUMNS;
    else c = (int)((whole << 8) + udiv(((d - whole * f) << 8) + (f >> 1), f));
    return frame >= head ? view.head + c : view.head - c;
}

// The frame at a column of the screen, 0 for one before the tape's start. Version 7, a time scale said: head + (column
// - the view's head) x frames256 / 256, its high bytes and its low byte apart (no product past 2^28).
static u32 frame_of(int column, u32 head) {
    if (!view.time) {
        i32 f = (i32)head + (((column - HEAD_X) * 2205) >> 1);
        return f < 0 ? 0u : (u32)f;
    }
    i32 n = column - view.head;
    u32 a = (u32)(n < 0 ? -n : n);
    if (a > (u32)FAR_COLUMNS) a = (u32)FAR_COLUMNS;
    u32 off = a * (view.frames256 >> 8) + ((a * (view.frames256 & 255u)) >> 8);
    if (n >= 0) return head + off;
    return off > head ? 0u : head - off;
}

// A level x 256 as the row of the level view: LEVELS_MOST (200) at row 36, 0 at row 135, LEVELS_RECORDED (100) at row
// 85. Version 15: 99 rows for 51,200 (up to 14 a row a level, 99 at row 36), so about two levels a row: the level x 256
// times 99 / 51,200, rounded, as a product and a shift (ROW_SCALE = 99 x 2^25 / 51,200 = 64,880.6, taken up so that
// 51,200 gives 99 exactly; under 2^32 for every level held to LEVELS_MOST x 256).
enum { ROW_SCALE = 64881, ROW_SHIFT = 25 };
static int level_row(u32 level8) {
    if (level8 > (u32)LEVELS_MOST << 8) level8 = (u32)LEVELS_MOST << 8;
    return LEVEL_BASE - (int)((level8 * (u32)ROW_SCALE + (1u << (ROW_SHIFT - 1))) >> ROW_SHIFT);
}

// Whole detents not yet used of a running total of turns, the remainder left for later.
static i32 take_detents(i32 total, i32* used) {
    i32 d = total - *used;
    i32 n = d >= 0 ? (d >> DETENT_SHIFT) : -((-d) >> DETENT_SHIFT);
    *used = *used + (n << DETENT_SHIFT);
    return n;
}

// One table copied into the other, word by word (through a volatile pointer, so no runtime copy is called).
static void copy_table(LevelsTable* to, const LevelsTable* from) {
    const u32* s = (const u32*)from;
    volatile u32* d = (volatile u32*)to;
    for (u32 i = 0; i < (u32)(sizeof(LevelsTable) >> 2); ++i) d[i] = s[i];
}

// The table the audio thread does not read, made a copy of the live one.
static LevelsTable* other_table() {
    LevelsTable* other = &levels_tables[(levels_live & 1u) ^ 1u];
    copy_table(other, &levels_tables[levels_live & 1u]);
    return other;
}

// The other table made the live one.
static void make_live(const LevelsTable* table) {
    levels_live = table == &levels_tables[1] ? 1u : 0u;
}

// The mark in hand let go (another track picked, a ride started or ended, a new ride mark in its place): dropped when
// it changes nothing, as end_hold drops one, with no line of its own (a ride counts it in its end line). Works on
// `table`, the copy being changed, or 0 for none yet; answers the copy changed, or `table` as it was.
static LevelsTable* let_go(LevelsTable* table) {
    if (state.have_mark) {
        const LevelsTable* cur = table != 0 ? table : &levels_tables[levels_live & 1u];
        int index = levels_find(cur, (int)state.mark_track, state.mark_at, 0);
        if (index >= 0 && levels_idle(cur, index)) {
            if (table == 0) table = other_table();
            levels_drop(table, index);
            state.ride_dropped = state.ride_dropped + 1u;
        }
    }
    state.have_mark = 0;
    return table;
}

// The knobs' work of this frame on the hold's mark. Answers 1 when it wrote a line.
static u32 shape_mark(u32 track, u32 head, i32 red, i32 grey, u32 clicks) {
    LevelsTable* table = 0;
    if (state.have_mark && state.mark_track != track) table = let_go(0);   // another track was picked in this hold
    const LevelsTable* cur = table != 0 ? table : &levels_tables[levels_live & 1u];
    u32 changed = table != 0 ? 1u : 0u, said = 0;
    int index = -1;
    if (state.have_mark) {
        index = levels_find(cur, (int)state.mark_track, state.mark_at, 0);
        if (index < 0) state.have_mark = 0;
    }
    if (!state.have_mark) {
        index = levels_find(cur, (int)track, head, view.near);
        if (index >= 0) {
            state.have_mark = 1;
            state.mark_track = cur->marks[index].track;
            state.mark_at = cur->marks[index].at;
        } else if (red != 0) {
            u32 now8 = levels_level8(cur, (int)track, head);
            if (table == 0) table = other_table();
            index = levels_put(table, (int)track, head, (int)((now8 + 128u) >> 8), 0);
            if (index >= 0) {
                state.have_mark = 1;
                state.mark_track = track;
                state.mark_at = table->marks[index].at;
            } else if (!state.full_said) {
                state.full_said = 1;
                op1f_log(3, LOG_FILE, 3, "levels: no room for a mark on track %u, %u marks", track + 1u, table->count);
                said = 1;
            }
        }
    }
    if (state.have_mark) {
        if (table == 0) table = other_table();
        changed = 1;
        said = 1;
        if (clicks) {
            levels_drop(table, index);
            state.have_mark = 0;
            op1f_log(3, LOG_FILE, 4, "levels: track %u at %u dropped, %u marks", state.mark_track + 1u, state.mark_at,
                     table->count);
        } else {
            const LevelsMark* m = &table->marks[index];
            i32 level = (i32)m->level + ((red >= 2 || red <= -2) ? red * 4 : red);
            i32 step = (i32)m->step + grey;
            if (level < 0) level = 0;
            if (level > LEVELS_MOST) level = LEVELS_MOST;
            if (step < 0) step = 0;
            if (step > LEVELS_STEPS - 1) step = LEVELS_STEPS - 1;
            levels_set(table, index, level, step);
            op1f_log(3, LOG_FILE, 5, "levels: track %u at %u: level %u step %u, %u marks", state.mark_track + 1u,
                     state.mark_at, (u32)level, (u32)step, table->count);
        }
    }
    if (changed) {
        make_live(table);
        levels_keep_note();
    }
    return said;
}

// Version 3, the ride. The tape playing and the TAPE key held, the first red turn of the hold starts it on
// the selected track; from then until the key comes up (or another track is picked, or the head stands still for a
// frame), every frame in which the tape plays is the ride's:
//   * the marks of its track the head passed since the last frame, or is about to pass, are taken away, but the
//     ride's mark in hand, so a ride writes over older moves (and frees room in the table);
//   * a mark in hand let go (the ride starts or ends, a new ride mark takes its place) is dropped when it changes
//     nothing (let_go);
//   * a turn changes the level of the mark in hand while the head is within its gap, so the sound follows the knob at
//     once; past the gap it puts a new mark at the head (its tick, never after the head), faded over its gap, so the
//     line glides; a turn that leaves the level where it was (held at 0 or LEVELS_MOST) puts nothing;
//   * the gap grows as the table fills (ride_step); at RIDE_MOST marks no new mark is put (FULL on the screen, one
//     line), the mark in hand may still change.
// The grey knob and the red clicks are let go in a ride frame (levels_frame takes them and hands them to nothing): a
// ride's fades are its gaps, and nothing in it is clicked away. Lines: one when the ride starts, one when it ends, one
// when it is full; never one a frame.

// The fade step of a new ride mark, its gap, from the marks in the table: longer as the table fills.
static i32 ride_step(u32 count) {
    if (count < 64u) return 1;                         // a quarter beat
    if (count < 96u) return 2;                         // half a beat
    if (count < 112u) return 3;                        // a beat
    return 4;                                          // two beats, up to RIDE_MOST
}

// The ride's frame: the head moved forward from the last frame's place (or, `jump` 1, it jumped: a loop's return,
// reverse, a leap; then no turn). `ahead`: how far past the head older marks count as passed (levels_frame's step 4).
// Answers 1 when it wrote a line.
static u32 ride(u32 track, u32 head, u32 ahead, i32 red, u32 jump) {
    u32 said = 0;
    LevelsTable* table = 0;
    if (!state.riding) {
        state.riding = 1;
        state.ride_track = track;
        state.seen = head;
        state.ride_written = 0;
        state.ride_dropped = 0;
        state.ride_full_said = 0;
        op1f_log(3, LOG_FILE, 6, "levels: a ride on track %u from %u, %u marks", track + 1u, head,
                 levels_tables[levels_live & 1u].count);
        said = 1;
        table = let_go(table);                         // a mark shaped on the standing tape in this hold
    }
    const LevelsTable* live = &levels_tables[levels_live & 1u];
    const LevelsTable* cur = table != 0 ? table : live;

    // 1. The marks the head passed taken away (after a jump: none passed, from the landing place on), and with them
    //    those just ahead of it, up to `ahead` past the head: a mark this close ahead counts as passed, for the audio
    //    thread would play it until the next frame takes it away (a cut to 0 heard for a frame, a dropout and a
    //    click). Never the mark in hand. From the top down, so that an index of the table read still names the same
    //    mark in the copy.
    u32 low = jump ? head : state.seen + 1u;
    for (u32 i = (jump && ahead == 0) ? 0u : cur->count; i > 0; --i) {   // a jump with no look-ahead takes nothing
        const LevelsMark* m = &cur->marks[i - 1u];
        if (m->track != track || m->at < low || m->at > head + ahead) continue;
        if (state.have_mark && state.mark_track == track && state.mark_at == m->at) continue;
        if (table == 0) table = other_table();
        levels_drop(table, (int)(i - 1u));
        state.ride_dropped = state.ride_dropped + 1u;
    }
    state.seen = head;

    // 2. The turn, from the knob's level: the mark in hand's, or at the ride's first mark the level at the head.
    if (red != 0 && !jump) {
        cur = table != 0 ? table : live;
        int index = state.have_mark && state.mark_track == track ? levels_find(cur, (int)track, state.mark_at, 0) : -1;
        if (index < 0) state.have_mark = 0;
        i32 from = index >= 0 ? (i32)cur->marks[index].level : (i32)((levels_level8(cur, (int)track, head) + 128u) >> 8);
        i32 level = from + ((red >= 2 || red <= -2) ? red * 4 : red);
        if (level < 0) level = 0;
        if (level > LEVELS_MOST) level = LEVELS_MOST;
        if (level != from) {
            const LevelsMark* m = index >= 0 ? &cur->marks[index] : 0;
            if (m != 0 && head >= m->at && head - m->at < m->fade) {
                if (table == 0) table = other_table();
                levels_set(table, index, level, (int)table->marks[index].step);
            } else if (cur->count >= (u32)RIDE_MOST) {
                if (!state.ride_full_said) {
                    state.ride_full_said = 1;
                    op1f_log(3, LOG_FILE, 7, "levels: the ride on track %u at %u is full: %u marks, no more put", track + 1u,
                             head, cur->count);
                    said = 1;
                }
            } else {
                table = let_go(table);                 // the mark in hand, replaced by the new one
                if (table == 0) table = other_table();
                u32 at = head & ~(LEVELS_TICK - 1u);
                i32 step = ride_step(table->count);
                int put = levels_find(table, (int)track, at, 0);      // an older mark on that very tick: taken over
                if (put >= 0) levels_set(table, put, level, step);
                else put = levels_put(table, (int)track, at, level, step);
                if (put >= 0) {
                    state.have_mark = 1;
                    state.mark_track = track;
                    state.mark_at = at;
                    state.ride_written = state.ride_written + 1u;
                }
            }
        }
    }
    if (table != 0) {
        make_live(table);
        levels_keep_note();
    }
    return said;
}

// The ride is over (the key came up, another track was picked, the tape stood still): its mark in hand let go.
// Answers 1: it wrote a line.
static u32 ride_end() {
    LevelsTable* table = let_go(0);
    if (table != 0) {
        make_live(table);
        levels_keep_note();
    }
    state.riding = 0;
    op1f_log(3, LOG_FILE, 8, "levels: the ride on track %u ended at %u: %u marks put, %u taken away, %u marks",
             state.ride_track + 1u, state.seen, state.ride_written, state.ride_dropped,
             levels_tables[levels_live & 1u].count);
    return 1;
}

// Version 12: the blue knob moved the head (levels_input's jump) since the last frame. A ride on ends (its line), so
// that no ride frame after the move takes the mark landed on away (a jump in a ride takes the marks from the landing
// place on); then the mark in hand is let go (dropped when it changes nothing, the table made live and noted when it
// changed), so that the red knob works on the mark at the new head. Answers 1 when it wrote a line.
static u32 after_jump() {
    u32 said = 0;
    if (state.riding) said = ride_end();
    LevelsTable* table = let_go(0);
    if (table != 0) {
        make_live(table);
        levels_keep_note();
    }
    return said;
}

// The hold is over: its mark dropped when it changes nothing (in a ride, by ride_end, said in its end line). Answers
// 1 when it wrote a line.
static u32 end_hold() {
    u32 said = 0;
    if (state.riding) {
        said = ride_end();
    } else if (state.have_mark) {
        const LevelsTable* live = &levels_tables[levels_live & 1u];
        int index = levels_find(live, (int)state.mark_track, state.mark_at, 0);
        if (index >= 0 && levels_idle(live, index)) {
            LevelsTable* table = other_table();
            levels_drop(table, index);
            make_live(table);
            levels_keep_note();
            op1f_log(3, LOG_FILE, 4, "levels: track %u at %u dropped, %u marks", state.mark_track + 1u, state.mark_at,
                     table->count);
            said = 1;
        }
    }
    state.have_mark = 0;
    state.full_said = 0;
    state.grey_used = grey_total;
    state.red_used = red_total;
    state.clicks_used = clicks_total;
    state.clears_used = clears_total;
    state.turns_used = turns_total;
    state.acts_used = acts_total;                      // version 14
    return said;
}

// Version 12 (step R72), the clear: every mark of the selected track taken away by two presses of shift and the red
// knob with the TAPE key held and no ride on. Once a held frame (and in the frame the key came up), after the
// ride or the hold's mark: first the clear armed is disarmed, nothing changed, by the key let go (`held_now` 0), any
// knob's turn or a plain red press in this frame (`other`), another track, or CLEAR_MS passed since it was armed; then
// this frame's presses (`presses`, any number counting as one), with the key held on a track here and no ride on (in
// a ride they are taken and let go, as clicks are): disarmed, the press arms it on the track when the track has marks
// (nothing shown when it has none); armed, it takes the track's marks away (levels_drop_track), makes the table live,
// notes it and says one line. Answers 1 when it wrote a line: only in a frame with no turn, no plain press and no
// ride, so no other line is written in it (step 5's rule).
static u32 clear_step(u32 track, u32 here, u32 held_now, u32 presses, u32 other, u32 ms) {
    if (state.clear_armed && (!held_now || other || track != state.clear_track || ms - state.clear_ms >= (u32)CLEAR_MS))
        state.clear_armed = 0;
    if (presses == 0 || !held_now || !here || state.riding) return 0;
    if (!state.clear_armed) {
        if (levels_find(&levels_tables[levels_live & 1u], (int)track, 0, 0xffffffffu) < 0) return 0;   // no marks
        state.clear_armed = 1;
        state.clear_track = track;
        state.clear_ms = ms;
        return 0;
    }
    state.clear_armed = 0;
    LevelsTable* table = other_table();
    u32 taken = levels_drop_track(table, (int)track);
    if (state.have_mark && state.mark_track == track) state.have_mark = 0;
    make_live(table);
    levels_keep_note();
    op1f_log(3, LOG_FILE, 16, "levels: track %u cleared: %u marks taken away, %u marks", track + 1u, taken, table->count);
    return 1;
}

// A mark's square in the level view: 7 x 7 in the track's colour, black or white inside.
static void paint_square(void* canvas, int x, int y, u32 colour, u32 lit) {
    op1f_paint_box(canvas, x - 3, y - 3, 7, 7, colour);
    op1f_paint_box(canvas, x - 2, y - 2, 5, 5, lit ? WHITE : BLACK);
}

// Version 13: what the level view shows of a track at the head, read by paint_view and by op1f_tape_auto_page alike, so
// that the page painted and the page read never disagree. index: the number's mark in the live table, the mark in hand
// on this track, else the mark of the track nearest the head within view.near; -1 none. number: that mark's level, or
// with none the level at the head. fade: its step, -1 none. clear: CLEAR? in the fade's place (the clear armed on this
// track). full: FULL beside the number (a ride on this track, the table at RIDE_MOST marks). level8: the line's level
// at the head, x 256.
struct LevelsReadout {
    i32 index, fade;
    u32 number, clear, full, level8;
};
static void readout(const LevelsTable* live, u32 track, u32 head, LevelsReadout* r) {
    r->level8 = levels_level8(live, (int)track, head);
    int index = -1;
    if (state.have_mark && state.mark_track == track) index = levels_find(live, (int)track, state.mark_at, 0);
    if (index < 0) index = levels_find(live, (int)track, head, view.near);
    r->index = index;
    r->number = index >= 0 ? (u32)live->marks[index].level : (r->level8 + 128u) >> 8;
    r->fade = index >= 0 ? (i32)live->marks[index].step : -1;
    r->clear = state.clear_armed && state.clear_track == track ? 1u : 0u;
    r->full = state.riding && state.ride_track == track && live->count >= (u32)RIDE_MOST ? 1u : 0u;
}

// The level view of the selected track, over the tape's picture, while the TAPE key is held. Version 12: the box and
// the head's line down to view.bottom (read_view: 148, or the row above base 61's ruler when lower). Version 13: the
// number, its fade, CLEAR? and FULL by readout, as op1f_tape_auto_page reads them; the same pixels as version 12's.
static void paint_view(void* canvas, const LevelsTable* live, u32 track, u32 head) {
    u32 colour = TRACK_COLOUR[track & 3u];
    op1f_paint_box(canvas, 40, VIEW_TOP, 416, view.bottom - VIEW_TOP, BLACK);
    op1f_paint_box(canvas, 40, 19, 145, 2, BLACK);
    op1f_paint_box(canvas, 296, 19, 160, 2, BLACK);
    int recorded = level_row((u32)LEVELS_RECORDED << 8);   // version 15: a guide at the track as recorded (row 85),
    for (int x = VIEW_LEFT; x <= VIEW_RIGHT; x += 4) {    // under the level line, which covers it
        op1f_paint_box(canvas, x, 34, 1, 1, GUIDE);
        op1f_paint_box(canvas, x, recorded, 1, 1, GUIDE);
        op1f_paint_box(canvas, x, 137, 1, 1, GUIDE);
    }
    // Version 7: the head where the view says, its line and square only inside the level view.
    u32 head_shown = view.head >= VIEW_LEFT && view.head <= VIEW_RIGHT ? 1u : 0u;
    if (head_shown) op1f_paint_box(canvas, view.head, HEAD_TOP, 2, view.bottom - HEAD_TOP, HEAD_GREY);

    // The level line, from its corners: the window's edges, each mark's place, each fade's end before the next mark.
    u32 left = frame_of(VIEW_LEFT, head), right = frame_of(VIEW_RIGHT, head);
    int x0 = VIEW_LEFT, y0 = level_row(levels_level8(live, (int)track, left));
    for (u32 i = 0; i < live->count; ++i) {
        const LevelsMark* m = &live->marks[i];
        if (m->track != track) continue;
        if (m->at > left && m->at < right) {
            int x = column_of(m->at, head), y = level_row(levels_level8(live, (int)track, m->at));
            op1f_paint_line(canvas, x0, y0, x, y, 2, colour);
            x0 = x; y0 = y;
        }
        u32 end = m->at + m->fade;
        u32 before_next = (i + 1u < live->count && live->marks[i + 1u].track == track) ? live->marks[i + 1u].at : 0xffffffffu;
        if (end < before_next && end > left && end < right) {
            int x = column_of(end, head), y = level_row(levels_level8(live, (int)track, end));
            op1f_paint_line(canvas, x0, y0, x, y, 2, colour);
            x0 = x; y0 = y;
        }
    }
    op1f_paint_line(canvas, x0, y0, VIEW_RIGHT, level_row(levels_level8(live, (int)track, right)), 2, colour);

    // The marks' squares, lit for the hold's mark and one at the head.
    for (u32 i = 0; i < live->count; ++i) {
        const LevelsMark* m = &live->marks[i];
        if (m->track != track) continue;
        int x = column_of(m->at, head);
        if (x < VIEW_LEFT || x > VIEW_RIGHT) continue;
        u32 near = (m->at >= head ? m->at - head : head - m->at) <= view.near ? 1u : 0u;
        u32 mine = state.have_mark && state.mark_track == track && state.mark_at == m->at ? 1u : 0u;
        paint_square(canvas, x, level_row(m->from8), colour, near | mine);
    }

    // Where the head crosses the line. The number: the level the mark in hand goes to (what the red knob sets) with
    // its fade under it, or, with no mark in hand, the level at the head. In a ride on a table too full for another
    // mark, FULL beside the number.
    LevelsReadout r;
    readout(live, track, head, &r);                    // version 13: the number's mark, the number, its fade, ...
    int y = level_row(r.level8);
    if (head_shown) op1f_paint_box(canvas, view.head - 2, y - 2, 5, 5, WHITE);
    // Version 5: the number, its fade and FULL on black boxes painted over the line and the squares, a margin of 4
    // round the digits and the letters, so that they read at every level; the head's square and the line right of
    // the number are outside them. Version 12: the clear armed on this track, CLEAR? in the fade's place, on its box.
    // Version 15: the number measured first (no canvas: nothing painted), the boxes and FULL placed by its width.
    int wide = levels_paint_number(0, NUMBER_X, NUMBER_Y, r.number, colour);
    if (wide < NUMBER_LEAST) wide = NUMBER_LEAST;
    int box_w = NUMBER_X + wide + BOX_MARGIN - NUMBER_BOX_X;
    if (box_w < NUMBER_BOX_W) box_w = NUMBER_BOX_W;
    int full_x = NUMBER_X + wide + FULL_GAP, full_box_x = full_x - BOX_MARGIN;
    int full_box_w = HEAD_X - full_box_x < FULL_BOX_W ? HEAD_X - full_box_x : FULL_BOX_W;
    op1f_paint_box(canvas, NUMBER_BOX_X, NUMBER_BOX_Y, box_w, r.index >= 0 || r.clear ? FADE_BOX_BOTTOM - NUMBER_BOX_Y
                   : NUMBER_BOX_BOTTOM - NUMBER_BOX_Y, BLACK);
    if (r.full) op1f_paint_box(canvas, full_box_x, FULL_BOX_Y, full_box_w, FULL_BOX_H, BLACK);
    // The number in the stock mixer's thin digits (build_r41_levels_digits.cpp: 52 pixels tall, two digits under 100,
    // three from 100).
    levels_paint_number(canvas, NUMBER_X, NUMBER_Y, r.number, colour);
    if (r.full) op1f_paint_text(canvas, full_x, FULL_Y, "FULL", WHITE, 2);
    if (r.clear) op1f_paint_text(canvas, 48, 132, CLEAR_TEXT, colour, 2);
    else if (r.fade >= 0) op1f_paint_text(canvas, 48, 132, FADE_TEXT[r.fade], colour, 2);

    // Version 4: not joined, the marks change no sound; a small sign says what is needed. Version 10: only when neither
    // join is offered (a full list has its line at the first frame, no sign).
    if (state.joined == (u32)LEVELS_JOIN_NONE) op1f_paint_text(canvas, SIGN_X, SIGN_Y, NEEDS_TEXT, WHITE, 1);
    // Version 15: joined to an elder join, which cannot raise a track, and the number above 100: what is heard stops at
    // 100. Not for a full list (nothing is heard there; its line said so at the first frame).
    else if ((state.joined == (u32)LEVELS_JOIN_EIGHT || state.joined == (u32)LEVELS_JOIN_BASE)
             && r.number > (u32)LEVELS_RECORDED)
        op1f_paint_text(canvas, CAPPED_X, SIGN_Y, CAPPED_TEXT, WHITE, 1);
}

// A mark's notch on its lane, nine rows on the lane's centre row. Upright (lean 0): two columns, x and x + 1. Since
// version 6 leaning, two columns thick, a column every two rows, the centre row on x and x + 1 as the upright one:
// lean 1 rises to the right as a slash (its top two rows at x + 2, its bottom two at x - 2), lean -1 falls as a
// backslash.
// Six columns wide, as many pixels as the upright notch (18); the base cuts a box at the screen's edges.
// Version 7: `high` rows from `top` (9 on the stock lane, the picture above to the pixel), each box cut to the tracks'
// area. The lean takes k steps each way, k = (high - 1) / 4 held to LEAN_MOST (4 to 8 columns wide; no lean under 5
// rows): k steps of s rows above the middle, k below, the middle the rows left (1 to 2k), s = (high - 1) / 2k by udiv.
static void notch_box(void* canvas, int x, int y, int w, int h) {
    if (x < view.left) { w -= view.left - x; x = view.left; }
    if (x + w > view.right) w = view.right - x;
    if (w > 0 && h > 0) op1f_paint_box(canvas, x, y, w, h, WHITE);
}
static void paint_notch(void* canvas, int x, int top, int high, int lean) {
    int k = (high - 1) >> 2;
    if (k > LEAN_MOST) k = LEAN_MOST;
    if (lean == 0 || k <= 0) {
        notch_box(canvas, x, top, 2, high);
        return;
    }
    int s = (int)udiv((u32)(high - 1), (u32)(2 * k));
    int y = top;
    for (int j = k; j > 0; --j) {
        notch_box(canvas, x + j * lean, y, 2, s);
        y += s;
    }
    notch_box(canvas, x, y, 2, high - 2 * k * s);
    y += high - 2 * k * s;
    for (int j = 1; j <= k; ++j) {
        notch_box(canvas, x - j * lean, y, 2, s);
        y += s;
    }
}

// The marks of the tracks shown, as notches on their lanes, each leaning the way its own change goes: from the level it
// starts from (from8, derived from the marks before it, so inside an earlier fade it is that fade's level there) to
// its level. Version 7: rows by lane_band, a mark's column inside the tracks' area (stock: 0 to 478). Version 8: every
// track's marks, whichever track is selected.
static void paint_notches(void* canvas, const LevelsTable* live, u32 head) {
    for (u32 i = 0; i < live->count; ++i) {
        const LevelsMark* m = &live->marks[i];
        int top = 0, high = lane_band(m->track, &top);
        if (high <= 0) continue;
        int x = column_of(m->at, head);
        if (x < view.left || x > view.right - 2) continue;
        u32 to8 = (u32)m->level << 8;
        paint_notch(canvas, x, top, high, to8 > (u32)m->from8 ? 1 : to8 < (u32)m->from8 ? -1 : 0);
    }
}

// Step 6 of levels_frame, the picture, only over the stock tape screen: the marks' notches, and the level view of the
// selected track while the TAPE key is held on a track here. Version 11: by what levels_frame kept of this frame in the
// state; called from levels_late when joined to the base's late call, else from levels_frame. Version 12: the level
// view not while the firmware's undo/redo popup is up (UNDO_POPUP above 0), which it would cover; the notches still.
// Version 13: the level view left out while a pack draws it itself (OP1F_TAPE_AUTO_PAGE said), the notches while a
// pack draws the marks (OP1F_TAPE_AUTO_NOTCHES), each by drawn_elsewhere. Version 14: the level view only once the
// hold has shown it (paint_held: HOLD_MS passed or a knob used, levels_frame's step 5b).
//
// Version 13: 1 when a pack said, by op1f_tape_auto_draw, that it draws `bit` (OP1F_TAPE_AUTO_PAGE or
// OP1F_TAPE_AUTO_NOTCHES) in this frame: its latest saying made for this frame before picture ran for it (a pack's
// frame function on base 61, or one earlier in the file order), or made for the frame before after picture had run for
// that one (base 60's frame-function paint, or a late function after ours). So a pack that stops saying it gets
// tape automation's own back in the next frame painted, and a saying never holds two frames (unsigned sums: the
// frame's number may wrap).
static u32 drawn_elsewhere(u32 bit, u32 frame) {
    u32 i = bit >> 1;                                  // OP1F_TAPE_AUTO_PAGE: 0, OP1F_TAPE_AUTO_NOTCHES: 1
    if (!state.draw_said[i]) return 0;
    return state.draw_after[i] ? (state.draw_frame[i] + 1u == frame ? 1u : 0u) : (state.draw_frame[i] == frame ? 1u : 0u);
}
static void picture(const Op1fFrame* now) {
    state.pictured = 1;                                // version 13: picture ran for this frame (op1f_tape_auto_draw)
    state.picture_frame = now->frame;
    if (now->bytes < (u32)FRAME_LEVEL_4 || now->canvas == 0 || now->mode != (u32)MODE_TAPE || now->page != 0) return;
    const LevelsTable* live = &levels_tables[levels_live & 1u];
    if (!drawn_elsewhere(OP1F_TAPE_AUTO_NOTCHES, now->frame)) paint_notches(now->canvas, live, state.paint_head);
    if (state.paint_held && state.paint_here && UNDO_POPUP <= 0 && !drawn_elsewhere(OP1F_TAPE_AUTO_PAGE, now->frame))
        paint_view(now->canvas, live, state.paint_track, state.paint_head);
}

// Version 11: the late function, joined at the first frame on base 61, called by the base once a frame after every
// pack's frame function (only in a frame in which levels_frame was called), so that what it paints lies over a later
// pack's paint of the whole tape screen. The tape view read again first: what a pack later in the order said in this
// frame counts.
static void levels_late(const Op1fFrame* now) {
    read_view();
    picture(now);
}

// Once a frame, on the display thread.
extern "C" void levels_frame(const Op1fFrame* now) OP1F_NAMED("levels_frame");
extern "C" void levels_frame(const Op1fFrame* now) {
    if (now->bytes < (u32)FRAME_LEVEL_1) return;
    u32 said = 0;
    read_view();                                       // version 7: the tape view of this frame, before any placing
    if (!state.started) {
        state.started = 1;
        if (TAPE_VIEW_NOW != 0) op1f_log(3, LOG_FILE, 1, "levels: ready, version 15, placing by the base's tape view");
        else op1f_log(3, LOG_FILE, 1, "levels: ready, version 15, placing on the stock tape screen");
        // Version 4: the sound through 8 tracks 16's join, asked once (build_r41_levels_sound.cpp); version 10: without
        // 8 tracks through base 56's, which takes the pack's own card, the answer saying which, one line for each answer.
        // Version 15: first the joins that can raise a track (gain4), their own lines.
        state.joined = levels_sound_join(&op1f_card_levels);
        if (state.joined == (u32)LEVELS_JOIN_EIGHT4)
            op1f_log(3, LOG_FILE, 17, "levels: joined 8 tracks' track gains up to 4x: levels to 200 heard");
        else if (state.joined == (u32)LEVELS_JOIN_BASE4)
            op1f_log(3, LOG_FILE, 18, "levels: joined the base's tape gains up to 4x (tracks 1 to 4): levels to 200 heard");
        else if (state.joined == (u32)LEVELS_JOIN_EIGHT4_FULL)
            op1f_log(3, LOG_FILE, 19, "levels: 8 tracks' list of track gains up to 4x is full: the marks are kept but change no sound");
        else if (state.joined == (u32)LEVELS_JOIN_BASE4_FULL)
            op1f_log(3, LOG_FILE, 20, "levels: the base's list of tape gains up to 4x is full: the marks are kept but change no sound");
        else if (state.joined == (u32)LEVELS_JOIN_EIGHT)
            op1f_log(3, LOG_FILE, 9, "levels: joined 8 tracks' track gains (a level above 100 heard as 100)");
        else if (state.joined == (u32)LEVELS_JOIN_BASE)
            op1f_log(3, LOG_FILE, 11, "levels: joined the base's tape gains (tracks 1 to 4; a level above 100 heard as 100)");
        else if (state.joined == (u32)LEVELS_JOIN_EIGHT_FULL)
            op1f_log(3, LOG_FILE, 12, "levels: 8 tracks' list of track gains is full: the marks are kept but change no sound");
        else if (state.joined == (u32)LEVELS_JOIN_BASE_FULL)
            op1f_log(3, LOG_FILE, 13, "levels: the base's list of tape gains is full: the marks are kept but change no sound");
        else op1f_log(3, LOG_FILE, 10,
                      "levels: neither 8 tracks 17 nor base 56 is on the unit: the marks are kept but change no sound");
        // Version 11: base 61's late paint call, joined once where its mark is (LATE_JOIN: -1 on an older base, nothing
        // asked, no line), its answer said in one line; joined, the picture is painted from levels_late, not here.
        i32 late = LATE_JOIN(&op1f_card_levels, levels_late);
        state.late = late == 1 ? 1u : 0u;
        if (late == 1) op1f_log(3, LOG_FILE, 14, "levels: joined the base's late paint call: the marks painted after every pack's frame");
        else if (late == 0)
            op1f_log(3, LOG_FILE, 15, "levels: the base's late paint call refused us: the marks painted from the frame function");
        said = 1;
    }

    // 1. The fades follow the tempo (a change of no kept number: nothing noted).
    u32 beat = beat_frames();
    if (beat != levels_tables[levels_live & 1u].beat) {
        LevelsTable* table = other_table();
        levels_derive(table, beat);
        make_live(table);
    }

    // 2. The selected track and the head; the tape playing when the head moved forward from the last frame by
    //    RIDE_CREEP or more and less than RIDE_LEAP, standing when it moved forward by less (the creep after the stop
    //    key) or not at all, a jump when it moved otherwise (a loop's return, a move back, a leap).
    //    Version 10: without 8 tracks only tracks 1 to 4 exist; a track word of 4 to 7 (the stock firmware never sets
    //    one) sets and rides no mark and shows no level view (track_here 0).
    u32 track = TRACK_WORD & 7u;
    u32 track_here = track < 4u || eight_tracks() ? 1u : 0u;
    i32 place = PLACE64;
    u32 head = place < 0 ? 0u : (u32)place >> 6;
    if (head >= FRAMES_MOST) head = 0;
    u32 forward = head > state.last_head ? head - state.last_head : 0u;
    u32 playing = forward >= (u32)RIDE_CREEP && forward < (u32)RIDE_LEAP ? 1u : 0u;
    u32 jumped = head < state.last_head || forward >= (u32)RIDE_LEAP ? 1u : 0u;
    u32 travel = playing ? head - state.last_head : 0u;
    state.last_head = head;

    // 3. The marks kept with the tape: a tape the base told of taken (then the mark in hand is let go), the page's
    //    changes handed over while no hold is on.
    u32 held_now = held;
    if (levels_keep_frame(beat, held_now || state.was_held)) state.have_mark = 0;

    // 3b. Version 12: a jump of the blue knob since the last frame (levels_input made the move): before step 4's ride
    //     call, a ride on ends and the mark in hand is let go (after_jump).
    u32 jumps = jumps_total;
    if (jumps != state.jumps_used) {
        state.jumps_used = jumps;
        said |= after_jump();
        // The knobs wait for this frame and the next: the firmware moves the head at the audio thread's next block,
        // so this frame may still read the old place, and a short move forward of a standing tape reads as playing
        // for one frame; a red turn then would start a ride that takes the mark landed on, or the next, away.
        state.jump_settle = 2;
    }
    u32 settling = 0;
    if (state.jump_settle != 0) {
        settling = 1;
        state.jump_settle = state.jump_settle - 1u;
    }

    // 4. The knobs while held (and in the frame the key came up, for turns that came just before). The tape playing, a
    //    red turn starts the ride, and while it is on every such frame is the ride's: the grey knob and the red clicks
    //    are taken and let go there. A jump in a ride (a loop's return, reverse, a leap) writes no mark and its turns
    //    are taken and let go too, so none pile up; it takes away the older marks just after the landing place. Marks
    //    just ahead of the head count as passed: up to twice the last playing frame's travel (at most RIDE_LEAP), but
    //    in the frame the key came up only up to the head (the ride ends there). Another track picked, or the head
    //    standing still, ends the ride; then (and with no ride) the hold's mark is shaped as before, at or near the
    //    head. Version 10: on a track not here the knobs are taken and let go, no ride starts and no mark is shaped (a
    //    ride on another track ends, as at any change of track). Version 12: then the clear (clear_step), by the shift +
    //    red presses and the turns of any knob since the last frame. Version 14: and `acted`, for step 5b: a turn of
    //    the blue, grey or red knob, a red click or a shift + red press since the last frame.
    u32 acted = 0;
    if (held_now || state.was_held) {
        i32 red = take_detents(red_total, &state.red_used);
        i32 grey = take_detents(grey_total, &state.grey_used);
        u32 total = clicks_total;
        u32 clicks = total - state.clicks_used;
        state.clicks_used = total;
        u32 presses = clears_total - state.clears_used;
        state.clears_used = state.clears_used + presses;
        u32 turns = turns_total - state.turns_used;
        state.turns_used = state.turns_used + turns;
        u32 acts = acts_total - state.acts_used;       // version 14
        state.acts_used = state.acts_used + acts;
        acted = acts != 0 || clicks != 0 || presses != 0 ? 1u : 0u;
        if (state.riding && (track != state.ride_track || (!playing && !jumped))) said |= ride_end();
        if (playing && (state.riding || red != 0)) state.ride_travel = travel;
        u32 ahead = held_now ? state.ride_travel << 1 : 0u;
        if (ahead > (u32)RIDE_LEAP) ahead = (u32)RIDE_LEAP;
        if (state.riding && jumped) {
            said |= ride(track, head, ahead, 0, 1);
            state.ride_travel = 0;                     // a loop's return looks ahead once; reverse play, every frame a
        }                                              // jump, takes nothing more until the tape plays forward again
        else if (settling) {                           // version 12: a jump's two frames: the turns and presses are
        }                                              // taken and let go, no ride starts, no mark is shaped
        else if (track_here && playing && (state.riding || red != 0)) said |= ride(track, head, ahead, red, 0);
        else if (track_here && (red != 0 || grey != 0 || clicks != 0)) said |= shape_mark(track, head, red, grey, clicks);
        said |= clear_step(track, track_here, held_now, presses, turns != 0 || clicks != 0 ? 1u : 0u, now->ms);
    }

    // 5. The hold is over (one line a frame at most: when this frame has said one, the end waits for the next; but a
    //    ride ends in the frame the key came up, so that no frame after it takes marks away).
    if (state.was_held && !held_now) {
        if (!said || state.riding) {
            said = end_hold();
            state.was_held = 0;
        }
    } else {
        state.was_held = held_now;
    }

    if (!state.said_blocks && levels_blocks != 0 && !said) {
        state.said_blocks = 1;
        op1f_log(3, LOG_FILE, 2, "levels: the tape calls us");
    }

    // 5b. Version 14: the level view waits for the hold. A hold starts at the first frame that sees the key
    //     down, its ms kept; its view is shown once it has lasted HOLD_MS, or from the frame in which a knob that acts
    //     was used in it (`acted`, step 4), and stays shown until the key comes up (unsigned sums: the ms may wrap).
    if (!held_now) {
        state.hold_on = 0;
        state.hold_shown = 0;
    } else {
        if (!state.hold_on) {
            state.hold_on = 1;
            state.hold_ms = now->ms;
        }
        if (acted || now->ms - state.hold_ms >= (u32)HOLD_MS) state.hold_shown = 1;
    }

    // 6. The picture, only over the stock tape screen (picture, above). Version 11: what it paints by kept in the state;
    //    joined to the base's late call, it is painted from levels_late, after every pack's frame function, not here.
    //    Version 13: and for the exports, the frame's number and whether it is the tape screen with no page over it.
    //    Version 14: paint_held is the key held and its view shown (step 5b), the one decision picture and
    //    op1f_tape_auto_page both read.
    state.paint_head = head;
    state.paint_track = track;
    state.paint_held = held_now && state.hold_shown ? 1u : 0u;
    state.paint_here = track_here;
    state.paint_frame = now->frame;
    state.paint_screen = now->bytes >= (u32)FRAME_LEVEL_4 && now->mode == (u32)MODE_TAPE && now->page == 0 ? 1u : 0u;
    if (!state.late) picture(now);
}

// --------------------------------------------------------------------------- version 13: the four names
// What other packs call (build_r41_levels_exports.h, their contract), on the display thread, from their frame or late
// functions: by what levels_frame kept of its frame, the view as last read and the live table (which only this thread
// writes). They log nothing, call nothing but read_view (op1f_tape_auto_page) and the marks unit's find and level, and
// change nothing but the view read and the sayings of op1f_tape_auto_draw. A mark handed out is the table's, word by
// word: the two layouts are one.
static_assert(sizeof(Op1fTapeAutoMark) == 16 && sizeof(LevelsMark) == 16 &&
              OP1F_PLACE_IN(Op1fTapeAutoMark, at) == OP1F_PLACE_IN(LevelsMark, at) &&
              OP1F_PLACE_IN(Op1fTapeAutoMark, fade) == OP1F_PLACE_IN(LevelsMark, fade) &&
              OP1F_PLACE_IN(Op1fTapeAutoMark, from8) == OP1F_PLACE_IN(LevelsMark, from8) &&
              OP1F_PLACE_IN(Op1fTapeAutoMark, track) == OP1F_PLACE_IN(LevelsMark, track) &&
              OP1F_PLACE_IN(Op1fTapeAutoMark, level) == OP1F_PLACE_IN(LevelsMark, level) &&
              OP1F_PLACE_IN(Op1fTapeAutoMark, step) == OP1F_PLACE_IN(LevelsMark, step) &&
              OP1F_PLACE_IN(Op1fTapeAutoMark, spare) == OP1F_PLACE_IN(LevelsMark, spare),
              "a mark handed out is laid out as the table's");
static_assert(sizeof(Op1fTapeAutoPage) == 64 && OP1F_PLACE_IN(Op1fTapeAutoPage, needs) == 52 &&
              OP1F_PLACE_IN(Op1fTapeAutoPage, recorded) == 56 && OP1F_PLACE_IN(Op1fTapeAutoPage, most) == 60,
              "version 13's page, fourteen words, then version 15's two: 64 bytes");

// The page as levels_frame left it: the tape view read anew first (read_view, which writes `view` alone), so that what
// a pack said of the view in its frame function counts here and in op1f_tape_auto_column after it, as in levels_late;
// up by the frame's screen, the hold and the track kept (and the popup now); the number, its fade and mark, CLEAR?,
// FULL and the level at the head by readout, as paint_view paints them. `mark` is the number's mark counted among the
// track's own (the index op1f_tape_auto_marks gives it); `needs` 0 before the first frame (no join asked yet). Filled
// byte by byte up to the smaller of the room given and ours. Version 14: the hold as picture reads it, paint_held (the
// key held and its view shown: HOLD_MS passed or a knob used), so `up` and the paint never disagree.
extern "C" unsigned int op1f_tape_auto_page(Op1fTapeAutoPage* page) {
    read_view();
    u32 up = state.paint_screen && state.paint_held && state.paint_here && UNDO_POPUP <= 0 ? 1u : 0u;
    if (page == 0 || page->bytes < 8u) return up;
    const LevelsTable* live = &levels_tables[levels_live & 1u];
    u32 track = state.paint_track & 7u;
    LevelsReadout r;
    readout(live, track, state.paint_head, &r);
    i32 mark = -1;
    if (r.index >= 0) {
        mark = 0;
        for (i32 i = 0; i < r.index; ++i)
            if (live->marks[i].track == track) ++mark;
    }
    u32 room = page->bytes < (u32)sizeof(Op1fTapeAutoPage) ? page->bytes : (u32)sizeof(Op1fTapeAutoPage);
    Op1fTapeAutoPage mine;
    mine.bytes = room;
    mine.frame = state.paint_frame;
    mine.up = up;
    mine.track = track;
    mine.number = r.number;
    mine.fade = r.fade;
    mine.mark = mark;
    mine.clear = r.clear;
    mine.full = r.full;
    mine.riding = state.riding && state.ride_track == track ? 1u : 0u;
    mine.level8 = r.level8;
    mine.head = state.paint_head;
    mine.reach = view.near;
    mine.needs = state.started && state.joined == (u32)LEVELS_JOIN_NONE ? 1u : 0u;
    mine.recorded = LEVELS_RECORDED;                   // version 15: the scale
    mine.most = LEVELS_MOST;
    const unsigned char* from = (const unsigned char*)&mine;
    volatile unsigned char* to = (volatile unsigned char*)page;
    for (u32 i = 0; i < room; ++i) to[i] = from[i];
    return up;
}

// A track's marks from the live table, in its order (by place), the first `most` copied word by word.
extern "C" unsigned int op1f_tape_auto_marks(unsigned int track, Op1fTapeAutoMark* out, unsigned int most) {
    if (track > 7u) return 0;
    const LevelsTable* live = &levels_tables[levels_live & 1u];
    u32 count = live->count < (u32)LEVELS_MARKS ? live->count : (u32)LEVELS_MARKS;
    u32 n = 0;
    for (u32 i = 0; i < count; ++i) {
        const LevelsMark* m = &live->marks[i];
        if (m->track != track) continue;
        if (out != 0 && n < most) {
            const u32* s = (const u32*)m;
            volatile u32* d = (volatile u32*)&out[n];
            for (u32 w = 0; w < (u32)(sizeof(LevelsMark) >> 2); ++w) d[w] = s[w];
        }
        ++n;
    }
    return n;
}

// A place on the tape (`at`, tape frames) as the notches and the view place it (column_of, at the head levels_frame
// kept, by the view as last read), held to FAR_COLUMNS either side of the head's column (column_of holds it so only
// at a time said or worked out).
extern "C" int op1f_tape_auto_column(unsigned int at) {
    int c = column_of(at, state.paint_head);
    int head = view.time ? view.head : HEAD_X;
    if (c > head + FAR_COLUMNS) c = head + FAR_COLUMNS;
    if (c < head - FAR_COLUMNS) c = head - FAR_COLUMNS;
    return c;
}

// A pack draws what `what` names in `frame`: each bit taken keeps its latest saying, the frame and whether picture had
// already run for that very frame (drawn_elsewhere reads them); a bit not named keeps its own; unknown bits are left
// out.
extern "C" unsigned int op1f_tape_auto_draw(unsigned int what, unsigned int frame) {
    u32 taken = what & (OP1F_TAPE_AUTO_PAGE | OP1F_TAPE_AUTO_NOTCHES);
    u32 after = state.pictured && state.picture_frame == frame ? 1u : 0u;
    for (u32 i = 0; i < 2u; ++i) {
        if (((taken >> i) & 1u) == 0) continue;
        state.draw_said[i] = 1;
        state.draw_frame[i] = frame;
        state.draw_after[i] = after;
    }
    return taken;
}
