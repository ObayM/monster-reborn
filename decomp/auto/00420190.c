#include "../types/lan_screen.h"
#include "../types/registry.h"

/* writes network settings (PlayerName, HostName, PortNo) to the "system" config section */
GAME_FN(0x420190, THISCALL, uint32_t, LanScreen_SaveSettings, (LanScreen *self)) {
    /* Registry_SetString takes the three strings by value: section, key, value, twelve words in all */
    uint32_t scratch[12] = {0};
    uint8_t *section = (uint8_t *)scratch;
    uint8_t *key = (uint8_t *)scratch + 0x10;
    uint8_t *value = (uint8_t *)scratch + 0x20;
    Registry *manager = Registry_Instance;
    /* the empty-allocator slots of the temporary strings, on the original's stack frame */
    uint8_t *alloc = (uint8_t *)guest_frame() + 0x10;

    value[0] = self->player_name.alloc;
    CALL(String_Tidy, value, 0);

    CALL(String_AssignSub, value, (uint8_t *)&self->player_name, 0, String_NoPosition);

    CALL(String_Construct, key, (const char *)STR(0x5eb978, "PlayerName"), alloc + 0);
    CALL(String_Construct, section, (const char *)STR(0x5eb720, "system"), alloc + 1);

    CALL(Registry_SetString, manager,
              scratch[0], scratch[1], scratch[2], scratch[3],
              scratch[4], scratch[5], scratch[6], scratch[7],
              scratch[8], scratch[9], scratch[10], scratch[11]);

    value[0] = self->host_name.alloc;
    scratch[9] = 0;
    scratch[10] = 0;
    scratch[11] = 0;

    CALL(String_AssignSub, value, (uint8_t *)&self->host_name, 0, String_NoPosition);

    CALL(String_Construct, key, (const char *)STR(0x5eb960, "HostName"), alloc + 1);
    CALL(String_Construct, section, (const char *)STR(0x5eb720, "system"), alloc + 0);

    CALL(Registry_SetString, manager,
              scratch[0], scratch[1], scratch[2], scratch[3],
              scratch[4], scratch[5], scratch[6], scratch[7],
              scratch[8], scratch[9], scratch[10], scratch[11]);

    scratch[11] = (uint32_t)(uintptr_t)&self->port;
    uint8_t *port_key = (uint8_t *)scratch + 0x1c;
    uint8_t *port_section = (uint8_t *)scratch + 0x0c;

    CALL(String_Construct, port_key, (const char *)STR(0x5eb958, "PortNo"), alloc + 2);
    CALL(String_Construct, port_section, (const char *)STR(0x5eb720, "system"), alloc + 3);

    return CALL(Registry_SetDword, manager,
                     scratch[3], scratch[4], scratch[5], scratch[6],
                     scratch[7], scratch[8], scratch[9], scratch[10],
                     scratch[11]);
}
