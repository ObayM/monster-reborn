/* Choosing a tutorial lesson */
#include "../types/asset_list.h"
#include "../types/game.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/tutorial.h"

/* loads the tutorial menu's pictures, silences input and puts the character on the left */
GAME_FN(0x48dd80, THISCALL, uint32_t, TutorialMenu_Init, (TutorialMenu *self)) {
    Game *game = (Game *)self->screen.game;
    CALL(KeyBindings_IgnoreUntilUpdate, game->keys);

    game = (Game *)self->screen.game;
    GameMouse *mouse = &game->mouse;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 0x18), mouse);

    CALL(ImageList_LoadGameFile, &self->pictures.list, STR(0x5ec888, "tutorial/menu.txt"));
    uint32_t result = CALL(TutorialBustUp_SetSide, &self->bust_up, 0);

    Game_FrameCount = 0;
    return result;
}

/* the scratch frame the original keeps on its own stack while hit testing */
struct HitTestFrame {
    uint32_t unused_00;
    uint32_t index;         /* 0x04  menu item index in, picture index out */
    int32_t x;              /* 0x08  cursor */
    int32_t y;              /* 0x0c */
    int32_t width;          /* 0x10  picture under the item */
    int32_t height;         /* 0x14 */
    uint32_t old_selected;  /* 0x18 */
};

/* finds which menu item the cursor is over and shows that item's description balloon */
GAME_FN(0x48ddd0, THISCALL, uint32_t, TutorialMenu_HitTest, (TutorialMenu *menu)) {
    uint32_t frame_count = Game_FrameCount;
    if (frame_count < 0x10)
        return frame_count;

    struct HitTestFrame *frame = (struct HitTestFrame *)guest_frame();
    uint8_t *cursor = (uint8_t *)(uint32_t)Pointer_Object;

    if (FIELD(uint8_t, cursor, 0x40) != 0) {
        uint32_t offset_x = FIELD(uint32_t, cursor, 0x4c);
        uint32_t cursor_x = FIELD(uint32_t, cursor, 0x44);
        uint32_t offset_y = FIELD(uint32_t, cursor, 0x50);
        uint32_t cursor_y = FIELD(uint32_t, cursor, 0x48);
        FIELD(uint32_t, frame, 0x08) = offset_x + cursor_x;
        FIELD(uint32_t, frame, 0x0c) = offset_y + cursor_y;
    } else {
        Game *game = (Game *)(uint32_t)menu->screen.game;
        VCALL(&game->mouse, 4, &frame->x, &frame->y);
    }

    frame->old_selected = (uint32_t)menu->selected;
    uint32_t count = menu->item_count + 1;
    menu->selected = -1;

    if ((int32_t)count > 0) {
        uint32_t i = 0;
        for (;;) {
            uint32_t item = count + i;
            frame->index = item;

            uint32_t *names = (uint32_t *)(uintptr_t)menu->pictures.list.names;
            uint32_t position = names[item * 2 + 1];

            VCALL(menu->pictures.list.ref.obj, 0, &frame->index);

            uint32_t picture_index = frame->index;
            VCALL(&menu->pictures, 8, picture_index, 0xffffffffu);

            picture_index = frame->index;
            uint32_t *picture_flags = (uint32_t *)(uintptr_t)FIELD(uint32_t, menu, 0x44);
            picture_flags[picture_index] = 0;

            picture_index = frame->index;
            OwnedPtr *images = (OwnedPtr *)(uintptr_t)menu->pictures.list.images.first;
            Surface *picture = (Surface *)images[picture_index].ptr;
            VCALL(picture, SURFACE_GET_SIZE, &frame->width, &frame->height);

            int32_t px = (int32_t)position / 1000;
            int32_t x = frame->x;
            int32_t width = frame->width;
            if (px <= x && x < (int32_t)((uint32_t)px + (uint32_t)width)) {
                int32_t py = (int32_t)position % 1000;
                int32_t y = frame->y;
                int32_t height = frame->height;
                if (py <= y && y < (int32_t)((uint32_t)py + (uint32_t)height)) {
                    menu->selected = (int32_t)i;
                    break;
                }
            }

            i++;
            count = menu->item_count + 1;
            if ((int32_t)i >= (int32_t)count)
                break;
        }
    }

    uint32_t new_selected = (uint32_t)menu->selected;
    if (new_selected == frame->old_selected)
        return new_selected;

    if (new_selected > 3) {
        menu->balloon.active = 0;
        return new_selected;
    }

    uint32_t y, mode;
    if (new_selected < 2) {
        y = 500;
        mode = 0;
    } else {
        y = 100;
        mode = 1;
    }

    uint32_t text = CALL(Dialog_Text, new_selected + 0x105e);
    return CALL(Balloon_Show, &menu->balloon, 0x104, y, text, mode, 0);
}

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

