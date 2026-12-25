/* Undo and redo of card moves */
#include "../types/deck_table.h"

/* constructs the nine undo steps and clears the ring's three indices */
GAME_FN(0x462c70, THISCALL, void *, UndoRing_Construct, (UndoRing *self)) {
    CALL(Array_ConstructEach, self, sizeof(UndoStep), 9, AT_Vector_Construct, AT_Vector_FreeEntries);
    self->newest = 0;
    self->oldest = 0;
    self->current = 0;
    return self;
}

/* moves the given card list into the next ring slot as an undo step, then destroys the leftover source */
GAME_FN(0x462ca0, THISCALL, uint32_t, UndoRing_Push,
        (UndoRing *self, uint32_t cards_alloc, uint32_t cards_first, uint32_t cards_last,
         uint32_t cards_cap, uint32_t from_row, uint32_t to_row)) {
    uint32_t moved[4];
    uint32_t source[6];
    uint32_t saved_from_row = from_row;
    uint32_t saved_to_row = to_row;

    int32_t current = self->current;
    int32_t next = (int32_t)((uint32_t)current + 1u) % 9;
    self->current = next;

    source[0] = cards_alloc;
    source[1] = cards_first;
    source[2] = cards_last;
    source[3] = cards_cap;
    source[4] = from_row;
    source[5] = (uint32_t)(uintptr_t)moved;

    CALL(UndoStep_MoveCards, moved, source);

    cards_first = source[1];
    cards_last = source[2];

    int32_t slot_index = self->current;
    UndoStep *slot = &self->steps[slot_index];
    CALL(UndoStep_Set, slot, moved[0], moved[1], moved[2], moved[3], saved_from_row, saved_to_row);

    int32_t newest = self->current;
    int32_t oldest = self->oldest;
    self->newest = newest;
    if (oldest == newest) {
        self->oldest = (int32_t)((uint32_t)oldest + 1u) % 9;
    }

    uint32_t entry_address = cards_first;
    if (entry_address != cards_last) {
        do {
            OwnedPtr *entry = (OwnedPtr *)(uintptr_t)entry_address;
            if (entry->owns) {
                CALL(Mem_Free, (uint32_t)(uintptr_t)entry->ptr);
            }
            entry_address += 8u;
        } while (entry_address != cards_last);
    }

    return CALL(Mem_Free, cards_first);
}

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

/* clone an 8-byte-element list into a freshly allocated buffer, consuming the source entries */
typedef struct CopyEntry CopyEntry;

struct CopyEntry {
    uint8_t flag;    /* 0x00 */
    uint8_t pad[3];  /* 0x01 */
    uint32_t value;  /* 0x04 */
};
_Static_assert(sizeof(CopyEntry) == 8 && offsetof(CopyEntry, value) == 4, "CopyEntry");

typedef struct CopyList CopyList;

struct CopyList {
    uint8_t flag;       /* 0x00 */
    CopyEntry *begin;   /* 0x04 */
    CopyEntry *end;     /* 0x08 */
    CopyEntry *cap;     /* 0x0c */
};
_Static_assert(offsetof(CopyList, begin) == 4 && offsetof(CopyList, end) == 8 &&
               offsetof(CopyList, cap) == 0xc, "CopyList");

/* Copies the list of cards, taking ownership from the source. */
GAME_FN(0x462f00, THISCALL, CopyList *, UndoStep_MoveCards, (CopyList *self, CopyList *source)) {
    self->flag = source->flag;

    int32_t count;
    if (source->begin == NULL) {
        count = 0;
    } else {
        int32_t diff = (int32_t)((uint32_t)source->end - (uint32_t)source->begin);
        count = diff >> 3;
    }
    if (count < 0) {
        count = 0;
    }

    uint32_t size = (uint32_t)count * 8u;
    uintptr_t dest = (uintptr_t)CALL(Mem_Alloc, size);
    self->begin = (CopyEntry *)dest;

    uintptr_t src_entry = (uintptr_t)source->begin;
    uintptr_t src_end = (uintptr_t)source->end;
    while (src_entry != src_end) {
        if (dest != 0) {
            uint8_t flag = *(uint8_t *)src_entry;
            *(uint8_t *)dest = flag;
            uint32_t value = *(uint32_t *)(src_entry + 4);
            *(uint8_t *)src_entry = 0;
            *(uint32_t *)(dest + 4) = value;
        }
        src_entry += 8;
        dest += 8;
    }

    self->end = (CopyEntry *)dest;
    self->cap = (CopyEntry *)dest;
    return self;
}

/* hands out the undo step at the cursor and moves the cursor back, wrapping from 0 to 8; NULL once it has reached the oldest step */
GAME_FN(0x462f70, THISCALL, uint32_t, UndoRing_StepBack, (UndoRing *self)) {
    uint32_t index = self->current;
    if (index == self->oldest) {
        return 0;
    }
    uint32_t slot = (uint32_t)(uintptr_t)&self->steps[index];
    self->current = (index == 0) ? 8 : index - 1;
    return slot;
}

/* moves the cursor forward, wrapping from 8 to 0, and hands out the step it lands on; NULL once it is at the newest step */
GAME_FN(0x462fb0, THISCALL, uint32_t, UndoRing_StepForward, (UndoRing *self)) {
    if (self->current == self->newest) {
        return 0;
    }
    self->current = (self->current + 1) % 9;
    return (uint32_t)(uintptr_t)&self->steps[self->current];
}

/* destroys the ring's nine undo steps */
GAME_FN(0x463d50, THISCALL, uint32_t, UndoRing_Destruct, (UndoRing *ring)) {
    return CALL(Array_DestructEach, ring, sizeof(UndoStep), 9, AT_Vector_FreeEntries);
}
