/* Title screen menu, options, its dialogs */
#include "../types/asset_list.h"
#include "../types/game.h"
#include "../types/keys.h"
#include "../types/list_screen.h"
#include "../pictures.h"
#include "../types/pointer_glide.h"
#include "../types/scene_stack.h"
#include "../types/screen.h"

/* title screen state init: resets fields, loads title/option text resources, sets up sub-objects */
GAME_FN(0x488850, THISCALL, uint32_t, TitleScreen_Init, (TitleScreen *self)) {
    Game *game = (Game *)self->screen.game;
    CALL(KeyBindings_IgnoreUntilUpdate, game->keys);

    game = (Game *)self->screen.game;
    VCALL(&game->mouse, 0x18);

    self->state = 1;
    self->next_state = 0;
    self->time = -4;
    self->unknown_1c = 0;
    self->choice = -1;

    CALL(ImageList_LoadGameFile, &self->pictures, STR(0x5ec7d4, "title/title.txt"));
    CALL(ImageList_LoadGameFile, &self->options, STR(0x5ec7f0, "title/option.txt"));
    CALL(VolumeSlider_Init, &self->volume, &self->options);
    self->volume.value = Save_Volume >> 4;

    Game_FrameCount = 0;
    return CALL(Audio_FadeOutMusic, 0x10);
}

/* loads the picture *index names and reads its size */
static void Title_PictureSize(TitleScreen *self, int32_t *index, int32_t *width, int32_t *height) {
    Layout *layout = &self->pictures;
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
    VCALL(((OwnedPtr *)layout->list.images.first)[*index].ptr, SURFACE_GET_SIZE, width, height);
}

/* The sub menu item under the pointer: 0 to 4 and 5 to 9 are rows of a list, 10 and 11 two buttons. -1, -2 and -3
 * mean none. A change of item restarts the counter */
GAME_FN(0x4888f0, THISCALL, int32_t, TitleScreen_HitTestSubMenu, (TitleScreen *self)) {
    /* on the original's stack */
    struct {
        int32_t item;
        int32_t index;
        int32_t x, y;    /* of the pointer */
        int32_t size[3]; /* the size of the picture, and the name offset of the button */
    } *frame = (void *)(uintptr_t)(guest_frame() + 0xc);

    PointerGlide *glide = (PointerGlide *)Pointer_Object;
    if (glide->moving) {
        /* where it is being moved to */
        frame->x = glide->from_x + glide->dx;
        frame->y = glide->from_y + glide->dy;
    } else {
        VCALL(Mouse_Object, 4, &frame->x, &frame->y);
    }

    int32_t state = self->state;
    if (state == 2) {
        int32_t position = ((AssetList *)&self->pictures)->entries[8].priority;
        frame->index = 8;
        frame->item = -1;
        Title_PictureSize(self, &frame->index, &frame->size[0], &frame->size[1]);

        int32_t x = frame->x;
        int32_t y = frame->y;
        int32_t width = frame->size[0];
        int32_t height = frame->size[1];
        int32_t left = position / 1000;
        if (left <= x && x < left + width) {
            int32_t top = position % 1000;
            if (top <= y && y < top + height)
                frame->item = (y - top) * 5 / height;
        }
    } else if (state == 3) {
        int32_t position = ((AssetList *)&self->pictures)->entries[15].priority;
        frame->index = 15;
        frame->item = -2;
        Title_PictureSize(self, &frame->index, &frame->size[1], &frame->size[0]);

        int32_t x = frame->x;
        int32_t y = frame->y;
        int32_t width = frame->size[1];
        int32_t height = frame->size[0];
        int32_t left = position / 1000;
        if (left <= x && x < left + width) {
            int32_t top = position % 1000;
            if (top <= y && y < top + height)
                frame->item = (y - top) * 5 / height + 5;
        }
    } else if (state == 4) {
        frame->item = -3;
        frame->size[0] = 0x110;
        for (int32_t button = 10; button < 12; button++) {
            uint8_t *names = (uint8_t *)((AssetList *)&self->pictures)->entries;
            int32_t position = FIELD(int32_t, names + frame->size[0], 0xc) + FIELD(int32_t, names, 0x114);
            frame->index = button + 25;
            Title_PictureSize(self, &frame->index, &frame->size[1], &frame->size[2]);

            int32_t x = frame->x;
            int32_t y = frame->y;
            int32_t width = frame->size[1];
            int32_t height = frame->size[2];
            int32_t left = position / 1000;
            if (left <= x && x < left + width) {
                int32_t top = position % 1000;
                if (top <= y && y < top + height)
                    frame->item = button;
            }

            frame->size[0] += 8;
        }
    }

    int32_t item = frame->item;
    if (self->choice != item) {
        self->choice = item;
        self->unknown_1c = 0;
    }
    return item;
}

/* hit-test of the mouse position against 8 option rectangles; returns 0 if state is -1, 1 if it is 1, hit index+2, or -1 */
GAME_FN(0x488bc0, THISCALL, int32_t, TitleScreen_HitTestOptions, (TitleScreen *self)) {
    int32_t x, y;
    uint8_t *mouse = GAME_VAR(uint8_t *, ADDR(Pointer_Object));

    if (FIELD(uint8_t, mouse, 0x40) != 0) {
        x = FIELD(int32_t, mouse, 0x4c) + FIELD(int32_t, mouse, 0x44);
        y = FIELD(int32_t, mouse, 0x50) + FIELD(int32_t, mouse, 0x48);
    } else {
        uint8_t *object = (uint8_t *)self->screen.game + 0x248;
        uint32_t *vtbl = *(uint32_t **)object;
        CALL_THIS(vtbl[1], object, &x, &y);
    }

    if (self->volume.pointed_part == -1) return 0;
    if (self->volume.pointed_part == 1) return 1;

    for (int32_t i = 0; i < 8; i++) {
        int32_t index = i + 1;
        int32_t packed = FIELD(int32_t, self->options.list.names, index * 8 + 4);
        int32_t left = packed / 1000;
        int32_t top = packed % 1000;
        int32_t width, height;

        uint8_t *object = self->options.list.ref.obj;
        uint32_t *vtbl = *(uint32_t **)object;
        CALL_THIS(vtbl[0], object, &index);

        uint32_t *layout_vtbl = (uint32_t *)self->options.list.vtbl;
        CALL_THIS(layout_vtbl[2], &self->options, index, 0xffffffff);

        FIELD(int32_t, FIELD(uint8_t *, self, 0xd8), index * 4) = 0;

        OwnedPtr *images = (OwnedPtr *)self->options.list.images.first;
        VCALL(images[index].ptr, SURFACE_GET_SIZE, &width, &height);

        if (i == 5 && CALL(Trunk_HasOlderCards) == 0) continue;
        if (x >= left && x < left + width && y >= top && y < top + height) return i + 2;
    }
    return -1;
}

