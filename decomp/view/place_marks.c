/* Marks over tributes and fusion materials */
#include "../types/asset_list.h"
#include "../types/card_view.h"
#include "../types/duel.h"
#include "../pictures.h"
#include "../types/place_marks.h"

/* forwards two arguments plus a zero to the method at PlaceMarks_AddTribute on the global object */
GAME_FN(0x486ca0, CDECLCALL, uint32_t, PlaceMarks_AddHeldTribute, (uint32_t a, uint32_t b)) {
    return CALL(PlaceMarks_AddTribute, PlaceMarks_Instance, a, b, 0);
}

/* Releases the mark on a place, or adds a released one. */
GAME_FN(0x486cc0, CDECLCALL, uint32_t, PlaceMarks_ShowTribute, (uint32_t a, uint32_t b)) {
    return CALL(PlaceMarks_AddOrReleaseTribute, PlaceMarks_Instance, a, b, 0);
}

/* forwards three arguments to PlaceMarks_FindOrAddFusion as a thiscall on the global object at PlaceMarks_Instance */
GAME_FN(0x486ce0, CDECLCALL, uint32_t, PlaceMarks_AddFusion, (uint32_t a0, uint32_t a1, uint32_t a2)) {
    return CALL(PlaceMarks_FindOrAddFusion, PlaceMarks_Instance, a0, a1, a2);
}

/* thin cdecl wrapper that forwards three args to the thiscall target with global this at PlaceMarks_Instance */
GAME_FN(0x486d00, CDECLCALL, uint32_t, PlaceMarks_Release, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(PlaceMarks_ReleaseAt, PlaceMarks_Instance, a, b, c);
}

/* tail-calls the method at PlaceMarks_HideAll with `this` taken from a global singleton */
GAME_FN(0x486d20, CDECLCALL, uint32_t, PlaceMarks_ClearBusy, (void)) {
    return CALL(PlaceMarks_HideAll, PlaceMarks_Instance);
}

/* true while any tribute or fusion mark still animates */
GAME_FN(0x486d30, CDECLCALL, uint32_t, PlaceMarks_IsBusy, (void)) {
    PlaceMarks *marks = PlaceMarks_Instance;
    SharedRef *mark = (SharedRef *)marks->marks.first;
    SharedRef *end = (SharedRef *)marks->marks.last;

    while (mark != end) {
        uint32_t busy = VCALL(mark->obj, PLACEMARK_IS_BUSY) & 0xff;
        mark++;
        if (busy)
            return 1;
    }
    return 0;
}

static inline void Layout_Construct(Layout *layout, uint8_t *alloc) {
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

/* loads from a file, the name is passed by value */
static inline void Layout_Load(Layout *layout, const uint32_t *name) {
    VCALL(layout, 0, name[0], name[1], name[2], name[3]);
}

GAME_FN(0x486d80, THISCALL, uint32_t, TributeMark_Construct, (TributeMark *self, CardSpot *spot, uint32_t released)) {
    CALL(ScreenObject_Construct, self, 1);
    self->object.vtbl = ADDR(PlaceMark_BaseVtable);
    self->released = released;
    self->time = 0;
    self->angle = 0;
    Layout_Construct(&self->pictures, (uint8_t *)&released);
    self->object.vtbl = ADDR(TributeMark_Vtable);
    self->object.layer = 0x110;

    uint64_t position = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    self->x = (uint32_t)position;
    self->y = (uint32_t)(position >> 32);
    self->spot = spot->word;

    String file, prefix;
    uint32_t path[4];
    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ec7a0, "duel/effect/sacrifice.txt"), (uint8_t *)&spot);
    /* the empty allocator, whatever is on the original's stack */
    uint8_t alloc[4];
    alloc[0] = ORIG_STACK(uint8_t, 0x13);
    alloc[1] = ORIG_STACK(uint8_t, 0x14);
    alloc[2] = ORIG_STACK(uint8_t, 0x15);
    alloc[3] = ORIG_STACK(uint8_t, 0x16);
    uint32_t prefix_string = CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), alloc);
    CALL(String_Concat, path, prefix_string, file_string);
    Layout_Load(&self->pictures, path);
    CALL(String_Tidy, &prefix, 1);
    CALL(String_Tidy, &file, 1);

    /* eight points at even angles round the card, each at its own random radius */
    int32_t *point = self->ring[0];
    for (int32_t angle = 0; angle < 0x1000; angle += 0x200, point += 2) {
        uint32_t radius = (CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister)) & 0x1f) + 0x10;
        int32_t turn = angle / 8;
        point[0] = ((int32_t)(EASE(turn) * radius) >> 16) + self->x;
        point[1] = ((int32_t)(EASE(turn - 0x80) * radius) >> 16) + self->y;
    }
    return (uint32_t)self;
}

