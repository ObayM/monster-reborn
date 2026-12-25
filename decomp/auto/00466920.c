#include "../types/card_tile.h"
#include "../types/deck_table.h"

/* Creates the tile for a trunk card in self->trunk_card if needed and centers it over one trunk cell */
GAME_FN(0x466920, THISCALL, uint32_t, DeckTable_PickUpTrunkCard,
    (DeckTable *self, uint32_t row, uint32_t card, uint32_t line, uint32_t flag)) {
    CardTile *tile;
    if (!self->trunk_card.obj) {
        tile = (CardTile *)CALL(Mem_Alloc, sizeof(CardTile));
        /* original also spills the allocation result into the frame slot at esp+0x18 */
        FIELD(uint32_t, (uint8_t *)guest_frame(), 0x18) = (uint32_t)tile;
        if (tile) {
            CALL(ScreenObject_Construct, tile, 1);
            CALL(CardSprite_Construct, &tile->sprite, 0xffffffff);
            tile->face_wanted = (tile->face_wanted & 0x3fc0) | 0x8014;
            tile->face = (tile->face & 0x3ffe) | 0x8000;
            tile->to_x = 0;
            tile->to_y = 0;
            tile->from_x = 0;
            tile->remove = 0;
            tile->base.vtbl = ADDR(CardTile_Vtable);
            tile->x = 0;
            tile->y = 0;
            tile->from_y = 0;
            tile->scale = 0x10000;
            tile->angle = 0;
            tile->time = 0;
            tile->moving = 0;
            tile->spiral_at_turn = 0xffffffff;
            tile->base.layer = 0x7d3;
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
        SharedRef *ref = &self->trunk_card;
        VCALL(ref, 4);
        if (tile) {
            ref->obj = tile;
            ref->prev = ref;
            ref->next = ref;
        }
    } else {
        tile = self->trunk_card.obj;
        tile->card = card;
        tile->sprite.card = card;
    }

    tile = self->trunk_card.obj;
    tile->unknown_1e = flag;

    tile = self->trunk_card.obj;
    uint32_t index = tile->turn > 0x7f ? tile->sprite.card : 0;

    Surface *surface = (Surface *)CALL(ImageList_Get, CardArt_MiniList, index);
    VCALL(surface, SURFACE_GET_SIZE, (uint32_t)((uint8_t *)guest_frame() + 0x14), (uint32_t)((uint8_t *)guest_frame() + 0x10));

    tile = self->trunk_card.obj;
    tile->row = row;
    tile = self->trunk_card.obj;
    tile->copies = 1;

    int32_t width = ORIG_STACK(int32_t, 0x14);
    int32_t height = ORIG_STACK(int32_t, 0x10);

    uint32_t y = (uint32_t)line * 55u + GAME_VAR(uint32_t, ADDR(DeckTable_OriginY)) + (uint32_t)(height / 2);
    uint32_t x = (uint32_t)(width / 2) + GAME_VAR(uint32_t, ADDR(DeckTable_ListOriginX));

    tile = self->trunk_card.obj;
    tile->motion = TILE_GLIDE;
    tile->moving = 1;
    tile->from_x = x;
    tile->x = x;
    tile->to_x = x;
    tile->from_y = y;
    tile->y = y;
    tile->to_y = y;
    tile->time = 0x100;
    return x;
}
