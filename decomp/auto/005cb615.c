#include "../decomp.h"

/* C runtime _filbuf: refill a FILE buffer and return the next byte, or -1 on EOF/error */
GAME_FN(0x5cb615, CDECLCALL, uint32_t, Crt_Filbuf, (uint32_t *fp)) {
    uint32_t flags = fp[3];
    if ((flags & 0x83) != 0 && (flags & 0x40) == 0) {
        if ((flags & 2) == 0) {
            uint32_t cnt;
            flags |= 1;
            fp[3] = flags;
            if ((flags & 0x10c) == 0) {
                CALL(CRT_GetBuf, fp);
            } else {
                fp[0] = fp[2];
            }
            cnt = CALL(Crt_ReadLocked, fp[4], fp[2], fp[6]);
            fp[1] = cnt;
            if (cnt != 0 && cnt != 0xffffffffu) {
                if ((fp[3] & 0x82) == 0) {
                    uint32_t fd = fp[4];
                    uint32_t f = fp[3];
                    uint8_t *ent;
                    if (fd == 0xffffffffu) {
                        ent = (uint8_t *)0x5f1e98;
                    } else {
                        ent = (uint8_t *)(GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4) + (fd & 0x1f) * 0x24);
                    }
                    if ((ent[4] & 0x82) == 0x82) {
                        fp[3] = f | 0x2000;
                    }
                }
                if (fp[6] == 0x200 && (fp[3] & 8) != 0 && (fp[3] & 0x400) == 0) {
                    fp[6] = 0x1000;
                }
                {
                    uint8_t *p = (uint8_t *)fp[0];
                    uint32_t ch;
                    fp[1] = cnt - 1;
                    ch = *p;
                    fp[0] = (uint32_t)(p + 1);
                    return ch;
                }
            }
            fp[3] |= (cnt != 0 ? 0x20u : 0x10u);
            fp[1] = 0;
        } else {
            fp[3] = flags | 0x20;
        }
    }
    return 0xffffffffu;
}