GAME_FN(0x486f40, THISCALL, uint32_t, TributeMark_GetSpot, (TributeMark *self)) {
    return (uint32_t)&self->spot;
}

GAME_DELETE(0x486f50, TributeMark_Delete, TributeMark_Destruct)

/* releases a reference-counted member, resets subobjects, and runs base cleanup */
GAME_FN(0x486f70, THISCALL, uint32_t, TributeMark_Destruct, (TributeMark *self)) {
    char *text = self->pictures.name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t users_count = *users;
        if (users_count == 0 || users_count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = users_count - 1;
        }
    }
    String_Reset(&self->pictures.name);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);
    CALL(OwnVec_Erase, &self->pictures.list.images,
              self->pictures.list.images.first,
              self->pictures.list.images.last);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures.list);
    return CALL(ScreenObject_Destruct, self);
}

/* true while the mark is held and its animation hasn't run past 0xf8 */
GAME_FN(0x487040, THISCALL, uint32_t, TributeMark_IsBusy, (TributeMark *self)) {
    return self->released != 0 && self->time < 0xf8;
}

/* advances the animation timer, stopping it while the mark is held */
GAME_FN(0x487060, THISCALL, uint32_t, TributeMark_Update, (TributeMark *self)) {
    int32_t time = self->time;
    if (self->released || time < 0x80) time += 8;
    self->time = time;
    self->object.active = time <= 0x180;
    if (time == 0x88) return CALL(Sound_Play, 0x1000000c, 0);
    return time;
}

/* arithmetic shift right */
static int32_t Sar32(int32_t v, unsigned n) {
    if (v < 0) {
        return (int32_t)~((~(uint32_t)v) >> n);
    }
    return (int32_t)((uint32_t)v >> n);
}

/* division by a power of two that rounds towards zero */
static int32_t DivPow2(int32_t v, unsigned n) {
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        u += (1 << n) - 1;
    }
    return Sar32((int32_t)u, n);
}

/* one entry of the cosine table: 1 is 0x10000, a full turn is 0x200 entries */
static int32_t Cosine(uint32_t idx) {
    return *(int32_t *)(uintptr_t)(ADDR(Math_Cosines) + ((idx & 0x1ff) << 2));
}

/* slots of our own frame */
typedef struct TributeFrame {
    uint8_t unused[0x10];
    int32_t scale;      /* 0x10  later the time of the spark being drawn */
    int32_t blend;      /* 0x14  also the number of the first picture drawn */
    int32_t number;     /* 0x18  of the other pictures */
    int32_t sparks;     /* 0x1c  left to draw */
    int32_t height;     /* 0x20  of a spark's picture */
    int32_t width;      /* 0x24 */
} TributeFrame;

/* the steps of picture() of pictures.h, written out so the stack is used as in the original */
#define PICTURE_USED(pictures, index) ((int32_t *)((AssetList *)(pictures))->age.data)[index] = 0
#define LOADED_PICTURE(pictures, index) (uint32_t)((OwnedPtr *)(pictures)->list.images.first)[index].ptr

/* draws the tribute mark: the dissolving card, two spinning copies of it, the ring of light and eight sparks
 * falling around the card */
