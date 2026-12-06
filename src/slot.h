/* SPDX-License-Identifier: GPL-2.0-or-later
 * Cartridges and the cartridge insert, Pocket Boy's (github.com/lampsonlnguyen/q2-boy): Cover
 * Flow shows each game as an Atari 2600 cartridge with its cover as the label, and playing one
 * turns the cartridge round and drops it into the console before the game starts. The scene is
 * art/slot-a26.q2s (made by tools/make-slot-scene.py from a render of the console); without it,
 * plain covers. */
#ifndef Q2ATARI_SLOT_H
#define Q2ATARI_SLOT_H
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    /* text into target (Q2_WIDTH x Q2_HEIGHT, 0xRRGGBB); size 16, 20 or 24 */
    void (*text)(uint32_t *target, int x, int y, const char *s, uint32_t ink, int size);
    int (*text_width)(const char *s, int size);
    /* drain input: true when a press asks to skip */
    bool (*pump)(void);
} SlotHost;

/* Reads dir/slot-a26.q2s, unless a scene is already read. */
void slot_open(const char *dir, const SlotHost *host);
bool slot_ready(void);
/* A game's cartridge for Cover Flow, at most 140x116: art (0xAARRGGBB, w x h) as its label when
 * has_art, else a label with the title. out holds 140 x 116 pixels. */
void slot_dress(const uint32_t *art, unsigned w, unsigned h, bool has_art, const char *title,
                uint32_t *out, unsigned *out_w, unsigned *out_h);
/* Plays the insert over what the screen shows now. cover_rect: {x, y, w, h} of the cartridge in
 * the middle of Cover Flow, where it starts; NULL starts it above the screen. Leaves the last
 * frame (the cartridge in, the light on, "Loading...") on the screen. */
void slot_play(const uint32_t *art, unsigned w, unsigned h, bool has_art, const char *title,
               const int *cover_rect);

#ifdef __cplusplus
}
#endif
#endif
