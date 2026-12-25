#include "../decomp.h"

/* CRT getenv: look up an environment variable, return pointer to its value or NULL */
GAME_FN(0x5cdcf1, CDECLCALL, uint32_t, Getenv_5cdcf1, (uint8_t *name)) {
    int32_t *env = GAME_VAR(int32_t *, 0xa539b0);
    if (GAME_VAR(int32_t, 0xa59700) == 0)
        return 0;
    if (env == NULL) {
        if (GAME_VAR(int32_t, 0xa539b8) == 0)
            return 0;
        if (CALL(ConvWideListToMb_5cf3ec) != 0)
            return 0;
        env = GAME_VAR(int32_t *, 0xa539b0);
        if (env == NULL)
            return 0;
    }
    if (name == NULL)
        return 0;
    uint32_t len = CALL(strlen_5c6070, name);
    for (;;) {
        uint32_t entry = (uint32_t)*env;
        if (entry == 0)
            return 0;
        if (CALL(strlen_5c6070, entry) > len && *(uint8_t *)(entry + len) == '=') {
            if (CALL(mbsnbicoll_5cf3ad, entry, name, len) == 0)
                return (uint32_t)*env + len + 1;
        }
        env++;
    }
}
