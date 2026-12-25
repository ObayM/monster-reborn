#include "../decomp.h"

/* Records how many cards a hand shows and how wide the row is drawn, capped at half a screen */
GAME_FN(0x45c600, CDECLCALL, void, Hand_SetCardCount, (int32_t player, int32_t count)) {
    int32_t half = CardArt_FullWidth / 2;
    int32_t width = (half + 8) * count;
    if (width > 0x200) width = 0x200;
    Hand_CardCount[player] = count;
    Hand_Width[player] = width - half;
}
