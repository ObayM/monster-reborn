#include "../decomp.h"

/* append a value returned by Hand_GetCardPos to the player's vector of 8-byte hand positions, growing it if needed */
GAME_FN(0x45c640, CDECLCALL, void, Hand_AddCardPos, (uint32_t player)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *positions = (uint8_t *)(ADDR(Hand_Positions) + (player << 4));
    uint32_t card_count, first, last, capacity, old_last, growth, unclamped_size, new_first, dest, src, old_first, fill_count;
    uint64_t pos;

    card_count = *(uint32_t *)(ADDR(Hand_CardCount) + player * 4);
    card_count += 1;
    *(uint32_t *)(ADDR(Hand_CardCount) + player * 4) = card_count;
    CALL(Hand_SetCardCount, player, card_count);
    pos = CALL64(Hand_GetCardPos, player, *(uint32_t *)(ADDR(Hand_CardCount) + player * 4) - 1);
    FIELD(uint32_t, frame, 0x10) = (uint32_t)pos;
    FIELD(uint32_t, frame, 0x14) = (uint32_t)(pos >> 32);

    last = FIELD(uint32_t, positions, 8);
    capacity = FIELD(uint32_t, positions, 0xc);
    old_last = last;

    if ((uint32_t)(((int32_t)(capacity - last)) >> 3) >= 1) {
        CALL_THIS(AT_Vector8_CopyRange, positions, old_last, last, old_last + 8);
        last = FIELD(uint32_t, positions, 8);
        fill_count = (uint32_t)(1 - (((int32_t)(last - old_last)) >> 3));
        CALL_THIS(AT_Vector8_FillCopy, positions, last, fill_count, (uint32_t)(frame + 0x10));
        last = FIELD(uint32_t, positions, 8);
        if (old_last != last) {
            do {
                FIELD(uint32_t, old_last, 0) = FIELD(uint32_t, frame, 0x10);
                FIELD(uint32_t, old_last, 4) = FIELD(uint32_t, frame, 0x14);
                old_last += 8;
            } while (old_last != last);
            last = FIELD(uint32_t, positions, 8);
        }
        FIELD(uint32_t, positions, 8) = last + 8;
        return;
    }

    first = FIELD(uint32_t, positions, 4);
    if (first == 0 || (uint32_t)(((int32_t)(last - first)) >> 3) <= 1)
        growth = 1;
    else
        growth = (uint32_t)(((int32_t)(last - first)) >> 3);

    if (first == 0)
        unclamped_size = 0;
    else
        unclamped_size = (uint32_t)(((int32_t)(last - first)) >> 3);

    unclamped_size += growth;
    FIELD(uint32_t, frame, 0xc) = unclamped_size;
    growth = ((int32_t)unclamped_size < 0) ? 0 : unclamped_size;
    new_first = CALL(Mem_Alloc, growth * 8);
    dest = new_first;
    src = FIELD(uint32_t, positions, 4);
    while (src != old_last) {
        CALL(ComMap_CopyPair, dest, src);
        src += 8;
        dest += 8;
    }
    CALL_THIS(AT_Vector8_FillCopy, positions, dest, 1, (uint32_t)(frame + 0x10));
    dest += 8;
    CALL_THIS(AT_Vector8_CopyRange, positions, old_last, FIELD(uint32_t, positions, 8), dest);
    CALL_THIS(AT_Vector8_DestroyNothing, positions, FIELD(uint32_t, positions, 4), FIELD(uint32_t, positions, 8));
    CALL(Mem_Free, FIELD(uint32_t, positions, 4));
    old_first = FIELD(uint32_t, positions, 4);
    FIELD(uint32_t, positions, 0xc) = new_first + FIELD(uint32_t, frame, 0xc) * 8;
    if (old_first == 0) {
        FIELD(uint32_t, positions, 4) = new_first;
        FIELD(uint32_t, positions, 8) = new_first + 8;
    } else {
        uint32_t old_size = (uint32_t)(((int32_t)(FIELD(uint32_t, positions, 8) - old_first)) >> 3);
        FIELD(uint32_t, positions, 4) = new_first;
        FIELD(uint32_t, positions, 8) = new_first + old_size * 8 + 8;
    }
}