/* Has the mouse pointer glide to an item of a menu, if the keys are in use. state is the menu's TitleScreen.state */
GAME_FN(0x488d10, THISCALL, uint32_t, TitleScreen_MoveCursorToItem, (TitleScreen *self, int32_t state, int32_t item)) {
    /* on the original's stack, the calls below write picture sizes over the arguments kept here */
    struct {
        int32_t self;
        int32_t unused;
        int32_t state;
        int32_t item;
    } *frame = (void *)(uintptr_t)(guest_frame() + 8);
    uint32_t pointer = Pointer_Object;

    frame->self = (int32_t)(uintptr_t)self;
    frame->state = state;
    frame->item = item;
    int32_t page = frame->state;

    if (page == 2 || page == 3) {
        AssetEntry *names = ((AssetList *)&self->pictures)->entries;
        int32_t list = page == 2 ? 8 : 15; /* the picture of the five rows */
        int32_t position = names[list].priority;
        Surface *picture = (Surface *)CALL(ImageList_Get, &self->pictures, list);
        VCALL(picture, SURFACE_GET_SIZE, &frame->self, &frame->state);
        int32_t row_height = frame->state / 5;
        frame->state = row_height;
        uint32_t below = ((uint32_t)frame->item + 1) * (uint32_t)row_height;
        int32_t y = position % 1000;
        return CALL(PointerGlide_StartIfKeysUsed, pointer, y, 400, below + y - 1);
    }

    if (page == 8) {
        AssetEntry *names = ((AssetList *)&self->options)->entries;
        int32_t choice = frame->item;
        if (choice >= 2) {
            int32_t index = choice - 1;
            int32_t position = names[index].priority;
            Surface *picture = (Surface *)CALL(ImageList_Get, &self->options, index);
            VCALL(picture, SURFACE_GET_SIZE, &frame->item, &frame->state);
            int32_t width = frame->item;
            int32_t height = frame->state;
            return CALL(PointerGlide_StartIfKeysUsed, pointer, height >> 31, position / 1000 + width / 2,
                        position % 1000 + height / 2);
        }
        int32_t base = TitleScreen_MenuBaseIndex;
        int32_t size = names[base + 2].priority;
        int32_t position = names[choice + base].priority;
        return CALL(PointerGlide_StartIfKeysUsed, pointer, position % 1000, position / 1000 + size / 1000 / 2,
                    size % 1000 / 2 + position % 1000);
    }

    if (page == 4) {
        int32_t button = frame->item;
        if (button < 0)
            return button;

        AssetEntry *names = ((AssetList *)&self->pictures)->entries;
        int32_t index = button + 0x23;
        frame->item = index;
        int32_t position = names[index].priority + names[34].priority;

        void *loader = self->pictures.list.ref.obj;
        VCALL(loader, 0, &frame->item);
        VCALL(&self->pictures, ASSETLIST_USE, frame->item, -1);
        ((int32_t *)((AssetList *)&self->pictures)->age.data)[frame->item] = 0;
        Surface *picture = ((OwnedPtr *)self->pictures.list.images.first)[frame->item].ptr;
        VCALL(picture, SURFACE_GET_SIZE, &frame->state, &frame->self);

        int32_t width = frame->state;
        int32_t height = frame->self;
        return CALL(PointerGlide_StartIfKeysUsed, pointer, height >> 31, position / 1000 + width / 2,
                    position % 1000 + height / 2);
    }

    return page;
}

/* moves the title menu's cursor with the arrow keys, and acts on the confirm key */
static int key_pressed(TitleScreen *self, uint32_t key)
{
    return (uint8_t)CALL(Keys_IsPressed, self->screen.game + 0x410, key);
}

GAME_FN(0x488f50, THISCALL, void, TitleScreen_HandleArrowKeys, (TitleScreen *self)) {
    int32_t choice;
    uint32_t state;

    if (!key_pressed(self, KEY_UP) && !key_pressed(self, KEY_DOWN) &&
        !key_pressed(self, KEY_RIGHT) && !key_pressed(self, KEY_LEFT)) {
        if (self->choice >= 0) return;
        if (!key_pressed(self, KEY_CONFIRM)) return;
    }
    state = self->state;
    if (state == 2 || state == 3) {
        choice = self->choice;
        if (state != 2) choice -= 5;
        if (key_pressed(self, KEY_UP)) {
            choice--;
        } else if (key_pressed(self, KEY_DOWN)) {
            choice += (choice < 4);
        }
        if (choice < 0) choice = 0;
        CALL(TitleScreen_MoveCursorToItem, self, self->state, choice);
        return;
    }

    if (state == 8) {
        choice = self->choice;
        if (key_pressed(self, KEY_UP) || key_pressed(self, KEY_LEFT)) {
            choice -= (choice > 0);
            if (choice == 7) {
                if ((int32_t)CALL(Trunk_HasOlderCards) == 0) {
                    CALL(TitleScreen_MoveCursorToItem, self, self->state, 6);
                    return;
                }
                CALL(TitleScreen_MoveCursorToItem, self, self->state, choice);
                return;
            }
        } else if (key_pressed(self, KEY_DOWN) || key_pressed(self, KEY_RIGHT)) {
            choice += (choice < 9);
            if (choice == 7) {
                if ((int32_t)CALL(Trunk_HasOlderCards) == 0) choice++;
            }
        }
        if (choice < 0) {
            CALL(TitleScreen_MoveCursorToItem, self, self->state, 9);
            return;
        }
        CALL(TitleScreen_MoveCursorToItem, self, self->state, choice);
        return;
    }

    if (state == 4) {
        choice = self->choice;
        if (key_pressed(self, KEY_LEFT)) {
            CALL(TitleScreen_MoveCursorToItem, self, self->state, 0);
            return;
        }
        if (key_pressed(self, KEY_RIGHT)) {
            CALL(TitleScreen_MoveCursorToItem, self, self->state, 1);
            return;
        }
        if (choice < 0) choice = 10;
        CALL(TitleScreen_MoveCursorToItem, self, self->state, choice);
        return;
    }
}

