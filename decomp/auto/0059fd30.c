#include "../types/duel.h"

GAME_FN(0x59fd30, THISCALL, void, Menu_DoFlipSummon, (void *self)) {
    CALL(Summon_Flip, DUEL.menu.player, DUEL.menu.index);
    DUEL.menu.is_picked = 0;
}
