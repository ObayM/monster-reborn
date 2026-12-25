#include "../decomp.h"

/* vector<SharedRef-like, 16 bytes>::insert(pos, n, value) fill-insert */
GAME_FN(0x478170, THISCALL, void, Vector_InsertBadgeRefs, (uint8_t *self, uint8_t *pos, uint32_t count, uint8_t *value)) {
    uint8_t *last = FIELD(uint8_t *, self, 8);
    if ((uint32_t)((int32_t)(FIELD(uint8_t *, self, 0xc) - last) >> 4) >= count) {
        if ((uint32_t)((int32_t)(last - pos) >> 4) >= count) {
            if (count != 0) {
                uint32_t bytes = count << 4;
                uint8_t *src = last - bytes;
                uint8_t *dst = last;
                uint8_t *dest, *from;
                while (src != last) {
                    CALL(SharedRef_CopyBadge, dst, src);
                    src += 16;
                    dst += 16;
                }
                dest = FIELD(uint8_t *, self, 8);
                from = dest - bytes;
                while (pos != from) {
                    from -= 16;
                    dest -= 16;
                    if (dest != from) {
                        CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, dest, 0), 4), dest);
                        if (FIELD(uint32_t, from, 8) != 0) {
                            FIELD(uint8_t *, dest, 8) = from;
                            FIELD(uint8_t *, dest, 0xc) = FIELD(uint8_t *, from, 0xc);
                            FIELD(uint8_t *, FIELD(uint8_t *, from, 0xc), 8) = dest;
                            FIELD(uint8_t *, from, 0xc) = dest;
                        }
                        FIELD(uint32_t, dest, 4) = FIELD(uint32_t, from, 4);
                    }
                }
                {
                    uint8_t *item = pos;
                    uint8_t *limit = pos + bytes;
                    while (item != limit) {
                        if (item != value) {
                            CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, item, 0), 4), item);
                            if (FIELD(uint32_t, value, 8) != 0) {
                                FIELD(uint8_t *, item, 8) = value;
                                FIELD(uint8_t *, item, 0xc) = FIELD(uint8_t *, value, 0xc);
                                FIELD(uint8_t *, FIELD(uint8_t *, value, 0xc), 8) = item;
                                FIELD(uint8_t *, value, 0xc) = item;
                            }
                            FIELD(uint32_t, item, 4) = FIELD(uint32_t, value, 4);
                        }
                        item += 16;
                    }
                }
                FIELD(uint8_t *, self, 8) = FIELD(uint8_t *, self, 8) + bytes;
            }
            return;
        } else {
            uint32_t bytes = count << 4;
            uint8_t *dst = pos + bytes;
            uint8_t *item;
            uint8_t *end;
            uint32_t left;
            for (item = pos; item != last; item += 16) {
                CALL(SharedRef_CopyBadge, dst, item);
                dst += 16;
            }
            end = FIELD(uint8_t *, self, 8);
            left = count - (uint32_t)((int32_t)(end - pos) >> 4);
            while (left != 0) {
                CALL(SharedRef_CopyBadge, end, value);
                end += 16;
                left--;
            }
            end = FIELD(uint8_t *, self, 8);
            for (item = pos; item != end; item += 16) {
                CALL(SharedRef_Assign, item, value);
            }
            FIELD(uint8_t *, self, 8) = FIELD(uint8_t *, self, 8) + bytes;
            return;
        }
    } else {
        uint8_t *first = FIELD(uint8_t *, self, 4);
        uint32_t grow = count;
        int32_t oldsize, newcap, alloc;
        uint8_t *mem, *dest, *item, *end;
        uint32_t left;
        if (first != 0) {
            uint32_t size = (uint32_t)((int32_t)(last - first) >> 4);
            if (count < size) grow = size;
        }
        if (first == 0) oldsize = 0;
        else oldsize = (int32_t)(last - first) >> 4;
        newcap = (int32_t)grow + oldsize;
        alloc = newcap < 0 ? 0 : newcap;
        mem = (uint8_t *)CALL(Mem_Alloc, (uint32_t)alloc << 4);
        dest = mem;
        for (item = FIELD(uint8_t *, self, 4); item != pos; item += 16) {
            CALL(SharedRef_CopyBadge, dest, item);
            dest += 16;
        }
        {
            uint8_t *fill = dest;
            for (left = count; left != 0; left--) {
                CALL(SharedRef_CopyBadge, fill, value);
                fill += 16;
            }
        }
        dest = dest + (count << 4);
        end = FIELD(uint8_t *, self, 8);
        for (item = pos; item != end; item += 16) {
            CALL(SharedRef_CopyBadge, dest, item);
            dest += 16;
        }
        end = FIELD(uint8_t *, self, 8);
        for (item = FIELD(uint8_t *, self, 4); item != end; item += 16) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, item, 0), 0), item, 0);
        }
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        first = FIELD(uint8_t *, self, 4);
        FIELD(uint8_t *, self, 0xc) = mem + ((uint32_t)newcap << 4);
        if (first != 0) {
            uint32_t size = (uint32_t)((int32_t)(FIELD(uint8_t *, self, 8) - first) >> 4);
            FIELD(uint8_t *, self, 4) = mem;
            FIELD(uint8_t *, self, 8) = mem + ((size + count) << 4);
            return;
        }
        FIELD(uint8_t *, self, 4) = mem;
        FIELD(uint8_t *, self, 8) = mem + (count << 4);
        return;
    }
}
