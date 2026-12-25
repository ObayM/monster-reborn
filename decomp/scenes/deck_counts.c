/* Card type totals and count lists */
#include "../types/deck_table.h"

/* adds a value to one of the stat counters chosen by kind and updates the matching label's picture */
GAME_FN(0x464580, THISCALL, void, DeckTable_CountCard, (DeckTable *self, uint32_t card, int32_t kind, int32_t amount)) {
    int32_t count;
    if (kind == 0) {
        uint32_t frame = CALL(Card_Frame, card) & 0xffff;
        switch (frame) {
        case 0: self->totals[0] += amount; break;   /* normal */
        case 1: self->totals[1] += amount; break;   /* effect */
        case 2: self->totals[7] += amount; break;   /* fusion */
        case 3: self->totals[4] += amount; break;   /* ritual */
        case 7: self->totals[2] += amount; break;   /* spell */
        case 8: self->totals[3] += amount; break;   /* trap */
        }
        count = self->totals[5] + amount;
        self->totals[5] = count;
        if (count >= 40 && count <= 80) {
            CALL(Label_SetPicture, &self->counts[5], 0, 9);
        } else {
            CALL(Label_SetPicture, &self->counts[5], 1, 9);
        }
    } else if (kind == 1) {
        count = self->totals[6] + amount;
        self->totals[6] = count;
        CALL(Label_SetPicture, &self->counts[6], count > 15 ? 1 : 0, 9);
    } else if (kind == 2) {
        count = self->totals[7] + amount;
        self->totals[7] = count;
        CALL(Label_SetPicture, &self->counts[7], count > 15 ? 1 : 0, 9);
    }
}

/* calls the destructor of every shared reference between two pointers; the caller empties the range */
static void DestroyRange(SharedRef *begin, SharedRef *end) {
    for (SharedRef *ref = begin; ref != end; ref++) {
        uint32_t vtbl = ref->vtbl;
        CALL_THIS(*(uint32_t *)vtbl, ref, 0);
    }
}

/* destroys every card list (rows, all and shown, one group per iteration) and resets the sorts and totals */
static void ClearLists(DeckTable *self) {
    Vector *rows = self->rows;
    Vector *all = self->all;
    Vector *shown = self->shown;
    int32_t *unknown_f0 = self->unknown_f0;
    int32_t *sorts = self->sort;

    for (int group = 0; group < 4; group++) {
        SharedRef *begin;

        begin = (SharedRef *)rows[group].first;
        DestroyRange(begin, (SharedRef *)rows[group].last);
        rows[group].last = (uint8_t *)begin;

        begin = (SharedRef *)all[group].first;
        DestroyRange(begin, (SharedRef *)all[group].last);
        all[group].last = (uint8_t *)begin;

        begin = (SharedRef *)shown[group].first;
        DestroyRange(begin, (SharedRef *)shown[group].last);
        shown[group].last = (uint8_t *)begin;

        unknown_f0[group] = -1;
        sorts[group] = 0;
    }

    for (int i = 0; i < 8; i++)
        self->totals[i] = 0;
}

GAME_FN(0x4646d0, THISCALL, void, DeckTable_Clear, (DeckTable *self)) {
    ClearLists(self);
}

/* std::vector<SharedRef>::reserve for one of the rows */
GAME_FN(0x464810, THISCALL, void, DeckTable_ReserveRow, (DeckTable *self, int32_t row, uint32_t room)) {
    Vector *refs = (Vector *)((uint32_t)(row + 2) * sizeof(Vector) + (uint32_t)self);    /* &self->rows[row] */
    uint32_t capacity = 0;
    if (refs->first != 0)
        capacity = (uint32_t)((int32_t)((uint32_t)refs->end - (uint32_t)refs->first) >> 4);
    if (capacity >= room)
        return;

    uint32_t fresh = CALL(Mem_Alloc, ((int32_t)room < 0 ? 0 : room) << 4);
    uint32_t end = (uint32_t)refs->last;
    uint32_t ref = (uint32_t)refs->first;
    uint32_t to = fresh;
    for (; ref != end; ref += sizeof(SharedRef), to += sizeof(SharedRef))
        CALL(SharedRef_CopyTile, to, ref);
    end = (uint32_t)refs->last;
    for (ref = (uint32_t)refs->first; ref != end; ref += sizeof(SharedRef)) {
        uint32_t vtbl = FIELD(uint32_t, ref, 0);
        CALL_THIS(vtbl ? FIELD(uint32_t, vtbl, 0) : 0, ref, 0);
    }
    CALL(Mem_Free, refs->first);

    uint32_t old = (uint32_t)refs->first;
    refs->end = (uint8_t *)((room << 4) + fresh);
    if (old == 0) {
        refs->first = (uint8_t *)fresh;
        refs->last = (uint8_t *)fresh;
        return;
    }
    uint32_t size = (uint32_t)((int32_t)((uint32_t)refs->last - old) >> 4);
    refs->first = (uint8_t *)fresh;
    refs->last = (uint8_t *)((size << 4) + fresh);
}

