/* Chain numbers over cards */
#include "../types/asset_list.h"
#include "../types/chain_mark.h"

GAME_EMPTY_INIT(0x41f500, ChainMark_StaticInit)

/* adds a chain number over a card and returns whether it worked */
GAME_FN(0x41f530, CDECLCALL, uint32_t, ChainMarks_AddLink, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(ChainMarks_Add, ChainMarks_Instance, a, b, c) & 0xff;
}

GAME_FN(0x41f550, CDECLCALL, uint32_t, ChainMarks_ResumeLink, (uint32_t player, uint32_t position, uint32_t number)) {
    return CALL(ChainMarks_Resume, ChainMarks_Instance, player, position, number);
}

/* true while any chain mark on screen is still animating */
GAME_FN(0x41f570, CDECLCALL, uint32_t, ChainMarks_IsAnimating, (void)) {
    Vector *marks = &ChainMarks_Instance->marks;
    SharedRef *mark = (SharedRef *)marks->first;
    while (mark != (SharedRef *)marks->last) {
        if ((uint8_t)VCALL(mark->obj, CHAINMARK_IS_ANIMATING)) {
            return 1;
        }
        mark++;
    }
    return 0;
}

/* Constructs a chain mark; the first time, initializes the global pictures list and loads its entries. */
GAME_FN(0x41f5c0, THISCALL, uint32_t *, ChainMark_Construct, (ChainMark *self, CardSpot *spot, int32_t number)) {
    CALL(ScreenObject_Construct, self, 1);

    self->number = number;
    self->time = 0;
    self->resume = 0;
    uint16_t spot_word = spot->word;
    self->vtbl = ADDR(ChainMark_Vtable);
    self->spot.word = spot_word;

    uint32_t old_refs = ChainMark_Refs;
    ChainMark_Refs = old_refs + 1;

    if (old_refs == 0) {
        uint8_t *pictures = (uint8_t *)CALL(Mem_Alloc, 0x8c);
        if (pictures != 0) {
            CALL(AssetList_Construct, pictures);
            *(uint32_t *)pictures = ADDR(ImageList_BaseVtable);
            CALL(Vector_Construct, pictures + 0x5c);
            *(uint32_t *)pictures = ADDR(ImageList_Vtable);
            *(uint8_t  *)(pictures + 0x6c) = 0;
            *(uint32_t *)(pictures + 0x78) = 0;
            *(uint32_t *)(pictures + 0x74) = 0;
            *(uint32_t *)(pictures + 0x70) = 0;
            *(uint8_t  *)(pictures + 0x7c) = (uint8_t)number;
            CALL(String_Tidy, pictures + 0x7c, 0);
            *(uint32_t *)pictures = ADDR(Layout_Vtable);
        } else {
            pictures = 0;
        }

        uint32_t allocslot = (uint32_t)pictures;
        ChainMark_Pictures = (uint32_t)pictures;

        uint32_t file_name[4]; /* stack string object, "duel/chain/chain.txt" */
        uint32_t base_name[4]; /* stack string object, "Mege/y/" */
        uint32_t full_name[4]; /* 16-byte temporary passed by value below */

        uint32_t file = CALL(String_Construct, file_name, STR(0x5eb940, "duel/chain/chain.txt"), (uint32_t)&allocslot);

        uint8_t dummy = ORIG_STACK(uint8_t, 0x13);
        uint32_t base = CALL(String_Construct, base_name, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&dummy);

        CALL(String_Concat, (uint32_t)full_name, base, file);

        volatile uint32_t *name = full_name;
        uint32_t w0 = name[0], w1 = name[1], w2 = name[2], w3 = name[3];
        VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, w0, w1, w2, w3);

        CALL(String_Tidy, base_name, 1);
        CALL(String_Tidy, file_name, 1);

        uint8_t *chain = (uint8_t *)ChainMark_Pictures;
        int32_t count = (int32_t)VCALL(chain, 0x24);
        for (int32_t i = 0; i < count; ++i) {
            VCALL(chain, ASSETLIST_USE, i, -1);
            count = (int32_t)VCALL(chain, 0x24);
        }
    }

    self->layer = number + 0x120;
    CALL(Sound_Play, 0x1000001e, 0);

    return (uint32_t *)self;
}

