#include "../decomp.h"

/* converts one UTF-16 code unit to a narrow char using the active code page; sets error 0x2a on failure */
GAME_FN(0x5cd7ad, CDECLCALL, int32_t, WideCharToMultiByte_5cd7ad, (char *out, uint32_t wch)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t dst = *(uint32_t *)(frame + 0x8);

    if (dst == 0) {
        return 0;
    }

    if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
        uint16_t ch = *(uint16_t *)(frame + 0xc);
        if (ch > 0xffu) {
            goto fail;
        }
        *(uint8_t *)(uintptr_t)dst = (uint8_t)ch;
        return 1;
    }

    *(uint32_t *)(frame + 0x8) = 0;
    {
        int32_t n = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f0),
                                      GAME_VAR(uint32_t, 0xa539ec),
                                      0x220u,
                                      (uint32_t)(uintptr_t)(frame + 0xc),
                                      1u,
                                      dst,
                                      GAME_VAR(uint32_t, 0x5f11f4),
                                      0u,
                                      (uint32_t)(uintptr_t)(frame + 0x8));
        if (n != 0 && *(uint32_t *)(frame + 0x8) == 0) {
            return n;
        }
    }

fail:
    {
        uint32_t errp = CALL_CDECL(0x5c8513);
        *(uint32_t *)(uintptr_t)errp = 0x2a;
        return -1;
    }
}
