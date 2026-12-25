/* Characters reacting during a duel */
#include "../types/bust_up.h"
#include "../pictures.h"
#include "../types/surface.h"

/* constructor: sets up the reaction cut-in, builds "Mege/y/<name>" and has the layout load it */
GAME_FN(0x4166f0, THISCALL, uint32_t, BustUpReaction_Construct,
        (BustUpReaction *self, const char *name, uint32_t sound, uint32_t blocking)) {
    String path, prefix;
    uint32_t joined[4];

    CALL(ScreenObject_Construct, self, (uint32_t)(((uint8_t)blocking != 0) + 1));

    self->sound = sound;
    self->time = 0;
    self->next_sound = 0;
    self->blocking = (uint8_t)blocking;

    Layout *pictures = &self->pictures;
    uint32_t allocator = (uint32_t)pictures;

    CALL(ImageList_ConstructBase, &pictures->list);
    CALL(Vector_Construct, &pictures->list.images);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)allocator;
    CALL(String_Tidy, &pictures->name, 0);

    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->picture.obj = NULL;
    self->picture.vtbl = ADDR(BustUpPictureRef_Vtable);
    self->picture.prev = NULL;
    self->picture.next = NULL;
    self->vtbl = ADDR(BustUpReaction_Vtable);

    uint8_t *path_text = (uint8_t *)CALL(String_Construct, &path, name, (uint8_t *)&allocator);
    uint8_t *prefix_text = (uint8_t *)CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), (uint8_t *)&sound);
    CALL(String_Concat, joined, prefix_text, path_text);
    VCALL(pictures, 0, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, &prefix, 1);
    CALL(String_Tidy, &path, 1);

    self->layer = 0xf01;
    if (self->blocking != 0) {
        uint8_t *transition = (uint8_t *)DuelTransition_Instance;
        if (transition != NULL && transition[4] == 0) {
            transition[5] = 1;
            transition = (uint8_t *)DuelTransition_Instance;
            *(uint32_t *)(transition + 8) = 3;
            transition = (uint8_t *)DuelTransition_Instance;
            *(uint32_t *)(transition + 0x10) = 0x20;
        }
    }
    return (uint32_t)self;
}

GAME_DELETE(0x416870, BustUpReaction_Delete, BustUpReaction_Destruct)

static void Name_Release(String *s)
{
    if (s->text) {
        uint8_t *users = (uint8_t *)s->text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(s);
}

/* Releases the picture reference, layout name and image list before destroying the base objects. */
GAME_FN(0x416890, THISCALL, uint32_t, BustUpReaction_Destruct, (BustUpReaction *self)) {
    SharedRef *picture = &self->picture;
    picture->vtbl = ADDR(BustUpPictureRef_Vtable);
    if (picture->next != NULL) {
        if (picture->next == picture) {
            void *obj = picture->obj;
            if (obj != NULL)
                VCALL(obj, 0, 1);
        } else {
            picture->next->prev = picture->prev;
            picture->prev->next = picture->next;
        }
        picture->prev = NULL;
        picture->next = NULL;
    }
    picture->obj = NULL;
    picture->vtbl = ADDR(BaseRef_Vtable);

    Layout *pictures = &self->pictures;
    Name_Release(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &pictures->list, 0x7fffffff);

    Vector *images = &pictures->list.images;
    OwnedPtr *first = (OwnedPtr *)images->first;
    CALL_THIS(AT_OwnVec_DestroyRange, images, first, images->last);
    images->last = (uint8_t *)first;
    for (OwnedPtr *image = (OwnedPtr *)images->first; image != first; image++)
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &pictures->list);
    return CALL(ScreenObject_Destruct, self);
}