/* direction keys step the cursor, confirm with nothing chosen yet steps onto the first item */
GAME_FN(0x48dfb0, THISCALL, void, TutorialMenu_HandleKeys, (TutorialMenu *self)) {
    int32_t count;
    int32_t item;

    if ((uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_UP)
        || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_DOWN)
        || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_RIGHT)
        || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_LEFT)
        || (self->selected < 0
            && (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_CONFIRM))) {
        count = self->item_count + 1;
        item = self->selected;
        if ((uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_UP)
            || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_LEFT)) {
            item -= (item > 0);
        } else if ((uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_DOWN)
            || (uint8_t)CALL(Keys_IsPressed, (GameKeys *)(self->screen.game + 0x410), KEY_RIGHT)) {
            count--;
            item += (item < count);
        }
        if (item < 0)
            item = 0;
        CALL(TutorialMenu_MoveCursorToItem, self, item);
    }
}

/* has the picture *index names loaded and notes that it was just used */
static inline void Layout_Load(Layout *layout, void *loader, int32_t *index) {
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
}

static inline Surface *Layout_Image(Layout *layout, int32_t index) {
    return ((OwnedPtr *)layout->list.images.first)[index].ptr;
}

/* Draws the entries of the menu (pictures 1 on) and over them the lit picture of the selected one. The layout's
 * names give the positions as x * 1000 + y */
GAME_FN(0x48e0b0, THISCALL, uint32_t, TutorialMenu_DrawItems, (TutorialMenu *self, Surface *target)) {
    /* on the original's stack */
    struct {
        int32_t index;
        int32_t name_offset;
        uint32_t target_vtbl;
        int32_t entry;
        int32_t unused;
        int32_t lit;
    } *frame = (void *)(uintptr_t)(guest_frame() + 0x10);

    if (self->item_count > 0) {
        frame->name_offset = 8;
        int32_t entry = 0;
        do {
            uint8_t *names = (uint8_t *)((AssetList *)&self->pictures)->entries;
            int32_t offset = frame->name_offset;
            entry++;
            int32_t position = FIELD(int32_t, names + offset, 4); /* names[entry].priority */
            void *loader = self->pictures.list.ref.obj;
            frame->entry = entry;
            frame->index = entry;
            Layout_Load(&self->pictures, loader, &frame->index);

            uint32_t vtbl = target->vtbl;
            frame->target_vtbl = vtbl;
            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), target, Layout_Image(&self->pictures, frame->index),
                      position / 1000, position % 1000, 0, 0, 0);
            frame->name_offset = offset + 8;
            entry = frame->entry;
        } while (entry < self->item_count);
    }

    int32_t selected = self->selected;
    if (selected >= 0) {
        int32_t item_count = self->item_count;
        if (selected <= item_count) {
            int32_t lit = selected + item_count + 1;
            AssetEntry *names = ((AssetList *)&self->pictures)->entries;
            frame->lit = lit;
            int32_t position = names[lit].priority;
            Layout_Load(&self->pictures, self->pictures.list.ref.obj, &frame->lit);
            return VCALL(target, SURFACE_DRAW, Layout_Image(&self->pictures, frame->lit), position / 1000,
                         position % 1000, 0, 0, 0);
        }
    }
    return selected;
}

/* does nothing */
GAME_FN(0x48e200, THISCALL, void, TutorialMenu_DoNothing, (uint8_t *self, uint32_t arg)) {}

