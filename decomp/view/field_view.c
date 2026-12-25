/* Field background, terrain change, blocked zones */
#include "../types/asset_list.h"
#include "../types/field_view.h"
#include "../pictures.h"
#include "../types/surface.h"

/* advances the terrain fade by 8 and calls the picture list at the start and end of the fade */
GAME_FN(0x4490c0, THISCALL, uint32_t, TerrainFade_Update, (TerrainFade *self)) {
    uint32_t value;
    uint32_t newTime;

    if (self->time == 0 && self->terrain != 0) {
        uint32_t *pictureList = (uint32_t *)(uintptr_t)self->pictures;
        uint32_t *vtbl = (uint32_t *)pictureList[0];
        value = (uint32_t)self->terrain * 2u + 1u;
        CALL_THIS(vtbl[2], pictureList, value, 0xffffffffu);
    }

    newTime = (uint32_t)self->time + 8u;
    self->time = (int32_t)newTime;

    if ((int32_t)newTime >= 0x280) {
        uint32_t *pictureList = (uint32_t *)(uintptr_t)self->pictures;
        uint32_t *vtbl = (uint32_t *)pictureList[0];
        CALL_THIS(vtbl[3], pictureList, 1u);

        pictureList = (uint32_t *)(uintptr_t)self->pictures;
        vtbl = (uint32_t *)pictureList[0];
        value = (uint32_t)self->terrain * 2u + 1u;
        {
            uint32_t result = CALL_THIS(vtbl[3], pictureList, value);
            self->active = 0;
            return result;
        }
    }

    return newTime;
}

/* the scratch slots of the original's frame */
typedef struct FadeStack {
    uint8_t unused[0x10];
    int32_t number;             /* 0x10  of the picture */
    int32_t height;             /* 0x14 */
    int32_t width;              /* 0x18 */
    int32_t size[2];            /* 0x1c  the size it is drawn with */
} FadeStack;

/* arithmetic shift right, the sign bits put back by hand */
static int32_t ShiftRight(int32_t value, unsigned count) {
    uint32_t bits = (uint32_t)value >> count;
    if (value < 0) bits |= 0xffffffffu << (32u - count);
    return (int32_t)bits;
}

/* has the list load the picture its picker chooses for this number, then marks it as just used */
#define LOAD_PICTURE(layout, picker, number, id) \
    VCALL(picker, 0, &(number)); \
    id = (number); \
    VCALL(layout, 8, id, 0xffffffff); \
    FIELD(int32_t *, layout, 0x28)[id = (number)] = 0
#define PICTURE(layout, number) ((uint32_t)((OwnedPtr *)(layout)->list.images.first)[number].ptr)

