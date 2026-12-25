#include "../types/duel.h"

/* moves the pointer to where a place on the table is drawn */
GAME_FN(0x5bf230, THISCALL, uint32_t, Pointer_MoveTo, (uint32_t self, uint32_t player, uint32_t place, uint32_t index)) {
    uint32_t slots[7];      /* the glide object, the mouse's position, a zone's position, the hand's offset */
    uint32_t mouse = (uint32_t)Mouse_Object;
    uint32_t get_position = FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 4);
    uint64_t pos;

    slots[0] = Pointer_Object;
    CALL_THIS(get_position, mouse, &slots[2], &slots[1]);

    if (place - PLACE_HAND > 3) {
        pos = CALL64(Place_GetScreenPos, player, place, index);
    } else if (place == PLACE_HAND) {
        pos = CALL64(Place_GetZonePos, player, place, index);
        uint32_t x = (uint32_t)pos;
        uint32_t y = (uint32_t)(pos >> 32);
        slots[3] = x;
        uint32_t *offset = (uint32_t *)CALL_THIS(AT_Cursor_GetHandOffset, self, &slots[5], player);
        return CALL_THIS(AT_PointerGlide_StartIfKeysUsed, slots[0], offset[0] + x, y + offset[1]);
    } else if (place == PLACE_DECK) {
        pos = CALL64(Place_GetScreenPos, player, place, 0);
    } else {
        pos = CALL64(Place_GetScreenPos, player, place, 1);
    }
    return CALL_THIS(AT_PointerGlide_StartIfKeysUsed, slots[0], (uint32_t)pos, (uint32_t)(pos >> 32));
}
