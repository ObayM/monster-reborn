#include "../decomp.h"

/* Loads a picture and keeps its file name for restoring. */
GAME_FN(0x4aa4b0, THISCALL, uint32_t, Surface_LoadAndRemember,
        (uint8_t *self, uint32_t name_alloc, uint32_t name_text, uint32_t name_length, uint32_t name_room, uint32_t load_option)) {
    uint32_t tmp[4];
    uint32_t result;
    uint32_t npos, count, rest, new_length;
    uint8_t *mem = self + 0x44;
    uint32_t vt = FIELD(uint32_t, self, 0);

    CALL_THIS(FIELD(uint32_t, vt, 0xd8), self);
    CALL(String_CopyConstruct, tmp, STACK_ARGS(uint32_t, 0));
    result = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0xdc), self, tmp[0], tmp[1], tmp[2], tmp[3], load_option);

    if (result == 0) {
        npos = String_NoPosition;
        count = name_length;
        if (npos < count) count = npos;

        if ((uint32_t)mem == (uint32_t)STACK_ARGS(uint32_t, 0)) {
            /* the caller passed our own file name: remove its first count bytes in place */
            if (FIELD(uint32_t, mem, 8) < count) {
                CALL(String_ThrowOutOfRange);
            }
            CALL(Str_Unshare, mem);
            rest = FIELD(uint32_t, mem, 8) - count;
            if (rest < npos) npos = rest;
            if (npos != 0) {
                uint32_t base = count + FIELD(uint32_t, mem, 4);
                CALL(Mem_MoveBytes, base, base + npos, rest - npos);
                new_length = FIELD(uint32_t, mem, 8) - npos;
                if ((uint8_t)CALL(String_Reserve, mem, new_length, 0)) {
                    CALL(String_SetLength, mem, new_length);
                }
            }
            CALL(String_Erase, mem, 0, 0);
        } else {
            if (count != 0 && count == name_length) {
                uint32_t text = name_text;
                if (text == 0) text = ADDR(String_Empty);
                if (FIELD(uint8_t, text, -1) < 0xfe) {
                    /* the text can be shared, so just point the file name at it */
                    CALL(String_Tidy, mem, 1);
                    text = name_text;
                    if (text == 0) text = ADDR(String_Empty);
                    FIELD(uint32_t, mem, 4) = text;
                    FIELD(uint32_t, mem, 8) = name_length;
                    FIELD(uint32_t, mem, 0xc) = name_room;
                    FIELD(uint8_t, text, -1) = (uint8_t)(FIELD(uint8_t, text, -1) + 1);
                    goto done;
                }
            }
            if ((uint8_t)CALL(String_Reserve, mem, count, 1)) {
                uint8_t *src = (uint8_t *)name_text;
                uint8_t *dst;
                uint32_t i;
                if (src == 0) src = (uint8_t *)ADDR(String_Empty);
                dst = (uint8_t *)FIELD(uint32_t, mem, 4);
                for (i = 0; i < count; i++) dst[i] = src[i];
                CALL(String_SetLength, mem, count);
            }
        }
done:
        FIELD(uint8_t, self, 0x54) = (uint8_t)load_option;
    }

    if (name_text != 0) {
        uint8_t users = FIELD(uint8_t, name_text, -1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, name_text - 1);
        } else {
            FIELD(uint8_t, name_text, -1) = (uint8_t)(users - 1);
        }
    }
    return result;
}