/* draws the new terrain picture flashing up over the old one in the last part of the fade */
GAME_FN(0x449120, THISCALL, void, TerrainFade_Draw, (TerrainFade *self, uint8_t *renderer)) {
    FadeStack *stack = (FadeStack *)guest_frame();
    int32_t time = self->time;

    if (time < 0x40 || time < 0x180 || time >= 0x280) return;
    if (self->terrain == 0) {
        self->time = 0x280;
        return;
    }

    time -= 0x180;
    if (time >= 0x40) {
        if (time <= 0xc0) time = 0x40;
        else time -= 0x80;
    }

    Layout *list = (Layout *)self->pictures;
    stack->number = self->terrain * 2 + 1;
    void *picker = list->list.ref.obj;
    int32_t id;
    LOAD_PICTURE(list, picker, stack->number, id);
    VCALL(PICTURE(list, id), SURFACE_GET_SIZE, &stack->width, &stack->height);

    int32_t center_x = GAME_VAR(int32_t, 0x5db570);
    uint32_t angle = (uint32_t)time * 2u;
    uint32_t swell = angle & 0x1ffu;
    uint32_t fading = (angle - 0x80u) & 0x1ffu;
    int32_t stretch = ShiftRight((int32_t)((0u - (uint32_t)EASE(swell)) << 6), 16);
    stack->size[0] = (int32_t)((uint32_t)(stretch + 0x80) * (uint32_t)stack->width) / 128;

    int32_t cosine = EASE(fading);
    uint32_t product = (uint32_t)cosine * (uint32_t)stack->height;
    int32_t alpha = ShiftRight(cosine, 8);
    stack->size[1] = ShiftRight((int32_t)product, 16);

    if (alpha >= 0x100) {
        Layout *shown = (Layout *)self->pictures;
        void *chooser = shown->list.ref.obj;
        stack->number = self->terrain * 2 + 1;
        LOAD_PICTURE(shown, chooser, stack->number, id);
        int32_t y = 300 - stack->height / 2;
        int32_t x = center_x - stack->width / 2;
        uint32_t image = PICTURE(shown, stack->number);
        VCALL(renderer, 0x4c, image, x, y, 0, 0, 0);
        return;
    }
    if (alpha == 0) return;

    Layout *shown = (Layout *)self->pictures;
    void *chooser = shown->list.ref.obj;
    stack->number = self->terrain * 2 + 1;
    LOAD_PICTURE(shown, chooser, stack->number, id);
    OwnedPtr *images = (OwnedPtr *)shown->list.images.first;
    int32_t y = 300 - stack->size[1] / 2;
    int32_t x = center_x - stack->size[0] / 2;
    uint32_t image = (uint32_t)images[stack->number].ptr;
    VCALL(renderer, 0x18, image, x, y, alpha, 0, stack->size, 0);
}

static void Layout_Init(Layout *layout, uint8_t *alloc)
{
    CALL(ImageList_ConstructBase, layout);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &layout->name, alloc);
    layout->list.vtbl = ADDR(Layout_Vtable);
}

/* builds the field view and loads the field and terrain effect pictures */
GAME_FN(0x449330, THISCALL, FieldView *, FieldView_Construct, (FieldView *self)) {
    uint8_t alloc[2];
    alloc[0] = ORIG_STACK(uint8_t, 0x12);
    alloc[1] = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);
    Layout_Init(&self->pictures, &alloc[0]);
    Layout_Init(&self->ground_pictures, &alloc[0]);

    TerrainFade *fade = &self->fade;
    CALL(ScreenObject_Construct, fade, 1);
    fade->vtbl = ADDR(TerrainFade_Vtable);
    fade->pictures = (uint32_t)&self->pictures;
    fade->active = 0;
    FIELD(uint32_t, fade, 0x0c) = 0xf00;    /* the layer */

    self->current.obj = NULL;
    self->current.vtbl = ADDR(LayerRef_Vtable);
    self->current.prev = NULL;
    self->current.next = NULL;

    self->vtbl = ADDR(FieldView_Vtable);
    FieldView_Instance = self;
    FIELD(uint32_t, self, 0x0c) = 0xffffff00;

    uint32_t name[4];
    uint32_t folder[4];
    uint32_t path[4];
    uint32_t name_string = CALL(String_Construct, name, STR(0x5ebb24, "duel/field/field.txt"), &alloc[0]);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &alloc[1]);
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(&self->pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, name, 1);

    name_string = CALL(String_Construct, folder, STR(0x5ebb0c, "duel/effect/chinka.txt"), &alloc[1]);
    folder_string = CALL(String_Construct, name, STR(0x5eb5e0, "Mege/y/"), &alloc[0]);
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(&self->ground_pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, name, 1);
    CALL(String_Tidy, folder, 1);

    self->terrain = 0;
    self->next_terrain = 0;
    self->time = 0;
    self->counter = 0;
    FIELD(uint32_t, self, 0x20) = 0xffffffff;   /* marked_player and marked_zone */
    self->blocked = 0;

    return self;
}

/* virtual call thunk: tail-calls vtable slot 1 of the fade subobject (void return) */
GAME_FN(0x449560, THISCALL, uint32_t, FieldView_IsFading, (FieldView *self)) {
    return VCALL(&self->fade, 0x04);
}

GAME_DELETE(0x449570, FieldView_Delete, FieldView_Destruct)

