#include "../decomp.h"

/* per-frame state-machine handler for card/table effects (4-phase state in a global byte) */
static uint32_t stateStep_5a1f30(void) {
    uint32_t st = GAME_VAR(uint32_t, Duel_PhaseStep);
    uint8_t lo = (uint8_t)st;
    uint32_t x = ((st + 1) ^ lo) & 0xff;
    uint16_t w = GAME_VAR(uint16_t, Duel_PhaseStep);
    GAME_VAR(uint16_t, Duel_PhaseStep) = (uint16_t)(w ^ (uint16_t)x);
    return 0;
}

GAME_FN(0x5a1f30, CDECLCALL, uint32_t, BattleStep_Declare, (uint32_t param_1)) {
    uint32_t st = GAME_VAR(uint32_t, Duel_PhaseStep);
    uint32_t ebx = (GAME_VAR(uint32_t, Battle_State) >> 1) & 1;
    uint32_t sel = st & 0xff;

    switch (sel) {
    case 0:
        CALL(Battle_RememberTargets);
        return stateStep_5a1f30();

    case 1:
        if (CALL(Field_CountActiveBoth, 0x602) != 0) {
            uint32_t g = GAME_VAR(uint32_t, Battle_State);
            uint32_t row = (g >> 8) & 7;
            uint32_t p = param_1 & 1;
            uint32_t D = *(const volatile uint32_t *)(uintptr_t)(Place_Card + 0x90 * row + 0xd44 * p);
            uint32_t dl = ((((D >> 24) & 0x7f) << 1) + ((D >> 12) & 1)) & 0xff;
            uint32_t packed = (dl << 8) | 3;
            uint32_t r = CALL(Card_FromKind, 0x602, packed);
            CALL(Dispatch_579790, param_1, r, packed);
        }
        return stateStep_5a1f30();

    case 2: {
        uint32_t uv = 1 - param_1;
        uint32_t base = (uv & 1) * 0xd44;
        uint32_t local = 5;
        uint32_t off = 0x2d0;
        do {
            uint32_t id = (uint32_t)*(const volatile uint16_t *)(uintptr_t)(Place_Card + base + off) & 0xfff;
            uint32_t r = CALL(Card_Kind, id);
            if ((uint16_t)r == 0x44b) {
                uint32_t e = *(const volatile uint32_t *)(uintptr_t)(Place_State + base + off);
                uint8_t b = *(const volatile uint8_t *)(uintptr_t)(Place_Flags + base + off);
                if ((((uint32_t)(b >> 1) & ~(e >> 5) & ~(e >> 1)) & 1) != 0) {
                    uint32_t g = GAME_VAR(uint32_t, Battle_State);
                    int32_t fr = (int32_t)CALL(Place_FindLink, param_1, (g >> 8) & 7, uv, local);
                    if (fr < 0) {
                        uint32_t id2 = (uint32_t)*(const volatile uint16_t *)(uintptr_t)(Place_Card + base + off) & 0xfff;
                        CALL(Event_ShowEffect, uv, id2, local);
                        uint32_t b1 = GAME_VAR(uint8_t, Battle_Places);
                        uint32_t a2 = (local << 8) | (uv & 0xff);
                        uint32_t a3 = ((b1 & 7) << 8) | (param_1 & 0xff);
                        CALL(Event_Post_Flag, uv, a2, a3, 6);
                    }
                }
            }
            off += 0x90;
            local++;
        } while (off < 0x5a0);
        return stateStep_5a1f30();
    }

    case 3: {
        if (CALL(Battle_CheckTargets, param_1) != 0)
            return 0;
        CALL(Duel_ChangeFlag, 1, 1);
        {
            uint32_t r = CALL(Field_CountActive, ebx, 0x590);
            if (r != 0) {
                uint32_t edi = SpellPlace_Card + 0xd44 * (ebx & 1);
                uint32_t ebp;
                for (ebp = 5; ebp < 10; ebp++) {
                    uint32_t id = (uint32_t)*(const volatile uint16_t *)(uintptr_t)edi & 0xfff;
                    uint32_t cr = CALL(Card_Kind, id);
                    if ((uint16_t)cr == 0x590) {
                        uint32_t e = *(const volatile uint32_t *)(uintptr_t)(edi + 0x8c);
                        uint8_t b = *(const volatile uint8_t *)(uintptr_t)(edi + 6);
                        if ((((uint32_t)(b >> 1) & ~(e >> 5) & ~(e >> 1)) & 1) != 0) {
                            uint32_t g = GAME_VAR(uint32_t, Battle_State);
                            uint32_t D = *(const volatile uint32_t *)(uintptr_t)edi;
                            uint32_t a3 = (((g >> 11) & 7) << 24) | ((ebx & 1) << 16) | (((g >> 8) & 7) << 8) | (param_1 & 0xff);
                            uint32_t a2 = ((D >> 12) & 1) | (((D >> 24) & 0x7f) << 1);
                            uint32_t a1 = ((((ebp & 0x1f) | (ebx << 15) | 0x2420) << 16) | (D & 0xfff));
                            CALL(Effect_Queue, a1, a2, a3);
                        }
                    }
                    edi += 0x90;
                }
            }
        }
        {
            uint32_t g = GAME_VAR(uint32_t, Battle_State);
            uint32_t a3 = (((g >> 11) & 7) << 24) | ((ebx & 1) << 16) | (((g >> 8) & 7) << 8) | (param_1 & 0xff);
            uint32_t p1 = (uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1;
            CALL(Trigger_Post, p1, 0x12, a3);
        }
        return stateStep_5a1f30();
    }

    default: {
        uint32_t r = CALL(Battle_CheckTargets, param_1);
        return (r == 0) ? 1 : 0;
    }
    }
}
