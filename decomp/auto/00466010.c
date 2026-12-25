#include "../types/deck_table.h"

/* refills shown[idx] from all[idx]: every entry when id is -1, otherwise the consecutive entries
 * from the first one with this card id on, stopping at the first that does not match */
GAME_FN(0x466010, THISCALL, void, DeckTable_FilterList, (DeckTable *self, int32_t idx, uint32_t id)) {
    Vector *shown = &self->shown[idx];
    Vector *all = &self->all[idx];
    SharedRef *new_last = (SharedRef *)CALL(Vector_AssignRefs, shown->last, shown->last, shown->first);
    CALL_THIS(AT_Vector_DestroyRefs, shown, new_last, shown->last);
    shown->last = (uint8_t *)new_last;

    if (id == 0xffffffff) {
        for (int32_t index = 0; ; index++) {
            SharedRef *entries = (SharedRef *)all->first;
            int32_t count = entries ? (int32_t)(all->last - (uint8_t *)entries) >> 4 : 0;
            if (index >= count) break;
            CALL(Vector8_InsertCopies, shown, shown->last, 1, &entries[index]);
        }
    } else {
        int32_t index = (int32_t)CALL(DeckTable_FindEntry, self, idx, 7, id, 1);
        for (;;) {
            SharedRef *entries = (SharedRef *)all->first;
            int32_t count = entries ? (int32_t)(all->last - (uint8_t *)entries) >> 4 : 0;
            if (index >= count) break;
            CardEntry *card_entry = (CardEntry *)entries[index].obj;
            uint32_t frame = CALL(Card_Frame, card_entry->card);
            if ((frame & 0xffff) != id) return;
            SharedRef *last = (SharedRef *)shown->last;
            SharedRef *match = (SharedRef *)all->first + index;
            if ((uint32_t)((int32_t)(shown->end - (uint8_t *)last) >> 4) < 1) {
                uint32_t ref_count = CALL(Vector_CountRefs, shown);
                uint32_t extra = ref_count <= 1 ? 1 : CALL(Vector_CountRefs, shown);
                uint32_t total = CALL(Vector_CountRefs, shown) + extra;
                uint32_t room = (int32_t)total < 0 ? 0 : total;
                SharedRef *buffer = (SharedRef *)CALL(Mem_Alloc, room << 4);
                SharedRef *insert_at = (SharedRef *)CALL_THIS(AT_Vector_CopyArrayRefs, shown, shown->first, last, buffer);
                CALL_THIS(AT_Vector_FillArrayRefs, shown, insert_at, 1, match);
                CALL_THIS(AT_Vector_CopyArrayRefs, shown, last, shown->last, insert_at + 1);
                CALL_THIS(AT_Vector_DestroyRefs, shown, shown->first, shown->last);
                CALL(Mem_Free, shown->first);
                shown->end = (uint8_t *)buffer + (total << 4);
                ref_count = CALL(Vector_CountRefs, shown);
                shown->first = (uint8_t *)buffer;
                shown->last = (uint8_t *)buffer + (ref_count + 1) * 16;
            } else {
                CALL_THIS(AT_Vector_CopyArrayRefs, shown, last, last, last + 1);
                SharedRef *moved_last = (SharedRef *)shown->last;
                CALL_THIS(AT_Vector_FillArrayRefs, shown, moved_last, 1 - ((int32_t)((uint8_t *)moved_last - (uint8_t *)last) >> 4), match);
                CALL(SharedRef_FillRange, last, shown->last, match);
                shown->last += 16;
            }
            index++;
        }
    }
}
