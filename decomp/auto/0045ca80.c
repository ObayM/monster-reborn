#include "../decomp.h"

/* reads the encrypted "system"/"flcrc" value from the registry; if there is none, makes one from the current time and saves it */
GAME_FN(0x45ca80, THISCALL, uint32_t, Registry_CheckConfig, (uint8_t *self))
{
    uint32_t registry = GAME_VAR(uint32_t, 0x5f33f8), cipher;
    uint32_t section[4], name[4];
    uint32_t plain[2] = { 0 };   /* used flag, time */
    uint8_t stored[16] = { 0 };
    uint8_t alloc = 0;

    CALL(String_Construct, name, STR(0x5ebe9c, "flcrc"), &alloc);
    CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc);
    if (CALL(Registry_QueryValue, registry, section[0], section[1], section[2], section[3],
                  name[0], name[1], name[2], name[3], stored, 13) == 0) {
        cipher = GAME_VAR(uint32_t, 0x5f301c);
        return CALL_THIS((*(uint32_t **)cipher)[1], cipher, stored, 8, self + 4) != 0;
    }

    plain[1] = CALL(Time_GetLocal, 0);
    *(uint8_t *)plain = 1;
    FIELD(uint32_t, self, 8) = plain[1];
    cipher = GAME_VAR(uint32_t, 0x5f301c);
    CALL_THIS((*(uint32_t **)cipher)[0], cipher, plain, 8, stored);

    CALL(String_Construct, name, STR(0x5ebe9c, "flcrc"), &alloc);
    CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc);
    CALL(RegKey_SetBinary, registry, section[0], section[1], section[2], section[3],
              name[0], name[1], name[2], name[3], stored, 13);
    return 0;
}
