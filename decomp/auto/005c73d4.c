#include "../decomp.h"

/* CRT helper: calls IsProcessorFeaturePresent(0) if KERNEL32 exports it, else falls back to the CRT routine at 0x5c7396 */
GAME_FN(0x5c73d4, CDECLCALL, uint32_t, CRT_IsProcessorFeaturePresent_5c73d4, (void)) {
    uint32_t hModule = CALL_STD(GAME_VAR(uint32_t, 0x5da078), (uint32_t)0x5dde54);
    if (hModule != 0) {
        uint32_t fn = CALL_STD(GAME_VAR(uint32_t, 0x5da1c8), hModule, (uint32_t)0x5dde38);
        if (fn != 0) {
            return CALL_STD(fn, 0);
        }
    }
    return CALL_CDECL(0x5c7396);
}
