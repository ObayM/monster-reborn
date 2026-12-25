#include "../decomp.h"

/* CRT getenv: look up an environment variable, return pointer to its value or NULL */
GAME_FN(0x5cdcf1, CDECLCALL, uint32_t, CRT_GetEnv, (uint8_t *name)) {
    int32_t *env = GAME_VAR(int32_t *, ADDR(Env_Table));
    if (GAME_VAR(int32_t, ADDR(Environ_Initialized)) == 0)
        return 0;
    if (env == NULL) {
        if (GAME_VAR(int32_t, ADDR(Env_WideTable)) == 0)
            return 0;
        if (CALL(Env_ConvertWideListToMb) != 0)
            return 0;
        env = GAME_VAR(int32_t *, ADDR(Env_Table));
        if (env == NULL)
            return 0;
    }
    if (name == NULL)
        return 0;
    uint32_t len = CALL(Crt_StrLen, name);
    for (;;) {
        uint32_t entry = (uint32_t)*env;
        if (entry == 0)
            return 0;
        if (CALL(Crt_StrLen, entry) > len && *(uint8_t *)(entry + len) == '=') {
            if (CALL(String_CompareMbNoCase, entry, name, len) == 0)
                return (uint32_t)*env + len + 1;
        }
        env++;
    }
}
