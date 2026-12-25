#include "../decomp.h"

/* costs 2000 when the card was taken with Graverobber */
GAME_FN(0x575a10, CDECLCALL, void, Hand_Use, (uint32_t param_1, int32_t param_2)) {
    uint32_t *puVar1;
    uint32_t v;
    uint32_t idx;
    uint32_t r;
    uint32_t id;

    if (param_2 < 0) return;

    puVar1 = (uint32_t *)CALL(Card_At, param_1, 0xb, (uint32_t)param_2);
    CALL(Hand_Remove, param_1, (uint32_t)param_2, (uint32_t)puVar1, 0);

    v = *puVar1;
    idx = ((v >> 0xc) & 1) + ((v >> 0x18) & 0x7f) * 2;

    r = CALL(Player_FindStolenCard, param_1, idx);
    if (r != 0) {
        id = CALL(Card_FromKind, 0x443);
        CALL(Event_ShowCard, param_1, id);
        CALL(Player_TakeDamage, param_1, 2000);
    }
}
