#include "../decomp.h"

/* runs one step of a scripted event object, dispatched on the global command word at 0xa55c8a */
typedef struct ScriptObj ScriptObj;
struct ScriptObj {
    uint16_t cmd;      /* 0x00 */
    uint16_t flags;    /* 0x02 */
    uint8_t  ctrl;     /* 0x04 */
    uint8_t  pad05;    /* 0x05 */
    uint16_t field06;  /* 0x06 */
    uint16_t slots[2]; /* 0x08 */
};
_Static_assert(offsetof(ScriptObj, flags) == 0x02 && offsetof(ScriptObj, ctrl) == 0x04 &&
               offsetof(ScriptObj, field06) == 0x06 && offsetof(ScriptObj, slots) == 0x08, "ScriptObj");

GAME_FN(0x587a90, CDECLCALL, uint16_t, Script_Run_587a90, (ScriptObj *p, uint32_t p2)) {
    if (p->ctrl & 4) return 0;

    uint16_t st = GAME_VAR(uint16_t, 0xa55c8a);
    uint32_t sw = (uint32_t)(st & 0xff) - 0x78;
    if (sw > 8) return 0;

    uint8_t *pb = (uint8_t *)p;

    switch (sw) {
    case 0:
        CALL_CDECL(0x5b9170, ((uint32_t)(uint16_t)(p->flags << 15) | 0x60), 0, 0, 0);
        return 0;

    case 1: {
        uint32_t m = (1u << (pb[0x0b] & 31)) | (1u << (pb[0x09] & 31)) | (1u << (pb[0x07] & 31));
        CALL_CDECL(0x576170, (uint32_t)(p->flags & 1), m);
        return 0x78;
    }

    case 2: {
        if ((st & 0xff00) < 0x200) {
            uint32_t u = st;
            do {
                CALL_CDECL(0x5747e0, (uint32_t)(p->flags & 1), (uint32_t)p->cmd,
                           (uint32_t)p->slots[(u & 0xffff) >> 8], 3);
                uint16_t now = GAME_VAR(uint16_t, 0xa55c8a);
                u = (((uint32_t)(now & 0xff00) + 0x100) ^ (uint32_t)(now & 0xff));
                GAME_VAR(uint16_t, 0xa55c8a) = (uint16_t)u;
            } while ((u & 0xff00) < 0x200);
        }
        return 0x79;
    }

    case 3: {
        if (0x1ff < (st & 0xff00)) {
            CALL_CDECL(0x579890);
            GAME_VAR(uint16_t, 0xa55c8a) = (uint16_t)(GAME_VAR(uint16_t, 0xa55c8a) & 0xff);
            return 0x7a;
        }
        uint32_t idx = (uint32_t)(st >> 8);
        uint32_t q = CALL_CDECL(0x56a030, (uint32_t)(p->flags & 1));
        uint32_t f = (uint32_t)(p->flags & 1);
        if (((((GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3) >> (f & 31)) & 1) == 0) {
            CALL_CDECL(0x40ccb0, idx + 1);
        } else {
            CALL_CDECL(0x5af5a0, f, (uint32_t)p->cmd, 0);
        }
        CALL_CDECL(0x5b9170, 0xf1, 10, 0, 0);
        uint32_t r = CALL_CDECL(0x40cab0);
        CALL_CDECL(0x5ada20, (uint32_t)(p->flags & 1), r, 0, 1, 0, 0xd, (uint32_t)(p->flags & 1));
        p->slots[idx] = (uint16_t)(((q & 0xff) << 8) | (uint32_t)(p->flags & 1));
        uint16_t now = GAME_VAR(uint16_t, 0xa55c8a);
        uint32_t u = (((uint32_t)(now & 0xff00) + 0x100) ^ (uint32_t)(now & 0xff));
        GAME_VAR(uint16_t, 0xa55c8a) = (uint16_t)u;
        return 0x7b;
    }

    case 4:
        CALL_CDECL(0x579810);
        CALL_CDECL(0x5754a0, (uint32_t)pb[6], (uint32_t)pb[7], (uint32_t)p->cmd);
        GAME_VAR(uint16_t, 0xa55c8a) = (uint16_t)(GAME_VAR(uint16_t, 0xa55c8a) & 0xff);
        return 0x7b;

    case 5: {
        uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)p->cmd);
        CALL_CDECL(0x40c940, (uint32_t)(p->flags & 1), 8, r & 0xffff, 0);
        return 0x7c;
    }

    case 6:
        CALL_CDECL(0x5bf800, 0x20);
        return 0x7d;

    case 7: {
        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) != 0) return 0x80;
        uint32_t r1 = CALL_CDECL(0x5aa440, 0xf0);
        uint32_t v5 = GAME_VAR(uint32_t, 0xa55044);
        if (r1 != 0) {
            uint32_t sum = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
            uint32_t r2 = CALL_CDECL(0x59dc50, p, GAME_VAR(uint32_t, 0xa55044), sum);
            if (r2 != 0) {
                uint32_t r3 = CALL_CDECL(0x5aa480);
                if (r3 != 0) {
                    CALL_CDECL(0x5b9170,
                               ((((uint32_t)p->flags << 15) & 0xffff) | 8),
                               GAME_VAR(uint32_t, 0xa55044) & 0xffff,
                               ((GAME_VAR(uint32_t, 0xa5504c) & 0xff) << 8) |
                                   (GAME_VAR(uint32_t, 0xa55048) & 0xff),
                               0);
                    p->field06 = (uint16_t)(((sum & 0xff) << 8) | (v5 & 0xff));
                    return 0x7e;
                }
            }
        }
        return 0x7f;
    }

    case 8: {
        uint32_t r = CALL_CDECL(0x59dd90, p, p2, 0);
        if (r != 0) {
            if (((((GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3) >> (p->flags & 1)) & 1) == 0) {
                CALL_CDECL(0x5bf800, 0x7c);
                return 0x7f;
            }
            uint32_t u = (GAME_VAR(uint32_t, 0xa57840) >> 11) & 7;
            uint32_t rr = CALL_CDECL(0x59dc50, p, (uint32_t)(p->flags & 1), u);
            while (rr == 0) {
                u = (u + 1) % 5;
                rr = CALL_CDECL(0x59dc50, p, (uint32_t)(p->flags & 1), u);
            }
            uint32_t v8 = (u & 0xff) << 8;
            CALL_CDECL(0x5b9170, (((uint32_t)p->flags << 15) | 8),
                       (uint32_t)(p->flags & 1), v8, 0);
            p->field06 = (uint16_t)((p->flags & 1) | v8);
            return 0x7c;
        }
        return 0;
    }
    }
    return 0;
}
