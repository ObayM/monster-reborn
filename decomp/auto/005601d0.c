#include "../decomp.h"

/* Replaces the object in slot `idx` of this->0x60 with a fresh one, builds a string from the slot's name, looks up an object via this+0x5c and SharedRef_GetObject, then calls vtable+0x44 on it with the string by value */
GAME_FN(0x5601d0, THISCALL, uint32_t, SoundList_Load, (uint8_t *self, int32_t idx)) {
    uint32_t tmp[4];
    uint8_t *slots = FIELD(uint8_t *, self, 0x60);
    int32_t off = idx * 8;
    uint8_t old = FIELD(uint8_t, slots, off);
    FIELD(uint8_t, slots, off) = 0;
    if (old != 0) {
        uint32_t *obj = FIELD(uint32_t *, slots, off + 4);
        FIELD(uint32_t, slots, off + 4) = 0;
        if (obj != NULL) {
            CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
        }
    } else {
        FIELD(uint32_t, slots, off + 4) = 0;
    }
    uint32_t mem = CALL(Mem_Alloc, 0x38);
    uint32_t created;
    if (mem != 0) {
        created = CALL(Sound_Construct, mem);
    } else {
        created = 0;
    }
    FIELD(uint32_t, slots, off + 4) = created;
    FIELD(uint8_t, slots, off) = 1;

    const uint8_t *src = FIELD(const uint8_t *, FIELD(uint8_t *, self, 0x8), off);
    uint32_t len = 0;
    while (src[len] != 0) len++;

    tmp[0] = 0;
    FIELD(uint8_t, tmp, 0) = (uint8_t)idx;
    tmp[1] = 0;
    tmp[2] = 0;
    tmp[3] = 0;
    if ((uint8_t)CALL(String_Reserve, (uint8_t *)tmp, len, 1) != 0) {
        uint8_t *dst = (uint8_t *)tmp[1];
        for (uint32_t i = 0; i < len; i++) dst[i] = src[i];
        CALL(String_SetLength, (uint8_t *)tmp, len);
    }
    uint32_t a = CALL(ImageList_GetSlot, self + 0x5c, idx);
    uint32_t *o = (uint32_t *)CALL(SharedRef_GetObject, a);
    return CALL_THIS(((uint32_t *)*o)[0x44 / 4], o, tmp[0], tmp[1], tmp[2], tmp[3]);
}
