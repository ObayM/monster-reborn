#include "../decomp.h"

/* takes the card at the given position out of the graveyard and shifts the ones behind it down */
GAME_FN(0x56c7c0, CDECLCALL, uint32_t, Grave_TakeAt, (uint32_t player, int32_t index, uint32_t *out)) {
    uint32_t owner = player & 1u;
    uint8_t *count_ptr = (uint8_t *)(ADDR(Player_GraveCount) + owner * 0xd44u);
    uint32_t count = (uint32_t)*count_ptr;

    if (index >= (int32_t)count) {
        return 0;
    }

    uint32_t entry_addr = ADDR(Player_Grave) + owner * 0xd44u + 4u * (uint32_t)index;
    CALL(Card_Copy, out, (uint32_t *)entry_addr);

    /* the word holds the grave and the fusion count: only the grave byte is counted down */
    uint16_t old_counts = *(uint16_t *)count_ptr;
    uint32_t grave_byte = (uint32_t)(uint8_t)old_counts;
    uint32_t delta = ((grave_byte - 1u) & 0xffu) ^ grave_byte;
    uint16_t new_counts = (uint16_t)((uint32_t)old_counts ^ delta);
    *(uint16_t *)count_ptr = new_counts;
    uint32_t remaining = (uint32_t)(uint8_t)new_counts;

    if (index >= (int32_t)remaining) {
        return 1;
    }

    int32_t shift = index;
    uint32_t slot_addr = entry_addr;
    for (;;) {
        CALL(Card_Copy, (uint32_t *)slot_addr, (uint32_t *)(slot_addr + 4u));
        uint32_t count_now = (uint32_t)*count_ptr;
        shift++;
        slot_addr += 4u;
        if (!(shift < (int32_t)count_now)) {
            break;
        }
    }

    return 1;
}
