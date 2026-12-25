#include "../decomp.h"

/* Parses "NAME=VALUE", records NAME in an internal string table, and mirrors it into the Win32 environment */
GAME_FN(0x5cfac3, CDECLCALL, uint32_t, Env_Set, (uint32_t nameval, uint32_t mirror)) {
    if (nameval == 0) return 0xffffffff;
    uint8_t *eq = (uint8_t *)CALL(String_FindCharMb, nameval, '=');
    if (eq == 0) return 0xffffffff;
    if (nameval == (uint32_t)eq) return 0xffffffff;

    int removing = (eq[1] == 0);

    /* the table still points at the startup environment: detach it into our own memory first */
    uint32_t table = Env_Table;
    if (table == GAME_VAR(uint32_t, 0xa539b4)) {
        table = CALL(Array_ConvertCopy, table);
        Env_Table = table;
    }

    if (table == 0) {
        if (mirror == 0 || Env_WideTable == 0) {
            if (removing) return 0;
            table = CALL(Crt_Malloc, 4);
            Env_Table = table;
            if (table == 0) return 0xffffffff;
            *(uint32_t *)table = 0;
            if (Env_WideTable == 0) {
                uint32_t wide = CALL(Crt_Malloc, 4);
                Env_WideTable = wide;
                if (wide == 0) return 0xffffffff;
                *(uint32_t *)wide = 0;
            }
        } else {
            if (CALL(Env_ConvertWideListToMb) != 0) return 0xffffffff;
        }
    }

    uint32_t nameLen = (uint32_t)eq - nameval;
    uint32_t *entries = (uint32_t *)Env_Table;
    int32_t idx = (int32_t)CALL(StrList_FindKey, nameval, nameLen);

    if (idx < 0 || entries[0] == 0) {
        if (removing) return 0;
        uint32_t slot = (idx < 0) ? 0u - (uint32_t)idx : (uint32_t)idx;
        uint32_t *grown = (uint32_t *)CALL(Crt_Realloc, (uint32_t)entries, slot * 4 + 8);
        if (grown == 0) return 0xffffffff;
        grown[slot] = nameval;
        grown[slot + 1] = 0;
        Env_Table = (uint32_t)grown;
    } else if (!removing) {
        entries[idx] = nameval;
    } else {
        CALL(Crt_Free, entries[idx]);
        uint32_t count = idx;
        uint32_t *entry = entries + idx;
        while (*entry != 0) {
            *entry = entry[1];
            count++;
            entry++;
        }
        uint32_t *shrunk = (uint32_t *)CALL(Crt_Realloc, (uint32_t)entries, count * 4);
        if (shrunk != 0) Env_Table = (uint32_t)shrunk;
    }

    if (mirror != 0) {
        uint32_t len = CALL(Crt_StrLen, nameval);
        uint32_t buf = CALL(Crt_Malloc, len + 2);
        if (buf != 0) {
            CALL(Crt_StrCopy, buf, nameval);
            uint32_t eqInBuf = buf - nameval + (uint32_t)eq;
            *(uint8_t *)eqInBuf = 0;
            WIN32(SetEnvironmentVariableA, buf, removing ? 0 : eqInBuf + 1);
            CALL(Crt_Free, buf);
        }
    }
    return 0;
}
