/* Badge on cards not seen yet */
#include "../types/asset_list.h"
#include "../types/deck_table.h"
#include "../pictures.h"
#include "../pixels.h"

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

GAME_DELETE(0x464430, NewBadge_Delete, NewBadge_Destruct)

/* the object behind a "new card" badge: screen object base, its SharedRef ring node and its surface */
typedef struct Node Node;

struct Node {
    uint32_t vtbl;          /* 0x00 */
    uint8_t pad04[0x0c];
    SharedRef ref;          /* 0x10 */
    uint8_t pad20[0x28];
    Surface surface;        /* 0x48 */
};
_Static_assert(offsetof(Node, ref) == 0x10 && offsetof(Node, surface) == 0x48, "Node");

GAME_FN(0x464450, THISCALL, uint32_t, NewBadge_Destruct, (Node *self))
{
    SharedRef *ref = &self->ref;

    self->vtbl = ADDR(NewBadge_Vtable);
    CALL(Surface_Destruct, &self->surface);
    ref->vtbl = ADDR(BadgeRef_Vtable);

    if (ref->next != 0) {
        if (ref->next == ref) {
            void *obj = ref->obj;
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)obj;
                CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0), obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
    return CALL(ScreenObject_Destruct, self);
}

/* calls the slot-4 virtual of a slot's badge ref, with the ref itself as this */
GAME_FN(0x464500, THISCALL, uint32_t, DeckTable_HideNewBadge, (DeckTable *self, int32_t slot))
{
    SharedRef *entry = (SharedRef *)self->badges.first + slot;
    return CALL_THIS(FIELD(uint32_t, (void *)entry->vtbl, 4), entry);
}

/* a "new" badge beside the trunk list: where it sits and which line it belongs to */
struct NewBadge {
    uint8_t unknown_00[0xd4];   /* 0x00 */
    int32_t x;                  /* 0xd4 */
    int32_t y;                  /* 0xd8 */
    uint32_t line;              /* 0xdc */
};

/* moves each of the 10 "new" badges to its place beside the trunk list */
GAME_FN(0x464520, THISCALL, void, DeckTable_PlaceNewBadges, (uint32_t self)) {
    DeckTable *table = (DeckTable *)self;
    for (int32_t i = 0; i < 10; i++) {
        SharedRef *entry = &((SharedRef *)table->badges.first)[i];
        struct NewBadge *badge = (struct NewBadge *)entry->obj;
        if (badge != NULL) {
            int32_t list_x = DeckTable_ListOriginX;
            int32_t grid_y = DeckTable_OriginY;
            int32_t slide_x = TrunkPanel_SlideX;
            badge->y = grid_y + 0xf + badge->line * 0x37;
            badge->x = list_x - 3 + slide_x;
        }
    }
}

/* what the badge keeps about its animation */
typedef struct SetAnimation_NewBadge {
    uint8_t unknown0[0x20];
    uint32_t slot;          /* 0x20  the list of slots this badge belongs to */
    uint32_t size;          /* 0x24 */
    uint8_t unknown28[4];
    uint32_t index;         /* 0x2c */
    uint32_t speed;         /* 0x30 */
    uint32_t frames;        /* 0x34 */
    uint32_t value;         /* 0x38 */
    uint32_t valueEnd;      /* 0x3c */
    uint32_t mode;          /* 0x40 */
    uint8_t unknown44[0x88];
    uint32_t resultSize;    /* 0xcc */
    uint32_t stepPerFrame;  /* 0xd0 */
} SetAnimation_NewBadge;

