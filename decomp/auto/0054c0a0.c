#include "../decomp.h"

typedef struct LocalRect LocalRect;
struct LocalRect {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
};
_Static_assert(offsetof(LocalRect, left) == 0 && offsetof(LocalRect, top) == 4 &&
               offsetof(LocalRect, right) == 8 && offsetof(LocalRect, bottom) == 0xc, "LocalRect");

/* initializes the scene/viewport, validates its dimensions, and updates the render targets */
GAME_FN(0x54c0a0, THISCALL, uint32_t, Movie_CreateFrame, (uint8_t *self))
{
    uint32_t objA_addr = FIELD(uint32_t, self, 0x1b0);
    uint8_t *objA = (uint8_t *)objA_addr;
    uint32_t vtA = FIELD(uint32_t, objA, 0x00);
    uint32_t fnA = FIELD(uint32_t, (uint8_t *)vtA, 0x00);
    CALL_STD(fnA, objA_addr, 0x5dea90, (uint32_t)(self + 0x1b4));

    uint32_t local[27];
    volatile uint32_t *zp = (volatile uint32_t *)local;
    int32_t i;
    for (i = 0; i < 27; ++i) {
        zp[i] = 0;
    }
    zp[0] = 0x6c;

    uint32_t objB_addr = FIELD(uint32_t, self, 0x1b4);
    uint8_t *objB = (uint8_t *)objB_addr;
    uint32_t vtB = FIELD(uint32_t, objB, 0x00);
    uint32_t fnB = FIELD(uint32_t, (uint8_t *)vtB, 0x24);
    CALL_STD(fnB, objB_addr, (uint32_t)local, 0, 0, 0);

    uint32_t val_ecx = zp[2];
    uint32_t val_eax = zp[3];
    FIELD(uint32_t, self, 0x17c) = val_eax;
    FIELD(uint32_t, self, 0x180) = val_ecx;

    volatile LocalRect rect;
    WIN32(SetRect, (uint32_t)&rect, 0, 0, val_eax, val_ecx);

    CALL(Surface_SetSystemMemory, (uint32_t)(self + 0x14), 1);

    int32_t w = (int32_t)((uint32_t)rect.right - (uint32_t)rect.left);
    if (w > 0) {
        int32_t h = (int32_t)((uint32_t)rect.bottom - (uint32_t)rect.top);
        if (h > 0) {
            uint8_t *sub14 = self + 0x14;
            uint32_t vt14 = FIELD(uint32_t, sub14, 0x00);
            uint32_t fn14 = FIELD(uint32_t, (uint8_t *)vt14, 0x68);
            CALL_THIS(fn14, (uint32_t)sub14, FIELD(uint32_t, self, 0x17c),
                      FIELD(uint32_t, self, 0x180), 0);

            uint32_t objOld_addr = FIELD(uint32_t, self, 0x1b4);
            uint8_t *objOld = (uint8_t *)objOld_addr;
            uint32_t savedVt = FIELD(uint32_t, objOld, 0x00);

            uint32_t r4ac = CALL(Surface_GetDirectDraw, (uint32_t)sub14);

            uint32_t objNew_addr = FIELD(uint32_t, self, 0x1b4);
            uint32_t fnOuter = FIELD(uint32_t, (uint8_t *)savedVt, 0x34);
            CALL_STD(fnOuter, objNew_addr, r4ac, (uint32_t)&rect, 1,
                     (uint32_t)(self + 0x1b8));

            CALL(Canvas_SetUseDib, FIELD(uint32_t, self, 0x11c), 1);

            uint8_t *sub114 = self + 0x114;
            uint32_t a2 = FIELD(uint32_t, self, 0x180);
            uint32_t vt114 = FIELD(uint32_t, sub114, 0x00);
            uint32_t a1 = FIELD(uint32_t, self, 0x17c);
            uint32_t fn114 = FIELD(uint32_t, (uint8_t *)vt114, 0x68);
            CALL_THIS(fn114, (uint32_t)sub114, a1, a2, 0);

            FIELD(uint8_t, self, 0x120) = 1;
            FIELD(uint8_t, self, 0x194) = 1;
            return 0;
        }
    }

    FIELD(uint8_t, self, 0x194) = 0;
    FIELD(uint8_t, self, 0x120) = 0;
    return 0;
}
