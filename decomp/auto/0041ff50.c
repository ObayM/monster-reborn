#include "../types/lan_screen.h"

static uint32_t Text_Length(const uint8_t *s) {
    uint32_t n = 0;
    while (s[n] != 0) n++;
    return n;
}

static void Text_Copy(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

static void Text_CopyAll(uint8_t *dst, const uint8_t *src) {
    for (;;) {
        uint8_t c = *src++;
        *dst++ = c;
        if (c == 0) break;
    }
}

/* Reads the player name, host name and port from the registry, with fallbacks. */
GAME_FN(0x41ff50, THISCALL, uint32_t, LanScreen_LoadSettings, (LanScreen *screen)) {
    uint32_t registry = (uint32_t)Registry_Instance;
    uint8_t user_name[256];
    uint8_t alloc = 0;
    uint32_t value_name[4] = {0, 0, 0, 0};
    uint32_t section[4] = {0, 0, 0, 0};
    uint32_t port_name[4] = {0, 0, 0, 0};

    CALL(String_Construct, value_name, STR(0x5eb978, "PlayerName"), &alloc);
    CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc);

    if (CALL(Registry_QueryString, registry,
             section[0], section[1], section[2], section[3],
             value_name[0], value_name[1], value_name[2], value_name[3],
             &screen->player_name, 0x100) != 0) {
        uint32_t size = 0x100;
        if (WIN32(GetUserNameA, user_name, &size) == 0) {
            Text_CopyAll(user_name, (const uint8_t *)STR(0x5eb96c, "Nameless"));
        }

        uint32_t len = Text_Length(user_name);
        uint8_t ok = (uint8_t)CALL(String_Reserve, &screen->player_name, len, 1);
        if (ok != 0) {
            uint8_t *dst = (uint8_t *)screen->player_name.text;
            Text_Copy(dst, user_name, len);
            screen->player_name.length = len;
            dst[len] = 0;
        }
    }

    CALL(String_Construct, value_name, STR(0x5eb960, "HostName"), &alloc);
    CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc);

    if (CALL(Registry_QueryString, registry,
             section[0], section[1], section[2], section[3],
             value_name[0], value_name[1], value_name[2], value_name[3],
             &screen->host_name, 0x100) != 0) {
        const uint8_t *src = (const uint8_t *)ADDR(String_Blank);
        uint32_t len = Text_Length(src);
        uint8_t ok = (uint8_t)CALL(String_Reserve, &screen->host_name, len, 1);
        if (ok != 0) {
            uint8_t *dst = (uint8_t *)screen->host_name.text;
            Text_Copy(dst, src, len);
            screen->host_name.length = len;
            dst[len] = 0;
        }
    }

    CALL(String_Construct, port_name, STR(0x5eb958, "PortNo"), &alloc);
    CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc);

    uint32_t failed = CALL(Registry_QueryDword, registry,
                          section[0], section[1], section[2], section[3],
                          port_name[0], port_name[1], port_name[2], port_name[3],
                          &screen->port);
    if (failed != 0) {
        screen->port = 0xa0d;
    }
    return failed;
}
