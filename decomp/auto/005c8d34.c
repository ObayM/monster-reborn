#include "../decomp.h"

/* reads a batch of monetary fields into a struct via Locale_ReadSetting, ORing the results; -1 if the pointer is NULL */
GAME_FN(0x5c8d34, CDECLCALL, uint32_t, Locale_ReadMonetaryFields, (uint8_t *fields)) {
    if (fields == NULL) return 0xffffffff;

    uint32_t country = GAME_VAR(uint16_t, 0xa53a28);
    uint32_t failed = CALL(Locale_ReadSetting, 1, country, 0x15, fields + 0xc);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x14, fields + 0x10);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x16, fields + 0x14);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x17, fields + 0x18);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x18, fields + 0x1c);
    CALL(Locale_FixGrouping, FIELD(uint32_t, fields, 0x1c));
    failed |= CALL(Locale_ReadSetting, 1, country, 0x50, fields + 0x20);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x51, fields + 0x24);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x1a, fields + 0x28);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x19, fields + 0x29);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x54, fields + 0x2a);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x55, fields + 0x2b);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x56, fields + 0x2c);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x57, fields + 0x2d);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x52, fields + 0x2e);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x53, fields + 0x2f);
    return failed;
}