/* updates the totals and moves one copy between the trunk and its row */
GAME_FN(0x4648e0, THISCALL, void, DeckTable_ChangeCount, (DeckTable *self, uint32_t card, uint32_t row, int32_t amount)) {
    CALL(DeckTable_CountCard, self, card, row, amount);
    if (amount > 0) {
        CALL(DeckTable_AddToList, self, row, card, 1);
        return;
    }
    if (amount < 0) {
        CALL(DeckTable_TakeFromList, self, row, card, 1);
    }
}

/* adds amount to the count of the entry with the given card in that row's shown list, creating the entry if missing;
 * returns the new count, or 0 when the trunk already lists the card */
GAME_FN(0x464c80, THISCALL, uint32_t, DeckTable_AddToList, (DeckTable *self, int32_t type, int32_t card, int32_t amount)) {
    Vector *list = &self->shown[type];
    SharedRef *entries;
    int32_t count;

    if (type == DECK_ROW_TRUNK) {
        Vector *trunk = &self->all[DECK_ROW_TRUNK];
        int32_t i = 0;
        for (;;) {
            entries = (SharedRef *)trunk->first;
            count = entries ? (int32_t)((uint8_t *)trunk->last - (uint8_t *)entries) >> 4 : 0;
            if (i >= count) break;
            CardEntry *entry = entries[i].obj;
            if (entry->card == card) {
                entry->count = entry->count + amount;
                return 0;
            }
            i++;
        }
    }

    int32_t i = 0;
    for (;;) {
        entries = (SharedRef *)list->first;
        count = entries ? (int32_t)((uint8_t *)list->last - (uint8_t *)entries) >> 4 : 0;
        if (i >= count) break;
        if (((CardEntry *)entries[i].obj)->card == card) break;
        i++;
    }

    entries = (SharedRef *)list->first;
    count = entries ? (int32_t)((uint8_t *)list->last - (uint8_t *)entries) >> 4 : 0;

    if (i == count) {
        CardEntry *entry = (CardEntry *)CALL(Mem_Alloc, 0xc);
        if (entry != NULL) {
            entry->count = 1;
            entry->card = card;
            entry->first = -1;
        }
        SharedRef ref;
        ref.obj = NULL;
        ref.vtbl = ADDR(ArrayRef_Vtable);
        ref.prev = NULL;
        ref.next = NULL;
        CALL(SharedRef_Set, &ref, entry);
        CALL(Vector_InsertArrayRef, list, list->last, &ref);
        CALL(SharedRef_DestructArray, &ref);
    } else {
        CardEntry *entry = entries[i].obj;
        entry->count = entry->count + amount;
    }
    entries = (SharedRef *)list->first;
    return ((CardEntry *)entries[i].obj)->count;
}

typedef struct TmpList TmpList;

struct TmpList {
    uint32_t vtbl;      /* 0x00 */
    uint32_t *node;     /* 0x04 */
    TmpList *next;      /* 0x08 */
    TmpList *prev;      /* 0x0c */
};
_Static_assert(offsetof(TmpList, vtbl) == 0 && offsetof(TmpList, node) == 4 &&
               offsetof(TmpList, next) == 8 && offsetof(TmpList, prev) == 0xc, "TmpList");

