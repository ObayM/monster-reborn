/* The one line input box, for names and file names */
#pragma once
#include "std.h"

typedef struct TextInput {
    int32_t x;                  /* 0x00 */
    int32_t y;                  /* 0x04 */
    int32_t width;              /* 0x08 */
    int32_t height;             /* 0x0c */
    uint32_t color;             /* 0x10 */
    uint8_t active;             /* 0x14 */
    String text;                /* 0x18 */
    int32_t cursor;             /* 0x28 */
    int32_t blink;              /* 0x2c  the cursor shows below 0x80 */
    Vector cursor_x;            /* 0x30  int32_t, one per place the cursor can be */
    uint8_t sprite[0x80];       /* 0x40  TextSprite */
    uint8_t font[0x5c];         /* 0xc0 */
    uint8_t keyboard[0xa00];    /* 0x11c its frame count since a key was pressed is at 0x9fc */
} TextInput;
_Static_assert(sizeof(TextInput) == 0xb1c, "TextInput");
_Static_assert(offsetof(TextInput, cursor_x) == 0x30, "TextInput.cursor_x");
_Static_assert(offsetof(TextInput, keyboard) == 0x11c, "TextInput.keyboard");
