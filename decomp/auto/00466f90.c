#include "../types/card_tile.h"

/* builds a card tile that flies from x,y to to_x,to_y and queues it in the flying tiles */
GAME_FN(0x466f90, THISCALL, uint32_t, DeckTable_AddFlyingTile,
        (Vector *self, uint32_t card, int32_t x, int32_t y, int32_t to_x, int32_t to_y))
{
    volatile CardTile *tile = (volatile CardTile *)CALL(Mem_Alloc, sizeof(CardTile));
    SharedRef ref;

    if (tile) {
        CALL(ScreenObject_Construct, (uint8_t *)tile, 1);
        CALL(CardArt_ConstructBase, (uint8_t *)&tile->sprite);

        tile->sprite.card = -1;
        tile->spiral_at_turn = -1;
        uint16_t face_wanted = tile->face_wanted;
        tile->to_x = 0;
        tile->from_x = 0;
        uint16_t face = tile->face;
        tile->remove = 0;
        tile->base.vtbl = ADDR(CardTile_Vtable);
        tile->x = 0;
        tile->y = 0;
        tile->to_y = 0;
        tile->from_y = 0;
        tile->scale = 0x10000;
        tile->angle = 0;
        tile->time = 0;
        tile->moving = 0;
        tile->face_wanted = (face_wanted & 0x3fc0) | 0x8014;
        tile->face = (face & 0x3ffe) | 0x8000;
        tile->base.layer = 3000;
        DeckTable_ShowPointed = 1;
        tile->turn = 0x100;
        tile->unknown_1d = 0;
        tile->copies = 0;
        tile->unknown_1e = 0;
        tile->motion = TILE_GLIDE;
        tile->picked = 0;
        tile->next_card = 0;
        DeckTable_SelectedTile = 0;
        tile->card = card;
        tile->sprite.card = card;
    }

    tile->to_x = to_x;
    tile->x = x;
    tile->y = y;
    tile->motion = TILE_GLIDE;
    tile->moving = 1;
    tile->to_y = to_y;
    tile->from_x = x;
    tile->from_y = y;
    tile->time = 0;

    ref.obj = NULL;
    ref.vtbl = ADDR(TileRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;

    CALL_THIS(GAME_VAR(uint32_t, ADDR(TileRef_Vtable) + 0x4), &ref);

    if (tile) {
        ref.obj = (void *)tile;
        ref.prev = &ref;
        ref.next = &ref;
    }

    CALL(Vector_InsertTileRefs, self, self->last, 1, &ref);

    ref.vtbl = ADDR(TileRef_Vtable);
    return CALL(SharedRef_Release, &ref);
}
