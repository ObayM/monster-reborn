#include "../types/tutorial.h"

/* one entry of an ImageList names array: a four letter file name, then the item's position on screen */
typedef struct MenuItem {
    uint32_t name;
    int32_t place;      /* x * 1000 + y */
} MenuItem;

/* moves the pointer to a menu item's position, so the keyboard can be used to reach it */
GAME_FN(0x48df60, THISCALL, uint32_t, TutorialMenu_MoveCursorToItem, (TutorialMenu *self, int32_t index)) {
    if (index < 0)
        return index;

    uint32_t entry = self->item_count + index + 1;
    int32_t place = ((MenuItem *)self->pictures.list.names)[entry].place;

    uint32_t x = (uint32_t)(place / 1000 + 0x40);
    uint32_t y = (uint32_t)(place % 1000 + 0x20);
    return CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, y, x, y);
}
