/* Card picture reference */
#include "../types/asset_list.h"
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/game_mouse.h"
#include "../pictures.h"

/* the tile keeps moving until its time counter has reached 0x100 */
GAME_FN(0x464b10, THISCALL, uint32_t, CardTile_IsMoving, (CardTile *self)) {
    return self->time != 0x100;
}

GAME_DELETE(0x464b30, CardTile_Delete, CardTile_Destruct)

/* destructor: drops the tile's claim on the shared card pictures, and frees the picture lists once the last tile is gone */
GAME_FN(0x464b50, THISCALL, uint32_t, CardTile_Destruct, (CardTile *self)) {
    self->sprite.vtbl = ADDR(CardArt_Vtable);
    if (--CardArt_Users == 0) {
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

/* fills a stack String with a path, ready to be passed on by value */
static void AssignPath(String *name, uint32_t alloc, const char *text) {
    uint32_t length = 0;
    uint32_t i;
    char *dst;

    name->alloc = (uint8_t)alloc;
    CALL(String_Tidy, name, 0);

    while (text[length] != '\0') length++;
    if ((uint8_t)CALL(String_Reserve, name, length, 1) != 0) {
        dst = name->text;
        for (i = 0; i < length; i++) dst[i] = text[i];
        CALL(String_SetLength, name, length);
    }
}

/* builds a card sprite, the first user also creates the two shared lists of card pictures */
GAME_FN(0x466b10, THISCALL, void, CardSprite_Construct, (CardSprite *self, uint32_t card)) {
    String name;
    uint32_t *words = (uint32_t *)&name;    /* the loaders take the string by value */
    uint8_t alloc;

    self->vtbl = ADDR(CardArt_Vtable);
    uint32_t users = CardArt_Users;
    CardArt_Users = users + 1;
    if (users != 0) {
        self->card = card;
        return;
    }

    Layout *list = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
    if (list != 0) {
        CALL(ImageList_ConstructBase, list);
        CALL(Vector_Construct, &list->list.images);
        list->list.vtbl = ADDR(ImageList_Vtable);
        list->list.has_load_options = 0;
        list->list.load_option_c = 0;
        list->list.load_option_b = 0;
        list->list.load_option_a = 0;
        CALL(Vector_ConstructWithAlloc, &list->name, &alloc);
        list->list.vtbl = ADDR(Layout_Vtable);
    }
    CardArt_FullList = list;

    list = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
    if (list != 0) {
        CALL(ImageList_Construct, list);
        list->name.alloc = (uint8_t)card;
        CALL(String_Tidy, &list->name, 0);
        list->list.vtbl = ADDR(Layout_Vtable);
    }
    CardArt_MiniList = list;

    AssignPath(&name, card, (const char *)STR(0x5eb89c, "Mege/card/list_card.txt"));
    list = CardArt_FullList;
    VCALL(list, 0, words[0], words[1], words[2], words[3]);

    AssignPath(&name, card, (const char *)STR(0x5eb884, "Mege/mini/list_card.txt"));
    list = CardArt_MiniList;
    VCALL(list, 0, words[0], words[1], words[2], words[3]);

    uint32_t picture = CALL(ImageList_Get, CardArt_FullList, 0);
    VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

    list = CardArt_MiniList;
    uint32_t slot = 0;
    VCALL(list->list.ref.obj, 0, &slot);
    VCALL(list, 8, slot, 0xffffffff);
    uint32_t index = slot;
    FIELD(uint32_t *, list, 0x28)[index] = 0;
    void *mini = ((OwnedPtr *)list->list.images.first)[index].ptr;
    VCALL(mini, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));

    self->card = card;
}

/* Aims a bounce move: the peak overshoots the target by 20%, and the move starts from where the tile is now */
GAME_FN(0x46ad90, THISCALL, uint32_t, CardTile_AimBounce, (CardTile *self)) {
    uint32_t x = self->x;
    uint32_t y = self->y;

    self->time = 0;

    self->peak_x = (int32_t)((int32_t)(((uint32_t)self->to_x - x) * 12u) / 10 + x);
    self->peak_y = (int32_t)((int32_t)(((uint32_t)self->to_y - y) * 12u) / 10 + y);

    self->from_x = self->x;
    self->from_y = self->y;

    return y;
}

/* Starts a bounce move from the card's current spot to its target */
GAME_FN(0x46adf0, THISCALL, uint32_t, CardTile_Bounce, (CardTile *self)) {
    self->motion = TILE_BOUNCE;
    self->moving = 1;
    self->from_y = self->y;
    self->from_x = self->x;
    return CALL(CardTile_AimBounce, self);
}

/* Starts a move: how far it is to the target and in which direction */
GAME_FN(0x46ae10, THISCALL, void, CardTile_AimSpiral, (CardTile *self)) {
    int dx = self->to_x - self->from_x;
    int dy = self->to_y - self->from_y;
    self->direction = atan2l(dy, dx);
    self->peak_y = (int)(int64_t)sqrtl(dx * dx + dy * dy);
    self->from_x = self->x;
    self->from_y = self->y;
    self->time = 0;
}

/* Starts a spiral move to a new target, ending at a given scale, with a random spin */
GAME_FN(0x46ae80, THISCALL, uint32_t, CardTile_SpiralTo, (CardTile *self, int32_t to_x, int32_t to_y, int32_t end_scale)) {
    self->to_x = to_x;
    self->to_y = to_y;
    self->motion = TILE_SPIRAL;
    self->moving = 1;
    self->from_x = self->x;
    self->from_y = self->y;

    uint32_t flip = CALL(Random_Next, ADDR(Rand_Twister));
    uint32_t spin = CALL(Random_Next, ADDR(Rand_Twister));

    self->end_scale = end_scale;
    self->spin = ((flip & 1) ? 1 : -1) * (int32_t)(spin & 0x7f);
    self->start_scale = self->scale;

    return CALL(CardTile_AimSpiral, self);
}

/* whether (x, y) is on the card, centred on its position. In the trunk only the left and upper 7/10 count */
GAME_FN(0x46aef0, THISCALL, uint8_t, CardTile_HitTest, (CardTile *self, int32_t x, int32_t y)) {
    int32_t width, height;
    int index;

    if ((uint8_t)VCALL(self, TILE_IS_MOVING)) return 0;

    Layout *cards = CardArt_MiniList;
    uint32_t mini;
    if (self->turn > 0x7f) {
        index = self->sprite.card;
        mini = picture(cards, &index);
    } else {
        index = 0;
        mini = picture(cards, &index);
    }
    PICTURE_SIZE(mini, &width, &height);

    int32_t centre_x = self->x;
    int32_t centre_y = self->y;

    if (self->row == 3) {
        if (x < centre_x - width / 2) return 0;
        if (x >= width * 7 / 10 - width / 2 + centre_x) return 0;
        if (y < centre_y - height / 2) return 0;
        if (y >= height * 7 / 10 - height / 2 + centre_y) return 0;
        return 1;
    }
    if (x < centre_x - width / 2) return 0;
    if (x >= centre_x + width / 2) return 0;
    if (y < centre_y - height / 2) return 0;
    if (y >= centre_y + height / 2) return 0;
    return 1;
}

/* moves (and turns over) a card on its way to its place by one step. The time goes from 0 to 0x100 */
#define COS(angle) Math_Cosines[(angle) & 0x1ff]

static int away(int a) { return a < 0 ? -a : a; }

static void jump(CardTile *self)
{
    int c = COS(self->time / 2 - 0x80);
    self->x = ((self->peak_x - self->from_x) * c >> 16) + self->from_x;
    self->y = ((self->peak_y - self->from_y) * c >> 16) + self->from_y;
}

GAME_FN(0x46b090, THISCALL, uint32_t, CardTile_Update, (CardTile *self))
{
    if (self->time == 0x100) {
        self->x = self->to_x;
        self->y = self->to_y;
        self->unknown_1d = 0;
        self->face = self->face_wanted;
        if (self->row == DECK_ROW_TRUNK) self->x += TrunkPanel_SlideX;
    } else if (self->motion == TILE_GLIDE) {
        int time = self->time += 0x20, done = 0;
        if (self->x == self->to_x && self->y == self->to_y) done = 1;
        else {
            int c = COS(time / 2 - 0x80);
            self->x = ((self->to_x - self->from_x) * c >> 16) + self->from_x;
            self->y = ((self->to_y - self->from_y) * c >> 16) + self->from_y;
            if (time == 0x100) { self->x = self->from_x = self->to_x; self->y = self->from_y = self->to_y; }
        }
        uint16_t shows = self->face, wanted = self->face_wanted;
        if ((shows ^ wanted) & 0x8000) {
            int next = self->next_card;
            self->turn = shows & 0x8000 ? 0x100 - time : time;
            if (time == 0x80) {
                if ((int)self->card != next && next) { self->sprite.card = next; self->card = next; }
            } else if (time == 0x100) {
                done |= 2;
                self->face = (shows & 0x7fff) | (wanted & 0x8000);
            }
            if (self->spiral_at_turn != -1 && self->turn == self->spiral_at_turn) {
                self->motion = 4;
                self->spiral_at_turn = -1;
            }
        } else done |= 2;
        if (done == 3) self->time = 0x100;
    } else if (self->motion == TILE_BOUNCE) {
        self->time += 0x20;
        if (self->time == 0x100 && away(self->to_x - self->x) < 4 && away(self->to_y - self->y) < 4) {
            self->x = self->to_x;
            self->y = self->to_y;
            self->motion = TILE_GLIDE;
        } else {
            if (self->time == 0x100) CALL(CardTile_AimBounce, self);
            jump(self);
        }
    } else if (self->motion == TILE_SPIRAL) {
        int time = self->time += 8;
        if (time == 0x100) {
            self->x = self->to_x;
            self->y = self->to_y;
            self->angle = self->spin;
            self->motion = TILE_GLIDE;
        } else {
            x87 turn = self->direction * 256.0 / 3.141592653589793 + time * 2;
            int distance = COS(time / 2) * self->peak_y >> 16, c = COS(time / 2 - 0x80);
            self->peak_y = distance;
            self->x = self->to_x - (COS((int)(int64_t)turn) * distance >> 16);
            self->y = self->to_y - (COS((int)(int64_t)turn - 0x80) * distance >> 16);
            self->angle = (0x10000 - c) * self->spin >> 16;
            self->scale = ((self->end_scale - self->start_scale >> 8) * c >> 8) + self->start_scale;
        }
    }
    if (DeckTable_PointedTile == self || self->picked) {
        if (DeckTable_Dragging) self->base.layer += 3000;
        else if (self->row != DECK_ROW_TRUNK && DeckTable_Current->held) self->base.layer = 1999;
    }
    uint32_t result = VCALL(self, TILE_IS_MOVING);
    if ((uint8_t)result) DeckTable_CardsMoving = 1;
    return result;
}

/* draws the cursor frame over this tile, bobbing while it is the selected one */
GAME_FN(0x46b3f0, THISCALL, void, CardTile_DrawCursor,
    (CardTile *self, Surface *screen, int32_t x, int32_t y, int32_t lift, uint32_t animate)) {
    int32_t number = 2;

    if (DeckTable_SelectedTile == (uint32_t)self) {
        if ((uint8_t)animate != 0) {
            DeckTable_Current->cursor_time += 0x19;
            lift += 4;
        }
        /* the low byte of the cursor time, as a signed number */
        int32_t phase = (int32_t)(((DeckTable *)DeckTable_Current)->cursor_time & 0x800000ff);
        if (phase < 0)
            phase = (int32_t)((((uint32_t)phase - 1) | 0xffffff00) + 1);
        uint32_t angle = ((uint32_t)phase - 0x80) & 0x1ff;
        int32_t bob = (int32_t)((uint32_t)Math_Cosines[angle] << 2);
        if ((int32_t)((uint32_t)bob & 0xffff0000) < 0x30000)
            number = bob >> 16;
        else
            number = 3;
        number += lift;
    }

    int32_t picture = number + 2;
    Layout *pictures = &((DeckTable *)DeckTable_Current)->pictures;
    VCALL(pictures->list.ref.obj, 0, &picture);
    VCALL(pictures, ASSETLIST_USE, picture, 0xffffffff);
    FIELD(int32_t *, pictures, 0x28)[picture] = 0;
    Surface *frame = (Surface *)((OwnedPtr *)pictures->list.images.first)[picture].ptr;

    VCALL(frame, SURFACE_SET_KEY_FROM_PIXEL, 0x14, 0x14);
    int32_t top = y - CardArt_MiniHeight / 2 - 3;
    int32_t left = x - CardArt_MiniWidth / 2 - 3;
    VCALL(screen, SURFACE_COPY_KEYED, frame, left, top, 0, 0, 0);
}

/* draws a card, however far it's turned over, with the pointer's shift while it's being dragged */
GAME_FN(0x46b510, THISCALL, void, CardTile_Draw, (CardTile *self, Surface *dst))
{
    int x = self->x, y = self->y, turn = self->turn, i = 0, w, h;
    int angle, scale;
    uint32_t pic = turn > 0x7f ? CALL(ImageList_Get, PICTURES, self->sprite.card) : picture((void *)(uintptr_t)PICTURES, &i);
    PICTURE_SIZE(pic, &w, &h);

    if (self->time != 0x100) {
        turn = self->turn;
        int size[2] = { (turn > 0x7f ? turn - 0x80 : 0x80 - turn) * w / 128, h };
        if (self->row == DECK_ROW_TRUNK) {
            int small[2] = { w * 7 / 10, h * 7 / 10 };
            CALL(Surface_BlitConvert, dst, pic, x - w / 2, y - h / 2, 0, small, 0);
            return;
        }
        angle = self->angle;
        scale = self->scale;
        if (!angle && scale == 0x10000)
            CALL(Surface_BlitConvert, dst, pic, (w - size[0]) / 2 - w / 2 + x, y - h / 2, 0, size, 0);
        else
            CALL(Sprite_DrawRotatedScaled, dst, pic, x - (scale * w / 2 >> 16), y - (scale * h / 2 >> 16), angle, scale, 4, 0, 0);
        return;
    }

    if ((DeckTable_PointedTile == self || self->picked) && DeckTable_Dragging) {
        GameMouse *mouse = Mouse_Object;
        char pressed, released, other[2];
        int mx, my;
        VCALL(mouse, 0x14, &pressed, &other[0]);
        VCALL(mouse, 0x30, &released, &other[1]);
        VCALL(mouse, 4, &mx, &my);
        if (pressed) { self->grab_x = x - mx; self->grab_y = y - my; }
        if (released) self->grab_y = self->grab_x = 0;
        if (DeckTable_Dragging) { x = self->grab_x + mx; y = self->grab_y + my; }
    }

    if (self->row != DECK_ROW_TRUNK) {
        angle = self->angle;
        scale = self->scale;
        if (angle || scale != 0x10000) {
            CALL(Sprite_DrawRotatedScaled, dst, pic, x - (scale * w / 2 >> 16), y - (scale * h / 2 >> 16), angle, scale, 4, 0, 0);
            return;
        }
        CALL(Surface_BlitConvert, dst, pic, x - w / 2, y - h / 2, 0, 0, 0);
        if (self->picked) {
            CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x - w / 2, y - h / 2, SURFACE_DRAW_ALIGNED, 0, 0, 0);
            CALL(CardTile_DrawCursor, self, dst, x, y, 0, 0);
            return;
        }
        if (DeckTable_PointedTile == self && DeckTable_ShowPointed)
            CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x - w / 2, y - h / 2, SURFACE_DRAW_ALIGNED, 0, 0, 0);
        if (DeckTable_SelectedTile == (uint32_t)self)
            CALL(CardTile_DrawCursor, self, dst, x, y, 0, 1);
        return;
    }

    int all_w, all_h;
    PICTURE_SIZE(pic, &all_w, &all_h);
    int small[2] = { all_w * 7 / 10, all_h * 7 / 10 };
    if (self->copies && !self->unknown_1e) {
        CALL(Surface_BlitConvert, dst, pic, x - w / 2, y - h / 2, 0, small, 0);
        if (DeckTable_PointedTile == self && DeckTable_ShowPointed)
            CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x - w / 2, y - h / 2, SURFACE_DRAW_ALIGNED, 0, small, 0);
        if (DeckTable_SelectedTile == (uint32_t)self)
            CALL(CardTile_DrawCursor, self, dst, x, y, 8, 1);
        return;
    }
    CALL_THIS(VIRTUAL(dst, 0x7c), dst, pic, x - w / 2, y - h / 2, 0x6e, 0, small, 0);
    if (self->picked)
        CALL(CardTile_DrawCursor, self, dst, x, y, 8, 1);
}