GAME_FN(0x4870b0, THISCALL, void, TributeMark_Draw, (TributeMark *self, Surface *target)) {
    TributeFrame *frame = (TributeFrame *)guest_frame();
    int32_t elapsed = self->time - 0x80;

    if (elapsed > 0) {
        int32_t blend = Sar32(Cosine(elapsed - 0x80), 8);
        frame->blend = blend;
        if (blend > 0xff) {
            frame->blend = 0xff;
            blend = 0xff;
        }

        if (elapsed < 0x80) {
            frame->blend = 0;
            VCALL(self->pictures.list.ref.obj, 0, &frame->blend);

            uint32_t index = frame->blend;
            VCALL(&self->pictures, ASSETLIST_USE, index, -1);

            PICTURE_USED(&self->pictures, index);

            uint32_t spot = self->spot;
            uint32_t sprite = LOADED_PICTURE(&self->pictures, index);

            CALL(Sprite_DrawBlendedRotated, target, sprite, self->x, self->y, (spot >> 14 & 1) << 7, 0x10000, 0x10000,
                 blend);
        } else {
            int32_t turned = self->spot >> 14 & 1;
            int32_t angle = (turned - 3) * 0x80 + 3 * elapsed;
            frame->scale = (0x180 - elapsed) << 8;
            frame->number = 0;
            VCALL(self->pictures.list.ref.obj, 0, &frame->number);

            uint32_t index = frame->number;
            VCALL(&self->pictures, ASSETLIST_USE, index, -1);

            PICTURE_USED(&self->pictures, index);

            uint32_t sprite = LOADED_PICTURE(&self->pictures, index);

            CALL(Sprite_DrawBlendedRotated, target, sprite, self->x, self->y, angle - DivPow2(elapsed - 0x80, 1),
                 frame->scale, frame->scale, DivPow2(blend, 1));

            uint32_t object = (uint32_t)self->pictures.list.ref.obj;
            uint32_t vtbl = FIELD(uint32_t, object, 0);
            frame->number = 0;
            CALL_THIS(FIELD(uint32_t, vtbl, 0), object, &frame->number);

            index = frame->number;
            VCALL(&self->pictures, ASSETLIST_USE, index, -1);

            int32_t scale = frame->scale;
            PICTURE_USED(&self->pictures, index);

            sprite = LOADED_PICTURE(&self->pictures, index);

            CALL(Sprite_DrawBlendedRotated, target, sprite, self->x, self->y, angle, scale, scale, blend);
        }
    }

    {
        int32_t ring_blend;

        if (elapsed < 0) {
            uint32_t time = self->time;
            int32_t c = Cosine(elapsed);
            frame->scale = time << 9;
            self->angle += Sar32((int32_t)((uint32_t)c << 2), 16);
            ring_blend = Sar32((int32_t)((uint32_t)c << 7), 16);
        } else if (elapsed == 0) {
            frame->scale = 0x10000;
            self->angle += 4;
            ring_blend = 0x80;
        } else {
            int32_t half = DivPow2(elapsed, 1);
            int32_t term = Sar32((int32_t)((uint32_t)Cosine(half - 0x80) << 2), 16);
                        self->angle += term + 4;
            if (elapsed < 0x80)
                frame->scale = 0x10000;
            else
                frame->scale = elapsed << 9;

            int32_t c = Cosine(half);
            ring_blend = Sar32((int32_t)((uint32_t)c * 0xb0), 16);
        }

        {
            frame->number = 1;
            VCALL(self->pictures.list.ref.obj, 0, &frame->number);

            uint32_t index = frame->number;
            VCALL(&self->pictures, ASSETLIST_USE, index, -1);

            int32_t scale = frame->scale;
            PICTURE_USED(&self->pictures, index);

            int32_t y = self->y;
            int32_t x = self->x;
            uint32_t sprite = LOADED_PICTURE(&self->pictures, index);

            CALL(Sprite_DrawBlendedRotated, target, sprite, x, y, -self->angle, scale, scale, ring_blend);
        }
    }

    if (elapsed > 0) {
        uint32_t object = (uint32_t)self->pictures.list.ref.obj;
        uint32_t vtbl = FIELD(uint32_t, object, 0);
        frame->number = 2;
        CALL_THIS(FIELD(uint32_t, vtbl, 0), object, &frame->number);

        uint32_t index = frame->number;
        VCALL(&self->pictures, ASSETLIST_USE, index, -1);

        PICTURE_USED(&self->pictures, index);

        uint32_t first = LOADED_PICTURE(&self->pictures, index);
        VCALL(first, SURFACE_GET_SIZE, &frame->width, &frame->height);

        int32_t blend = Sar32(Cosine(elapsed - 0x80), 8);
        frame->blend = blend;
        if (blend > 0xff)
            frame->blend = 0xff;

        int32_t *spark = &self->ring[0][0];
        frame->scale = elapsed;
        frame->sparks = 8;
        uint32_t left = 8;

        while (left != 0) {
            int32_t step = DivPow2(elapsed, 3);

            if (elapsed >= 0) {
                frame->number = (step & 1) + 2;

                VCALL(self->pictures.list.ref.obj, 0, &frame->number);

                uint32_t number = frame->number;
                VCALL(&self->pictures, ASSETLIST_USE, number, -1);

                PICTURE_USED(&self->pictures, number);

                int32_t alpha = frame->blend;
                int32_t drop = DivPow2(step * step, 4);

                int32_t y = spark[1] - drop - DivPow2(frame->height, 1);
                int32_t x = spark[0] - DivPow2(frame->width, 1);

                uint32_t sprite = LOADED_PICTURE(&self->pictures, number);
                VCALL(target, SURFACE_ADD_MIX_KEYED, sprite, x, y, alpha, 0, 0, 0);
            }

            elapsed = frame->scale - 0x10;
            spark += 2;
            left = frame->sparks - 1;
            frame->scale = elapsed;
            frame->sparks = left;
        }
    }
}

