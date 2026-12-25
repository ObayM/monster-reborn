#include "../decomp.h"

/* returns the global value stored at DeckStore_Instance */
GAME_FN(0x447870, CDECLCALL, uint32_t, DeckFile_GetCurrent, (void)) {
    return (uint32_t)DeckStore_Instance;
}
