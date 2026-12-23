#include "../decomp.h"

/* Scans one side's candidate slot table, filters entries, and counts free ones against a remaining budget */
GAME_FN(0x57f130, CDECLCALL, uint32_t, sub_57f130_57f130,
        (uint32_t side, int32_t remaining, uint32_t target, uint32_t filterA, uint32_t filterB))
{
    int32_t probe = (int32_t)CALL_CDECL(0x5699c0, 0x49cu);
    uint32_t offset = (side & 1u) * 0xd44u;
    uint32_t positive = (probe > 0) ? 1u : 0u;

    if (*(uint8_t *)(0xa55d68u + offset) != 0) {
        uint32_t *entry = (uint32_t *)(0xa56434u + offset);
        uint32_t idx = 0;
        do {
            uint32_t v = *entry & 0xfffu;
            uint32_t keep = (v > 0) ? 1u : 0u;

            if (target == v) {
                keep = 0;
                target = 0;
            }
            if (filterA != 0) {
                if (CALL_CDECL(0x402690, v) == 0) keep = 0;
            }
            if (filterB != 0) {
                if ((uint16_t)CALL_CDECL(0x4025d0, v) != 0x16) keep = 0;
            }
            if (positive != 0) {
                if ((uint16_t)CALL_CDECL(0x4025d0, v) == 0x16) keep = 0;
            }
            if (CALL_CDECL(0x570be0, side, (uint32_t)entry) == 0 && keep != 0) {
                remaining = remaining - 1;
            }
            idx++;
            entry++;
        } while (idx < (uint32_t)*(uint8_t *)(0xa55d68u + offset));
    }
    return (remaining <= 0) ? 1u : 0u;
}