/* Text_Release() taking the address as a number, which is what this function needs to compile as before */
static void Release_Path(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* builds the mark over a card picked as fusion material and loads duel/effect/fusion.txt */
GAME_FN(0x4874c0, THISCALL, FusionMark *, FusionMark_Construct, (FusionMark *self, CardSpot *spot, uint32_t released)) {
    String file = {0}, directory = {0}, path = {0};
    uint32_t file_allocator, directory_allocator;

    CALL(ScreenObject_Construct, &self->object, 1);
    self->object.vtbl = ADDR(PlaceMark_BaseVtable);
    Layout *pictures = &self->pictures;
    self->released = released;
    self->time = 0;
    self->angle = 0;

    file_allocator = (uint32_t)pictures;    /* the allocator bytes are whatever these hold */
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)(uint32_t)pictures;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->object.vtbl = ADDR(FusionMark_Vtable);

    if (spot->place == PLACE_HAND)
        self->object.layer = (spot->index << 4) + 0x201;
    else
        self->object.layer = 0x110;
    self->spot = spot->word;
    self->place = CALL(CardViews_Get, spot->player, spot->place, spot->index);

    directory_allocator = (uint32_t)spot;
    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ebd98, "duel/effect/fusion.txt"), &file_allocator);
    uint32_t directory_string = CALL(String_Construct, &directory, STR(0x5eb5e0, "Mege/y/"), &directory_allocator);
    CALL(String_Concat, &path, directory_string, file_string);
    VCALL(pictures, 0, FIELD(uint32_t, &path, 0), path.text, path.length, path.room);
    CALL(String_Tidy, &directory, 1);
    Release_Path((uint32_t)file.text);

    self->object.active = self->place != 0;
    return self;
}

GAME_DELETE(0x487660, FusionMark_Delete, FusionMark_Destruct)

