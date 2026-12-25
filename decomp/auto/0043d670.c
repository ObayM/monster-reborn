#include "../decomp.h"

/* redraws the pile's card back at its zone and the number of cards left in it */
GAME_FN(0x43d670, THISCALL, uint32_t, BanishedPile_Draw, (uint8_t *self, uint32_t arg)) {
    uint32_t spot = (uint32_t)FIELD(uint16_t, self, 0x24);
    uint32_t index, rem, x, y;

    uint64_t pos = CALL64(Place_GetZonePos, spot & 1u, (spot >> 1) & 0x1fu, 0u);
    x = (uint32_t)pos;
    y = (uint32_t)(pos >> 32);

    if (FIELD(uint32_t, self, 0xb8) == 0u)
        return 0;

    /* 3 for the pile of the player on this screen, 5 for the other one's */
    uint32_t sel = ((~(uint32_t)Duel_Seats) & 1u) ^ ((~spot) & 1u);
    index = 3u + sel * 2u;

    int blinking = FIELD(uint32_t, self, 0x18) == 1u && FIELD(int32_t, self, 0x1c) < 0x80 &&
                   ((FIELD(int32_t, self, 0x1c) / 16) & 1) != 0;
    if (blinking || (Cursor_CardObject == (uint32_t)(uintptr_t)self && CardView_HoverGlow != 0u))
        index++;

    uint32_t pictures = (uint32_t)Pile_Pictures;
    int32_t offset = FIELD(int32_t, FIELD(uint32_t, pictures, 0x08), index * 8u + 4u);
    int32_t pages = offset / 1000;

    uint32_t drawer = FIELD(uint32_t, pictures, 0x50);
    rem = (uint32_t)(offset % 1000);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, drawer, 0), 0), drawer, &index);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pictures, 0), 8), pictures, index, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), index * 4u) = 0u;

    uint32_t target = arg;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, target, 0), 0x4c), target,
              FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), index * 8u + 4u),
              x - (uint32_t)pages, y - rem, 0u, 0u, 0u);

    pictures = (uint32_t)NumberFont_Pictures;
    arg = 0;                    /* reused as the glyph index picked for the count */
    drawer = FIELD(uint32_t, pictures, 0x50);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, drawer, 0), 0), drawer, &arg);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pictures, 0), 8), pictures, arg, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), arg * 4u) = 0u;
    FIELD(uint32_t, self, 0xb0) = FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), arg * 8u + 4u);

    uint32_t columns = FIELD(uint32_t, FIELD(uint32_t, (uint32_t)NumberFont_Pictures, 0x08), 0x04);
    FIELD(uint32_t, self, 0xb4) = columns;
    if (columns == 0u)
        columns = 10;
    FIELD(uint32_t, self, 0xb4) = columns;

    return CALL(NumberFont_DrawCentered, self + 0xac, target, x, y - 1u,
                FIELD(uint32_t, self, 0xb8), 0u, 7u);
}
