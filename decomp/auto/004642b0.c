#include "../types/deck_table.h"
#include "../pictures.h"

/* makes sure the slot's badge exists, then points it at the card row and the newest card picture */
GAME_FN(0x4642b0, THISCALL, uint32_t, DeckTable_ShowNewBadge, (DeckTable *self, int32_t slot))
{
    uint32_t badge_offset = (uint32_t)slot << 4;
    uint8_t *badges = (uint8_t *)FIELD(uint32_t, self, 0xa6c);
    uint8_t *entry = badges + badge_offset;
    uint32_t existing = FIELD(uint32_t, entry, 4);

    if (existing != 0)
        return existing;

    uint8_t *created = (uint8_t *)CALL(Mem_Alloc, 0xe0);
    if (created != 0) {
        CALL(ScreenObject_Construct, created, 1);
        CALL(SharedRef_ConstructBadge, created + 0x10, 0, 0);
        FIELD(uint32_t, created, 0x24) = 0;
        FIELD(uint32_t, created, 0x28) = 1;
        FIELD(uint32_t, created, 0x2c) = 0;
        FIELD(uint32_t, created, 0x30) = 0;
        FIELD(uint32_t, created, 0x40) = 0;
        FIELD(uint32_t, created, 0x44) = 0;
        CALL(Surface_Construct, created + 0x48);
        FIELD(uint8_t, created, 0xc8) = 1;
        FIELD(uint32_t, created, 0xdc) = 0xffffffff;
        FIELD(uint32_t, created, 0x00) = ADDR(NewBadge_Vtable);
        FIELD(uint32_t, created, 0xd8) = 0;
        FIELD(uint32_t, created, 0xd4) = 0;
    }

    uint32_t vtbl = FIELD(uint32_t, entry, 0);
    CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), entry);

    if (created != 0) {
        FIELD(uint32_t, entry, 4) = (uint32_t)created;
        FIELD(uint32_t, entry, 0xc) = (uint32_t)entry;
        FIELD(uint32_t, entry, 0x8) = (uint32_t)entry;
    }

    uint8_t *badge = (uint8_t *)FIELD(uint32_t, entry, 4);
    FIELD(uint32_t, badge, 0x20) = (uint32_t)((char *)self + 0x114);
    CALL(NewBadge_SetAnimation, badge, 0x13, 5, 5, 4, 0, 0);

    uint32_t origin_y = GAME_VAR(uint32_t, ADDR(DeckTable_OriginY));
    uint32_t origin_x = GAME_VAR(uint32_t, ADDR(DeckTable_ListOriginX));
    FIELD(uint32_t, badge, 0x0c) = 0x835;
    FIELD(uint32_t, badge, 0xd4) = origin_x - 3;
    FIELD(uint32_t, badge, 0xd8) = origin_y + (uint32_t)slot * 55 + 0xf;
    FIELD(uint32_t, badge, 0xdc) = slot;

    uint32_t picture = NewBadge_Picture;
    if (picture == 0xffffffff)
        return picture;
    FIELD(uint32_t, badge, 0x38) = picture;
    FIELD(uint32_t, badge, 0x30) = NewBadge_Frame;
    uint32_t picture_info = NewBadge_PictureInfo;
    FIELD(uint32_t, badge, 0x44) = picture_info;
    return picture_info;
}