/* stores the animation parameters in the badge, clears the slot's entry, and reads back two values */
GAME_FN(0x475460, THISCALL, uint32_t, NewBadge_SetAnimation,
        (SetAnimation_NewBadge *self, uint32_t index, uint32_t frames, uint32_t value,
         uint32_t mode, uint32_t size, uint32_t speed)) {
    uint32_t totalFrames = frames;
    uint32_t list = self->slot;

    self->valueEnd = value;
    self->value = value;
    self->size = size;
    self->frames = frames;
    self->index = index;
    self->speed = speed;
    self->mode = mode;

    uint32_t helper = FIELD(uint32_t, list, 0x50);
    VCALL(helper, 0, &index);

    VCALL(list, 8, index, 0xffffffff);

    *(uint32_t *)(FIELD(uint32_t, list, 0x28) + index * 4) = 0;

    uint32_t item = FIELD(uint32_t, FIELD(uint32_t, list, 0x60), index * 8 + 4);
    VCALL(item, 0x38, &size, &frames);

    self->resultSize = size;
    int32_t stepPerFrame = (int32_t)frames / (int32_t)totalFrames;
    self->stepPerFrame = stepPerFrame;
    return (uint32_t)stepPerFrame;
}

/* layout of the new-card badge object, only the fields this code touches */
typedef struct Update_NewBadge {
    uint8_t head[0x24];
    uint32_t mode;      /* 0x24  which animation cycle is running */
    uint32_t state;     /* 0x28 */
    uint32_t reserved;  /* 0x2c */
    uint32_t index;     /* 0x30  current frame or card */
    uint32_t count;     /* 0x34  how many frames or cards there are */
    uint32_t remain;    /* 0x38  frames left on the current picture */
    uint32_t hold;      /* 0x3c  frame count the next picture is held for */
} Update_NewBadge;

/* updates the badge's frame counters for the current mode */
GAME_FN(0x475500, THISCALL, uint32_t, NewBadge_Update, (uint8_t *self_ptr)) {
    Update_NewBadge *self = (Update_NewBadge *)self_ptr;

    if (self->state != 1)
        return self->state - 1;

    if (self->remain != 0) {
        uint32_t left = self->remain - 1;
        self->remain = left;
        if ((int32_t)left <= 0) {
            self->remain = 0;
            return 0;
        }
        self->remain = --left;
        return left;
    }

    self->remain = self->hold;

    uint32_t mode = self->mode;
    switch (mode) {
    case 0: {
        uint32_t index = self->index + 1;
        uint32_t count = self->count;
        self->index = index;
        if (index == count)
            self->index = 0;
        return index;
    }
    case 1:
        self->state = 2;
        return 0;
    case 2: {
        uint32_t index = self->index + 1;
        uint32_t count = self->count;
        self->index = index;
        if ((int32_t)index >= (int32_t)count) {
            self->index = count;
            return count;
        }
        self->index = ++index;
        return index;
    }
    default:
        return mode - 2;
    }
}

/* the "new" badge, only what is used here is known */
typedef struct Draw_Badge {
    ScreenObject base;       /* 0x00 */
    SharedRef ref;           /* 0x10  deleted once the animation is over */
    Layout *pictures;        /* 0x20 */
    uint8_t unknown_24[4];   /* 0x24 */
    uint32_t state;          /* 0x28 */
    int32_t picture_index;   /* 0x2c */
    uint32_t frame_index;    /* 0x30  current frame in the strip */
    uint8_t unknown_34[0x0c];
    uint32_t speed;          /* 0x40  0 while the badge sits still */
    int32_t pos;             /* 0x44 */
    uint8_t unknown_48[0x80];
    uint8_t keyed;           /* 0xc8  picks the draw call when opaque */
    uint8_t unknown_c9[3];
    int32_t frame_width;     /* 0xcc */
    uint32_t frame_height;   /* 0xd0 */
    int32_t x;               /* 0xd4 */
    int32_t y;               /* 0xd8 */
} Draw_Badge;

/* the slots of our own frame the picture calls use */
typedef struct DrawFrame {
    uint8_t unused[0x0c];
    int32_t picture_index;   /* 0x0c */
    struct rect part;        /* 0x10 */
} DrawFrame;

