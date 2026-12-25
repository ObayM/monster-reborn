#include "../decomp.h"

/* validates a slot descriptor against the bank/index table, posts events, reports 0 in AX */
typedef struct {
    uint16_t word0;   /* 0x00 */
    uint16_t word1;   /* 0x02 */
    uint8_t  flags;   /* 0x04 */
} SlotEntry_584040;
_Static_assert(offsetof(SlotEntry_584040, word1) == 2, "word1");
_Static_assert(offsetof(SlotEntry_584040, flags) == 4, "flags");

GAME_FN(0x584040, CDECLCALL, uint16_t, Run_CastleOfDarkIllusions, (SlotEntry_584040 *e)) {
    uint16_t v;
    uint32_t bank, idx, off, eax, b, i;

    if (e->flags & 4)
        return 0;

    v = e->word1;
    bank = (uint32_t)v & 1u;
    idx = ((uint32_t)v >> 1) & 0x1fu;
    off = bank * 0xd44u + idx * 0x90u;

    if ((*(uint32_t *)(uintptr_t)(ADDR(Place_Card) + off) & 0xfffu) != (uint32_t)e->word0)
        return 0;
    if ((*(uint8_t *)(uintptr_t)(ADDR(Place_Flags) + off) & 2u) == 0)
        return 0;

    CALL(Event_Post, ((uint32_t)v << 15) | 0x94u, ((uint32_t)v >> 1) & 0x1fu, 0u, 0u);

    eax = 0;
    for (b = 0; b < 2; b++) {
        eax = b;
        for (i = 0; i < 5; i++) {
            uint32_t base = ADDR(Place_Card) + b * 0xd44u + i * 0x90u;
            if ((*(uint32_t *)(uintptr_t)base & 0xfffu) != 0u &&
                (*(uint8_t *)(uintptr_t)(base + 6u) & 2u) != 0u) {
                uint32_t r = CALL(Monster_Race, b, i);
                eax = r;
                if ((uint16_t)r == 2) {
                    uint16_t v2 = e->word1;
                    uint32_t a1 = (uint32_t)v2 & 1u;
                    uint32_t a2 = ((((uint32_t)v2 >> 1) & 0x1fu) << 8) | ((uint32_t)v2 & 1u);
                    uint32_t a3 = (i << 8) | b;
                    eax = CALL(Event_AddLink, a1, a2, a3, 6u);
                }
            }
        }
    }
    return eax & 0xffff0000u;
}
