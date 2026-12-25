#include "../types/std.h"

/* vector<char>::insert(pos, value): returns where the byte ended up */
GAME_FN(0x44b690, THISCALL, uint8_t *, Vector_InsertByte, (Vector *self, uint8_t *pos, uint8_t *value)) {
    uint32_t last = (uint32_t)self->last;
    uint32_t end = (uint32_t)self->end;
    uint32_t first = (uint32_t)self->first;
    uint32_t offset = (uint32_t)pos - first;

    if (end - last >= 1) {
        if (last - (uint32_t)pos >= 1) {
            CALL_THIS(AT_Vector_CopyBytes, self, last - 1, last, last);
            uint32_t src = (uint32_t)self->last - 1;
            uint32_t dst = (uint32_t)self->last;
            while ((uint32_t)pos != src) *(uint8_t *)--dst = *(uint8_t *)--src;
            for (uint32_t at = (uint32_t)pos; at != (uint32_t)pos + 1; at++) *(uint8_t *)at = *value;
        } else {
            CALL_THIS(AT_Vector_CopyBytes, self, pos, last, pos + 1);
            uint32_t grown = (uint32_t)self->last;
            CALL_THIS(AT_Vector_FillBytes, self, grown, (uint32_t)pos - grown + 1, value);
            grown = (uint32_t)self->last;
            for (uint32_t at = (uint32_t)pos; at != grown; at++) *(uint8_t *)at = *value;
        }
        self->last = (uint8_t *)((uint32_t)self->last + 1);
        return (uint8_t *)((uint32_t)self->first + offset);
    }

    uint32_t size = last - first;
    uint32_t extra = first != 0 ? (size > 1 ? size : 1) : 1;
    uint32_t room = (first != 0 ? size : 0) + extra;
    uint8_t *fresh = (uint8_t *)CALL(Mem_Alloc, (int32_t)room >= 0 ? room : 0);

    uint8_t *out = fresh;
    for (uint8_t *src = self->first; src != pos; src++) {
        CALL(Vector_ConstructByte, out, src);
        out++;
    }
    CALL(Vector_ConstructByte, out, value);
    out++;
    uint8_t *old_last = self->last;
    for (uint8_t *src = pos; src != old_last; src++) {
        CALL(Vector_ConstructByte, out, src);
        out++;
    }
    CALL(Mem_Free, self->first);

    self->end = (uint8_t *)((uint32_t)fresh + room);
    uint32_t old_first = (uint32_t)self->first;
    if (old_first == 0) {
        self->first = fresh;
        self->last = (uint8_t *)((uint32_t)fresh + 1);
        return (uint8_t *)((uint32_t)fresh + offset);
    }
    uint32_t old_size = (uint32_t)self->last - old_first;
    self->first = fresh;
    self->last = (uint8_t *)((uint32_t)fresh + old_size + 1);
    return (uint8_t *)((uint32_t)fresh + offset);
}
