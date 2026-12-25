#include "../decomp.h"

GAME_FN(0x59d240, CDECLCALL, void, Field_RunForcedRequisition, (uint32_t player)) {
    if (!CALL(Field_CountActive, player, 0x476))
        return;
    uint32_t base = ADDR(SpellPlace_State) + (player & 1) * 0x351 * 4;
    uint32_t slot;
    for (slot = 5; (int32_t)slot <= 10; slot++, base += 0x90) {
        uint32_t v = GAME_VAR(uint32_t, base - 0x8c);
        uint32_t id = v & 0xfff;
        uint32_t r = CALL(Card_Kind, id);
        if ((uint16_t)r != 0x476)
            continue;
        uint32_t f = GAME_VAR(uint32_t, base);
        uint32_t b = GAME_VAR(uint8_t, base - 0x86);
        if ((((b >> 1) & ~(f >> 5) & ~(f >> 1)) & 1) == 0)
            continue;
        uint32_t mask = player ? 0x8000u : 0u;
        if ((f & 0x10) == 0) {
            CALL(Place_ChangeFlag, player, slot, 4, 1);
            CALL(Event_Post, mask | 0x88, slot, 0, 0);
            uint32_t v2 = GAME_VAR(uint32_t, base - 0x8c);
            uint32_t a2 = ((v2 >> 12) & 1) + ((v2 >> 24) & 0x7f) * 2;
            uint32_t a1 = (((slot & 0x1f) | (player << 15) | 0x3c20) << 16) | id;
            CALL(Effect_Queue, a1, a2, player & 0xff);
        } else {
            CALL(Event_Post, mask | 0x88, slot, 1, 1);
        }
    }
}
