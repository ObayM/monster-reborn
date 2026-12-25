#include "../decomp.h"

/* scans per-card tables for matching card ids and dispatches event records to callbacks */
GAME_FN(0x59d370, CDECLCALL, void, Card_DispatchEvent, (uint32_t param_1, uint32_t param_2))
{
    uint32_t a = param_1 & 1u;
    uint32_t idx = param_2 * 0x90u + a * 0xd44u;

    if ((uint16_t)CALL(Card_Kind, (*(uint16_t *)(uintptr_t)(Place_Card + idx)) & 0xfffu) != 0x48a)
        return;

    uint32_t intid = CALL(Card_FromKind, 0x48au) & 0xffffu;
    uint32_t pair = ((param_2 & 0xffu) << 8) | (param_1 & 0xffu);

    uint32_t sVar2 = 0;
    uint32_t cnt = *(uint16_t *)(uintptr_t)(Place_LinkCount + idx);
    if ((int32_t)cnt > 0) {
        uint32_t i = 0;
        do {
            if ((*(uint8_t *)(uintptr_t)(Place_LinkKind + idx + 2u * i) & 0xfu) == 9u) {
                sVar2 = *(uint16_t *)(uintptr_t)(Place_LinkFrom + idx + 2u * i);
                break;
            }
            i++;
        } while ((int32_t)i < (int32_t)cnt);
    }

    CALL(Place_PostMarkDrop, param_1, param_2, intid, 1u);

    for (uint32_t b = 0; b < 2; b++) {
        uint32_t base = Place_Card + b * 0xd44u;
        for (int k = 0; k < 11; k++) {
            uint32_t e = base + (uint32_t)k * 0x90u;
            uint32_t cid = (*(uint16_t *)(uintptr_t)e) & 0xfffu;
            if (CALL(Card_SameName, cid, sVar2) != 0) {
                uint32_t v = *(uint32_t *)(uintptr_t)e;
                uint32_t cl = (uint8_t)((((v >> 24) & 0x7fu) << 1) + ((v >> 12) & 1u));
                CALL(Event_Post_Flag, param_1, intid, pair, (cl << 8) | 0xbu);
            }
        }
    }

    if ((uint16_t)CALL(Card_Kind, sVar2) != 0x2fa)
        return;

    for (uint32_t c = 0; c < 2; c++) {
        uint32_t base = c * 0xd44u;
        if (*(volatile uint16_t *)(uintptr_t)(Player_MarkCount + base) == 0)
            continue;
        uint32_t i = 0;
        do {
            uint32_t e = Player_MarkKind + base + 2u * i;
            if ((*(uint8_t *)(uintptr_t)e & 0xfu) == 0xdu &&
                *(uint16_t *)(uintptr_t)(e - 0x40u) == sVar2) {
                uint32_t out = ((uint32_t)*(uint8_t *)(uintptr_t)(e + 1u) << 8) | 0xbu;
                CALL(Event_Post_Flag, param_1, intid, pair, out);
            }
            i++;
        } while ((int32_t)i < (int32_t)*(volatile uint16_t *)(uintptr_t)(Player_MarkCount + base));
    }
}