static void Name_Free(String *name)
{
    char *text = name->text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }
    String_Reset(name);
}

static void GroundPictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &layout->list.images);
    CALL(OwnVec_Clear, &layout->list.images);
    CALL(AssetList_Destruct, layout);
}

static void Images_Destroy(Vector *images)
{
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_Clear, images);
}

static void FieldPictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x449590, THISCALL, uint32_t, FieldView_Destruct, (FieldView *self)) {
    SharedRef *current = &self->current;
    current->vtbl = ADDR(LayerRef_Vtable);
    SHARED_REF_LEAVE(current, VCALL(obj, 0, 1))
    current->vtbl = ADDR(BaseRef_Vtable);

    CALL(ScreenObject_Destruct, &self->fade);
    GroundPictures_Destruct(&self->ground_pictures);
    FieldPictures_Destruct(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* Records the new terrain and starts the fade that swaps the background picture */
GAME_FN(0x449740, THISCALL, void, FieldView_SetTerrain, (FieldView *self, uint32_t terrain)) {
    if (self->next_terrain != terrain) {
        self->next_terrain = terrain;
        self->time = 0;
        self->fade.terrain = terrain;
        self->fade.time = 0;
        self->fade.active = 1;
        CALL(Sound_Play, 0x10000012, 0);
    }
}

GAME_FN(0x449780, CDECLCALL, uint32_t, FieldView_MarkZone, (uint32_t player, uint32_t zone)) {
    return CALL(FieldView_SetMarkedZone, FieldView_Instance, player, zone);
}

/* Packs the player and the zone (in the high byte) into the marked fields at this+0x20 */
GAME_FN(0x4497a0, THISCALL, uint32_t, FieldView_SetMarkedZone, (FieldView *self, uint32_t player, uint32_t zone)) {
    uint32_t packed = ((zone & 0xff) << 8) | (player & 0xff);
    FIELD(uint32_t, self, 0x20) = packed;
    return packed;
}

/* Marks the blocked zones of the one field view on the given player's side */
GAME_FN(0x4497b0, CDECLCALL, uint32_t, FieldView_ShowBlocked, (uint32_t mask)) {
    return CALL(FieldView_SetBlockedMask, FieldView_Instance, mask);
}

/* Sets each of the ten 3-bit zone fields to nonzero/zero according to the matching bit of the mask */
GAME_FN(0x4497d0, THISCALL, void, FieldView_SetBlockedMask, (FieldView *self, int32_t mask)) {
    for (uint32_t zone = 0; zone < 10; zone++) {
        uint32_t shift = zone * 3;
        uint32_t blocked = self->blocked;
        uint32_t wanted = (mask >> zone) & 1;
        uint32_t is_set = ((blocked >> shift) & 7) != 0;
        if (is_set != wanted) {
            if (wanted)
                self->blocked = blocked | (1u << shift);
            else
                self->blocked = blocked & ~(7u << shift);
        }
    }
}

/* advances a cursor: steps the terrain fade time while the drawn terrain still differs from the next one, always counts a frame */
GAME_FN(0x449830, THISCALL, uint32_t, FieldView_Update, (FieldView *self)) {
    uint32_t terrain = self->terrain;
    if (terrain != self->next_terrain) {
        self->time += 8;
    }
    self->counter += 1;
    return terrain;
}

#define FIELD_ALPHA 0xe6u

/* has the list load the picture for the number in the slot, then marks it as just used */
#define Draw_LOAD_PICTURE(layout, slot, index) do { \
    void *picker_ = (layout)->list.ref.obj; \
    VCALL(picker_, 0, slot); \
    (index) = *(slot); \
    VCALL(layout, 8, index, 0xffffffffu); \
    ((int32_t *)FIELD(uint32_t, layout, 0x28))[index] = 0; \
} while (0)
#define Draw_PICTURE(layout, index) (((OwnedPtr *)(layout)->list.images.first)[index].ptr)

/* draws the field, fading to the next terrain, then the blocked zones and the spinning mark */
GAME_FN(0x449850, THISCALL, uint32_t, FieldView_Draw, (FieldView *self, Surface *target))
{
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t *number = (uint32_t *)(gf + 0x10);
    uint32_t *ground_number = (uint32_t *)(gf + 0x3c);
    int32_t *zone_number = (int32_t *)(gf + 0x10);
    uint32_t *shift = (uint32_t *)(gf + 0x18);
    uint32_t *from = (uint32_t *)(gf + 0x10);       /* the screen places are x, y */
    uint32_t *to = (uint32_t *)(gf + 0x1c);
    SharedRef *copied = (SharedRef *)(gf + 0x1c);
    uint32_t time = self->time;

    if (time == 0u) {
        /* the fade has not started: show the terrain's ground picture */
        uint32_t index;

        *number = self->terrain * 2u + 2u;
        Draw_LOAD_PICTURE(&self->pictures, number, index);
        VCALL(target, SURFACE_DRAW, Draw_PICTURE(&self->pictures, index), FIELD_ALPHA, 0u, 0u, 0u, 0u);
    } else if ((int32_t)time >= 0x180) {
        /* the fade is over: switch to the next terrain for good */
        SharedRef *current = &self->current;
        uint32_t next_terrain;
        uint32_t index;

        uint32_t old_number = self->terrain * 2u + 2u;
        VCALL(&self->pictures, 0xc, old_number);
        VCALL(current, 4);

        self->time = 0u;
        next_terrain = self->next_terrain;
        self->terrain = next_terrain;

        *number = next_terrain * 2u + 2u;
        Draw_LOAD_PICTURE(&self->pictures, number, index);
        VCALL(target, SURFACE_DRAW, Draw_PICTURE(&self->pictures, index), FIELD_ALPHA, 0u, 0u, 0u, 0u);
    } else {
        /* while the fade runs, copy the next terrain's picture into current once */
        if (self->current.obj == 0) {
            uint32_t index;

            *number = self->terrain * 2u + 2u;
            Draw_LOAD_PICTURE(&self->pictures, number, index);

            uint32_t copy_addr = CALL(Surface_CopyShared, Draw_PICTURE(&self->pictures, index), copied);
            SharedRef *copy = (SharedRef *)copy_addr;
            SharedRef *current = &self->current;

            if (current != copy) {
                VCALL(current, 4);

                if (copy->next != 0) {
                    current->next = copy;
                    current->prev = copy->prev;
                    copy->prev->next = current;
                    copy->prev = current;
                }

                current->obj = copy->obj;
            }

            copied->vtbl = ADDR(LayerRef_Vtable);
            CALL(SharedRef_Release, copied);
        }

        {
            uint32_t index;

            *number = self->next_terrain * 2u + 2u;
            Draw_LOAD_PICTURE(&self->pictures, number, index);

            uint32_t picture = (uint32_t)Draw_PICTURE(&self->pictures, index);
            uint32_t passed = self->time;
            int32_t mark = (int32_t)(passed * 0x24u) / 0x180;

            uint64_t end = CALL64(FieldView_GetMarkPos, (uint32_t)mark);
            int32_t before = (int32_t)((uint32_t)mark - 1u);
            to[0] = (uint32_t)end;
            to[1] = (uint32_t)(end >> 32);

            uint64_t start = CALL64(FieldView_GetMarkPos, (uint32_t)before);
            from[1] = (uint32_t)(start >> 32);
            from[0] = (uint32_t)start;

            CALL(Surface_DrawThickLine, self->current.obj, picture, from, to, 0x40);

            void *lines = self->current.obj;
            VCALL(target, SURFACE_DRAW, lines, FIELD_ALPHA, 0u, 0u, 0u, 0u);
        }
    }

    /* the ten zones: grow each zone's blocked counter by one step and draw its mark */
    *zone_number = 0;
    *shift = 0u;

    for (;;) {
        uint32_t bit = *shift;
        uint32_t zone_index = *zone_number;
        uint32_t flags = (self->blocked >> (bit & 31u)) & 7u;

        if (flags != 0u) {
            int32_t place = (int32_t)zone_index;
            int32_t player = place / 5;
            int32_t zone = place % 5;
            uint32_t index;

            uint64_t pos = CALL64(Place_GetFirstCardPos, (uint32_t)player, zone);
            to[0] = (uint32_t)pos;
            to[1] = (uint32_t)(pos >> 32);

            *ground_number = flags / 2u;
            Draw_LOAD_PICTURE(&self->ground_pictures, ground_number, index);

            VCALL(target, SURFACE_DRAW_ALIGNED, Draw_PICTURE(&self->ground_pictures, index), to[0], to[1], 0u, 0x100u);

            uint32_t blocked = self->blocked;
            uint32_t at = *shift;
            uint32_t mask = 7u << (at & 31u);
            uint32_t grow = (flags < 7u) ? 1u : 0u;
            self->blocked = ((flags + grow) << (at & 31u)) | (blocked & ~mask);
        }

        {
            uint32_t next_shift = *shift + 3u;
            uint32_t next_zone = *zone_number + 1u;
            *zone_number = next_zone;
            *shift = next_shift;
            if ((int32_t)next_shift >= 0x1e) {
                break;
            }
        }
    }

    /* a marked zone gets two spinning card backs on it */
    {
        uint32_t marked = FIELD(uint32_t, self, 0x20);

        if ((int32_t)marked < 0) {
            FIELD(uint32_t, self, 0x20) = 0xffffffffu;
            return marked;
        }

        {
            uint32_t side = marked & 0xffu;
            uint32_t zone = self->marked_zone;
            uint32_t index;

            uint64_t pos = CALL64(Place_GetFirstCardPos, side, zone);
            from[1] = (uint32_t)(pos >> 32);
            from[0] = (uint32_t)pos;

            int32_t frame_count = GAME_VAR(int32_t, ADDR(Game_FrameCount));
            uint32_t angle = (0u - (uint32_t)frame_count) << 2;

            *ground_number = 5u;
            Draw_LOAD_PICTURE(&self->ground_pictures, ground_number, index);

            uint32_t x = from[0];
            uint32_t y = from[1];
            CALL(Sprite_DrawRotScaled, target, Draw_PICTURE(&self->ground_pictures, index), x, y,
                 angle, 0x10000u, 0x10000u, 0u);

            void *picker = self->ground_pictures.list.ref.obj;
            *shift = 4u;
            VCALL(picker, 0, shift);

            index = *shift;
            VCALL(&self->ground_pictures, 8, index, 0xffffffffu);
            ((int32_t *)FIELD(uint32_t, &self->ground_pictures, 0x28))[index] = 0;

            x = from[0];
            y = from[1];
            uint32_t result = CALL(Sprite_DrawRotScaled, target, Draw_PICTURE(&self->ground_pictures, index), x, y,
                                   angle + angle, 0x10000u, 0x10000u, 0u);

            FIELD(uint32_t, self, 0x20) = 0xffffffffu;
            return result;
        }
    }
}

/* Screen position of one of the slot marks, x in the low half. */
GAME_FN(0x449ca0, CDECLCALL, uint64_t, FieldView_GetMarkPos, (int32_t index)) {
    uint32_t x, y;

    if (index < 0) {
        x = 0x41;
        y = 0x48;
    } else {
        uint32_t half = (uint32_t)index >> 1;

        if (index & 1) {
            int32_t beyond = (int32_t)half - 9;
            x = (beyond < 0 ? 0u : (uint32_t)beyond) * 50 + 0x41;
            y = (half > 9 ? 9 : half) * 50 + 0x48;
        } else {
            int32_t along = (int32_t)half + 1;
            int32_t beyond = along - 9;
            x = (along > 9 ? 9u : (uint32_t)along) * 50 + 0x41;
            y = (beyond < 0 ? 0u : (uint32_t)beyond) * 50 + 0x48;
        }
    }

    return ((uint64_t)y << 32) | x;
}
