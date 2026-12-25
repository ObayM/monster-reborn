/* Help text popup during a duel */
#include "../types/asset_list.h"
#include "../types/card_view.h"
#include "../types/game_mouse.h"
#include "../types/help_tip.h"
#include "../types/keys.h"
#include "../pictures.h"

GAME_EMPTY_INIT(0x45e210, HelpTip_StaticInit)

GAME_FN(0x45e240, CDECLCALL, void, Hint_Set, (uint32_t value)) {
    Hint_Wanted = value;
}

static void Release_Text(char *text) {
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
}

/* constructor, loads duel/help/help.txt as the pictures */
GAME_FN(0x45e250, THISCALL, uint8_t *, HelpTip_Construct, (HelpTip *self)) {
    Layout *pictures = &self->pictures;
    uint8_t path_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t prefix_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t path[4] = {0, 0, 0, 0};
    uint32_t prefix[4] = {0, 0, 0, 0};
    uint32_t full[4] = {0, 0, 0, 0};

    CALL(ScreenObject_Construct, self, 1);
    self->time = 0;
    CALL(AssetList_Construct, pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = path_alloc;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->base.vtbl = ADDR(HelpTip_Vtable);
    self->base.layer = 0xf00;

    uint32_t file_string = CALL(String_Construct, path, (const char *)ADDR(HelpTip_HelpFilePath), &path_alloc);
    uint32_t folder_string = CALL(String_Construct, prefix, (const char *)STR(0x5eb5e0, "Mege/y/"), &prefix_alloc);
    CALL(String_Concat, full, folder_string, file_string);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, full[0], full[1], full[2], full[3]);

    Release_Text(((String *)prefix)->text);
    String_Reset((String *)prefix);
    Release_Text(((String *)path)->text);

    Hint_Wanted = -1;
    self->shown = -1;
    return (uint8_t *)self;
}

GAME_DELETE(0x45e3b0, HelpTip_Delete, HelpWindow_Destruct)

/* Counts the tip's timer up and shows or hides the help text for the card under the cursor */
GAME_FN(0x45e3d0, THISCALL, uint32_t, HelpTip_Update, (HelpTip *tip)) {
    int32_t time = tip->time;
    tip->time = (int32_t)((uint32_t)time + (time < 0x100 ? 4u : 0u));

    CardView *card = (CardView *)Cursor_CardObject;
    if (card == NULL || CardView_HoverGlow != 0) {
        tip->shown = -1;
        Hint_Wanted = -1;
        return 0xffffffffu;
    }

    uint32_t spot_address = CALL(CardView_GetSpot, card, (uint16_t *)((uint8_t *)guest_frame() + 0xa));
    uint16_t card_spot = *(uint16_t *)(uintptr_t)spot_address;

    int32_t shown = tip->shown;
    if (shown >= 0) {
        if (shown != Hint_Wanted) {
            tip->shown = -1;
            Hint_Wanted = -1;
            return 0xffffffffu;
        }
        uint16_t changed = (uint16_t)(tip->spot ^ card_spot);
        if ((changed & 0x3f) != 0) {
            tip->shown = -1;
            Hint_Wanted = -1;
            return 0xffffffffu;
        }
        if ((changed & 0x3fc0) != 0) {
            tip->shown = -1;
            Hint_Wanted = -1;
            return 0xffffffffu;
        }
        Hint_Wanted = -1;
        return ((uint32_t)shown & 0xffff0000u) | (uint32_t)changed;
    }

    int32_t wanted = Hint_Wanted;
    if (wanted < 0) {
        Hint_Wanted = -1;
        return (uint32_t)wanted;
    }
    if (wanted != 9) {
        uint8_t seats = (uint8_t)(Duel_Seats ^ (uint8_t)card_spot);
        if (seats & 1) {
            Hint_Wanted = -1;
            return (uint32_t)wanted;
        }
    }

    if ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED2) == 0) {
        uint32_t confirm = CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM);
        if ((uint8_t)confirm == 0) {
            Hint_Wanted = -1;
            return confirm;
        }
    }

    tip->spot = card_spot;
    int32_t result = Hint_Wanted;
    tip->shown = result;
    tip->time = 0;
    Hint_Wanted = -1;
    return (uint32_t)result;
}

