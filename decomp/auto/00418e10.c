#include "../decomp.h"

/* is the point on the card? */
GAME_FN(0x418e10, THISCALL, uint8_t, CardView_Contains, (uint8_t *self, int x, int y))
{
    int w, h;
    if ((uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 4), self)) return 0;
    uint32_t pictures = FIELD(int, self, 0x48) >= 0x80 ? (uint32_t)(self + 0x54) : CardView_BackPictures;
    uint32_t picture = CALL_THIS((self[0x24] & 0x3e) == 0x16 ? AT_CardArt_GetHandPicture : AT_CardArt_GetFieldPicture, pictures, FIELD(int, self, 0x40) / 128 * 90);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, picture, 0), 0x38), picture, &w, &h);
    int cx = FIELD(int, self, 0x30), cy = FIELD(int, self, 0x34);
    return x >= cx - w / 2 && x < cx + w / 2 && y >= cy - h / 2 && y < cy + h / 2;
}