/* Builds "Mege/y/" + file_name, loads the layout with it, and with blocking set arms the duel transition */
GAME_FN(0x416a00, THISCALL, uint32_t, BustUpReaction_ConstructTwoSounds,
        (BustUpReaction *self, uint32_t file_name, uint32_t sound, uint32_t next_sound, uint32_t blocking)) {
    /* the empty allocator only keeps the low byte of the owning object's address */
    uint32_t layout_name_alloc;
    uint32_t prefix_alloc = sound;
    uint32_t file[4];       /* the strings as raw dwords, as the original keeps them */
    uint32_t prefix[4];
    uint32_t joined[4];
    uint32_t groups = ((uint8_t)blocking != 0) ? 2u : 1u;
    uint32_t file_text;
    uint32_t prefix_text;
    Layout *pictures;

    CALL(ScreenObject_Construct, self, groups);

    self->sound = sound;
    self->time = 0;
    self->next_sound = next_sound;
    self->blocking = (uint8_t)blocking;

    pictures = &self->pictures;
    layout_name_alloc = (uint32_t)pictures;

    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    pictures->name.alloc = (uint8_t)layout_name_alloc;
    CALL(String_Tidy, &pictures->name, 0u);

    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->picture.obj = 0;
    self->picture.vtbl = ADDR(BustUpPictureRef_Vtable);
    self->picture.prev = 0;
    self->picture.next = 0;
    self->vtbl = ADDR(BustUpReaction_Vtable);

    file_text = CALL(String_Construct, file, file_name, (uint32_t)&layout_name_alloc);
    prefix_text = CALL(String_Construct, prefix, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&prefix_alloc);
    CALL(String_Concat, joined, prefix_text, file_text);

    {
        uint32_t vtable = pictures->list.vtbl;
        uint32_t load = FIELD(uint32_t, (uint8_t *)vtable, 0x00);
        CALL_THIS(load, pictures, joined[0], joined[1], joined[2], joined[3]);
    }

    CALL(String_Tidy, prefix, 1u);
    CALL(String_Tidy, file, 1u);

    uint8_t blocked = self->blocking;
    self->layer = 0xf01;
    if (blocked != 0) {
        uint8_t *transition = (uint8_t *)DuelTransition_Instance;
        if (transition != 0 && FIELD(uint8_t, transition, 4) == 0) {
            FIELD(uint8_t, transition, 5) = 1;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x08) = 3;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x10) = 0x20;
        }
    }

    return (uint32_t)self;
}

/* one step of the reaction lasts a 33rd of the effect's length, at least 32 milliseconds */
GAME_FN(0x416b80, THISCALL, int32_t, BustUpReaction_GetStepTime, (BustUpReaction *self)) {
    int32_t step = (int32_t)CALL(Audio_GetEffectLength, self->sound);
    step /= 33;
    if (step < 1) {
        step = 32;
    }
    return step;
}

/* a blocking reaction keeps the duel waiting while it is active */
GAME_FN(0x416bb0, THISCALL, uint32_t, BustUpReaction_IsBlocking, (BustUpReaction *self)) {
    if (self->blocking == 0) {
        return 0;
    }
    return self->active;
}

/* an entry of the layout table is x * 1000 + y */
static void split_xy(int *to, int entry)
{
    to[0] = entry / 1000;
    to[1] = entry % 1000;
}

/* the surface of picture i, once it has been loaded */
static uint32_t image_at(uint8_t *list, int i)
{
    return (uint32_t)((OwnedPtr *)((Layout *)list)->list.images.first)[i].ptr;
}

/* picture(), not keeping the possibly limited index */
static uint32_t load_picture(uint8_t *list, int frame)
{
    return picture(list, &frame);
}

/* the layout table has one line per picture, each 8 bytes with the number in the second half */
typedef struct TableLine {
    uint32_t unknown_00;
    int32_t value;
} TableLine;

#define LINE(n) (((TableLine *)self->pictures.list.names)[n].value)

