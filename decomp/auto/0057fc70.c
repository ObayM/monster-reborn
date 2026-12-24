#include "../decomp.h"

static uint32_t Table_GetEntry_57fc70(uint32_t lowbit, uint32_t slot)
{
    return (uint32_t)(GAME_VAR(uint16_t, 0x00a55d74u + slot * 0x90u + lowbit * 0x0d44u) & 0x0fffu);
}

GAME_FN(0x57fc70, CDECLCALL, uint32_t, sub_57fc70, (uint8_t *param1, uint8_t *param2, uint32_t param3))
{
    uint16_t p1w;
    uint16_t p2w;
    uint16_t cardw;
    uint32_t id;
    uint32_t res;
    uint32_t low;
    uint32_t high;
    uint32_t entry;
    uint32_t p1low;
    uint32_t p1slot;

    if (param3 != 0 || param2 == 0)
        return 0;

    p2w = FIELD(uint16_t, param2, 2);
    if ((((p2w >> 14) & 1u) ^ (p2w & 1u)) == (uint32_t)(param1[2] & 1u))
        return 0;

    cardw = FIELD(uint16_t, param2, 0);
    id = CALL_CDECL(0x4022e0, (uint32_t)cardw) & 0xffffu;

    if (id > 0x426u) {
        if (id > 0x46fu) {
            if (id != 0x609u)
                return 0;

            res = CALL_CDECL(0x583440, (uint32_t)(uintptr_t)param2, 0);
            low = res & 0xffu;
            high = (res >> 8) & 0xffu;
            entry = Table_GetEntry_57fc70(low & 1u, high);
            if (entry == 0)
                return 0;

            p1w = FIELD(uint16_t, param1, 2);
            p1low = p1w & 1u;
            p1slot = (p1w >> 1) & 0x1fu;
            if (low == p1low && high == p1slot)
                return 0;

            if ((uint16_t)CALL_CDECL(0x4025d0, entry) == 0x15u)
                return 1;

            (void)CALL_CDECL(0x57ed20, low, high, entry);
            return 0;
        }

        if (id >= 0x46eu)
            goto common_single;

        if (id == 0x42bu)
            goto scan_slots;

        if (id == 0x437u)
            goto common_single;

        return 0;
    }

    if (id >= 0x425u)
        goto scan_slots;

    if (id > 0x249u) {
        if (id == 0x29fu)
            goto scan_slots;

        if (id == 0x3ecu)
            goto common_single;

        return 0;
    }

    if (id == 0x249u)
        goto loop_249;

    if (id != 0x53u && id != 0xdfu)
        return 0;

common_single:
    res = CALL_CDECL(0x583440, (uint32_t)(uintptr_t)param2, 0);
    low = res & 0xffu;
    high = (res >> 8) & 0xffu;
    entry = Table_GetEntry_57fc70(low & 1u, high);
    if (entry == 0)
        return 0;

    p1w = FIELD(uint16_t, param1, 2);
    p1low = p1w & 1u;
    p1slot = (p1w >> 1) & 0x1fu;
    if (low == p1low && high == p1slot)
        return 0;

    return ((uint16_t)CALL_CDECL(0x4025d0, entry) == 0x15u) ? 1u : 0u;

scan_slots:
    {
        uint32_t slot;
        for (slot = 5; slot < 10; ++slot) {
            p1w = FIELD(uint16_t, param1, 2);
            p1low = p1w & 1u;
            p1slot = (p1w >> 1) & 0x1fu;

            entry = Table_GetEntry_57fc70(p1low, slot);
            if (entry != 0 && slot != p1slot) {
                if ((uint16_t)CALL_CDECL(0x4025d0, entry) == 0x15u)
                    return 1;
            }
        }
    }
    return 0;

loop_249:
    {
        uint32_t i;
        for (i = 0; i < 2; ++i) {
            res = CALL_CDECL(0x583440, (uint32_t)(uintptr_t)param2, i);
            low = res & 0xffu;
            high = (res >> 8) & 0xffu;
            entry = Table_GetEntry_57fc70(low & 1u, high);

            if (entry != 0) {
                p1w = FIELD(uint16_t, param1, 2);
                p1low = p1w & 1u;
                p1slot = (p1w >> 1) & 0x1fu;

                if (!(low == p1low && high == p1slot)) {
                    if ((uint16_t)CALL_CDECL(0x4025d0, entry) == 0x15u)
                        return 1;
                }
            }
        }
    }
    return 0;
}
