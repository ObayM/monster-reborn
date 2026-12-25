#include "../decomp.h"

/* writes network settings (PlayerName, HostName, PortNo) to the "system" config section */
GAME_FN(0x420190, THISCALL, uint32_t, Config_SaveNetworkSettings, (uint8_t *self)) {
    uint32_t scratch[12] = {0};
    uint8_t *sb = (uint8_t *)scratch;
    uint32_t manager = GAME_VAR(uint32_t, 0x5f33f8);
    uint8_t *alloc = (uint8_t *)guest_frame() + 0x10;

    uint8_t *t3 = sb + 0x00;
    uint8_t *t2 = sb + 0x10;
    uint8_t *t1 = sb + 0x20;

    t1[0] = self[0xa8];
    CALL(RefString_Release, t1, 0);

    uint32_t limit = GAME_VAR(uint32_t, String_NoPosition);
    CALL(String_AssignSub, t1, self + 0xa8, 0, limit);

    CALL(String_Construct, t2, (const char *)STR(0x5eb978, "PlayerName"), alloc + 0);
    CALL(String_Construct, t3, (const char *)STR(0x5eb720, "system"), alloc + 1);

    CALL(RegSetValue_482540, (void *)manager,
              scratch[0], scratch[1], scratch[2], scratch[3],
              scratch[4], scratch[5], scratch[6], scratch[7],
              scratch[8], scratch[9], scratch[10], scratch[11]);

    t1[0] = self[0xbc];
    scratch[9] = 0;
    scratch[10] = 0;
    scratch[11] = 0;

    limit = GAME_VAR(uint32_t, String_NoPosition);
    CALL(String_AssignSub, t1, self + 0xbc, 0, limit);

    CALL(String_Construct, t2, (const char *)STR(0x5eb960, "HostName"), alloc + 1);
    CALL(String_Construct, t3, (const char *)STR(0x5eb720, "system"), alloc + 0);

    CALL(RegSetValue_482540, (void *)manager,
              scratch[0], scratch[1], scratch[2], scratch[3],
              scratch[4], scratch[5], scratch[6], scratch[7],
              scratch[8], scratch[9], scratch[10], scratch[11]);

    scratch[11] = (uint32_t)(uintptr_t)(self + 0xb8);

    uint8_t *u1 = sb + 0x1c;
    uint8_t *u2 = sb + 0x0c;

    CALL(String_Construct, u1, (const char *)STR(0x5eb958, "PortNo"), alloc + 2);
    CALL(String_Construct, u2, (const char *)STR(0x5eb720, "system"), alloc + 3);

    return CALL(Reg_SetValue, (void *)manager,
                     scratch[3], scratch[4], scratch[5], scratch[6],
                     scratch[7], scratch[8], scratch[9], scratch[10],
                     scratch[11]);
}
