#include "../decomp.h"

/* dispatches a menu/input action based on a global mode byte; returns a status code (0 / 0x78 / 0x7e / 0x7f) */
typedef struct {
    uint16_t word0; /* 0x00 */
    uint16_t word2; /* 0x02 */
    uint8_t  byte4; /* 0x04 */
} MenuParam_590080;
_Static_assert(offsetof(MenuParam_590080, word2) == 2, "MenuParam_590080");
_Static_assert(offsetof(MenuParam_590080, byte4) == 4, "MenuParam_590080");

GAME_FN(0x590080, CDECLCALL, uint16_t, sub_590080, (MenuParam_590080 *p)) {
    uint32_t mode;

    if ((GAME_VAR(uint8_t, 0xa577fa) & 0x0e) != 0x0a) {
        if (p->byte4 & 4)
            return 0;
        CALL_CDECL(0x579790, p->word2 & 1, (uint32_t)p->word0, 3);
        return 0;
    }

    mode = GAME_VAR(uint8_t, 0xa55c8a);
    if (mode == 0x7e) {
        uint32_t u = CALL_CDECL(0x40cab0);
        CALL_CDECL(0x575d50, p, p->word2 & 1, u);
        return 0x78;
    }
    if (mode == 0x7f) {
        uint32_t card = CALL_CDECL(0x4022e0, (uint32_t)p->word0) & 0xffff;
        CALL_CDECL(0x40c940, p->word2 & 1, 6, card, 0);
        return 0x7e;
    }
    if (mode == 0x80) {
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)p->word0);
        uint32_t sel = CALL_CDECL(0x599e30, p->word2 & 1, id, 0);
        if (sel == 0)
            return 0;
        if (((((uint32_t)GAME_VAR(uint8_t, 0xa54e5c)) >> 1) >> (p->word2 & 1)) & 1) {
            CALL_CDECL(0x5af5a0, p->word2 & 1, (uint32_t)p->word0, 0);
            return 0x7e;
        }
        CALL_CDECL(0x5bf800, 0x4d);
        return 0x7f;
    }
    return 0;
}
