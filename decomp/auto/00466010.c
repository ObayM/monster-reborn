#include "../decomp.h"

/* refills shown[idx] from all[idx]: every entry when id is -1, otherwise the consecutive entries
 * from the first one with this card id on, stopping at the first that does not match */
GAME_FN(0x466010, THISCALL, void, DeckTable_FilterList, (uint8_t *self, int32_t idx, uint32_t id)) {
    uint8_t *shown = self + (idx + 0xb) * 16;   /* &self->shown[idx], a Vector: 0x4 first, 0x8 last, 0xc end */
    uint8_t *all = self + (idx + 7) * 16;       /* &self->all[idx] */
    uint32_t new_last = CALL(Vector_AssignRefs, FIELD(uint32_t, shown, 8), FIELD(uint32_t, shown, 8), FIELD(uint32_t, shown, 4));
    CALL_THIS(AT_Vector_DestroyRefs, shown, new_last, FIELD(uint32_t, shown, 8));
    FIELD(uint32_t, shown, 8) = new_last;
    if (id == 0xffffffff) {
        int32_t index = 0;
        uint32_t offset = 0;
        for (;;) {
            int32_t count;
            uint32_t first = FIELD(uint32_t, all, 4);
            if (first == 0) count = 0;
            else count = (int32_t)(FIELD(uint32_t, all, 8) - first) >> 4;
            if (index >= count) break;
            CALL(Vector8_InsertCopies, shown, FIELD(uint32_t, shown, 8), 1, FIELD(uint32_t, self, idx * 16 + 0x74) + offset);
            index++;
            offset += 0x10;
        }
    } else {
        int32_t index = (int32_t)CALL(DeckTable_FindEntry, self, idx, 7, id, 1);
        uint32_t offset = (uint32_t)index << 4;
        for (;;) {
            int32_t count;
            uint32_t first = FIELD(uint32_t, all, 4);
            uint32_t frame, last, entry;
            if (first == 0) count = 0;
            else count = (int32_t)(FIELD(uint32_t, all, 8) - first) >> 4;
            if (index >= count) break;
            frame = CALL(Card_Frame, *(uint32_t *)FIELD(uint32_t, (uint8_t *)(FIELD(uint32_t, self, idx * 16 + 0x74) + offset), 4));
            if ((frame & 0xffff) != id) return;
            last = FIELD(uint32_t, shown, 8);
            entry = offset + FIELD(uint32_t, self, idx * 16 + 0x74);
            if ((uint32_t)((int32_t)(FIELD(uint32_t, shown, 0xc) - last) >> 4) < 1) {
                uint32_t ref_count, extra, total, room, buffer, insert_at;
                ref_count = CALL(Vector_CountRefs, shown);
                if (ref_count <= 1) extra = 1;
                else extra = CALL(Vector_CountRefs, shown);
                total = CALL(Vector_CountRefs, shown) + extra;
                room = ((int32_t)total < 0) ? 0 : total;
                buffer = CALL(Mem_Alloc, room << 4);
                insert_at = CALL_THIS(AT_Vector_CopyArrayRefs, shown, FIELD(uint32_t, shown, 4), last, buffer);
                CALL_THIS(AT_Vector_FillArrayRefs, shown, insert_at, 1, entry);
                CALL_THIS(AT_Vector_CopyArrayRefs, shown, last, FIELD(uint32_t, shown, 8), insert_at + 0x10);
                CALL_THIS(AT_Vector_DestroyRefs, shown, FIELD(uint32_t, shown, 4), FIELD(uint32_t, shown, 8));
                CALL(Mem_Free, FIELD(uint32_t, shown, 4));
                FIELD(uint32_t, shown, 0xc) = (total << 4) + buffer;
                ref_count = CALL(Vector_CountRefs, shown);
                FIELD(uint32_t, shown, 4) = buffer;
                FIELD(uint32_t, shown, 8) = (ref_count + 1) * 16 + buffer;
            } else {
                uint32_t moved_last;
                CALL_THIS(AT_Vector_CopyArrayRefs, shown, last, last, last + 0x10);
                moved_last = FIELD(uint32_t, shown, 8);
                CALL_THIS(AT_Vector_FillArrayRefs, shown, moved_last, 1 - ((int32_t)(moved_last - last) >> 4), entry);
                CALL(SharedRef_FillRange, last, FIELD(uint32_t, shown, 8), entry);
                FIELD(uint32_t, shown, 8) += 0x10;
            }
            index++;
            offset += 0x10;
        }
    }
}
