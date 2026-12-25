#include "../types/deck_table.h"

/* assigns this undo step from the one passed by value on the stack, then destroys and frees the source */
GAME_FN(0x462d80, THISCALL, uint32_t, UndoStep_Set,
        (UndoStep *self, uint32_t cards_alloc, uint8_t *cards_first, uint8_t *cards_last,
         uint32_t cards_cap, uint32_t from_row, uint32_t to_row)) {
    /* the six arguments after this are the source step, still read in place on the stack */
    UndoStep *source = STACK_ARGS(UndoStep, 0);

    if (self != source) {
        uint8_t *from = source->cards.first;
        uint8_t *to = source->cards.last;
        uint32_t source_count = from ? (uint32_t)((int32_t)(to - from) >> 3) : 0;
        uint32_t self_count = self->cards.first
            ? (uint32_t)((int32_t)(self->cards.last - self->cards.first) >> 3) : 0;

        if (source_count > self_count) {
            uint32_t room = CALL(Vector8_GetCapacity, self);
            if (CALL(Vector8_GetCount, source) > room) {
                /* nothing fits: throw the old cards away and move the source into a fresh buffer */
                CALL_THIS(AT_Vector_FreeOwnedRange, self, self->cards.first, self->cards.last);
                CALL(Mem_Free, self->cards.first);
                int32_t count = (int32_t)CALL(Vector8_GetCount, source);
                if (count < 0)
                    count = 0;
                uint8_t *fresh = (uint8_t *)CALL(Mem_Alloc, (uint32_t)count << 3);
                uint8_t *move_to = source->cards.last;
                self->cards.first = fresh;
                uint8_t *filled = (uint8_t *)CALL_THIS(AT_Vector8_MoveConstructRange, self, source->cards.first, move_to, fresh);
                self->cards.last = filled;
                self->cards.end = filled;
            } else {
                /* the old cards give their room up: move over them, then construct the rest */
                uint8_t *kept = source->cards.first;
                uint32_t old_count = CALL(Vector8_GetCount, self);
                uint8_t *mid = kept + (old_count << 3);
                CALL(Vector8_MoveArrays, source->cards.first, mid, self->cards.first);
                uint8_t *old_last = self->cards.last;
                CALL_THIS(AT_Vector8_MoveConstructRange, self, mid, source->cards.last, old_last);
                uint32_t count = CALL(Vector8_GetCount, source);
                self->cards.last = (uint8_t *)((uint32_t)self->cards.first + (count << 3));
            }
        } else {
            /* everything fits: move over what is there and free what is left of the old cards */
            uint8_t *filled = (uint8_t *)CALL(Vector8_MoveArrays, from, to, self->cards.first);
            CALL_THIS(AT_Vector_FreeOwnedRange, self, filled, self->cards.last);
            uint32_t count = CALL(Vector8_GetCount, source);
            self->cards.last = (uint8_t *)((uint32_t)self->cards.first + (count << 3));
        }
    }

    uint32_t source_from_row = source->from_row;
    uint32_t source_to_row = source->to_row;
    uint8_t *last = source->cards.last;
    self->from_row = source_from_row;
    self->to_row = source_to_row;

    for (OwnedPtr *entry = (OwnedPtr *)source->cards.first; entry != (OwnedPtr *)last; entry++) {
        if (entry->owns)
            CALL(Mem_Free, entry->ptr);
    }
    return CALL(Mem_Free, source->cards.first);
}
