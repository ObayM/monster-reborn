#include "../decomp.h"

/* reads a batch of fields into a struct via Locale_ReadSetting, ORing the results; -1 if the pointer is NULL */
GAME_FN(0x5c8d34, CDECLCALL, uint32_t, Locale_ReadMonetaryFields, (uint8_t *p)) {
    uint32_t h;
    uint32_t r;
    if (p == NULL) {
        return 0xffffffff;
    }
    h = GAME_VAR(uint16_t, 0xa53a28);
    r = CALL(Locale_ReadSetting, 1, h, 0x15, p + 0xc);
    r |= CALL(Locale_ReadSetting, 1, h, 0x14, p + 0x10);
    r |= CALL(Locale_ReadSetting, 1, h, 0x16, p + 0x14);
    r |= CALL(Locale_ReadSetting, 1, h, 0x17, p + 0x18);
    r |= CALL(Locale_ReadSetting, 1, h, 0x18, p + 0x1c);
    CALL(Locale_FixGrouping, FIELD(uint32_t, p, 0x1c));
    r |= CALL(Locale_ReadSetting, 1, h, 0x50, p + 0x20);
    r |= CALL(Locale_ReadSetting, 1, h, 0x51, p + 0x24);
    r |= CALL(Locale_ReadSetting, 0, h, 0x1a, p + 0x28);
    r |= CALL(Locale_ReadSetting, 0, h, 0x19, p + 0x29);
    r |= CALL(Locale_ReadSetting, 0, h, 0x54, p + 0x2a);
    r |= CALL(Locale_ReadSetting, 0, h, 0x55, p + 0x2b);
    r |= CALL(Locale_ReadSetting, 0, h, 0x56, p + 0x2c);
    r |= CALL(Locale_ReadSetting, 0, h, 0x57, p + 0x2d);
    r |= CALL(Locale_ReadSetting, 0, h, 0x52, p + 0x2e);
    r |= CALL(Locale_ReadSetting, 0, h, 0x53, p + 0x2f);
    return r;
}
