#include "../types/duel.h"

/* Destiny Board on the table and its three Spirit Messages face up */
GAME_FN(0x5bbfd0, CDECLCALL, uint32_t, Player_HasDestinyBoard, (uint32_t player)) {
    if (CALL(Field_CountActive, player, KIND_DESTINY_BOARD) == 0) return 0;
    if ((int32_t)CALL(Field_FindFaceUpSpell, player, KIND_SPIRIT_MESSAGE_I) < 0) return 0;
    if ((int32_t)CALL(Field_FindFaceUpSpell, player, KIND_SPIRIT_MESSAGE_N) < 0) return 0;
    if ((int32_t)CALL(Field_FindFaceUpSpell, player, KIND_SPIRIT_MESSAGE_A) < 0) return 0;
    return (int32_t)CALL(Field_FindFaceUpSpell, player, KIND_SPIRIT_MESSAGE_L) >= 0;
}
