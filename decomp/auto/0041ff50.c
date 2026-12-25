#include "../decomp.h"

typedef struct GameIdentity {
    uint8_t pad00[0xa8];      /* 0x00 */
    uint32_t playerRes;       /* 0xa8 */
    uint8_t *playerName;      /* 0xac */
    uint32_t playerLen;       /* 0xb0 */
    uint32_t padB4;           /* 0xb4 */
    uint32_t port;            /* 0xb8 */
    uint32_t hostRes;         /* 0xbc */
    uint8_t *hostName;        /* 0xc0 */
    uint32_t hostLen;         /* 0xc4 */
} GameIdentity;
_Static_assert(offsetof(GameIdentity, playerRes) == 0xa8 &&
               offsetof(GameIdentity, playerName) == 0xac &&
               offsetof(GameIdentity, playerLen) == 0xb0 &&
               offsetof(GameIdentity, port) == 0xb8 &&
               offsetof(GameIdentity, hostRes) == 0xbc &&
               offsetof(GameIdentity, hostName) == 0xc0 &&
               offsetof(GameIdentity, hostLen) == 0xc4, "GameIdentity");

static uint32_t Identity_StrLen(const uint8_t *s) {
    uint32_t n = 0;
    while (s[n] != 0) n++;
    return n;
}

static void Identity_CopyBytes(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

static void Identity_CopyCStrIncludingNull(uint8_t *dst, const uint8_t *src) {
    for (;;) {
        uint8_t c = *src++;
        *dst++ = c;
        if (c == 0) break;
    }
}

/* initializes player name, host name and port from the registry or fallbacks */
GAME_FN(0x41ff50, THISCALL, uint32_t, LanScreen_LoadSettings, (GameIdentity *client)) {
    uint32_t registry = (uint32_t)Registry_Instance;
    uint8_t nameBuf[256];
    uint8_t allocDummy = 0;
    uint32_t tmpName[4] = {0, 0, 0, 0};
    uint32_t tmpSystem[4] = {0, 0, 0, 0};
    uint32_t tmpPort[4] = {0, 0, 0, 0};

    CALL(String_Construct, tmpName, (uint32_t)STR(0x5eb978, "PlayerName"), (uint32_t)&allocDummy);
    CALL(String_Construct, tmpSystem, (uint32_t)STR(0x5eb720, "system"), (uint32_t)&allocDummy);

    if (CALL(Registry_QueryString, registry,
                  tmpSystem[0], tmpSystem[1], tmpSystem[2], tmpSystem[3],
                  tmpName[0], tmpName[1], tmpName[2], tmpName[3],
                  (uint32_t)&client->playerRes, 0x100) != 0) {
        uint32_t size = 0x100;
        uint32_t userNameOk = WIN32(GetUserNameA,
                                       (uint32_t)nameBuf, (uint32_t)&size);
        if (userNameOk == 0) {
            Identity_CopyCStrIncludingNull(nameBuf, (const uint8_t *)STR(0x5eb96c, "Nameless"));
        }

        uint32_t len = Identity_StrLen(nameBuf);
        uint8_t ok = (uint8_t)CALL(String_Reserve, &client->playerRes, len, 1);
        if (ok != 0) {
            uint8_t *dst = client->playerName;
            Identity_CopyBytes(dst, nameBuf, len);
            client->playerLen = len;
            dst[len] = 0;
        }
    }

    CALL(String_Construct, tmpName, (uint32_t)STR(0x5eb960, "HostName"), (uint32_t)&allocDummy);
    CALL(String_Construct, tmpSystem, (uint32_t)STR(0x5eb720, "system"), (uint32_t)&allocDummy);

    if (CALL(Registry_QueryString, registry,
                  tmpSystem[0], tmpSystem[1], tmpSystem[2], tmpSystem[3],
                  tmpName[0], tmpName[1], tmpName[2], tmpName[3],
                  (uint32_t)&client->hostRes, 0x100) != 0) {
        const uint8_t *src = (const uint8_t *)ADDR(String_Blank);
        uint32_t len = Identity_StrLen(src);
        uint8_t ok = (uint8_t)CALL(String_Reserve, &client->hostRes, len, 1);
        if (ok != 0) {
            uint8_t *dst = client->hostName;
            Identity_CopyBytes(dst, src, len);
            client->hostLen = len;
            dst[len] = 0;
        }
    }

    CALL(String_Construct, tmpPort, (uint32_t)STR(0x5eb958, "PortNo"), (uint32_t)&allocDummy);
    CALL(String_Construct, tmpSystem, (uint32_t)STR(0x5eb720, "system"), (uint32_t)&allocDummy);

    uint32_t portResult = CALL(Registry_QueryDword, registry,
                                    tmpSystem[0], tmpSystem[1], tmpSystem[2], tmpSystem[3],
                                    tmpPort[0], tmpPort[1], tmpPort[2], tmpPort[3],
                                    (uint32_t)&client->port);
    if (portResult != 0) {
        client->port = 0xa0d;
    }
    return portResult;
}
