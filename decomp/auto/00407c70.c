#include "../decomp.h"

/* Processes a per-state machine step for an indexed game state entry */
GAME_FN(0x407c70, CDECLCALL, void, sub_407c70, (void)) {
    uint32_t d0 = GAME_VAR(uint32_t, Event_Current);
    uint32_t d4 = GAME_VAR(uint32_t, Event_Arg2);

    uint32_t b      = (d0 & 0xffff) >> 15;  /* esi: 0 or 1 */
    uint32_t ebxVal = d0 >> 16;             /* word at Event_Arg1 */
    uint32_t uVar7  = d4 & 0xffff;          /* word at Event_Arg2 (ecx) */
    uint32_t uVar5  = d4 >> 16;             /* word at Event_Arg3 (ebp) */

    uint32_t edx = b * 3;
    edx = edx * 9;
    edx <<= 1;
    edx -= b;
    edx <<= 4;
    edx += b;
    uint32_t eax = (ebxVal * 9) << 4;
    uint32_t edi = Place_Card + eax + edx * 4;

    if ((*(uint16_t *)edi & 0xfff) == 0) {
        uint32_t s = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = s & 0xffffbfff;
        return;
    }

    uint32_t st  = GAME_VAR(uint32_t, Command_State);
    uint32_t sel = st & 0x7f;

    if (sel == 0) {
        if (uVar5 != 0 && uVar7 == 0) {
            uint32_t byte6 = *(uint8_t *)(edi + 6);
            CALL(sub_403e10, b, 1 - (byte6 & 1));
            st = GAME_VAR(uint32_t, Command_State);
        }
        GAME_VAR(uint32_t, Command_State) = st ^ (((st + 1) ^ st) & 0x7f);
        return;
    }

    if (sel == 1) {
        uint32_t base  = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t entry = *(uint32_t *)(base + 0x132c);
        while (entry != *(uint32_t *)(base + 0x1330)) {
            uint32_t thisptr = *(uint32_t *)(entry + 4);
            uint32_t vtbl    = *(uint32_t *)thisptr;
            uint32_t r = CALL_THIS(((uint32_t *)vtbl)[1], (void *)thisptr);
            if ((r & 0xff) != 0) {
                return;
            }
            entry += 0x10;
        }

        uint32_t byte6   = *(uint8_t *)(edi + 6);
        uint32_t lowbyte = (uint32_t)(1 - (byte6 & 1)) & 0xff;
        uint32_t hi      = (((uint32_t)byte6 >> 1) & 1) ^ (uVar7 & 0xff);
        uint32_t arg     = (hi << 24) | (lowbyte << 16) | ((ebxVal & 0xff) << 8) | (b & 0xff);
        CALL(sub_40cd70, 1, arg);
        if (uVar5 != 0 && uVar7 != 0) {
            CALL(Place_SetFlag, b, ebxVal, 1, 1);
        }
        st = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = st ^ (((st + 1) ^ st) & 0x7f);
        return;
    }

    if (sel == 2) {
        uint16_t w   = *(uint16_t *)(edi + 6);
        uint32_t nb0 = (w & 1) ^ 1;
        uint32_t nb1 = (uint32_t)((w >> 1) & 1) ^ (uVar7 & 1);
        uint16_t nw  = (uint16_t)((w & 0xfffc) | nb0 | (nb1 << 1));
        *(uint16_t *)(edi + 6) = nw;
        if ((nw & 2) == 0 && uVar7 != 0) {
            CALL(Monster_ResetFaceDown, b, ebxVal);
        }
        uint32_t s = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = s & 0xffffbfff;
        return;
    }
}
