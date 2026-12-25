#include "../decomp.h"

/* allocates and initialises a 0x90-byte card tile, links it into rows[*row] and returns the new entry */
GAME_FN(0x464930, THISCALL, uint32_t, DeckTable_AddTile, (uint32_t self, uint32_t card, int32_t *row, uint32_t amount)) {
    uint32_t ref[4];
    uint32_t slot = (uint32_t)(*row + 2) * 0x10 + self;  /* &self->rows[*row] */
    int32_t count;
    uint32_t tile;
    int32_t offset;
    uint32_t entry;
    uint32_t release;

    if (FIELD(uint32_t, slot, 4) == 0) {
        count = 0;
    } else {
        count = ((int32_t)(FIELD(uint32_t, slot, 8) - FIELD(uint32_t, slot, 4))) >> 4;
    }

    tile = CALL(Mem_Alloc, 0x90);
    if (tile != 0) {
        CALL(ScreenObject_Construct, tile, 1);
        CALL(CardArt_ConstructBase, tile + 0x10);
        FIELD(uint32_t, tile, 0x14) = 0xffffffff;   /* sprite.card: none yet */
        FIELD(uint32_t, tile, 0x64) = 0;            /* to_x */
        FIELD(uint32_t, tile, 0x5c) = 0;            /* from_x */
        uint16_t wanted = FIELD(uint16_t, tile, 0x6e);  /* face_wanted */
        FIELD(uint32_t, tile, 0x68) = 0;            /* to_y */
        FIELD(uint32_t, tile, 0x60) = 0;            /* from_y */
        uint16_t face = FIELD(uint16_t, tile, 0x6c);
        wanted = (uint16_t)((wanted & 0x3fc0) | 0x8014);
        face = (uint16_t)((face & 0x3ffe) | 0x8000);
        FIELD(uint8_t, tile, 0x1c) = 0;             /* remove */
        FIELD(uint32_t, tile, 0) = ADDR(CardTile_Vtable);
        FIELD(uint32_t, tile, 0x54) = 0;            /* x */
        FIELD(uint32_t, tile, 0x58) = 0;            /* y */
        FIELD(uint32_t, tile, 0x78) = 0x10000;      /* scale */
        FIELD(uint32_t, tile, 0x7c) = 0;            /* angle */
        FIELD(uint32_t, tile, 0x80) = 0;            /* time */
        FIELD(uint8_t, tile, 0x84) = 0;             /* moving */
        FIELD(uint32_t, tile, 0x70) = 0xffffffff;   /* spiral_at_turn */
        FIELD(uint16_t, tile, 0x6e) = wanted;
        FIELD(uint16_t, tile, 0x6c) = face;
        FIELD(uint32_t, tile, 0xc) = 0;             /* base.layer */
        DeckTable_ShowPointed = 1;
        FIELD(uint32_t, tile, 0x74) = 0x100;        /* turn */
        FIELD(uint8_t, tile, 0x1d) = 0;
        FIELD(uint32_t, tile, 0x4c) = 0;            /* copies */
        FIELD(uint8_t, tile, 0x1e) = 0;
        FIELD(uint32_t, tile, 0x20) = 0;            /* motion */
        FIELD(uint32_t, tile, 0x44) = 0;            /* picked */
        FIELD(uint32_t, tile, 0x48) = 0;            /* next_card */
        DeckTable_SelectedTile = 0;
        FIELD(uint32_t, tile, 0x50) = card;
        FIELD(uint32_t, tile, 0x14) = card;
    }

    slot = (uint32_t)(*row + 2) * 0x10 + self;
    CALL(SharedRef_ConstructTile, (uint32_t)(uintptr_t)ref, 0, 0);
    release = *(uint32_t *)(uintptr_t)(ref[0] + 4);
    CALL_THIS(release, (uint32_t)(uintptr_t)ref);
    if (tile != 0) {
        ref[1] = tile;                      /* obj */
        ref[3] = (uint32_t)(uintptr_t)ref;  /* prev */
        ref[2] = (uint32_t)(uintptr_t)ref;  /* next */
    }
    CALL(Vector_InsertTileRef, slot, FIELD(uint32_t, slot, 8), (uint32_t)(uintptr_t)ref);
    CALL(SharedRef_DestructTile, (uint32_t)(uintptr_t)ref);

    offset = (int32_t)((uint32_t)count << 4);
    entry = FIELD(uint32_t, FIELD(uint32_t, self, ((uint32_t)*row << 4) + 0x24), (uint32_t)offset + 4);
    FIELD(uint32_t, entry, 0x18) = (uint32_t)*row;  /* entry->row */
    CALL(DeckTable_ChangeCount, self, card, (uint32_t)*row, amount);
    FIELD(uint32_t, self, 0x100 + (uint32_t)*row * 4) = 0;  /* self->sort[*row] */
    return FIELD(uint32_t, FIELD(uint32_t, self, ((uint32_t)*row << 4) + 0x24), (uint32_t)offset + 4);
}
