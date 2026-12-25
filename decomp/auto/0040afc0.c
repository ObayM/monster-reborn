#include "../decomp.h"

/* Advances the table-permutation state machine and updates the affected slot entries. */
GAME_FN(0x40afc0, CDECLCALL, uint32_t, sub_40afc0, (void)) {
    uint32_t v;
    uint32_t callParam;
    uint16_t flags;
    uint32_t state;
    uint32_t r;

    callParam = ((GAME_VAR(uint32_t, Event_Arg2) & 0xffffu) << 16) |
                (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    flags = GAME_VAR(uint16_t, Event_Arg3);
    v = (GAME_VAR(uint32_t, Event_Current) & 0xffffu) >> 15;
    state = GAME_VAR(uint32_t, Command_State) & 0x7fu;

    if (state == 0) {
        uint32_t A[5];
        uint32_t B[5];
        uint8_t localC[0x2d0];
        int32_t count;
        int32_t i;
        int32_t j;
        int32_t rnd;
        uint32_t tmp;
        uint32_t prevEax;
        uint32_t eax;
        uint32_t arg2;
        uint32_t base;
        uint32_t off;
        uint32_t entryAddr;
        uint32_t *entry;
        uint32_t *vtbl;
        uint32_t val;
        uint32_t g;
        uint32_t nx;

        count = 0;
        for (i = 0; i < 5; i++) {
            if ((((uint32_t)flags >> i) & 1u) != 0) {
                A[count] = (uint32_t)i;
                B[count] = (uint32_t)i;
                count++;
            }
        }

        if (count < 2) {
            g = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
            GAME_VAR(uint32_t, Command_State) = g;
            return g;
        }

        CALL(sub_5c3bf5, callParam);

        for (i = count - 1; i > 0; i--) {
            rnd = (int32_t)CALL(Rand_Range, (uint32_t)(i + 1));
            tmp = A[i];
            A[i] = A[rnd];
            A[rnd] = tmp;
        }

        prevEax = 0;
        for (j = 0; j < count; j++) {
            eax = (prevEax & 0xffff0000u) | (B[j] & 0xffu);
            eax <<= 8;
            arg2 = eax | (v + 2u);
            prevEax = CALL(UnitTable_ReplaceId, eax | v, arg2);
        }

        base = v * 0xd44u;

        for (j = 0; j < count; j++) {
            off = B[j] * 0x90u;
            CALL(MemCopy,
                       (uint32_t *)(localC + off),
                       (uint32_t *)(Place_Card + base + off),
                       0x90u);
        }

        for (i = 0; i < count; i++) {
            off = A[i] * 0x90u;
            CALL(MemCopy,
                       (uint32_t *)(Place_Card + base + off),
                       (uint32_t *)(localC + B[i] * 0x90u),
                       0x90u);
        }

        for (i = 0; i < count; i++) {
            CALL(UnitTable_ReplaceId,
                       (B[i] << 8) | (v + 2u),
                       (A[i] << 8) | v);
        }

        for (i = 0; i < 5; i++) {
            if ((((uint32_t)flags >> i) & 1u) != 0) {
                entryAddr = CALL(Slot_GetEntry, v, 0u, (uint32_t)i);
                if (entryAddr != 0) {
                    entry = (uint32_t *)entryAddr;
                    vtbl = (uint32_t *)entry[0];
                    val = *(uint32_t *)(Place_Card + base + (uint32_t)i * 0x90u) & 0xfffu;
                    CALL_THIS(vtbl[4], entry, val);
                    entry[6] = 5;
                    entry[7] = 0x200;
                }
            }
        }

        g = GAME_VAR(uint32_t, Command_State);
        nx = g ^ (((g + 1u) ^ g) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = nx;
        return nx;
    } else if (state == 1) {
        uint32_t g;

        r = CALL(sub_41d050, GAME_VAR(uint32_t, 0x5f300c));
        if ((r & 0xffu) != 0) {
            return r;
        }

        g = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = g;
        return g;
    }

    return state - 1u;
}
