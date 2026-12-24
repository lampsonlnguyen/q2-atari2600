// SPDX-License-Identifier: GPL-2.0-or-later
// Drawing on the 375x320 canvas: rectangles and antialiased text in Pocket Boy's Exo 2 masks
// (src/font.h, three sizes), as q2-pico8's src/ui.h.
#ifndef Q2ATARI_UI_H
#define Q2ATARI_UI_H
#include <stdint.h>
#include <string>
#include "platform.h"

namespace ui {
enum { W = Q2_WIDTH, H = Q2_HEIGHT };
enum Size { SMALL, MEDIUM, LARGE };

/* Pocket Boy's frame (after Carbon-66's Q2-PSXEmu): dark greys, the chosen row in the 2600's
 * orange. */
constexpr uint32_t BLACK = 0x000000, WHITE = 0xffffff, GRAY = 0xa4a5ad,
                   DIM = 0x777777, BUTTON = 0x2a2b31, BUTTON_OFF = 0x1b1c20,
                   ROW = 0x24252b, ROW_ON = 0x9c4a1a, EDGE = 0xf0a040;

uint32_t *canvas();
/* Draw into another 375x320 buffer instead of the screen's canvas (NULL: back to it). */
void set_target(uint32_t *target);
void clear(uint32_t color);
void fill(int x, int y, int w, int h, uint32_t color);
/* Blend color over the area with alpha 0..256. */
void shade(int x, int y, int w, int h, uint32_t color, unsigned alpha);
uint32_t blend(uint32_t under, uint32_t over, unsigned alpha);
int text_width(const std::string &text, Size size);
int line_height(Size size);
/* Draws text from x, clipped to [left, right); returns the end x. */
int text(int x, int y, const std::string &text, uint32_t ink, Size size,
         int left = 0, int right = W);
/* Centred caption; text wider than the margins scrolls by offset px. */
void caption(int y, const std::string &text, uint32_t ink, Size size, int offset = 0,
             int edge = 18);
/* A text of the app's own (not a game's name) in width pixels at x: smaller when a translation is
 * too long for it (q2_lang.h). Returns the end x. */
int label(int x, int y, const std::string &text, uint32_t ink, Size size, int width, bool centred = false);
/* The same across the screen, centred. */
void message(int y, const std::string &text, uint32_t ink, Size size);
/* Text ellipsised with "..." to fit width. */
std::string fit(const std::string &text, Size size, int width);
void button(int x, int y, int w, int h, const std::string &label, bool enabled, bool focused);
void ellipsis(int x, int y, uint32_t ink);
/* Pocket Boy's marquee: pause, scroll to the end, pause, scroll back. */
int marquee(int overflow, unsigned elapsed_ms);
/* UTF-8 to the ASCII the masks cover; other characters become '?'. */
std::string ascii(const std::string &utf8);
}
#endif