/* builds two single-node temp lists holding (card,count,-1) and inserts them into the shown list and the backing list of a row */
GAME_FN(0x464e20, THISCALL, void, DeckTable_AppendTrunkEntry, (uint8_t *self, uint32_t row, uint32_t card, uint32_t count)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    TmpList *shown_ref = (TmpList *)(frame + 0x24);
    TmpList *all_ref = (TmpList *)(frame + 0x14);
    TmpList *next;
    uint32_t *entry;
    uint8_t *vector;

    entry = (uint32_t *)CALL(Mem_Alloc, 0xc);
    if (entry) {
        entry[0] = card;
        entry[1] = count;
        entry[2] = 0xffffffffu;
    }
    vector = self + (row + 0xbu) * 0x10u;
    shown_ref->node = NULL;
    shown_ref->prev = NULL;
    shown_ref->next = NULL;
    shown_ref->vtbl = ADDR(ArrayRef_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ArrayRef_Vtable) + 0x4), shown_ref);
    if (entry) {
        shown_ref->node = entry;
        shown_ref->prev = shown_ref;
        shown_ref->next = shown_ref;
    }
    CALL(Vector_InsertArrayRef, vector, FIELD(uint32_t, vector, 8), shown_ref);
    shown_ref->vtbl = ADDR(ArrayRef_Vtable);
    CALL(SurfaceFactoryRef_Release, shown_ref);

    entry = (uint32_t *)CALL(Mem_Alloc, 0xc);
    if (entry) {
        entry[0] = card;
        entry[1] = count;
        entry[2] = 0xffffffffu;
    }
    vector = self + (row + 7u) * 0x10u;
    all_ref->node = NULL;
    all_ref->vtbl = ADDR(ArrayRef_Vtable);
    all_ref->prev = NULL;
    all_ref->next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ArrayRef_Vtable) + 0x4), all_ref);
    if (entry) {
        all_ref->node = entry;
        all_ref->prev = all_ref;
        all_ref->next = all_ref;
    }
    CALL(Vector8_InsertCopies, vector, FIELD(uint32_t, vector, 8), 1, all_ref);
    next = all_ref->next;
    all_ref->vtbl = ADDR(ArrayRef_Vtable);
    if (next) {
        if (next == all_ref) {
            CALL(Mem_Free, all_ref->node);
            return;
        }
        next->prev = all_ref->prev;
        all_ref->prev->next = next;
    }
}

/* std::vector<SharedRef>::reserve */
static void Reserve(Vector *refs, uint32_t room) {
    uint32_t capacity = 0;
    if (refs->first != 0)
        capacity = (uint32_t)((int32_t)((uint32_t)refs->end - (uint32_t)refs->first) >> 4);
    if (capacity < room) {
        uint32_t fresh = CALL(Mem_Alloc, ((int32_t)room < 0 ? 0 : room) << 4);
        uint32_t end = (uint32_t)refs->last;
        uint32_t ref = (uint32_t)refs->first;
        uint32_t to = fresh;
        for (; ref != end; ref += sizeof(SharedRef), to += sizeof(SharedRef))
            CALL(SharedRef_CopyArray, to, ref);
        end = (uint32_t)refs->last;
        for (ref = (uint32_t)refs->first; ref != end; ref += sizeof(SharedRef))
            VCALL(ref, 0, 0);
        CALL(Mem_Free, refs->first);

        refs->end = (uint8_t *)((room << 4) + fresh);
        uint32_t size = 0;
        if (refs->first != 0)
            size = (uint32_t)((int32_t)((uint32_t)refs->last - (uint32_t)refs->first) >> 4);
        refs->first = (uint8_t *)fresh;
        refs->last = (uint8_t *)((size << 4) + fresh);
    }
}

/* makes room in a row's list of all cards and in its sorted and filtered one */
GAME_FN(0x464fc0, THISCALL, void, DeckTable_ReserveLists, (DeckTable *self, uint32_t row, uint32_t room)) {
    Reserve(&self->shown[row], room);
    Reserve(&self->all[row], room);
}

/* how many entries one of the shown lists holds, counted the way the original counts it */
static int32_t Shown_Count(Vector *list) {
    uint32_t diff;
    if (!list->first)
        return 0;
    diff = (uint32_t)list->last - (uint32_t)list->first;
    if ((int32_t)diff < 0)
        return (int32_t)~((~diff) >> 4); /* the same as an arithmetic shift right by 4 */
    return (int32_t)(diff >> 4);
}

