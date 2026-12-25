#include "../decomp.h"

/* one x,y pair in a player's hand position list */
typedef struct { uint32_t x, y; } HandPos;

/* the std::vector of HandPos the game keeps for each player */
typedef struct {
    uint8_t alloc;
    uint32_t first, last, end;
} HandPosVec;

/* append a value returned by Hand_GetCardPos to the player's vector of 8-byte hand positions, growing it if needed */
GAME_FN(0x45c640, CDECLCALL, void, Hand_AddCardPos, (uint32_t player)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    HandPosVec *positions = (HandPosVec *)(ADDR(Hand_Positions) + player * 0x10);
    HandPos *new_pos = (HandPos *)(frame + 0x10);
    uint32_t *saved_size = (uint32_t *)(frame + 0xc);
    uint32_t card_count, last, old_last, first, growth, new_size, new_first, src, dest, count;
    uint64_t pos;

    card_count = (uint32_t)Hand_CardCount[player] + 1;
    Hand_CardCount[player] = card_count;
    CALL(Hand_SetCardCount, player, card_count);
    pos = CALL64(Hand_GetCardPos, player, (uint32_t)Hand_CardCount[player] - 1);
    new_pos->x = (uint32_t)pos;
    new_pos->y = (uint32_t)(pos >> 32);

    last = positions->last;
    old_last = last;
    if ((uint32_t)((int32_t)(positions->end - last) >> 3) >= 1) {
        CALL_THIS(AT_Vector8_CopyRange, positions, old_last, last, old_last + 8);
        last = positions->last;
        count = (uint32_t)(1 - ((int32_t)(last - old_last) >> 3));
        CALL_THIS(AT_Vector8_FillCopy, positions, last, count, new_pos);
        last = positions->last;
        if (old_last != last) {
            do {
                ((HandPos *)old_last)->x = new_pos->x;
                ((HandPos *)old_last)->y = new_pos->y;
                old_last += 8;
            } while (old_last != last);
            last = positions->last;
        }
        positions->last = last + 8;
        return;
    }

    first = positions->first;
    if (first == 0 || (uint32_t)((int32_t)(last - first) >> 3) <= 1)
        growth = 1;
    else
        growth = (uint32_t)((int32_t)(last - first) >> 3);
    new_size = (first == 0) ? 0 : (uint32_t)((int32_t)(last - first) >> 3);
    new_size += growth;
    *saved_size = new_size;
    growth = ((int32_t)new_size < 0) ? 0 : new_size;
    new_first = CALL(Mem_Alloc, growth * 8);
    dest = new_first;
    src = positions->first;
    while (src != old_last) {
        CALL(ComMap_CopyPair, dest, src);
        src += 8;
        dest += 8;
    }
    CALL_THIS(AT_Vector8_FillCopy, positions, dest, 1, new_pos);
    dest += 8;
    CALL_THIS(AT_Vector8_CopyRange, positions, old_last, positions->last, dest);
    CALL_THIS(AT_Vector8_DestroyNothing, positions, positions->first, positions->last);
    CALL(Mem_Free, positions->first);
    first = positions->first;
    positions->end = new_first + *saved_size * 8;
    if (first == 0) {
        positions->first = new_first;
        positions->last = new_first + 8;
    } else {
        uint32_t old_size = (uint32_t)((int32_t)(positions->last - first) >> 3);
        positions->first = new_first;
        positions->last = new_first + old_size * 8 + 8;
    }
}