GAME_DELETE(0x41f760, ChainMark_Delete, ChainMark_Destruct)

/* resets the object's vtable and releases the shared singleton when the last reference goes away */
GAME_FN(0x41f780, THISCALL, uint32_t, ChainMark_Destruct, (ChainMark *self)) {
    self->vtbl = ADDR(ChainMark_Vtable);

    ChainMark_Refs = ChainMark_Refs - 1;
    if (ChainMark_Refs == 0) {
        ImageList *pictures = (ImageList *)ChainMark_Pictures;
        if (pictures) {
            VCALL(pictures, IMAGELIST_DELETE, 1);
            ChainMark_Pictures = 0;
        }
    }

    return CALL(ScreenObject_Destruct, (uint32_t *)self);
}

/* lets the chain number carry on fading in after it waited at its full time */
GAME_FN(0x41f800, THISCALL, void, ChainMark_Resume, (ChainMark *self)) {
    self->resume = 1;
}

/* active and either still waiting to be resumed or not yet fully faded in */
GAME_FN(0x41f810, THISCALL, uint32_t, ChainMark_IsAnimating, (ChainMark *self)) {
    return self->active != 0 && (self->resume != 0 || self->time != 0x80);
}

/* moves the fade-in on by 4, but waits at 0x80 until resumed; done at 0xc0 */
GAME_FN(0x41f830, THISCALL, int32_t, ChainMark_Step, (ChainMark *self))
{
    int32_t time = self->time;
    if (self->resume || time < 0x80) time += 4;
    self->time = time;
    self->active = time < 0xc0;
    return time;
}

static uint32_t read32(uint32_t address)
{
    return *(uint32_t *)(uintptr_t)address;
}

static void write32(uint32_t address, uint32_t value)
{
    *(uint32_t *)(uintptr_t)address = value;
}