/* asks the layout's loader for the picture *index names and notes that it was just used */
static void Title_LoadPicture(Layout *layout, int32_t *index) {
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
}

static Surface *Title_Image(Layout *layout, int32_t index) {
    return ((OwnedPtr *)layout->list.images.first)[index].ptr;
}

/* Draws the menu while it comes in, phase 0 to 0x100: two heading strips slide past each other, then the third
 * picture fades in */
GAME_FN(0x489170, THISCALL, void, TitleScreen_DrawMenuSlide, (TitleScreen *self, Surface *target, int32_t phase)) {
    Layout *pictures = &self->pictures;
    uint32_t vtbl = target->vtbl; /* read before the picture is loaded */

    uint32_t back = CALL(ImageList_Get, pictures, 5);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), target, back, 0, 0, 0, 0, 0);

    if (phase >= 0x80) {
        int32_t position = ((AssetList *)pictures)->entries[6].priority;
        int32_t alpha = phase * 4 - 0x200;
        if (alpha > 0x100)
            alpha = 0x100;

        int32_t index = 6;
        Title_LoadPicture(pictures, &index);
        VCALL(target, SURFACE_DRAW_FADED, Title_Image(pictures, index), position / 1000, position % 1000, alpha,
              0, 0, 0);

        if (self->state == 1 && self->time == 0xc0)
            self->time = 0x100;
        return;
    }

    int32_t in_weight = phase * 2;
    int32_t out_weight = (0x80 - phase) * 2;
    /* each strip is three pictures: a canvas, the text and its alpha */
    for (int32_t row = 22, name = 0xa8; name < 0xd8; row += 3, name += 0x18, in_weight += 0x10, out_weight -= 0x10) {
        int32_t index = row - 1;
        Title_LoadPicture(pictures, &index);
        Surface *canvas = Title_Image(pictures, index);
        int32_t x, y, width, height;
        canvas->keep_pixels = 1;
        VCALL(canvas, SURFACE_GET_SIZE, &x, &y);

        AssetEntry *names = ((AssetList *)pictures)->entries;
        x = 0x136;
        int32_t position = FIELD(int32_t, names, name + 0xc); /* names[row].priority */
        index = row;
        Title_LoadPicture(pictures, &index);
        VCALL(Title_Image(pictures, index), SURFACE_GET_SIZE, &width, &height);

        int32_t left = position / 1000;
        int32_t shift = ((left - x) * in_weight + (left + 0x230) * out_weight) / 256;
        CALL(Surface_FillRect, canvas, 0);

        index = row;
        Title_LoadPicture(pictures, &index);
        CALL(Surface_BlitConvert, canvas, Title_Image(pictures, index), left - shift, 0, 0, 0, 0);

        index = row + 1;
        Title_LoadPicture(pictures, &index);
        VCALL(canvas, 0x94, Title_Image(pictures, index), 0, 0xff, 0, 0xff, 0);

        VCALL(target, SURFACE_ADD_KEYED, canvas, shift, position % 1000, 0, 0, 0);
    }
}

/* ImageList_Get written out: has the picture loaded and notes that it was just used */
static Surface *Title_Picture(TitleScreen *self, int32_t *index) {
    Layout *layout = &self->pictures;
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
    return ((OwnedPtr *)layout->list.images.first)[*index].ptr;
}

/* the position that comes with a name in the layout file, as x * 1000 + y */
static inline int32_t Layout_Position(Layout *layout, int32_t index) {
    return ((AssetList *)layout)->entries[index].priority;
}

/* Draws the sub menu that item belongs to: 0 to 4 the first, 5 to 9 the second (with the stage level under it),
 * 10 and 11 the third. An alpha other than 0x100 fades it as a whole */