/* take the given number of copies of the given card out of one of the shown lists,
   removing the entry entirely when it runs out */
GAME_FN(0x465150, THISCALL, uint32_t, DeckTable_TakeFromList, (DeckTable *self, int32_t slot, uint32_t key, int32_t amount)) {
    Vector *list = &self->shown[slot];
    int32_t idx = 0;
    uint32_t offset = 0;
    int32_t count;

    for (;;) {
        SharedRef *ref;
        count = Shown_Count(list);
        if (idx >= count)
            break;
        ref = (SharedRef *)((uint8_t *)list->first + offset);
        if (((CardEntry *)ref->obj)->card == key)
            break;
        idx++;
        offset += 0x10u;
    }
    count = Shown_Count(list);
    if (idx == count)
        return 0;

    if (slot == DECK_ROW_TRUNK) {
        SharedRef *ref = (SharedRef *)((uint8_t *)list->first + (uint32_t)idx * 0x10u);
        CardEntry *entry = (CardEntry *)ref->obj;
        int32_t left = entry->count;
        if (left >= amount)
            entry->count = left - amount;
        ref = (SharedRef *)((uint8_t *)list->first + (uint32_t)idx * 0x10u);
        return (uint32_t)((CardEntry *)ref->obj)->count;
    }

    {
        SharedRef *ref = (SharedRef *)((uint8_t *)list->first + (uint32_t)idx * 0x10u);
        CardEntry *entry = (CardEntry *)ref->obj;
        int32_t left = entry->count;
        if (left > amount) {
            entry->count = left - amount;
            ref = (SharedRef *)((uint8_t *)list->first + (uint32_t)idx * 0x10u);
            return (uint32_t)((CardEntry *)ref->obj)->count;
        }
        {
            /* the entry goes away: move the ones after it down, then let the last one go */
            SharedRef *src = ref + 1;
            SharedRef *last = (SharedRef *)list->last;
            if (src != last) {
                SharedRef *dst = src - 1;
                do {
                    CALL(SharedRef_Assign, dst, src);
                    src++;
                    dst++;
                } while (src != last);
            }
            last = (SharedRef *)list->last;
            {
                SharedRef *spare = last - 1;
                if (spare != last) {
                    do {
                        CALL_THIS(FIELD(uint32_t, spare->vtbl, 0), spare, 0);
                        spare++;
                    } while (spare != last);
                }
            }
            list->last = (uint8_t *)((SharedRef *)list->last - 1);
            return 0;
        }
    }
}

/* counts the tiles being picked up in the main, side and fusion rows: one counts when its card kind (tile field 0x44) is set */
GAME_FN(0x465280, THISCALL, int32_t, DeckTable_CountPicked, (DeckTable *self)) {
    int32_t count = 0;
    Vector *rows = self->rows;
    int32_t left = 3;
    do {
        SharedRef *cards = (SharedRef *)rows->first;
        int32_t i = 0;
        uint32_t offset = 0;
        for (;;) {
            int32_t size = cards ? (int32_t)(rows->last - (uint8_t *)cards) >> 4 : 0;
            if (i >= size) break;
            uint32_t tile = FIELD(uint32_t, (uint8_t *)cards + offset, 4);
            if (FIELD(uint32_t, tile, 0x44) != 0) {
                count++;
            }
            i++;
            offset += 0x10;
        }
        rows++;
        left--;
    } while (left != 0);
    return count;
}

/* clears the picked card and the picked flag of every tile in the main, side and fusion rows */
GAME_FN(0x4652d0, THISCALL, void, DeckTable_ClearPicked, (DeckTable *self)) {
    DeckTable_SelectedTile = 0;
    self->held = 0;
    self->holding = 0;
    self->selected_row = -1;
    self->selected = -1;
    for (int row = DECK_ROW_MAIN; row <= DECK_ROW_FUSION; row++) {
        Vector *tiles = &self->rows[row];
        int32_t index = 0;
        for (;;) {
            SharedRef *first = (SharedRef *)tiles->first;
            int32_t count = first ? (int32_t)(tiles->last - (uint8_t *)first) >> 4 : 0;
            if (index >= count)
                break;
            SharedRef *tile = &first[index];
            index++;
            FIELD(uint32_t, tile->obj, 0x44) = 0;
        }
    }
}