/* what picture() of pictures.h does up to the read. No block around it, so the stack is used as in the original */
#define LOAD_PICTURE(pictures, number, index) \
    VCALL((pictures)->list.ref.obj, 0, number); \
    index = *(number); \
    VCALL(pictures, ASSETLIST_USE, index, -1); \
    ((int32_t *)((AssetList *)(pictures))->age.data)[*(number)] = 0
#define LOADED_PICTURE(pictures, number) (uint32_t)((OwnedPtr *)(pictures)->list.images.first)[*(number)].ptr

/* arithmetic shifts, with the sign bits put back by hand */
static int32_t ShiftRight6(int32_t value)
{
    uint32_t shifted = (uint32_t)value >> 6;
    if (value < 0)
        shifted |= 0xfc000000u;
    return (int32_t)shifted;
}

static int32_t ShiftRight8(int32_t value)
{
    uint32_t shifted = (uint32_t)value >> 8;
    if (value < 0)
        shifted |= 0xff000000u;
    return (int32_t)shifted;
}

/* draws the badge's current frame, fading it near the ends of its travel, then moves it on */
GAME_FN(0x475580, THISCALL, void, NewBadge_Draw, (Draw_Badge *self, Surface *target)) {
    DrawFrame *frame = (DrawFrame *)guest_frame();

    uint32_t frame_index = self->frame_index;
    frame->part.right = self->frame_width;
    uint32_t frame_height = self->frame_height;
    frame->part.left = 0;
    frame->part.top = frame_height * frame_index;
    frame->part.bottom = (frame_index + 1) * frame_height;

    int32_t alpha = 0xff;
    int32_t pos = self->pos;
    if (pos < 0x40) {
        uint32_t angle = (uint32_t)pos << 7;
        if (angle & 0x80000000u)
            angle += 0x3f;
        alpha = ShiftRight8(EASE(ShiftRight6(angle) - 0x80));
    } else if (pos >= 0xc0) {
        uint32_t angle = (uint32_t)(pos - 0xc0) << 7;
        if (angle & 0x80000000u)
            angle += 0x3f;
        alpha = ShiftRight8(EASE(ShiftRight6(angle)));
    }

    int32_t index;
    Layout *pictures = self->pictures;
    frame->picture_index = self->picture_index;
    LOAD_PICTURE(pictures, &frame->picture_index, index);
    uint32_t sprite = LOADED_PICTURE(pictures, &frame->picture_index);
    uint32_t has_alpha = VCALL(sprite, SURFACE_HAS_ALPHA);

    int opaque = 0;
    uint8_t keyed = 0;
    if ((uint8_t)has_alpha == 0 && self->speed == 0) {
        opaque = 1;
        keyed = self->keyed;
    }

    pictures = self->pictures;
    frame->picture_index = self->picture_index;
    LOAD_PICTURE(pictures, &frame->picture_index, index);
    int32_t y = self->y;
    int32_t x = self->x;
    sprite = LOADED_PICTURE(pictures, &frame->picture_index);
    if (!opaque)
        VCALL(target, SURFACE_DRAW_FADED, sprite, x, y, alpha, &frame->part, 0, 0);
    else if (keyed != 0)
        VCALL(target, SURFACE_COPY_KEYED, sprite, x, y, &frame->part, 0, 0);
    else
        VCALL(target, SURFACE_DRAW, sprite, x, y, &frame->part, 0, 0);

    /* the signed remainder by 256, written out */
    uint32_t next_pos = (self->speed + (uint32_t)self->pos) & 0x800000ffu;
    if ((int32_t)next_pos < 0)
        next_pos = ((next_pos - 1) | 0xffffff00u) + 1;
    self->pos = (int32_t)next_pos;

    if (self->state == 2) {
        SharedRef *node = self->ref.prev;
        if (node != NULL) {
            for (;;) {
                SharedRef *next = node->prev;
                node->next = NULL;
                node->prev = NULL;
                if (node == &self->ref || next == NULL)
                    break;
                node = next;
            }
        }
        void *object = self->ref.obj;
        if (object != NULL)
            VCALL(object, 0, 1);
    }
}
