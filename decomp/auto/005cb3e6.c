#include "../decomp.h"

/* CRT _lseek: seek on a file descriptor, clearing the EOF flag on success */
GAME_FN(0x5cb3e6, CDECLCALL, int32_t, CRT_lseek_5cb3e6, (uint32_t fd, int32_t offset, uint32_t origin)) {
    uint32_t h = CALL_CDECL(0x5ce00d, fd);
    uint32_t pos;
    uint32_t err;
    if (h == 0xffffffff) {
        FIELD(uint32_t, CALL_CDECL(0x5c8513), 0) = 9;
        return -1;
    }
    pos = CALL_STD(GAME_VAR(uint32_t, 0x5da19c), h, offset, 0, origin);
    if (pos == 0xffffffff) {
        err = CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
    } else {
        err = 0;
    }
    if (err == 0) {
        uint32_t tbl = GAME_VAR(uint32_t, 0xa585c0 + ((int32_t)fd >> 5) * 4);
        FIELD(uint8_t, tbl, (fd & 0x1f) * 0x24 + 4) &= 0xfd;
        return (int32_t)pos;
    }
    CALL_CDECL(0x5c84a0, err);
    return -1;
}