GAME_FN(0x489490, THISCALL, uint32_t, TitleScreen_DrawSubMenu,
        (TitleScreen *self, Surface *target, int32_t item, uint32_t alpha)) {
    int32_t index;
    int32_t title = 0; /* the picture with the sub menu's heading, 0 for the third one */
    if (item >= -1 && item % 100 < 5) {
        title = 7;
    } else if (item >= -2 && item % 100 < 10) {
        title = 0xe;
        item -= 5;
    }

    if (title == 0) {
        int32_t position = Layout_Position(&self->pictures, 0x22);
        int32_t choice = item - 10;
        if (self->state == 9)
            alpha = (self->time & 8) ? 0xff : 0x100;

        if (alpha == 0x100) {
            alpha = 0x22;
            Surface *picture = Title_Picture(self, (int32_t *)&alpha);
            VCALL(target, SURFACE_DRAW, picture, position / 1000, position % 1000, 0, 0, 0);

            if (choice >= 0 && choice < 2) {
                alpha = choice + 0x23;
                int32_t offset = Layout_Position(&self->pictures, alpha) + Layout_Position(&self->pictures, 0x22);
                picture = Title_Picture(self, (int32_t *)&alpha);
                VCALL(target, SURFACE_DRAW, picture, offset / 1000, offset % 1000, 0, 0, 0);
            }
        } else {
            index = 0x22;
            Surface *picture = Title_Picture(self, &index);
            VCALL(target, 0x18, picture, position / 1000, position % 1000, alpha, 0, 0, 0);
        }
    } else {
        AssetEntry *names = ((AssetList *)&self->pictures)->entries; /* not read again after the calls below */
        int32_t position = names[title].priority;
        if (alpha != 0x100) {
            index = title;
            Surface *picture = Title_Picture(self, &index);
            VCALL(target, 0x18, picture, position / 1000, position % 1000, alpha, 0, 0, 0);
        } else {
            index = title;
            Surface *picture = Title_Picture(self, &index);
            VCALL(target, SURFACE_DRAW, picture, position / 1000, position % 1000, 0, 0, 0);

            if (item >= 0 && item < 5) {
                uint32_t lit = TitleScreen_SubMenuIds[(uint32_t)self->unknown_1c / 3 % 10] + title + 1;
                if (self->state == 9)
                    lit = ((~(uint32_t)self->time >> 4) & 1) + title + 5;

                /* a fifth of the highlight picture, the row of this item */
                int32_t lit_position = names[title + 1].priority;
                index = lit;
                Surface *lit_picture = Title_Picture(self, &index);
                struct { int32_t left, top, right, bottom; } part;
                part.left = lit_picture->clip_left;
                part.right = lit_picture->clip_right;
                int32_t height = lit_picture->clip_bottom;
                part.top = height * item / 5;
                part.bottom = part.top + height / 5;

                index = lit;
                lit_picture = Title_Picture(self, &index);
                VCALL(target, SURFACE_DRAW, lit_picture, lit_position / 1000, lit_position % 1000 + part.top, &part, 0, 0);
            }

            if (title == 0xe && self->state != 5 && self->state != 6) {
                /* one mark per level, the last one animated while the level differs from the previous one */
                int32_t level = Level_Current + Level_Stage * 2;
                int32_t previous = Level_Previous + Level_Stage * 2;
                int32_t marks = (level >= 9 ? 9 : level) - (level > previous);

                int32_t first = Layout_Position(&self->pictures, 0x1b);
                int32_t spacing = Layout_Position(&self->pictures, 0x1c);
                int32_t x = first / 1000;
                for (int32_t i = 0; i < marks; i++, x += spacing) {
                    index = 0x1b;
                    picture = Title_Picture(self, &index);
                    VCALL(target, 0x4c, picture, x, first % 1000, 0, 0, 0);
                }

                int32_t time = self->time;
                int32_t fade = time * 4;
                if (fade > 0x100 || self->state != 3)
                    fade = 0x100;

                level = Level_Current + Level_Stage * 2;
                previous = Level_Previous + Level_Stage * 2;
                if (level < previous) {
                    int32_t wave = EASE(fade / 2);
                    alpha = ((~(uint32_t)time >> 4) & 1) + 0x1c;
                    picture = Title_Picture(self, (int32_t *)&alpha);
                    int32_t rest = 0x100 - fade;
                    VCALL(target, SURFACE_DRAW_FADED, picture, first / 1000 + spacing * marks,
                          ((0x10000 - wave) >> 12) + first % 1000, rest, 0, 0, 0);

                    int32_t word = Layout_Position(&self->pictures, 0x20);
                    alpha = 0x20;
                    picture = Title_Picture(self, (int32_t *)&alpha);
                    VCALL(target, SURFACE_DRAW_FADED, picture, word / 1000 + rest / 2, word % 1000, fade, 0, 0, 0);
                } else if (level > previous) {
                    int32_t mark = 0x1b;
                    if (time < 0x100)
                        mark = ((~(uint32_t)time >> 4) & 1) + 0x1e;
                    int32_t wave = EASE(fade - 0x80);
                    alpha = mark;
                    picture = Title_Picture(self, (int32_t *)&alpha);
                    VCALL(target, SURFACE_DRAW_FADED, picture, first / 1000 + spacing * marks, first % 1000 - (wave >> 13), fade,
                          0, 0, 0);

                    int32_t word = Layout_Position(&self->pictures, 0x21);
                    alpha = 0x21;
                    picture = Title_Picture(self, (int32_t *)&alpha);
                    VCALL(target, SURFACE_DRAW_FADED, picture, word / 1000 + (0x100 - fade) / 2, word % 1000, fade, 0, 0, 0);
                }
            }
        }
    }
    return ++self->unknown_1c;
}

/* the two halves of ImageList_Get written out: has the picture loaded and notes that it was just used */
static inline void Layout_Load(Layout *layout, int32_t *index) {
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
}

static inline Surface *Layout_Image(Layout *layout, int32_t index) {
    return ((OwnedPtr *)layout->list.images.first)[index].ptr;
}

/* a picture of the options menu at its position, drawn by the target's method at slot */
static inline void DrawOption(TitleScreen *self, Surface *target, int32_t *index, int32_t position, uint32_t slot) {
    Layout_Load(&self->options, index);
    VCALL(target, slot, Layout_Image(&self->options, *index), position / 1000, position % 1000, 0, 0, 0);
}

static inline void DrawOptionPart(TitleScreen *self, Surface *target, int32_t position, uint32_t index) {
    uint32_t vtbl = target->vtbl; /* read before the picture is loaded */
    uint32_t picture = CALL(ImageList_Get, &self->options, index);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), target, picture, position / 1000, position % 1000, 0, 0, 0);
}

/* Draws the options menu, faded as a whole unless alpha is 0x100. highlighted 2 and up lights one of the choices */
GAME_FN(0x489d50, THISCALL, void, TitleScreen_DrawOptions,
        (TitleScreen *self, Surface *target, int32_t highlighted, uint32_t alpha)) {
    int32_t mouse[2]; /* asked for and not used */
    VCALL(Mouse_Object, 4, &mouse[1], &mouse[0]);
    int32_t index;

    if (alpha != 0x100) {
        int32_t position = Layout_Position(&self->options, 0);
        index = 0;
        Layout_Load(&self->options, &index);
        VCALL(target, 0x18, Layout_Image(&self->options, index), position / 1000, position % 1000, alpha, 0, 0, 0);
        return;
    }

    DrawOptionPart(self, target, Layout_Position(&self->options, 0), 0);

    int32_t mode = Config_DisplayMode;
    if (mode == 0) {
        DrawOptionPart(self, target, Layout_Position(&self->options, 1), 1);
    } else if (mode == 0x10 || mode == 0x18 || mode == 0x20) {
        DrawOptionPart(self, target, Layout_Position(&self->options, 2), 2);
        int32_t choice = mode / 8;
        int32_t position = Layout_Position(&self->options, choice + 1);
        index = choice + 1;
        DrawOption(self, target, &index, position, SURFACE_DRAW);
    }

    index = (Level_Stage == 0) + 6;
    DrawOption(self, target, &index, Layout_Position(&self->options, index), 0x4c);

    if (Save_UseForbiddenList) {
        index = 8;
        DrawOption(self, target, &index, Layout_Position(&self->options, 8), 0x4c);
    }

    if (highlighted >= 2) {
        int32_t choice = highlighted - 2;
        int32_t position = Layout_Position(&self->options, choice + 1);
        index = choice + 1;
        Layout_Load(&self->options, &index);
        VCALL(target, SURFACE_DRAW_FADED, Layout_Image(&self->options, index), position / 1000, position % 1000, 0x80,
              0, 0, 0);
    }
}

