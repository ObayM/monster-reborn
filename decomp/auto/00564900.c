#include "../decomp.h"

/* Draws a text sprite: measures its text, sizes the target through a virtual call, then renders it
 * through a scratch TextImage (CanvasRef at 0x10, its Font at 0x1c, two extra fields at 0x68/0x6c) */
GAME_FN(0x564900, THISCALL, uint32_t, TextSprite_Draw, (uint32_t self)) {
    uint32_t image[0x20];
    uint32_t width, height;
    uint32_t vt;

    vt = FIELD(uint32_t, self, 0);
    if ((uint8_t)CALL_THIS(FIELD(uint32_t, vt, 0x3c), self) == 0) {
        CALL(Font_Measure, self + 0x80, &image[1], &image[2]);
        width = image[1];
        if (width == 0 || (height = image[2]) == 0) {
            height = 1;
            width = 1;
            image[2] = height;
            image[1] = width;
        }
        if (FIELD(uint8_t, self, 0xd4) != 0) {
            uint32_t swap = width;
            width = height;
            height = swap;
            image[1] = width;
            image[2] = height;
        }
        vt = FIELD(uint32_t, self, 0);
        if (CALL_THIS(FIELD(uint32_t, vt, 0x68), self, width, height, 0) != 0) {
            return 1;
        }
    }
    CALL(TextImage_Init, &image[4]);
    CALL(String_AssignSub, &image[8], self + 0x84, 0, String_NoPosition);
    FIELD(uint32_t, image, 0x30) = FIELD(uint32_t, self, 0x94);
    FIELD(uint32_t, image, 0x38) = FIELD(uint32_t, self, 0x9c);
    FIELD(uint32_t, image, 0x3c) = FIELD(uint32_t, self, 0xa0);
    FIELD(uint32_t, image, 0x34) = FIELD(uint32_t, self, 0x98);
    FIELD(uint32_t, image, 0x40) = FIELD(uint32_t, self, 0xa4);
    CALL(String_AssignSub, &image[0x11], self + 0xa8, 0, String_NoPosition);
    FIELD(uint32_t, image, 0x58) = FIELD(uint32_t, self, 0xbc);
    FIELD(uint32_t, image, 0x54) = FIELD(uint32_t, self, 0xb8);
    FIELD(uint8_t, image, 0x5e) = FIELD(uint8_t, self, 0xc2);
    FIELD(uint8_t, image, 0x5c) = FIELD(uint8_t, self, 0xc0);
    FIELD(uint32_t, image, 0x60) = FIELD(uint32_t, self, 0xc4);
    FIELD(uint8_t, image, 0x5d) = FIELD(uint8_t, self, 0xc1);
    FIELD(uint32_t, image, 0x68) = FIELD(uint32_t, self, 0xcc);
    FIELD(uint8_t, image, 0x0c) = FIELD(uint8_t, self, 0xd4);
    FIELD(uint32_t, image, 0x64) = FIELD(uint32_t, self, 0xc8);
    FIELD(uint32_t, image, 0x6c) = FIELD(uint32_t, self, 0xd0);
    CALL(TextImage_SetVertical, &image[4], FIELD(uint8_t, image, 0x0c));
    CALL(TextImage_Draw, &image[4]);
    CALL(Blit_DispatchByMode, self, &image[4], 0, 0, 0, 0, 0);
    FIELD(uint32_t, self, 0xd8) = 1;
    image[4] = ADDR(TextImage_Vtable);
    CALL(Font_Destruct, &image[7]);
    CALL(CanvasRef_Destruct, &image[4]);
    return 0;
}
