#include "../types/deck_table.h"

/* the "new" badge, as far as this function touches it */
typedef struct Badge {
    ScreenObject base;          /* 0x00 */
    SharedRef ref;              /* 0x10 */
    Layout *pictures;           /* 0x20 */
    uint32_t unknown_24;
    uint32_t unknown_28;
    uint32_t unknown_2c;
    uint32_t frame_index;       /* 0x30 */
    uint32_t unknown_34;
    uint32_t unknown_38;
    uint32_t unknown_3c;
    uint32_t unknown_40;
    int32_t travel;             /* 0x44 */
    Surface surface;            /* 0x48 */
    uint8_t unknown_c8;
    uint8_t unknown_c9[0x0b];
    int32_t x;                  /* 0xd4 */
    int32_t y;                  /* 0xd8 */
    int32_t slot;               /* 0xdc */
} Badge;

/* makes sure the slot's badge exists, then places it beside its row of the trunk list */
GAME_FN(0x4642b0, THISCALL, uint32_t, DeckTable_ShowNewBadge, (DeckTable *self, int32_t slot)) {
    SharedRef *entry = &((SharedRef *)self->badges.first)[slot];
    if (entry->obj) return (uint32_t)entry->obj;

    Badge *created = (Badge *)CALL(Mem_Alloc, sizeof(Badge));
    if (created) {
        CALL(ScreenObject_Construct, &created->base, 1);
        CALL(SharedRef_ConstructBadge, &created->ref, 0, 0);
        created->unknown_24 = 0;
        created->unknown_28 = 1;
        created->unknown_2c = 0;
        created->frame_index = 0;
        created->unknown_40 = 0;
        created->travel = 0;
        CALL(Surface_Construct, &created->surface);
        created->unknown_c8 = 1;
        created->slot = -1;
        created->base.vtbl = ADDR(NewBadge_Vtable);
        created->y = 0;
        created->x = 0;
    }

    /* let go of the badge that was there before */
    VCALL(entry, 4);
    if (created) {
        entry->obj = created;
        entry->prev = entry;
        entry->next = entry;
    }

    Badge *badge = (Badge *)entry->obj;
    badge->pictures = &self->pictures;
    CALL(NewBadge_SetAnimation, badge, 0x13, 5, 5, 4, 0, 0);

    int32_t origin_y = DeckTable_OriginY;
    int32_t origin_x = DeckTable_ListOriginX;
    badge->base.layer = 0x835;
    badge->x = origin_x - 3;
    badge->y = origin_y + slot * 55 + 15;
    badge->slot = slot;

    uint32_t saved = NewBadge_Picture;
    if (saved == 0xffffffff) return saved;
    badge->unknown_38 = saved;
    badge->frame_index = NewBadge_Frame;
    uint32_t info = NewBadge_PictureInfo;
    badge->travel = info;
    return info;
}
