#include "../types/duel.h"

/* 2 on the field, 1 nowhere, 0 may still come */
GAME_FN(0x5aef10, CDECLCALL, uint32_t, Cpu_CheckRapidFireMagician, (uint32_t player))
{
    if (CALL(Field_CountActive, player, KIND_RAPID_FIRE_MAGICIAN) != 0) return 2;
    int32_t in_hand = CALL(Hand_CountKind, player, KIND_RAPID_FIRE_MAGICIAN);
    int32_t in_grave = CALL(Grave_CountKind, player, KIND_RAPID_FIRE_MAGICIAN);
    return in_hand + in_grave <= 0;
}