/* Frees the pictures' name string, resets the layout, and tears the rest down. */
GAME_FN(0x487680, THISCALL, uint32_t, FusionMark_Destruct, (FusionMark *mark)) {
    char *text = mark->pictures.name.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t shares = *users;
        if (shares == 0 || shares == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(shares - 1);
        }
    }

    mark->pictures.name.text = NULL;
    mark->pictures.name.length = 0;
    mark->pictures.name.room = 0;
    mark->pictures.list.vtbl = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &mark->pictures, 0x7fffffff);
    CALL(OwnVec_Erase, &mark->pictures.list.images, mark->pictures.list.images.first, mark->pictures.list.images.last);
    CALL(OwnVec_Clear, &mark->pictures.list.images);
    CALL(AssetList_Destruct, &mark->pictures);
    return CALL(ScreenObject_Destruct, mark);
}

/* returns the mark's spot, refreshing it from the card lying there when that view is active */
GAME_FN(0x487750, THISCALL, uint32_t, FusionMark_GetSpot, (FusionMark *mark)) {
    CardView *view = (CardView *)mark->place;

    if (view->active != 0) {
        uint16_t *out = (uint16_t *)((uint8_t *)guest_frame() + 2);
        uint16_t *spot = (uint16_t *)CALL(CardView_GetSpot, view, out);
        mark->spot = *spot;
    }
    return (uint32_t)&mark->spot;
}

GAME_FN(0x487780, THISCALL, void, PlaceMark_Release, (FusionMark *mark)) {
    mark->released = 1;
}

/* busy while the animation has not run to its end */
GAME_FN(0x487790, THISCALL, uint32_t, FusionMark_IsBusy, (FusionMark *mark)) {
    return mark->released != 0 && mark->time < 0x180;
}

/* Speeds the timer up to 8 per frame once the mark is released or past 0x80, and keeps it active until 0x180. */
GAME_FN(0x4877b0, THISCALL, int32_t, FusionMark_Update, (FusionMark *self)) {
    int32_t step = (self->released || self->time < 0x80) ? 8 : 0;
    self->time += step;
    self->object.active = self->time < 0x180;
    return self->time;
}

/* the card lying on the spot, as far as this code looks at it */
typedef struct {
    uint8_t unknown_00[0x04];
    uint8_t flag;               /* 0x04  nothing is drawn while 0 */
    uint8_t unknown_05[0x2b];
    int32_t x;                  /* 0x30 */
    int32_t y;                  /* 0x34 */
} SpotCard;

/* Draws the card lying on the spot, spinning it in while the mark appears and out while it fades away. */
GAME_FN(0x4877f0, THISCALL, uint32_t, FusionMark_Draw, (FusionMark *self, uint32_t target)) {
    SpotCard *card = (SpotCard *)self->place;
    int32_t time = self->time;
    int32_t fade = time - 0x80;

    if (card->flag == 0) {
        return time;
    }

    int32_t x = card->x;
    int32_t y = card->y;
    uint8_t *frame = (uint8_t *)guest_frame();
    *(int32_t *)(frame + 0xc) = x;
    *(int32_t *)(frame + 0x10) = y;

    /* spin and size come from the cosine table: it spins up before 0x80 and away after it */
    uint32_t spin = self->angle;
    int32_t scale;
    int32_t alpha;

    if (fade < 0) {
        int32_t v = EASE(fade);
        spin += (v << 2) >> 16;
        scale = time << 9;
        alpha = (v * 160) >> 16;
    } else if (fade == 0) {
        spin += 4;
        scale = 0x10000;
        alpha = 0xa0;
    } else {
        int32_t half = fade / 2;
        spin += ((EASE(half - 0x80) << 2) >> 16) + 4;
        scale = fade < 0x80 ? 0x10000 : fade << 9;
        alpha = (EASE(half) * 176) >> 16;
    }
    self->angle = spin;

    /* reserve a picture slot and pick the loaded surface that goes with it */
    uint32_t *slot = (uint32_t *)(frame + 8);
    *slot = 0;
    void *ref = self->pictures.list.ref.obj;
    VCALL(ref, 0, slot);
    uint32_t index = *slot;

    VCALL(&self->pictures.list, 8, index, 0xffffffffu);
    FIELD(uint32_t *, &self->pictures.list, 0x28)[index] = 0;

    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    uint32_t surface = (uint32_t)images[index].ptr;
    uint32_t angle = 0u - spin;

    return CALL(Sprite_DrawBlendedRotated, target, surface, x, y, angle, scale, scale, alpha);
}

