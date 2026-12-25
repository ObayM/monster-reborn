#include "../decomp.h"

/* vector<16-byte element>::insert(pos, const value&): returns pointer to inserted element */
GAME_FN(0x4784a0, THISCALL, uint32_t, Vector_InsertTileRef, (uint8_t *self, uint32_t pos, uint32_t val)) {
    uint32_t first = FIELD(uint32_t, self, 4);
    uint32_t last = FIELD(uint32_t, self, 8);
    int32_t index = ((int32_t)(pos - first)) >> 4;

    if ((uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xc) - last)) >> 4) >= 1) {
        if ((uint32_t)(((int32_t)(last - pos)) >> 4) >= 1) {
            CALL_THIS(AT_Vector_CopyTileRefs, self, last - 0x10, last, last);
            CALL(Vector_AssignRefsBackward, pos, FIELD(uint32_t, self, 8) - 0x10, FIELD(uint32_t, self, 8));
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        } else {
            CALL_THIS(AT_Vector_CopyTileRefs, self, pos, last, pos + 0x10);
            uint32_t grown_last = FIELD(uint32_t, self, 8);
            int32_t fill_count = 1 - (((int32_t)(grown_last - pos)) >> 4);
            CALL_THIS(AT_Vector_FillTileRefs, self, grown_last, (uint32_t)fill_count, val);
            CALL(SharedRef_FillRange, pos, FIELD(uint32_t, self, 8), val);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 0x10;
        return (uint32_t)(index * 0x10) + FIELD(uint32_t, self, 4);
    }

    int32_t growth;
    if (first == 0 || (growth = ((int32_t)(last - first)) >> 4, (uint32_t)growth <= 1)) {
        growth = 1;
    }
    int32_t count;
    if (first == 0) count = 0;
    else count = ((int32_t)(last - first)) >> 4;
    int32_t total = count + growth;
    int32_t alloc_count = total;
    if (alloc_count < 0) alloc_count = 0;
    uint32_t buffer = CALL(Mem_Alloc, (uint32_t)(alloc_count << 4));
    uint32_t dest = buffer;
    uint32_t src = FIELD(uint32_t, self, 4);
    while (src != pos) {
        CALL(SharedRef_CopyTile, dest, src);
        src += 0x10;
        dest += 0x10;
    }
    CALL(SharedRef_CopyTile, dest, val);
    dest += 0x10;
    CALL_THIS(AT_Vector_CopyTileRefs, self, pos, FIELD(uint32_t, self, 8), dest);
    CALL_THIS(AT_Vector_DestroyRefs, self, FIELD(uint32_t, self, 4), FIELD(uint32_t, self, 8));
    CALL(Mem_Free, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 0xc) = (uint32_t)(total << 4) + buffer;
    uint32_t kept = CALL(Vector_CountRefs, self);
    FIELD(uint32_t, self, 4) = buffer;
    FIELD(uint32_t, self, 8) = (kept + 1) * 0x10 + buffer;
    return (uint32_t)(index * 0x10) + buffer;
}
