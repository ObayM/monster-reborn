#include "../decomp.h"

/* The C library's getenv: the value of the named environment variable, or 0. */
GAME_FN(0x5cdcf1, CDECLCALL, uint32_t, CRT_GetEnv, (uint8_t *name)) {
    char **env = (char **)Env_Table;
    if (Environ_Initialized == 0) {
        return 0;
    }
    if (env == NULL) {
        if (Env_WideTable == 0) {
            return 0;
        }
        if (CALL(Env_ConvertWideListToMb) != 0) {
            return 0;
        }
        env = (char **)Env_Table;
        if (env == NULL) {
            return 0;
        }
    }
    if (name == NULL) {
        return 0;
    }
    uint32_t length = CALL(Crt_StrLen, name);
    for (;;) {
        char *entry = *env;
        if (entry == NULL) {
            return 0;
        }
        if (CALL(Crt_StrLen, entry) > length && entry[length] == '=') {
            if (CALL(String_CompareMbNoCase, entry, name, length) == 0) {
                return (uint32_t)*env + length + 1;
            }
        }
        env++;
    }
}
