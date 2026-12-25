/* A card flying from one place to another */
#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/screen_object.h"
#include "../types/surface.h"

/* a card flying from one place to another (vtable LinkEffect_Vtable) */
typedef struct LinkEffect {
    ScreenObject base;          /* 0x00 */
    int32_t time;               /* 0x10  to 0xc0 */
    uint32_t card;              /* 0x14  0 when it flies face down */
    uint16_t spot;              /* 0x18 */
    uint16_t other_spot;        /* 0x1a */
    uint32_t card_pictures;     /* 0x1c */
} LinkEffect;

/* loads from a file, the name is passed by value */
static void Layout_Load(Layout *layout, const uint32_t *name)
{
    VCALL(layout, 0, name[0], name[1], name[2], name[3]);
}

static void FirstPicture_GetSize(Layout *list, int32_t *width, int32_t *height)
{
    uint32_t surface = CALL(ImageList_Get, list, 0);
    VCALL(surface, SURFACE_GET_SIZE, width, height);
}

/* sets up a flying-card effect, loading the shared card art lists on first use */
GAME_FN(0x456490, THISCALL, uint32_t, LinkEffect_Construct,
        (LinkEffect *self, uint32_t card, uint16_t *other_spot, uint16_t *spot)) {
    uint32_t list_name[4];

    CALL(ScreenObject_Construct, self, 1);
    self->time = 0;
    self->card_pictures = ADDR(CardArt_Vtable);

    uint32_t users = CardArt_Users;
    CardArt_Users = users + 1;
    if (users == 0) {
        Layout *layout;

        layout = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (layout == NULL) {
            CardArt_FullList = NULL;
        } else {
            CALL(ImageList_Construct, &layout->list);
            layout->name.alloc = (uint8_t)(uint32_t)spot;
            CALL(String_Tidy, &layout->name, 0);
            layout->list.vtbl = ADDR(Layout_Vtable);
            CardArt_FullList = layout;
        }

        layout = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (layout == NULL) {
            CardArt_MiniList = NULL;
        } else {
            uint8_t alloc = ORIG_STACK(uint8_t, 0x13);
            CALL(ImageList_Construct, &layout->list);
            CALL(Vector_ConstructWithAlloc, &layout->name, &alloc);
            layout->list.vtbl = ADDR(Layout_Vtable);
            CardArt_MiniList = layout;
        }

        *(uint8_t *)list_name = (uint8_t)(uint32_t)spot;
        CALL(String_Tidy, list_name, 0);
        CALL(String_AssignN, list_name, STR(0x5eb89c, "Mege/card/list_card.txt"),
             __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));
        Layout_Load(CardArt_FullList, list_name);

        *(uint8_t *)list_name = (uint8_t)(uint32_t)spot;
        CALL(String_Tidy, list_name, 0);
        CALL(String_AssignN, list_name, STR(0x5eb884, "Mege/mini/list_card.txt"),
             __builtin_strlen((char *)STR(0x5eb884, "Mege/mini/list_card.txt")));
        Layout_Load(CardArt_MiniList, list_name);

        FirstPicture_GetSize(CardArt_FullList, &CardArt_FullWidth, &CardArt_FullHeight);
        FirstPicture_GetSize(CardArt_MiniList, &CardArt_MiniWidth, &CardArt_MiniHeight);
    }

    self->base.vtbl = ADDR(LinkEffect_Vtable);
    self->card = card & ((*spot & 0x8000) ? 0xffffffff : 0);
    self->other_spot = *other_spot;
    self->spot = *spot;
    self->base.layer = 0x110;
    return (uint32_t)self;
}

GAME_DELETE(0x456680, LinkEffect_Delete, LinkEffect_Destruct)

/* destructor: restores vtable, releases globals when the last instance goes away, then destroys base */
GAME_FN(0x4566a0, THISCALL, uint32_t, LinkEffect_Destruct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x1c) = ADDR(CardArt_Vtable);
    CardArt_Users--;
    if (CardArt_Users == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }
    return CALL(ScreenObject_Destruct, self);
}

/* moves a position on by 8 */
GAME_FN(0x456730, THISCALL, void, Effect_AdvanceBy8, (uint8_t *self))
{
    FIELD(uint32_t, self, 0x10) += 8;
}

/* guest stack memory, the first word's address goes to the list that fills in the picture number */
typedef struct DrawFrame {
    uint8_t unused_00[0x10];
    volatile uint32_t picture;  /* 0x10 */
    volatile uint32_t size;     /* 0x14 */
    uint32_t unused_18;
    volatile uint32_t end_y;    /* 0x1c */
} DrawFrame;

/* one frame of a card flying from one place to another: it grows out of its start place, flies over
 * turned around for the side it lands on, and a sound plays once it has arrived */
GAME_FN(0x456740, THISCALL, uint32_t, LinkEffect_Draw, (LinkEffect *self, uint32_t target)) {
    DrawFrame *frame = (DrawFrame *)guest_frame();

    /* packed place: player in bit 0, place in bits 1 to 5, index in bits 6 to 13 */
    uint32_t spot = self->other_spot;
    uint64_t end = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
    uint32_t end_x = (uint32_t)end;
    frame->end_y = (uint32_t)(end >> 32);

    spot = self->spot;
    uint64_t start = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
    uint32_t start_x = (uint32_t)start;
    uint32_t start_y = (uint32_t)(start >> 32);

    int32_t time = self->time;
    uint32_t step = (uint32_t)time - 0x80;
    frame->picture = step;

    /* past the halfway point the size curve runs twice as fast */
    uint32_t entry = (time >= 0x80) ? step * 2 : step;
    frame->size = (uint32_t)(Math_Cosines[entry & 0x1ff] / 256 + 0x100);

    int32_t progress = 0;
    if (time >= 0x80)
        progress = (int32_t)(frame->picture * 4);

    int32_t dx = (int32_t)((end_x - start_x) * (uint32_t)progress) / 256;
    int32_t dy = (int32_t)((frame->end_y - start_y) * (uint32_t)progress) / 256;
    uint32_t x = (uint32_t)dx + start_x;
    uint32_t y = (uint32_t)dy + start_y;

    uint32_t card = self->card;
    Layout *cards = CardArt_FullList;
    void *book = cards->list.ref.obj;
    uint32_t book_vtbl = FIELD(uint32_t, book, 0);
    frame->picture = card;
    CALL_THIS(FIELD(uint32_t, book_vtbl, 0), book, &frame->picture);

    uint32_t picture = frame->picture;
    VCALL(cards, ASSETLIST_USE, picture, -1);

    uint32_t size = frame->size;
    ((uint32_t *)((AssetList *)cards)->age.data)[frame->picture] = 0;

    uint32_t own_spot = self->spot;
    uint32_t seats = Duel_Seats;
    uint32_t angle = ((~seats & 1) ^ (~own_spot & 1)) << 8;
    void *surface = ((OwnedPtr *)cards->list.images.first)[frame->picture].ptr;

    CALL(Sprite_DrawBlendedRotated, target, surface, x, y, angle, size << 6, size << 6, 0x80);

    uint32_t time_now = self->time;
    if (time_now == 0xc0) {
        uint32_t result = CALL(Sound_Play, 0x1000000a, 0);
        self->base.active = 0;
        return result;
    }
    return time_now;
}
