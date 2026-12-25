#include "../decomp.h"

GAME_FN(0x48dd00, CDECLCALL, void, Chat_AddLine, (uint32_t player, const char *text)) {
    if (CALL(Duel_IsNetGame) != 0) {
        CALL(Chat_ShowLine, Chat_Instance, player, text);
    }
}
