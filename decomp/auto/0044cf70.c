#include "../types/card_view.h"
#include "../pictures.h"
#include "../types/screen_object.h"

typedef struct CardViewScreen {
    CardViews views;            /* 0x000 */
    ScreenObject object;        /* 0x8c0 */
    uint8_t unknown_8d0[8];
    ImageList pictures;         /* 0x8d8 */
    String name;                /* 0x954 */
    Surface surface;            /* 0x964 */
} CardViewScreen;

_Static_assert(offsetof(CardViewScreen, object) == 0x8c0, "CardViewScreen.object");
_Static_assert(offsetof(CardViewScreen, pictures) == 0x8d8, "CardViewScreen.pictures");
_Static_assert(offsetof(CardViewScreen, name) == 0x954, "CardViewScreen.name");
_Static_assert(offsetof(CardViewScreen, surface) == 0x964, "CardViewScreen.surface");

/* Both sides' card views and the affect marks. */
GAME_FN(0x44cf70, THISCALL, uint32_t, CardViews_Destruct, (CardViewScreen *self)) {
    CALL(Surface_Destruct, &self->surface);

    char *text = self->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    self->name.text = NULL;
    self->name.length = 0;
    self->name.room = 0;

    self->pictures.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);

    Vector *images = &self->pictures.images;
    uint8_t *first = images->first;
    uint8_t *last = images->last;
    CALL_THIS(AT_OwnVec_DestroyRange, images, first, last);
    images->last = first;

    OwnedPtr *picture = (OwnedPtr *)images->first;
    while (picture != (OwnedPtr *)first) {
        CALL(OwnedPtr_Delete, picture, 0);
        picture++;
    }

    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, &self->pictures);
    CALL(ScreenObject_Destruct, &self->object);

    return CALL(Array_DestructEach, &self->views, sizeof(SideViews), 2, AT_SideViews_Destruct);
}