/* SharedRef_Set written out for a layer of the stage that has no surface yet, then the surface is returned */
static inline Surface *Stage_Layer(Stage *stage, int32_t number) {
    SharedRef *layer = &stage->layers[number];
    if (!layer->obj) {
        uint32_t created = CALL(Surface_MakeNew);
        VCALL(layer, 4);
        if (created) {
            layer->obj = (void *)(uintptr_t)created;
            layer->prev = layer;
            layer->next = layer;
        }
        VCALL((Surface *)layer->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)layer->obj)->keep_pixels = 1;
    }
    return (Surface *)layer->obj;
}

/* Draws the tutorial menu and starts the chosen lesson, or leaves when the entry after the lessons is picked */
GAME_FN(0x48e210, THISCALL, void, TutorialMenu_Update, (TutorialMenu *self, Surface *screen)) {
    if (self->time < 0x100) {
        CALL_STD(AT_TutorialMenu_DoNothing, screen);
        return;
    }

    CALL(TutorialMenu_HitTest, self);
    CALL(TutorialMenu_HandleKeys, self);
    CALL(ScreenObject_UpdateAll, 1);
    self->bust_up.unknown_24 = VCALL(&self->balloon, SCREEN_OBJECT_IS_ACTIVE) & 0xff;

    uint32_t vtbl = screen->vtbl; /* read before the picture is loaded */
    uint32_t background = CALL(ImageList_Get, &self->pictures, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), screen, background, 0, 0, 0, 0, 0);
    CALL(TutorialMenu_DrawItems, self, screen);
    CALL(ScreenObject_DrawAll, screen, 1);

    uint32_t confirmed = CALL(Keys_IsPressed, ((Game *)self->screen.game)->keys, KEY_CONFIRM);
    if (!(uint8_t)confirmed)
        confirmed = VCALL(&((Game *)self->screen.game)->mouse, MOUSE_IS_PRESSED2);
    if (!(uint8_t)confirmed)
        return;

    int32_t selected = self->selected;
    int32_t item_count = self->item_count;
    if (selected < 0 || selected >= item_count) {
        if (selected != item_count)
            return;
        Surface *layer = Stage_Layer(&((Game *)self->screen.game)->stage, 1);
        VCALL(layer, SURFACE_DRAW, screen, 0, 0, 0, 0, 0);
        CALL(Transition_Start, &((Game *)self->screen.game)->stage, 0x4b, 0x10, 0, 0x100);
        VCALL(self->screen.scenes, 0, 2);
        return;
    }

    if ((uint8_t)VCALL(&self->balloon, SCREEN_OBJECT_IS_ACTIVE))
        return;

    String path = {0};
    /* the string's allocator byte is whatever was there, here the screen's address */
    path.alloc = (uint8_t)(uintptr_t)screen;
    CALL(String_Tidy, &path, 0);
    CALL(String_AssignN, &path, STR(0x5ec89c, "Mege/y/file/tutorial"),
         __builtin_strlen((char *)STR(0x5ec89c, "Mege/y/file/tutorial")));
    uint8_t digit = self->selected + '1';
    CALL(String_AppendFill, &path, 1, ((uint32_t)(uintptr_t)screen & 0xffffff00) | digit);
    CALL(String_AppendN, &path, STR(0x5ebaf8, ".ydr"), __builtin_strlen((char *)STR(0x5ebaf8, ".ydr")));
    CALL(Duel_SetUp, 6, String_Text(&path));

    Surface *layer = (Surface *)(uintptr_t)CALL(Stage_GetLayer, &((Game *)self->screen.game)->stage, 1);
    VCALL(layer, SURFACE_DRAW, screen, 0, 0, 0, 0, 0);
    CALL(Transition_Start, &((Game *)self->screen.game)->stage, 0x13, 0x10, 0, 0x100);
    VCALL(self->screen.scenes, 0, 3);
    CALL(String_Tidy, &path, 1);
}

GAME_EMPTY_INIT(0x48e490, TutorialMenu_StaticInit)
