#include "../decomp.h"

typedef struct Unk58de30 {
    uint16_t w0;   /* 0x00 */
    uint8_t  b2;   /* 0x02 */
    uint8_t  b3;   /* 0x03 */
    uint8_t  b4;   /* 0x04 */
} Unk58de30;
_Static_assert(offsetof(Unk58de30, w0) == 0 &&
               offsetof(Unk58de30, b2) == 2 &&
               offsetof(Unk58de30, b4) == 4, "Unk58de30");

/* conditionally posts an event based on a table entry selected by a per-player word */
GAME_FN(0x58de30, CDECLCALL, uint32_t, Event_PostFromTable_58de30, (Unk58de30 *p)) {
    uint32_t eax;

    if ((p->b4 & 4) == 0) {
        uint32_t sel = (uint32_t)GAME_VAR(uint8_t, 0xa577fa) & 1u;
        uint16_t w = *(uint16_t *)(0xa57854u - (sel << 4));
        uint32_t val = *(uint32_t *)(0xa55d74u
                          + (((uint32_t)((w >> 1) & 7)) * 0x90u)
                          + (((uint32_t)(w & 1)) * 0xD44u));

        if ((val & 0xfff) != 0) {
            uint32_t arg1 = (uint32_t)(p->b2 & 1);
            uint32_t arg2 = (uint32_t)p->w0;
            uint32_t arg3 = ((((uint32_t)w >> 1) & 7u) << 8) | (uint32_t)(w & 1u);
            eax = CALL_CDECL(0x5747e0, arg1, arg2, arg3, 3);
        } else {
            eax = val;
        }
    } else {
        eax = (uint32_t)p->b4;
    }

    return eax & 0xffff0000u;
}