/* slots of the volume scroll bar */
enum { SLIDER_GET_VALUE = 0x2c, SLIDER_UPDATE = 0x34 };

/* a std::string passed by value through the game's own functions, as four words */
typedef union { String s; uint32_t words[4]; } StrArg;

#define PASS_STRING(s) (s).words[0], (s).words[1], (s).words[2], (s).words[3]

static uint32_t text_length(const char *text)
{
    uint32_t n = 0;
    while (text[n]) n++;
    return n;
}

static void tidy(String *s, uint32_t release) {
    CALL(String_Tidy, s, release);
}

static void set_text(String *s, uint8_t alloc, const char *text)
{
    s->alloc = alloc;
    tidy(s, 0);
    CALL(String_AssignN, s, text, text_length(text));
}

static Game *game_of(TitleScreen *self) { return (Game *)self->screen.game; }

static void goto_screen(TitleScreen *self, uint32_t screen)
{
    uint32_t scenes = self->screen.scenes;
    VCALL(scenes, SCENESTACK_GO_TO, screen);
}

static void enter_state(TitleScreen *self, uint32_t state, uint32_t after)
{
    self->state = state;
    self->next_state = after;
    self->time = 0;
}

static void play_sound(uint32_t id)
{
    CALL(Sound_Play, id, 0);
}

static int update_key_pressed(TitleScreen *self, uint32_t action)
{
    return (uint8_t)CALL(Keys_IsPressed, (GameKeys *)game_of(self)->keys, action);
}

static int mouse_pressed(TitleScreen *self, uint32_t slot)
{
    Game *game = game_of(self);
    GameMouse *mouse = &game->mouse;
    return (uint8_t)VCALL(mouse, slot);
}

static void keep_screen(TitleScreen *self, uint32_t dst)
{
    Game *game = game_of(self);
    uint32_t copy = CALL(Stage_GetLayer, &game->stage, 1);
    DRAW_PART(copy, dst, 0, 0, 0, 0);
}

static void start_fade(TitleScreen *self, uint32_t speed)
{
    Game *game = game_of(self);
    CALL(Transition_Start, &game->stage, speed, 0x10, 0, 0x100);
}

static uint32_t idle_frames(void)
{
    uint32_t keys = Keys_Object->idle_frames;
    uint32_t mouse = Mouse_Object->still_frames;
    return keys < mouse ? keys : mouse;
}

static int set_up_duel(uint32_t which)
{
    String name;
    String *made = (String *)CALL(Deck_GetCpuFileName, &name);
    int found = CALL(Duel_SetUp, which, String_Text(made));
    tidy(&name, 1);
    return found;
}

/* lets go of what a SharedRef holds and takes the new object, alone on its ring */
static void set_owned(SharedRef *link, void *obj)
{
    VCALL(link, 4);
    if (obj) {
        link->obj = obj;
        link->prev = link;
        link->next = link;
    }
}

static void drop_owned(SharedRef *link)
{
    VCALL(link, 4);
}

/* the file window's constructor, written out at both places that open one; without widths that vector is
 * set up empty in place */
static ListScreen *make_window(ListScreen *window, Vector *widths, uint8_t widths_alloc, Vector *folder, Vector *more)
{
    uint32_t mouse = (uint32_t)Mouse_Object;
    CALL(Panel_Construct, &window->panel);
    CALL(ScrollBar_ConstructBase, window->scroll);
    CALL(Layout_Construct, window->scroll + 0x64);
    FIELD(uint32_t, window->scroll, 0) = ADDR(InputRef_Vtable) + 8;
    CALL(Surface_Construct, &window->sheet);
    window->state = 0;
    window->chosen_row = -1;
    if (widths) {
        CALL(Vector_ConstructWithAlloc, &window->widths, widths);
    } else {
        window->widths.first = 0;
        window->widths.alloc = widths_alloc;
        window->widths.last = 0;
        window->widths.end = 0;
    }
    CALL(Vector_ConstructWithAlloc, &window->folder, folder);
    CALL(Vector_ConstructWithAlloc, &window->unknown_298, more);
    CALL(TextInput_Construct, &window->name);
    CALL(Vector_Construct, &window->names);
    CALL(SharedRef_ConstructTextStyle, &window->style, 0, 0);
    CALL(SharedRef_ConstructTextStyle, &window->unknown_de4, 0, 0);
    CALL(Button_Construct, &window->ok);
    CALL(Button_Construct, &window->cancel);
    CALL(TextStyle_ConstructHolder, &window->list_text);
    CALL(TextStyle_ConstructHolder, &window->unknown_f98);
    CALL(SharedRef_ConstructQuestionWindow, &window->question, 0, 0);
    CALL(SharedRef_ConstructNoticeWindow, &window->notice, 0, 0);
    CALL(SharedRef_ConstructPanel, &window->warning, 0, 0);
    window->focus = 0;
    window->panel.base.vtbl = ADDR(ListScreen_Vtable);
    window->panel.mouse = mouse;
    window->held_frames = 0;
    window->unknown_fe4 = 1;
    return window;
}

/* a message box showing the game's text number id */
static uint32_t make_message(uint32_t id, uint8_t alloc)
{
    uint8_t *mem = (uint8_t *)CALL(Mem_Alloc, 0x348);
    if (!mem) return 0;
    StrArg text;
    uint32_t words = CALL(Dialog_Text, id);
    CALL(String_Construct, &text.s, words, &alloc);
    uint32_t mouse = CALL(Mouse_Get);
    return CALL(WarningWindow_Construct, mem, mouse, PASS_STRING(text), 0x190, 0x12c);
}

