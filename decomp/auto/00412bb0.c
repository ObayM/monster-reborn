#include "../decomp.h"

/* string erase(pos, n): removes n chars at pos, copy-on-write aware; returns this */
GAME_FN(0x412bb0, THISCALL, uint32_t, String_Erase, (uint32_t self, uint32_t pos, uint32_t n)) {
    char *old;
    uint32_t len, rem;
    char *buf;
    char rc;

    if (FIELD(uint32_t, self, 8) < pos) {
        CALL(String_ThrowOutOfRange);
    }
    old = FIELD(char *, self, 4);
    if (old != NULL && old[-1] != 0 && (unsigned char)old[-1] != 0xff) {
        char *src = old;
        uint32_t i;
        old[-1] = (char)(old[-1] - 1);
        FIELD(uint32_t, self, 4) = 0;
        FIELD(uint32_t, self, 8) = 0;
        FIELD(uint32_t, self, 0xc) = 0;
        len = 0;
        while (src[len] != 0) len++;
        if ((uint8_t)CALL(String_Reserve, self, len, 1) != 0) {
            char *dst = FIELD(char *, self, 4);
            for (i = 0; i < len; i++) dst[i] = old[i];
            CALL(String_SetLength, self, len);
        }
    }
    rem = FIELD(uint32_t, self, 8) - pos;
    if (rem < n) n = rem;
    if (n == 0) return self;

    buf = FIELD(char *, self, 4) + pos;
    CALL(Mem_MoveBytes, buf, buf + n, rem - n);
    rem = FIELD(uint32_t, self, 8) - n;
    if (rem > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    buf = FIELD(char *, self, 4);
    if (buf != NULL && buf[-1] != 0 && (unsigned char)buf[-1] != 0xff) {
        rc = buf[-1];
        if (rem == 0) {
            buf[-1] = (char)(rc - 1);
            CALL(String_Tidy, self, 0);
            return self;
        }
        CALL(String_Grow, self, rem);
    } else {
        if (rem == 0) {
            if (buf == NULL) return self;
            FIELD(uint32_t, self, 8) = 0;
            buf[0] = 0;
            return self;
        }
        if (FIELD(uint32_t, self, 0xc) < rem) {
            CALL(String_Grow, self, rem);
        }
    }
    buf = FIELD(char *, self, 4);
    FIELD(uint32_t, self, 8) = rem;
    buf[rem] = 0;
    return self;
}
