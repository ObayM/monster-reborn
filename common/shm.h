/* Shared memory block between the 32-bit game core and the 64-bit SDL frontend. */
#pragma once
#include <stdint.h>
#define YGO_SHM_MAGIC 0x314f4759u
#define YGO_W 800
#define YGO_H 600
#define YGO_AUDIO_FRAMES 16384   /* ring size in stereo frames, 44100 Hz s16 */
#define YGO_IN_EVENTS 1024
enum { YEV_MOUSE_MOVE = 1, YEV_MOUSE_BUTTON, YEV_KEY, YEV_CLOSE };
struct ygo_event { uint32_t type; int32_t a, b, c; };
struct ygo_shm {
    uint32_t magic;
    volatile uint32_t frame_seq;       /* bumped by core after writing pixels */
    volatile uint32_t cursor_visible;
    volatile uint32_t core_exited;
    volatile uint32_t in_head, in_tail;   /* frontend writes tail, core reads head */
    struct ygo_event in[YGO_IN_EVENTS];
    volatile uint32_t au_write, au_read;  /* core writes, frontend reads (frame indices, free running) */
    int16_t audio[YGO_AUDIO_FRAMES * 2];
    uint32_t pixels[YGO_W * YGO_H];       /* XRGB8888 */
};
