/* Single pixels as the software blitters see them, one "this" per pixel */
#pragma once
#include "../decomp.h"

typedef struct Pixel24 { uint8_t c[3]; } Pixel24;
typedef struct Pixel32 { uint8_t c[3]; uint8_t alpha; } Pixel32;
/* a 16-bit pixel with a 4-bit alpha beside it */
typedef struct Pixel16A { uint16_t color; uint8_t alpha; uint8_t unknown_3; } Pixel16A;
/* two 16-bit pixels done at once */
typedef struct PixelPair { uint16_t first, second; } PixelPair;
_Static_assert(sizeof(Pixel24) == 3 && sizeof(Pixel16A) == 4 && sizeof(PixelPair) == 4, "pixels");

/* the "this" of the Tinted routines: how strong the source is, and for the keyed ones the color left out */
typedef struct Tint {
    uint32_t level;         /* 0x00 */
    uint32_t key;           /* 0x04 */
} Tint;
/* of the MixTwoAlphas routines on color keyed sources */
typedef struct KeyedLevels {
    uint32_t key;           /* 0x00 */
    uint32_t level;         /* 0x04 */
    uint32_t level2;        /* 0x08 */
} KeyedLevels;
_Static_assert(sizeof(Tint) == 8 && sizeof(KeyedLevels) == 12, "Tint");
