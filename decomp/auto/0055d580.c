#include "../decomp.h"

/* vector<8-byte element>::insert(pos, count, const value&) -- fill insert */
GAME_FN(0x55d580, THISCALL, void, Vector_InsertOwnedPtr, (uint32_t *self, char *pos, uint32_t count, char *value)) {
    char *end = (char *)self[2];
    if ((uint32_t)(((int32_t)self[3] - (int32_t)end) >> 3) >= count) {
        if ((uint32_t)(((int32_t)end - (int32_t)pos) >> 3) >= count) {
            if (count != 0) {
                char *dst = end;
                char *src;
                for (src = end - count * 8; src != end; src += 8) {
                    CALL(AutoPtr_MoveConstruct, dst, src);
                    dst += 8;
                }
                char *up_to = (char *)self[2];
                char *up_from = up_to - count * 8;
                if (pos != up_from) {
                    do {
                        up_from -= 8;
                        up_to -= 8;
                        CALL(OwnedPtr_MoveAssign, up_to, up_from);
                    } while (up_from != pos);
                }
                char *stop = pos + count * 8;
                for (; pos != stop; pos += 8) {
                    if (pos != value) {
                        uint32_t held = FIELD(uint32_t, pos, 4);
                        if (held == FIELD(uint32_t, value, 4)) {
                            *pos = *value;
                            *value = 0;
                        } else {
                            if (*pos != 0 && held != 0) {
                                CALL_THIS(*(uint32_t *)FIELD(uint32_t, held, 0), held, 1);
                            }
                            *pos = *value;
                            uint32_t given = FIELD(uint32_t, value, 4);
                            *value = 0;
                            FIELD(uint32_t, pos, 4) = given;
                        }
                    }
                }
                self[2] += count * 8;
            }
            return;
        }
        {
            char *dst = pos + count * 8;
            char *src;
            for (src = pos; src != end; src += 8) {
                CALL(AutoPtr_MoveConstruct, dst, src);
                dst += 8;
            }
        }
        char *fill = (char *)self[2];
        uint32_t missing = count - (((int32_t)fill - (int32_t)pos) >> 3);
        while (missing != 0) {
            CALL(AutoPtr_MoveConstruct, fill, value);
            fill += 8;
            missing--;
        }
        char *stop = (char *)self[2];
        char *src;
        for (src = pos; src != stop; src += 8) {
            CALL(OwnedPtr_MoveAssign, src, value);
        }
        self[2] = self[2] + count * 8;
        return;
    }

    uint32_t first = self[1];
    int32_t old_count;
    uint32_t room;
    if (first == 0 || (room = ((int32_t)end - (int32_t)first) >> 3, count >= room)) {
        room = count;
    }
    if (first == 0) old_count = 0;
    else old_count = ((int32_t)end - (int32_t)first) >> 3;
    int32_t total = (int32_t)room + old_count;
    int32_t alloc = total < 0 ? 0 : total;
    char *buf = (char *)CALL(Mem_Alloc, alloc * 8);
    char *out = buf;
    char *src;
    for (src = (char *)self[1]; src != pos; src += 8) {
        CALL(AutoPtr_MoveConstruct, out, src);
        out += 8;
    }
    char *fill = out;
    if (count != 0) {
        uint32_t left = count;
        do {
            CALL(AutoPtr_MoveConstruct, fill, value);
            fill += 8;
            left--;
        } while (left != 0);
    }
    char *rest = out + count * 8;
    char *copy_end = (char *)self[2];
    for (src = pos; src != copy_end; src += 8) {
        CALL(AutoPtr_MoveConstruct, rest, src);
        rest += 8;
    }
    char *destruct_end = (char *)self[2];
    for (src = (char *)self[1]; src != destruct_end; src += 8) {
        CALL(OwnedPtr_Destruct, src);
    }
    CALL(Mem_Free, self[1]);
    self[3] = (uint32_t)(buf + total * 8);
    uint32_t old_first = self[1];
    if (old_first != 0) {
        uint32_t new_count = (((int32_t)self[2] - (int32_t)old_first) >> 3) + count;
        self[1] = (uint32_t)buf;
        self[2] = (uint32_t)(buf + new_count * 8);
        return;
    }
    self[1] = (uint32_t)buf;
    self[2] = (uint32_t)(buf + count * 8);
}
