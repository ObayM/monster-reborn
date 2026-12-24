#include "../decomp.h"

/* returns 1 if the 16-bit code (lo8(param2) | lo8(param3)<<8) is among the entries of the list at param1 */
GAME_FN(0x592b50, CDECLCALL, uint32_t, EntryList_Contains_592b50, (uint32_t list, uint32_t lo, uint32_t hi)) {
    uint16_t w = *(const uint16_t *)(list + 4);
    if ((w & 0xe000) == 0) {
        return 0;
    }
    uint32_t target = ((hi & 0xff) << 8) | (lo & 0xff);
    int32_t count = (int32_t)(w >> 13);
    for (int32_t i = 0; i < count; i++) {
        if (CALL_CDECL(0x583440, list, (uint32_t)i) == target) {
            return 1;
        }
    }
    return 0;
}
