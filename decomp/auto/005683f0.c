#include "../decomp.h"

/* checks whether a card id (and a mode value) falls in a hardcoded set of card ids */
GAME_FN(0x5683f0, CDECLCALL, uint32_t, Card_CheckIdSet_5683f0, (uint32_t card, uint32_t mode)) {
    uint32_t id = CALL_CDECL(0x4022e0, card) & 0xffff;

    if (id > 0x5f5) {
        if (id == 0x5fb) return 1;
    } else {
        if (id == 0x5f5) return 1;
        if (id >= 0x404) {
            if (id <= 0x406) return 1;
            if (id == 0x529) return 1;
        }
    }

    switch (mode) {
    case 0xd:
        id = CALL_CDECL(0x4022e0, card) & 0xffff;
        if (id < 0x172) return 0;
        if (id <= 0x174) return 1;
        return id == 0x5ff;
    case 0xe:
        id = CALL_CDECL(0x4022e0, card) & 0xffff;
        if (id == 0x474 || id == 0x49b || id == 0x518) return 1;
        return 0;
    case 0x13:
        id = CALL_CDECL(0x4022e0, card) & 0xffff;
        if (id > 0x49a) {
            if (id > 0x522) {
                if (id == 0x587) return 1;
                if (id == 0x5fe) return 1;
                return 0;
            }
            if (id == 0x522) return 1;
            if (id >= 0x4b3) {
                if (id <= 0x4b4) return 1;
                if (id == 0x4dc) return 1;
                return 0;
            }
            return 0;
        }
        if (id == 0x49a) return 1;
        if (id > 0x3f8) {
            if (id < 0x433) return 0;
            if (id <= 0x434) return 1;
            if (id == 0x43a) return 1;
            return 0;
        }
        if (id >= 0x3f7) return 1;
        if (id == 0x28a || id == 0x291 || id == 0x2b0) return 1;
        return 0;
    case 0x15:
        id = CALL_CDECL(0x4022e0, card) & 0xffff;
        if (id == 0x3b6) return 1;
        return id == 0x515;
    default:
        return 0;
    }
}
