#include "../types/image_list.h"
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
