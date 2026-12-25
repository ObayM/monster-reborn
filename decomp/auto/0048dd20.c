#include "../types/tutorial.h"

/* returns whether a net-game player still has time left on a chat line */
GAME_FN(0x48dd20, CDECLCALL, uint32_t, Chat_IsLineShown, (int32_t index)) {
    if (CALL(Duel_IsNetGame) == 0) {
        return 0;
    }
    Chat *chat = (Chat *)(uintptr_t)Chat_Instance;
    return (int32_t)chat->time_left[index] > 0;
}