/* Returns the mark whose spot has the asked-for player, card and place, or 0. */
GAME_FN(0x487930, THISCALL, uint32_t, PlaceMarks_Find, (PlaceMarks *self, uint32_t player, uint32_t card, uint32_t place)) {
    for (SharedRef *entry = (SharedRef *)self->marks.first; entry != (SharedRef *)self->marks.last; entry++) {
        void *mark = entry->obj;
        uint32_t spot = VCALL(mark, PLACEMARK_GET_SPOT);
        uint32_t id = *(uint16_t *)spot;

        if (player == (id & 1)) {
            uint32_t tag = ((id >> 6) & 0xff) + ((id >> 1) & 0x1f);
            if (place + card == tag) {
                return (uint32_t)mark;
            }
        }
    }
    return 0;
}

typedef struct VSRef VSRef;

struct VSRef {
    uint32_t vtbl;   /* 0x00 */
    void **obj;      /* 0x04 */
    VSRef *next;     /* 0x08 */
    VSRef *prev;     /* 0x0c */
};
_Static_assert(offsetof(VSRef, vtbl) == 0 && offsetof(VSRef, obj) == 4 &&
               offsetof(VSRef, next) == 8 && offsetof(VSRef, prev) == 0xc, "VSRef");

typedef struct ListOwner ListOwner;

struct ListOwner {
    uint32_t field_00; /* 0x00 */
    uint32_t vec;      /* 0x04 */
    uint32_t field_08; /* 0x08 */
    uint32_t pos;      /* 0x0c */
};
_Static_assert(offsetof(ListOwner, vec) == 4 && offsetof(ListOwner, pos) == 0xc, "ListOwner");

/* Marks a card as picked for a tribute, unless it is marked already. */
GAME_FN(0x4879a0, THISCALL, void, PlaceMarks_AddTribute, (ListOwner *self, uint32_t player, uint32_t place, uint32_t index)) {
    if (CALL(PlaceMarks_Find, self, player, place, index) != 0)
        return;

    uint32_t spot = place + index;
    uint32_t side = player & 1;
    uint32_t defense;
    if ((int32_t)spot < 5) {
        uint32_t flags_addr = ADDR(Place_Flags) + 0xd44u * side + 0x90u * spot;
        defense = *(const uint8_t *)flags_addr & 1;
    } else {
        defense = 0;
    }
    uint32_t packed = (((defense | 0xfffeu) << 13) | (spot & 0x1f)) << 1 | side;
    uint32_t mark_param = (index & 0xffff0000u) | (packed & 0xffffu);

    uint32_t memory = CALL(Mem_Alloc, 0xf4);
    uint32_t mark = 0;
    if (memory != 0)
        mark = CALL(TributeMark_Construct, memory, &mark_param, 0);

    VSRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &ref);
    if (mark != 0) {
        ref.obj = (void **)mark;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertEffectRefs, &self->vec, self->pos, 1, &ref);

    ref.vtbl = ADDR(EffectRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            if (ref.obj != NULL) {
                CALL_THIS(((uint32_t *)*ref.obj)[0], ref.obj, 1);
            }
        } else {
            VSRef *next = ref.next;
            VSRef *prev = ref.prev;
            next->prev = prev;
            prev->next = next;
        }
    }
}

