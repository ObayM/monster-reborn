#include "../types/duel.h"

/* named by Prohibition */
GAME_FN(0x56b440, CDECLCALL, uint32_t, Card_IsProhibited, (uint32_t id, uint32_t count)) {
    uint32_t player;
    if (count == 0) return 0;
    for (player = 0; (int32_t)player < 2; player++) {
        uint32_t link_base = 0x168;     /* the spell and field places, 0x48 entries of the link arrays per Place */
        uint32_t state_addr = ADDR(SpellPlace_State) + (player & 1) * 0x351 * 4;
        do {
            uint32_t kind = CALL(Card_Kind, (uint32_t)(GAME_VAR(uint16_t, state_addr - 0x8c) & 0xfff));
            if ((uint16_t)kind == KIND_PROHIBITION) {
                uint32_t state = GAME_VAR(uint32_t, state_addr);
                uint8_t flags = GAME_VAR(uint8_t, state_addr - 0x86);
                /* face up, not negated, not in use */
                if ((((uint32_t)(flags >> 1)) & ~(state >> 5) & ~(state >> 1) & 1) != 0) {
                    int32_t link;
                    for (link = 0; ; link++) {
                        uint32_t flat, from_addr, kind_addr, type;
                        if (link >= (int32_t)GAME_VAR(uint16_t, state_addr - 0x82)) return 1;
                        flat = link_base + (player & 1) * 0x6a2 + (uint32_t)link;
                        from_addr = ADDR(Place_LinkFrom) + flat * 2;
                        kind_addr = ADDR(Place_LinkKind) + flat * 2;
                        type = GAME_VAR(uint8_t, kind_addr) & 0xf;
                        if (type == LINK_PROHIBITED) {
                            if (CALL(Card_SameName, id, (uint32_t)GAME_VAR(uint16_t, from_addr)) == 0) break;
                            if ((int32_t)count < 0) return 1;
                        } else if (type == LINK_LASTING_MARK) {
                            uint32_t prohibition_id = CALL(Card_FromKind, KIND_PROHIBITION);
                            if (GAME_VAR(uint16_t, from_addr) == (uint16_t)prohibition_id) {
                                if ((uint32_t)GAME_VAR(uint8_t, kind_addr + 1) == count) break;
                            }
                        }
                    }
                }
            }
            link_base += 0x48;
            state_addr += 0x90;
        } while ((int32_t)link_base <= 0x2d0);
    }
    return 0;
}
