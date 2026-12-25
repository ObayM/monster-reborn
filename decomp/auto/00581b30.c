#include "../types/duel.h"

/* Backup Soldier: needs five monsters lying in a graveyard */
GAME_FN(0x581b30, CDECLCALL, uint32_t, CanUse_BackupSoldier, (Effect *effect)) {
    if ((int32_t)CALL(Grave_CountMonsters, effect->player) < 5) {
        return 0;
    }
    uint32_t kind = CALL(Card_Kind, effect->id);
    return CALL(Selection_Build, effect->player, kind, 0) != 0;
}
