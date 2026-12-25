#include "../decomp.h"

/* CRT helper: calls IsProcessorFeaturePresent(0) if KERNEL32 exports it, else falls back to the CRT routine at HasDivideBug_5c7396 */
GAME_FN(0x5c73d4, CDECLCALL, uint32_t, CRT_IsProcessorFeaturePresent, (void)) {
    uint32_t hModule = WIN32(GetModuleHandleA, (uint32_t)STR(0x5dde54, "KERNEL32"));
    if (hModule != 0) {
        uint32_t fn = WIN32(GetProcAddress, hModule, (uint32_t)0x5dde38);
        if (fn != 0) {
            return CALL_STD(fn, 0);
        }
    }
    return CALL(HasDivideBug_5c7396);
}
