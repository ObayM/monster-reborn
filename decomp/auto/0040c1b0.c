#include "../decomp.h"

/* updates a card slot's state and clears bit 14 of the global flag word */
GAME_FN(0x40c1b0, CDECLCALL, uint32_t, sub_40c1b0, (void)) {
    uint32_t cfg = GAME_VAR(uint32_t, Event_Current);
    uint32_t sel = (cfg & 0xffff) >> 15;
    uint32_t b2 = (cfg >> 16) & 0xff;
    uint32_t b3 = (cfg >> 24) & 0xff;
    uint32_t raw = GAME_VAR(uint16_t, Event_Arg2);
    uint32_t cardId = (uint16_t)CALL(Card_FromKind, raw);
    uint32_t *entry = (uint32_t *)CALL(Slot_GetEntry, sel, b2, b3);

    if (entry != NULL) {
        uint32_t *vtbl = (uint32_t *)*entry;
        CALL_THIS(vtbl[4], entry, cardId);

        uint32_t *state = (uint32_t *)CALL(Card_At, sel, b2, b3);
        uint32_t old = *state;
        uint32_t next = (old ^ cardId) & 0xfff;
        next ^= old;
        *state = next;
    }

    uint32_t flags = GAME_VAR(uint32_t, Command_State) & 0xffffbfff;
    GAME_VAR(uint32_t, Command_State) = flags;
    return flags;
}