/* draws the two animated pieces of a panel, each moving the way its table entry says */
GAME_FN(0x416bc0, THISCALL, void, BustUpReaction_Draw, (BustUpReaction *self, Surface *dst))
{
    if (self->blocking) {
        uint32_t screen = whole_screen((uint8_t *)((uint32_t)Game_Instance + 0x3b0));
        VCALL(dst, SURFACE_DRAW, screen, 0, 0, 0, 0, 0);
    }
    int origin = LINE(0), x0 = origin / 1000, y0 = origin % 1000;
    /* the corners of the quad are table lines 1, 2, 4 and 3, in that order */
    int quad[8], placed[8];
    split_xy(quad, LINE(1));
    split_xy(quad + 2, LINE(2));
    split_xy(quad + 4, LINE(4));
    split_xy(quad + 6, LINE(3));
    for (int k = 0; k < 4; k++) {
        placed[k * 2] = quad[k * 2] + x0;
        placed[k * 2 + 1] = quad[k * 2 + 1] + y0;
    }
    uint8_t *list = (uint8_t *)&self->pictures;
    uint32_t first = CALL(ImageList_Get, list, 0);
    CALL(Surface_BlitQuad, dst, first, quad, placed, 0, 0, 4);

#define PUT(slot, pic, pos) VCALL(dst, slot, pic, (pos) / 1000 + x0, (pos) % 1000 + y0, 0, 0, 0)
/* draws picture number frame of the list where the table's line for it says */
#define PUT_FRAME(frame, pos) \
    do { int i_ = frame; picture(list, &i_); PUT(SURFACE_DRAW, image_at(list, i_), pos); } while (0)

    for (int part = 0; part < 2; part++) {
        int base = 6 + 3 * part;
        int entry = LINE(base - 1), kind = entry % 1000;
        int mid, now, frame, pos;
        switch (kind) {
        case 1: case 2: case 9: {
            uint32_t time = Game_FrameCount;
            int shake[4] = { -1, 0, 1, 0 };
            int step = shake[(time >> 1) & 3];
            if (kind == 2) {
                if (time & 0x18) break;
            } else if (kind == 9) {
                step = time & 0x18 ? 1 : -step;
            }
            if (step < 0) break;
            frame = base + step;
            if (entry / 1000) {
                pos = LINE(frame);
                uint32_t pic = CALL(ImageList_Get, list, frame);
                PUT(0x4c, pic, pos);
            } else {
                pos = LINE(frame);
                PUT_FRAME(frame, pos);
            }
            break;
        }
        case 10: case 3: case 8:
            /* 10 draws the piece two frames on first, then does what 3 and 8 do */
            for (int ahead = kind == 10 ? 2 : 0; ahead >= 0; ahead -= 2) {
                mid = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
                mid = mid > 16 ? 16 : (int)CALL(BustUpReaction_GetStepTime, self) / 2;
                now = self->time / 8;
                if (now < mid) continue;
                int count = LINE(base - 1) / 1000;
                if (count < 2) count = 2;
                int step = (now - mid) / 2;
                if (count - 1 < step) step = count - 1;
                frame = step + base + ahead;
                pos = LINE(frame);
                PUT_FRAME(frame, pos);
            }
            break;
        case 4: {
            mid = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            now = self->time / 8;
            if (now < mid) break;
            pos = LINE(base);
            int i = base;
            picture(list, &i);
            PUT(0x4c, image_at(list, i), pos);
            break;
        }
        case 5:
            for (int a = 0; a < 0x80; a += 0x40) {
                int h = self->time / 2 + a, r = h & 0x7f;
                int alpha = EASE(((h * 2) & 0xff) - 0x80) >> 8, size = r + 0x80;
                int blend = EASE(r - 0x80) >> 8;
                int from = LINE(base), to = LINE(base + 1);
                int x = ((from / 1000 * (0x100 - blend) + to / 1000 * blend) >> 8) + x0;
                int y = ((from % 1000 * (0x100 - blend) + to % 1000 * blend) >> 8) + y0;
                uint32_t pic = load_picture(list, base);
                int w, ht;
                VCALL(pic, SURFACE_GET_SIZE, &w, &ht);
                int sized[2] = { (w * size) >> 8, (ht * size) >> 8 };
                int i = base;
                picture(list, &i);
                VCALL(dst, SURFACE_DRAW_FADED, image_at(list, i), x - sized[0] / 2, y - sized[1] / 2, alpha, 0, sized, 0);
            }
            break;
        case 6: {
            int i = base;
            if (self->time < 0x200) {
                picture(list, &i);
                CALL(Surface_MixPolygon, dst, image_at(list, i), self->time / 2, quad, placed, 0, 0, 4);
            } else {
                picture(list, &i);
                CALL(Surface_BlitQuad, dst, image_at(list, i), quad, placed, 0, 0, 4);
            }
            break;
        }
        case 7: {
            int j = (self->time - 0x40) / 8 / 3;
            if (j < 0) break;
            frame = j + base;
            if (frame >= (int)VCALL(list, 0x24) - 1) frame = VCALL(list, 0x24) - 1;
            pos = LINE(frame);
            PUT_FRAME(frame, pos);
            break;
        }
        case 11: {
            mid = (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            mid = mid > 16 ? 16 : (int)CALL(BustUpReaction_GetStepTime, self) / 2;
            now = self->time / 8;
            int k = now < mid ? (now << 8) / mid : 0x100, rest = 0x100 - k;
            int from = LINE(base), to = LINE(base + 1);
            int x = (from / 1000 * rest + to / 1000 * k) >> 8;
            int y = (from % 1000 * rest + to % 1000 * k) >> 8;
            int clip[4] = { 0, 0, 800, from % 1000 + y0 };
            int i = base;
            picture(list, &i);
            VCALL(dst, 0x4c, image_at(list, i), x + x0, y + y0, 0, 0, clip);
            break;
        }
        case 12: {
            int room = (int)VCALL(list, 0x24) - 7 - 3 * part;
            int j = self->time / 8 / 3;
            int step = j % (room + 1);
            if (step <= 0) break;
            frame = base + step;
            pos = LINE(frame);
            PUT_FRAME(frame, pos);
            break;
        }
        case 13: {
            int w1, h1, w2, h2;
            uint32_t pic = load_picture(list, base);
            VCALL(pic, SURFACE_GET_SIZE, &w1, &h1);
            pic = load_picture(list, base + 1);
            VCALL(pic, SURFACE_GET_SIZE, &w2, &h2);
            int den = (int)CALL(BustUpReaction_GetStepTime, self) * 8;
            den = den < 0x100 ? 0x100 : (int)CALL(BustUpReaction_GetStepTime, self) * 8;
            int shown = (self->time << 8) / den;
            if (shown > 0x100) shown = 0x100;
            if (!(uint32_t)self->picture.obj) {
                CALL(SharedRef_NewSurface, &self->picture);
                uint32_t made = (uint32_t)self->picture.obj;
                VCALL(made, SURFACE_CREATE_CLEARED, w1, h1, 1);
            }
            int i = base + 1;
            picture(list, &i);
            CALL(Surface_BlitConvert, (uint32_t)self->picture.obj, image_at(list, i), 0,
                      -((h2 - h1) * (0x100 - shown) / 256), 0, 0, 0);
            i = base;
            picture(list, &i);
            uint32_t made = (uint32_t)self->picture.obj;
            VCALL(made, 0x94, image_at(list, i), 0, 0xff, 0, 0xff, 0);
            VCALL(dst, 0x4c, (uint32_t)self->picture.obj, x0, y0, 0, 0, 0);
            break;
        }
        }
    }

    if (self->time == 8) {
        CALL(Sound_Play, self->sound, 0);
        return;
    }
    if (self->next_sound && (uint8_t)CALL(Audio_IsFinished, self->sound)) {
        uint32_t next = self->next_sound;
        self->sound = next;
        self->next_sound = 0;
        CALL(Sound_Play, next, 0);
        return;
    }
    if (self->time >= 0x100 && (uint8_t)CALL(Audio_IsFinished, self->sound)) {
        self->active = 0;
        if (self->blocking) {
            uint32_t owner = DuelTransition_Instance;
            if (owner) *(uint8_t *)(owner + 5) = 0;
        }
    }
}

/* initializes a node, calling a virtual reset and allocating a 0x80-byte object for it; returns the object */
GAME_FN(0x417ec0, THISCALL, uint32_t, SharedRef_NewSurface, (SharedRef *self)) {
    CALL_THIS(((uint32_t *)self->vtbl)[1], self);

    uint32_t surface = CALL(Mem_Alloc, 0x80);
    if (surface != 0) {
        surface = CALL(Surface_Construct, surface);
    }

    self->obj = (void *)surface;
    self->prev = self;
    self->next = self;
    return surface;
}
