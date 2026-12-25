#include "../decomp.h"

GAME_FN(0x5b53e0, CDECLCALL, uint32_t, Cpu_WantsPrematureBurial, (uint8_t *card)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t r = (int32_t)CALL(Cpu_PickCard,
                                    *(volatile uint8_t *)(card + 2) & 1,
                                    (uint32_t)*(uint16_t *)card, 0u);
    if (r < 0) return 0;

    uint32_t entry = CALL(Table_GetEntry);
    uint32_t skip = 1 - (*(volatile uint8_t *)(card + 2) & 1);
    uint32_t id = *(uint32_t *)entry & 0xfff;

    CALL(Field_GetBestStats, skip, (uint32_t)(frame + 0x10), (uint32_t)(frame + 0x8), 1u);

    if ((uint16_t)CALL(Card_Attack, id) > 0x6a4) {
        int32_t a = *(int32_t *)(frame + 0x10);
        int32_t b = *(int32_t *)(frame + 0x8);
        int32_t mx = (a > b) ? a : b;
        uint32_t v = CALL(Card_Attack, id) & 0xffff;
        if ((int32_t)v > mx) return 1;
    }
    if ((uint16_t)CALL(Card_Frame, id) == 1) {
        if (CALL(Card_HasFlipEffect, id, 0xffffffffu) == 0) return 1;
    }
    return 0;
}