static void update_and_draw_dialogs(uint32_t dst)
{
    CALL(ScreenObject_UpdateAll, 1);
    CALL(ScreenObject_DrawAll, dst, 1);
}

/* runs the title screen for one frame: intro, the menu and its slide-ins, the options, and the dialogs it opens */
GAME_FN(0x48a150, THISCALL, void, TitleScreen_Update, (TitleScreen *self, uint32_t dst))
{
    int timer = self->time += 4;
    switch (self->state) {
    case 0:
        if (timer == 8) play_sound(0x20000001);
        if (self->time < 0x80) {
            int step = self->time / 4;
            Game *game = game_of(self);
            uint32_t odd = step % 2 == 1;
            uint32_t pic = CALL(ImageList_Get, &self->pictures, 3);
            CALL(Transition_DrawProgress, dst, &game->stage, pic, step / 2 * 16, odd);
        } else {
            uint32_t pic = CALL(ImageList_Get, &self->pictures, 3);
            DRAW_PART(dst, pic, 0, 0, 0, 0);
            if (update_key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2)) {
                keep_screen(self, dst);
                start_fade(self, 0x20);
                BustUpScreen_Kind = 0;
                BustUpScreen_NextScene = SCREEN_JANKEN;
                set_up_duel(0);
                goto_screen(self, SCREEN_BUST_UP);
            } else if (update_key_pressed(self, 0)) {
                uint8_t *part = (uint8_t *)game_of(self)->unknown_04 + 4;
                VCALL(part, 0x18);
            } else if (idle_frames() > 0x1c2 && self->time >= 0x788) {
                if (!set_up_duel(7)) {
                    keep_screen(self, dst);
                    start_fade(self, 0x20);
                    goto_screen(self, SCREEN_DUEL);
                }
            }
        }
        break;

    case 1:
        if (timer == 8) play_sound(0x20000001);
        if (self->time < 0x100) {
            CALL(TitleScreen_DrawMenuSlide, self, dst, self->time);
        } else {
            CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
            int at = FIELD(int32_t, self->pictures.list.names, 7 * 8 + 4);
            int slide = self->time * 4 - 0x400;
            uint32_t pic = CALL(ImageList_Get, &self->pictures, 7);
            VCALL(dst, 0x18, pic, at / 1000, at % 1000, slide, 0, 0, 0);
            if (self->time == 0x13c) {
                VCALL(&self->pictures, 0xc, 5);
                Game_FrameCount = 0;
                enter_state(self, 2, 0);
                CALL(TitleScreen_MoveCursorToItem, self, 2, 0);
            }
        }
        break;

    case 2:
        CALL(TitleScreen_HitTestSubMenu, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, self->choice, 0x100);
        if (idle_frames() > 0x1c2 && self->time >= 0x708) {
            self->time -= 0x4b0;
            if (!set_up_duel(7)) {
                keep_screen(self, dst);
                start_fade(self, 0x20);
                goto_screen(self, SCREEN_DUEL);
            }
        }
        if (self->choice >= 0 && (update_key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2))) {
            play_sound(0x10000001);
            enter_state(self, 9, 0);
        } else if (update_key_pressed(self, 0)) {
            self->choice = 4;
            play_sound(0x10000001);
            enter_state(self, 9, 0);
        }
        break;

    case 3:
        CALL(TitleScreen_HitTestSubMenu, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, self->choice, 0x100);
        if (update_key_pressed(self, KEY_CANCEL) || mouse_pressed(self, MOUSE_IS_PRESSED1)) {
            play_sound(0x10000002);
            enter_state(self, 5, 2);
        }
        if (self->choice != 7 && self->choice >= 0
            && (update_key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2))) {
            play_sound(0x10000001);
            enter_state(self, 9, 0);
            uint32_t high = Level_Stage;
            if (Level_Current + high * 2 != Level_Previous + high * 2) {
                uint32_t file[5];
                StrArg name;
                CALL(Mutex_Construct, file);
                set_text(&name.s, ORIG_STACK(uint8_t, 0x13), (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!"));
                CALL(Mutex_CreateAndWait, file, PASS_STRING(name));
                CALL(Save_Reload);
                Level_Previous = Level_Current;
                CALL_CDECL(0x5be090);
                CALL_THIS(0x54d660, file);
                CALL(Mutex_Destruct, file);
            }
        }
        break;

    case 4:
        CALL(TitleScreen_HitTestSubMenu, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, self->choice, 0x100);
        if (update_key_pressed(self, KEY_CANCEL) || mouse_pressed(self, MOUSE_IS_PRESSED1)) {
            play_sound(0x10000002);
            enter_state(self, 6, 3);
        }
        if (self->choice >= 0 && (update_key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2))) {
            play_sound(0x10000001);
            enter_state(self, 9, 0);
        }
        break;

    case 5:
    case 6: {
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        uint32_t after = self->next_state;
        int in = (after == 3 ? self->time : 0x20 - self->time) * 8;
        int which = self->state == 6 || after == 4 ? -3 : -1;
        CALL(TitleScreen_DrawSubMenu, self, dst, which, 0x100 - in);
        CALL(TitleScreen_DrawSubMenu, self, dst, -2, in);
        if (self->time == 0x20) {
            uint32_t to = self->next_state;
            enter_state(self, to, 0);
            CALL(TitleScreen_MoveCursorToItem, self, to, 0);
        }
        break;
    }

    case 7: {
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        int in = (self->next_state == 8 ? self->time : 0x20 - self->time) * 8;
        CALL(TitleScreen_DrawSubMenu, self, dst, -1, 0x100 - in);
        CALL(TitleScreen_DrawOptions, self, dst, -1, in);
        if (self->time == 0x20) {
            uint32_t to = self->next_state;
            enter_state(self, to, 0);
            CALL(TitleScreen_MoveCursorToItem, self, to, to == 8 ? 9 : 3);
        }
        break;
    }

    case 8: {
        VolumeSlider *slider = &self->volume;
        uint8_t moved = 0;
        if (timer == 4) {
            CALL(Save_Reload);
            slider->value = Save_Volume >> 4;
        }
        uint32_t before = VCALL(slider, SLIDER_GET_VALUE);
        VCALL(slider, SLIDER_UPDATE);
        self->choice = CALL(TitleScreen_HitTestOptions, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawOptions, self, dst, self->choice, 0x100);
        VCALL(slider, CONTROL_DRAW, dst);
        if (update_key_pressed(self, KEY_CANCEL) || mouse_pressed(self, MOUSE_IS_PRESSED1)) {
            play_sound(0x10000002);
            moved = 1;
        }
        if (update_key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2)) {
            if (self->choice >= 0) play_sound(0x10000001);
            int choice = self->choice;
            switch (choice) {
            case 0:
                if (slider->shown) slider->value -= slider->value > slider->minimum;
                break;
            case 1:
                if (slider->shown) slider->value += slider->value < slider->maximum;
                break;
            case 2: CALL(Game_ApplyDisplayMode, game_of(self), 0); break;
            case 3:
            case 4: CALL(Game_ApplyDisplayMode, game_of(self), 0x10); break;
            case 5: CALL(Game_ApplyDisplayMode, game_of(self), 0x18); break;
            case 6: CALL(Game_ApplyDisplayMode, game_of(self), 0x20); break;
            case 7:
            case 8: Level_Stage = choice == 7; break;
            case 9: Save_UseForbiddenList = !Save_UseForbiddenList; break;
            }
        }
        if (VCALL(slider, SLIDER_GET_VALUE) != before) {
            if (!Save_Volume) {
                Save_Volume = 1;
                CALL_THIS(AT_Audio_InitFiles, game_of(self));
                CALL(Audio_SetVolumeStep, 0);
                CALL(Duel_CanViewAll, 0x80000100);
                play_sound(0x20000001);
            }
            uint32_t volume = VCALL(slider, SLIDER_GET_VALUE);
            CALL(Audio_SetVolumeStep, volume);
        }
        if (moved) {
            uint32_t file[5];
            StrArg name;
            Save_Volume = VCALL(slider, SLIDER_GET_VALUE) << 4;
            Save_DisplayMode = *(uint16_t *)&Config_DisplayMode;
            CALL(Mutex_Construct, file);
            set_text(&name.s, moved, (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!"));
            CALL(Mutex_CreateAndWait, file, PASS_STRING(name));
            CALL_CDECL(0x5be090);
            CALL_THIS(0x54d660, file);
            if (!Save_Volume) CALL(Audio_Shutdown);
            set_text(&name.s, moved, (const char *)STR(0x5eb6dc, "deck.ydc"));
            uint32_t config = CALL(DeckFile_GetCurrent);
            if (CALL(DeckStore_LoadMyDeck, config, PASS_STRING(name))) {
                keep_screen(self, dst);
                start_fade(self, 0x1e);
                DeckEdit_NextScene = SCREEN_TITLE;
                goto_screen(self, SCREEN_DECK_EDIT);
            } else {
                enter_state(self, 7, 2);
            }
            CALL(Mutex_Destruct, file);
        }
        break;
    }

    case 9: {
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, self->choice, 0x100);
        if (self->time < 0x40) break;
        uint32_t choice = self->choice;
        switch (choice) {
        case 0:
            enter_state(self, 5, 3);
            break;
        case 1:
            keep_screen(self, dst);
            start_fade(self, 0x1e);
            DeckEdit_NextScene = SCREEN_TITLE;
            goto_screen(self, SCREEN_DECK_EDIT);
            break;
        case 2:
            keep_screen(self, dst);
            start_fade(self, 0x20);
            goto_screen(self, SCREEN_TRUNK);
            break;
        case 3:
            enter_state(self, 7, 8);
            break;
        case 4: {
            uint8_t *part = (uint8_t *)game_of(self)->unknown_04 + 4;
            VCALL(part, 0x18);
            break;
        }
        case 5:
        case 6: {
            uint32_t mode = choice != 5 || CALL(Duel_CanViewAll);
            keep_screen(self, dst);
            start_fade(self, 0x20);
            if (set_up_duel(mode)) {
                DeckEdit_NextScene = SCREEN_TITLE;
                goto_screen(self, SCREEN_DECK_EDIT);
            } else {
                BustUpScreen_Kind = 0;
                BustUpScreen_NextScene = SCREEN_JANKEN;
                goto_screen(self, SCREEN_BUST_UP);
            }
            break;
        }
        case 8: {
            uint8_t widths = ORIG_STACK(uint8_t, 0x13);
            uint8_t folder = ORIG_STACK(uint8_t, 0x1b);
            uint8_t more = ORIG_STACK(uint8_t, 0x1a);
            uint8_t title_alloc = ORIG_STACK(uint8_t, 0x2c);
            uint8_t *window = (uint8_t *)CALL(Mem_Alloc, 0xfec);
            if (window) window = (uint8_t *)make_window((ListScreen *)window, (Vector *)&widths, 0, (Vector *)&folder, (Vector *)&more);
            set_owned((SharedRef *)((uint8_t *)self + 0x1a4), window);
            FIELD(uint32_t, FIELD(uint8_t *, self, 0x1a8), 0xc) = 0xbba;
            String pattern;
            StrArg title;
            StrArg body;
            pattern.alloc = more;
            tidy(&pattern, 0);
            const char *wildcard = (const char *)STR(0x5ebb04, "*.ydr");
            uint32_t length = text_length(wildcard);
            if ((uint8_t)CALL(String_Reserve, &pattern, length, 1)) {
                for (uint32_t i = 0; length > i; i++) pattern.text[i] = wildcard[i];
                CALL(String_SetLength, &pattern, length);
            }
            CALL(String_Construct, &title.s, ADDR(Shared_CurrentDirName), &title_alloc);
            CALL(String_CopyConstruct, &body.s, &pattern);
            uint32_t target = CALL(SharedRef_GetObject, &self->file_window);
            CALL(ListScreen_Open, target, LIST_SCREEN_REPLAY_LOAD, PASS_STRING(body), PASS_STRING(title), 0x190, 0x12c);
            ListScreen *opened = (ListScreen *)self->file_window.obj;
            opened->panel.progress = 0;
            opened->panel.state = PANEL_OPENING;
            tidy(&pattern, 1);
            self->choice = 0x6c;
            break;
        }
        case 9:
            enter_state(self, 6, 4);
            break;
        case 10: {
            Game *game = game_of(self);
            uint8_t *held = (uint8_t *)game + 0x3a0;
            if (!FIELD(uint32_t, held, 4)) {
                uint32_t made = CALL(Surface_MakeNew);
                CALL(SharedRef_Set, held, made);
                uint32_t surface = FIELD(uint32_t, held, 4);
                VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
                FIELD(Surface *, held, 4)->keep_pixels = 1;
            }
            DRAW_PART(FIELD(uint32_t, held, 4), dst, 0, 0, 0, 0);
            start_fade(self, 0x20);
            StrArg name;
            name.s.alloc = ORIG_STACK(uint8_t, 0x19);
            name.s.text = 0;
            name.s.length = name.s.room = 0;
            CALL(String_AssignN, &name.s, STR(0x5eb6dc, "deck.ydc"),
                 text_length((const char *)STR(0x5eb6dc, "deck.ydc")));
            uint32_t config = CALL(DeckFile_GetCurrent);
            if (CALL(DeckStore_LoadMyDeck, config, PASS_STRING(name))) {
                DeckEdit_NextScene = SCREEN_LAN;
                goto_screen(self, SCREEN_DECK_EDIT);
            } else {
                goto_screen(self, SCREEN_LAN);
            }
            break;
        }
        case 11: {
            uint8_t widths = ORIG_STACK(uint8_t, 0x19);
            uint8_t folder = ORIG_STACK(uint8_t, 0x1a);
            uint8_t more = ORIG_STACK(uint8_t, 0x1b);
            uint8_t title_alloc = ORIG_STACK(uint8_t, 0x2e);
            uint8_t body_alloc = ORIG_STACK(uint8_t, 0x2f);
            ListScreen *window = (ListScreen *)CALL(Mem_Alloc, sizeof(ListScreen));
            if (window) window = make_window(window, 0, widths, (Vector *)&folder, (Vector *)&more);
            set_owned(&self->file_window, window);
            FIELD(ListScreen *, &self->file_window, 4)->panel.base.layer = 0xbba;
            StrArg title;
            StrArg body;
            CALL(String_Construct, &title.s, ADDR(Shared_CurrentDirName), &title_alloc);
            CALL(String_Construct, &body.s, ADDR(WindowStack_StarText), &body_alloc);
            uint32_t target = CALL(SharedRef_GetObject, &self->file_window);
            CALL(ListScreen_Open, target, LIST_SCREEN_REPLAY_LOAD_ALL, PASS_STRING(body), PASS_STRING(title), 0x190,
                 0x12c);
            ListScreen *opened = (ListScreen *)self->file_window.obj;
            opened->panel.progress = 0;
            opened->panel.state = PANEL_OPENING;
            self->choice = 0x6f;
            break;
        }
        case 0x6c: {
            update_and_draw_dialogs(dst);
            ListScreen *window = (ListScreen *)self->file_window.obj;
            if (window->panel.state != PANEL_CLOSED) break;
            if (window->unknown_fe4) {
                enter_state(self, 3, 0);
                drop_owned(&self->file_window);
                break;
            }
            String typed;
            String path;
            uint32_t got = CALL(ListScreen_GetFilePath, window, &typed);
            CALL(String_ConcatCStr, &path, got, STR(0x5ebaf8, ".ydr"));
            tidy(&typed, 1);
            int found = CALL(Duel_SetUp, 4, path.text ? path.text : (char *)ADDR(String_Empty));
            if (!found) {
                keep_screen(self, dst);
                start_fade(self, 0x13);
                goto_screen(self, SCREEN_DUEL);
            } else {
                uint32_t note = found == 10 ? make_message(0x102e, ORIG_STACK(uint8_t, 0x2b))
                                            : make_message(0x102d, ORIG_STACK(uint8_t, 0x19));
                set_owned(&self->message_box, (void *)note);
                self->choice = 0xd0;
            }
            tidy(&path, 1);
            drop_owned(&self->file_window);
            break;
        }
        case 0x6f: {
            update_and_draw_dialogs(dst);
            ListScreen *window = (ListScreen *)self->file_window.obj;
            if (window->panel.state != PANEL_CLOSED) break;
            if (window->unknown_fe4) {
                enter_state(self, 4, 0);
                drop_owned(&self->file_window);
                break;
            }
            String typed;
            CALL(ListScreen_GetFilePath, window, &typed);
            if (!CALL(DeckStore_OpenTrunkIn, typed.text ? typed.text : (char *)ADDR(String_Empty))) {
                Save_UseForbiddenList = 0;
                uint32_t surface = whole_screen((uint8_t *)game_of(self) + 0x3a0);
                DRAW_PART(surface, dst, 0, 0, 0, 0);
                start_fade(self, 0x20);
                DeckEdit_NextScene = SCREEN_LAN;
                goto_screen(self, SCREEN_DECK_EDIT);
            } else {
                uint32_t note = make_message(0x1029, ORIG_STACK(uint8_t, 0x2d));
                set_owned(&self->message_box, (void *)note);
                self->choice = 0xd3;
            }
            if (typed.text) {
                uint8_t users = typed.text[-1];
                if (users && users != 0xff) typed.text[-1] = users - 1;
                else CALL(Mem_Free, typed.text - 1);
            }
            drop_owned(&self->file_window);
            break;
        }
        case 0xd0: {
            update_and_draw_dialogs(dst);
            Panel *note = (Panel *)self->message_box.obj;
            if (note && note->state != PANEL_CLOSED) break;
            drop_owned(&self->message_box);
            enter_state(self, 3, 0);
            break;
        }
        case 0xd3: {
            update_and_draw_dialogs(dst);
            Panel *note = (Panel *)self->message_box.obj;
            if (note && note->state != PANEL_CLOSED) break;
            drop_owned(&self->message_box);
            enter_state(self, 6, 3);
            break;
        }
        }
        break;
    }
    }
}

GAME_EMPTY_INIT(0x48c150, TitleScreen_StaticInit)
GAME_EMPTY_INIT(0x48c180, TitleScreen_StaticInitExit)