/* the picture whose index the stack slot holds, loaded and marked as just used */
static Surface *PictureAt(ImageList *pictures, uint32_t slot)
{
    void *limiter = pictures->ref.obj;
    VCALL(limiter, 0, slot);
    uint32_t id = read32(slot);
    VCALL(pictures, 0x08, id, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[id] = 0;
    return (Surface *)((OwnedPtr *)pictures->images.first)[id].ptr;
}

/* draws one chain mark: a frame picture that fades in or out, with the chain number written over it */
GAME_FN(0x41f870, THISCALL, void, ChainMark_Draw, (ChainMark *mark, Surface *target)) {
    uint32_t frame = (uint32_t)(uintptr_t)guest_frame();
    int32_t time = mark->time;
    if (time == 0) return;

    if (time <= 0x80) {
        uint16_t spot = mark->spot.word;
        uint64_t pos = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
        int32_t x = pos;
        int32_t y = pos >> 32;
        write32(frame + 0x28, (uint32_t)x);
        write32(frame + 0x2c, (uint32_t)y);

        int32_t step = time / 4;
        write32(frame + 0x20, (uint32_t)step);
        int32_t key = step;
        if (key > 0x19) key = 0x19;
        write32(frame + 0x10, (uint32_t)key);

        ImageList *pictures = (ImageList *)ChainMark_Pictures;
        Surface *frame_picture = PictureAt(pictures, frame + 0x10);

        VCALL(frame_picture, SURFACE_GET_SIZE, frame + 0x14, frame + 0x1c);
        int32_t frame_width = (int32_t)read32(frame + 0x14);
        int32_t frame_height = (int32_t)read32(frame + 0x1c);
        uint32_t target_vtbl = target->vtbl;
        write32(frame + 0x10, target_vtbl);
        int32_t frame_x = x - frame_width / 2;
        int32_t frame_y = y - frame_height / 2 - 0x10;
        CALL_THIS(read32(target_vtbl + SURFACE_COPY_KEYED), target, frame_picture,
                  (uint32_t)frame_x, (uint32_t)frame_y, 0, 0, 0);

        write32(frame + 0x10, 0);
        Surface *digits_picture = PictureAt(pictures, frame + 0x10);
        write32(frame + 0x24, (uint32_t)(uintptr_t)digits_picture);

        VCALL(digits_picture, SURFACE_GET_SIZE, frame + 0x14, frame + 0x1c);

        int32_t number = mark->number;
        if (number != 0) {
            int32_t fade = (int32_t)read32(frame + 0x20) - 16;
            write32(frame + 0x20, (uint32_t)fade);

            int32_t rest = number;
            do {
                int32_t digit = rest % 10;
                int32_t width = (int32_t)read32(frame + 0x14);
                int32_t height = (int32_t)read32(frame + 0x1c);
                int32_t clamped_fade = fade < 0 ? 0 : fade;
                int32_t scale = 0x20 - clamped_fade;

                int32_t src_left = digit * width / 10;
                int32_t src_right = (digit + 1) * width / 10;
                int32_t digit_width = width / 10;
                int32_t dest_width = scale * digit_width / 16;
                int32_t dest_height = scale * height / 16;

                int32_t cur_x = (int32_t)read32(frame + 0x28);
                int32_t cur_y = (int32_t)read32(frame + 0x2c);
                int32_t draw_x = cur_x - dest_width / 2;
                int32_t draw_y = cur_y - dest_height / 2 + 0x16;
                uint32_t opacity = (uint32_t)clamped_fade << 4;

                uint32_t draw_vtbl = target->vtbl;
                write32(frame + 0x3c, 0);
                write32(frame + 0x38, (uint32_t)src_left);
                write32(frame + 0x44, (uint32_t)height);
                write32(frame + 0x40, (uint32_t)src_right);
                write32(frame + 0x34, (uint32_t)dest_height);
                write32(frame + 0x10, draw_vtbl);
                write32(frame + 0x30, (uint32_t)dest_width);

                CALL_THIS(read32(draw_vtbl + SURFACE_DRAW_FADED), target, digits_picture,
                          (uint32_t)draw_x, (uint32_t)draw_y, opacity,
                          frame + 0x38, frame + 0x30, 0);

                rest = rest / 10;
                int32_t next_width = (int32_t)read32(frame + 0x14);
                cur_x -= next_width / 10;
                write32(frame + 0x28, (uint32_t)cur_x);
            } while (rest != 0);
        }
        return;
    }

    uint16_t spot = mark->spot.word;
    uint64_t pos = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
    int32_t x = pos;
    int32_t y = pos >> 32;
    write32(frame + 0x30, (uint32_t)x);
    write32(frame + 0x34, (uint32_t)y);

    int32_t step = (time - 0x80) / 4;
    write32(frame + 0x20, (uint32_t)step);
    int32_t key = 0x0f - step;
    if (key < 1) key = 1;
    write32(frame + 0x14, (uint32_t)key);

    ImageList *pictures = (ImageList *)ChainMark_Pictures;
    Surface *frame_picture = PictureAt(pictures, frame + 0x14);

    VCALL(frame_picture, SURFACE_GET_SIZE, frame + 0x10, frame + 0x1c);
    int32_t frame_width = (int32_t)read32(frame + 0x10);
    int32_t frame_height = (int32_t)read32(frame + 0x1c);
    uint32_t target_vtbl = target->vtbl;
    write32(frame + 0x24, target_vtbl);
    int32_t frame_x = x - frame_width / 2;
    int32_t frame_y = y - frame_height / 2 - 0x10;
    CALL_THIS(read32(target_vtbl + SURFACE_COPY_KEYED), target, frame_picture,
              (uint32_t)frame_x, (uint32_t)frame_y, 0, 0, 0);

    write32(frame + 0x14, 0);
    Surface *digits_picture = PictureAt(pictures, frame + 0x14);
    write32(frame + 0x28, (uint32_t)(uintptr_t)digits_picture);

    VCALL(digits_picture, SURFACE_GET_SIZE, frame + 0x10, frame + 0x1c);

    int32_t number = mark->number;
    if (number != 0) {
        int32_t fade = 0x10 - (int32_t)read32(frame + 0x20);
        int32_t scale = 0x20 - fade;
        uint32_t opacity = (uint32_t)fade << 4;
        write32(frame + 0x24, (uint32_t)scale);
        write32(frame + 0x20, opacity);

        int32_t rest = number;
        do {
            int32_t digit = rest % 10;
            int32_t width = (int32_t)read32(frame + 0x10);
            int32_t height = (int32_t)read32(frame + 0x1c);
            int32_t cur_x = (int32_t)read32(frame + 0x30);

            int32_t src_left = digit * width / 10;
            int32_t src_right = (digit + 1) * width / 10;
            int32_t digit_width = width / 10;
            int32_t dest_width = digit_width * scale / 16;
            int32_t dest_height = scale * height / 16;

            int32_t cur_y = (int32_t)read32(frame + 0x34);
            int32_t draw_x = cur_x - dest_width / 2;
            int32_t draw_y = cur_y - dest_height / 2 + 0x16;

            uint32_t draw_vtbl = target->vtbl;
            write32(frame + 0x3c, 0);
            write32(frame + 0x38, (uint32_t)src_left);
            write32(frame + 0x44, (uint32_t)height);
            write32(frame + 0x40, (uint32_t)src_right);
            write32(frame + 0x18, (uint32_t)dest_height);
            write32(frame + 0x14, (uint32_t)dest_width);

            CALL_THIS(read32(draw_vtbl + SURFACE_DRAW_FADED), target, digits_picture,
                      (uint32_t)draw_x, (uint32_t)draw_y, opacity,
                      frame + 0x38, frame + 0x14, 0);

            rest = rest / 10;
            int32_t next_width = (int32_t)read32(frame + 0x10);
            cur_x -= next_width / 10;
            write32(frame + 0x30, (uint32_t)cur_x);
        } while (rest != 0);
    }
}

/* The chain mark with the given number over the given card, or a newly created one; bit 0 of the result says a new one was made */
GAME_FN(0x41fd60, THISCALL, uint32_t, ChainMarks_Add,
        (ChainMarks *self, uint32_t player, uint32_t place, uint32_t number)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    SharedRef *entry = (SharedRef *)self->marks.first;
    SharedRef *end = (SharedRef *)self->marks.last;
    while (entry != end) {
        if (((ChainMark *)entry->obj)->number == number)
            return (uint32_t)entry & 0xffffff00u;
        entry++;
    }

    /* the spot of the new mark: face up, on the given player's place */
    *(uint16_t *)(frame + 0x34) = (uint16_t)((((place & 0x1f) | 0xC000) << 1) | (player & 1));

    uint32_t allocated = CALL(Mem_Alloc, 0x1c);
    *(uint32_t *)(frame + 0x30) = allocated;

    ChainMark *created = NULL;
    if (allocated)
        created = (ChainMark *)CALL(ChainMark_Construct, allocated, frame + 0x34, number);

    /* a temporary reference on the frame, to hand to the vector */
    SharedRef *ref = (SharedRef *)(frame + 0x0c);
    ref->obj = NULL;
    ref->vtbl = ADDR(EffectRef_Vtable);
    ref->prev = NULL;
    ref->next = NULL;

    CALL_THIS(EffectRef_Vtable[1], ref);

    if (created) {
        ref->obj = created;
        ref->prev = ref;
        ref->next = ref;
    }

    CALL(Vector_InsertEffectRefs, &self->marks, self->marks.last, 1, ref);

    ref->vtbl = ADDR(EffectRef_Vtable);

    /* let go of the temporary reference again */
    uint32_t released;
    SharedRef *next = ref->next;
    if (next == NULL) {
        released = 0;
    } else if (next == ref) {
        void *obj = ref->obj;
        if (obj == NULL)
            released = (uint32_t)ref;
        else
            released = VCALL((ChainMark *)obj, CHAINMARK_DELETE, 1);
    } else {
        SharedRef *prev = ref->prev;
        next->prev = prev;
        prev = ref->prev;
        SharedRef *following = ref->next;
        prev->next = following;
        released = (uint32_t)prev;
    }

    return (released & 0xffffff00u) | 1u;
}

/* resumes the mark over a card, found by its spot when there is no chain number, otherwise by number */
GAME_FN(0x41fea0, THISCALL, void, ChainMarks_Resume,
        (ChainMarks *self, uint32_t player, uint32_t position, uint32_t number)) {
    SharedRef *end = (SharedRef *)self->marks.last;
    for (SharedRef *ref = (SharedRef *)self->marks.first; ref != end; ref++) {
        ChainMark *mark = (ChainMark *)ref->obj;
        if (number == 0) {
            if (mark->spot.player == player && mark->spot.index + mark->spot.place == position) {
                CALL(ChainMark_Resume, mark);
                return;
            }
        }
        if (mark->number == number) {
            CALL(ChainMark_Resume, mark);
            return;
        }
    }
}