/* Marks a card as picked for a tribute; if it is marked already, lets that mark run to its end. */
GAME_FN(0x487b00, THISCALL, void, PlaceMarks_AddOrReleaseTribute, (PlaceMarks *self, uint32_t player, uint32_t place, uint32_t index)) {
    uint32_t found = CALL(PlaceMarks_Find, self, player, place, index);
    if (found != 0) {
        VCALL((void *)found, PLACEMARK_RELEASE);
        return;
    }

    uint32_t spot = place + index;
    uint32_t defense = 0;
    if ((int32_t)spot < 5)
        defense = PLACE_OF(player, spot)->defense;

    uint32_t spot_id = (((defense | 0xfffeu) << 13) | (spot & 0x1f)) << 1 | (player & 1u);
    uint32_t key = (index & 0xffff0000u) | (spot_id & 0xffffu);

    uint32_t mark = 0;
    uint32_t memory = CALL(Mem_Alloc, 0xf4);
    if (memory != 0)
        mark = CALL(TributeMark_Construct, memory, &key, 1);

    SharedRef ref;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.obj = NULL;
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &ref);
    if (mark != 0) {
        ref.obj = (void *)mark;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertEffectRefs, &self->marks, self->marks.last, 1, &ref);

    ref.vtbl = ADDR(EffectRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            if (ref.obj != NULL)
                VCALL(ref.obj, SCREEN_OBJECT_DELETE, 1);
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
    }
}

/* finds the fusion mark on a place, or makes one and adds it to the list */
GAME_FN(0x487c70, THISCALL, uint32_t, PlaceMarks_FindOrAddFusion, (PlaceMarks *self, uint32_t player, uint32_t place, uint32_t serial)) {
    uint32_t mark = CALL(PlaceMarks_Find, self, player, place, serial);
    if (mark != 0) {
        return mark;
    }

    uint32_t defense;
    if ((int32_t)place >= 5) {
        defense = 0;
    } else {
        uint32_t offset = place * 0x90u + (player & 1u) * 0xd44u;
        defense = *(uint8_t *)(uintptr_t)(ADDR(Place_Flags) + offset) & 1u;
    }

    uint32_t key = ((defense | 0xfeu) << 8) | (serial & 0xffu);
    key <<= 5;
    key |= place & 0x1fu;
    key <<= 1;
    key |= player & 1u;
    key = (place & 0xffff0000u) | (key & 0xffffu);

    FusionMark *object = NULL;
    uint32_t memory = CALL(Mem_Alloc, 0xb0u);
    if (memory != 0) {
        object = (FusionMark *)CALL(FusionMark_Construct, memory, &key, 0u);
    }

    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;

    CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &ref);

    if (object != NULL) {
        ref.obj = object;
        ref.prev = &ref;
        ref.next = &ref;
    }

    CALL(Vector_InsertEffectRefs, &self->marks, self->marks.last, 1u, &ref);

    ref.vtbl = ADDR(EffectRef_Vtable);

    if (ref.next == NULL) {
        return 0;
    }
    if (ref.next == &ref) {
        if (ref.obj != NULL) {
            return VCALL(ref.obj, SCREEN_OBJECT_DELETE, 1u);
        }
        return (uint32_t)(uintptr_t)&ref;
    }
    SharedRef *next = ref.next;
    SharedRef *prev = ref.prev;
    next->prev = prev;
    prev->next = next;
    return (uint32_t)(uintptr_t)prev;
}

/* lets the fusion mark on a place run to its end, if there is one */
GAME_FN(0x487df0, THISCALL, uint32_t, PlaceMarks_ReleaseAt, (PlaceMarks *self, uint32_t player, uint32_t place, uint32_t serial)) {
    uint32_t mark = CALL(PlaceMarks_Find, self, player, place, serial);
    if (mark != 0) {
        return VCALL((ScreenObject *)(uintptr_t)mark, PLACEMARK_RELEASE);
    }
    return 0;
}

/* deactivates every mark in the list */
GAME_FN(0x487e20, THISCALL, void, PlaceMarks_HideAll, (PlaceMarks *self)) {
    SharedRef *mark = (SharedRef *)self->marks.first;
    if (mark != (SharedRef *)self->marks.last) {
        do {
            ScreenObject *obj = (ScreenObject *)mark->obj;
            mark++;
            obj->active = 0;
        } while (mark != (SharedRef *)self->marks.last);
    }
}

GAME_EMPTY_INIT(0x487e40, PlaceMarks_StaticInit)