/* Exact arithmetic shift right by n bits. */
static int32_t sar_32_exact(int32_t v, uint32_t n) {
    uint32_t sh = n & 31;
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        return (int32_t)~((~u) >> sh);
    }
    return (int32_t)(u >> sh);
}

/* Division by 2 rounding towards zero, the way the compiler writes it. */
static int32_t div2_trunc(int32_t v) {
    uint32_t u = (uint32_t)v;
    uint32_t adjusted = u + (u >> 31);
    return sar_32_exact((int32_t)adjusted, 1);
}

/* The picture of an image list's OwnedPtr slot, read straight out of the vector. */
static Surface *list_picture(ImageList *list, int32_t index) {
    return (Surface *)((uint32_t *)list->images.first)[index * 2 + 1];
}

/* The stack slots this function shares with the calls it hands pointers to. */
struct DrawSlots {
    uint32_t unused_00;     /* 0x00 */
    uint32_t index;         /* 0x04  which picture the card art picked */
    int32_t height;         /* 0x08 */
    int32_t width;          /* 0x0c */
    uint32_t unused_10;     /* 0x10 */
    int32_t top;            /* 0x14 */
    int32_t draw_width;     /* 0x18 */
    int32_t draw_height;    /* 0x1c */
};

/* Draws the picture for the shown help text over the duel, sliding in from the left while fading. */
GAME_FN(0x45e4a0, THISCALL, uint32_t, HelpTip_Draw, (HelpTip *self, Surface *target)) {
    struct DrawSlots *slot = (struct DrawSlots *)guest_frame();
    if (self->shown < 0)
        return self->shown;

    CardSpot spot;
    spot.word = self->spot;
    uint64_t pos = CALL64(Place_GetScreenPos, spot.player, spot.place, spot.index);
    int32_t x = (int32_t)pos;
    int32_t y = (int32_t)(pos >> 32);

    /* place 11 uses the full-sized card; the spot is read again after the call */
    CardSpot placed;
    placed.word = self->spot;
    int32_t card_height = (placed.place == 11) ? div2_trunc(CardArt_FullHeight) : CardArt_MiniHeight;

    slot->top = y - div2_trunc(card_height);

    int32_t fade = 0x100;
    if (self->time < 0x10) {
        uint32_t angle = ((uint32_t)self->time * 8 - 0x80) & 0x1ff;
        fade = sar_32_exact(Math_Cosines[angle], 8);
    }

    slot->index = self->shown;
    Surface *measure_picture = (Surface *)picture(&self->pictures.list, (int *)&slot->index);
    VCALL(measure_picture, SURFACE_GET_SIZE, &slot->width, &slot->height);

    int32_t limit = 800 - div2_trunc(slot->width);
    if (x >= limit)
        x = limit;

    if (slot->top <= slot->height)
        slot->top = slot->height;

    uint32_t product = (uint32_t)slot->height * (uint32_t)fade;
    uint32_t rounding = (product >> 31) ? 0xff : 0;
    slot->draw_width = slot->width;
    slot->draw_height = sar_32_exact(product + rounding, 8);

    slot->index = self->shown;
    Surface *draw_picture = (Surface *)picture(&self->pictures.list, (int *)&slot->index);

    int32_t scaled_height = div2_trunc(slot->draw_height);
    int32_t height_half = div2_trunc(slot->height);
    int32_t draw_y = slot->top - height_half - scaled_height;
    int32_t draw_x = x - div2_trunc(slot->draw_width);

    draw_picture = list_picture(&self->pictures.list, slot->index);

    return CALL_THIS(VIRTUAL(target, 0x4c), target, draw_picture, draw_x, draw_y, 0, &slot->draw_width, 0);
}
