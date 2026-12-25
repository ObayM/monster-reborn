/* The fusion animation */
#include "../pictures.h"
#include "../types/screen_effect.h"

/* builds the fusion effect: loads duel/effect/fusion.txt and keeps the cards involved */
GAME_FN(0x4520e0, THISCALL, FusionEffect *, FusionEffect_Construct,
    (FusionEffect *self, uint32_t time, uint32_t result_card, uint32_t material_a, uint32_t material_b,
     uint32_t material_c)) {
    uint32_t path_words[4], file_words[4], folder_words[4];
    uint8_t *path = (uint8_t *)path_words;
    uint8_t *folder = (uint8_t *)folder_words;
    uint8_t *file = (uint8_t *)file_words;
    uint32_t vtbl, word0, word1, word2, word3;
    uint8_t allocs[3];
    uint8_t *alloc_full = &allocs[0];
    uint8_t *alloc_mini = &allocs[1];
    uint8_t *alloc_folder = &allocs[2];

    CALL(ScreenObject_Construct, self, 2);

    self->frame = 0;
    self->title_angle = 0;
    FIELD(uint32_t, self, 0x34) = ADDR(CardArt_Vtable);

    uint32_t users = CardArt_Users;
    CardArt_Users = users + 1;

    if (users == 0) {
        uint32_t full = CALL(Mem_Alloc, 0x8c);
        if (full != 0) {
            CALL(ImageList_Construct, (uint8_t *)full);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)(full + 0x7c), alloc_full);
            *(uint32_t *)full = ADDR(Layout_Vtable);
        } else {
            full = 0;
        }
        CardArt_FullList = (Layout *)full;

        uint32_t mini_raw = CALL(Mem_Alloc, 0x8c);
        uint32_t mini;
        if (mini_raw != 0) {
            mini = CALL(Layout_Construct, (uint8_t *)mini_raw);
        } else {
            mini = 0;
        }
        CardArt_MiniList = (Layout *)mini;

        path[0] = (uint8_t)time;
        CALL(String_Tidy, path, 0);

        uint32_t length = 0;
        while (((const uint8_t *)STR(0x5eb89c, "Mege/card/list_card.txt"))[length] != 0) {
            length++;
        }
        CALL(String_AssignN, path, STR(0x5eb89c, "Mege/card/list_card.txt"), length);

        Layout *list = CardArt_FullList;
        vtbl = list->list.vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, 0), list, path_words[0], path_words[1], path_words[2], path_words[3]);

        CALL(String_Construct, path, STR(0x5eb884, "Mege/mini/list_card.txt"), alloc_mini);
        list = CardArt_MiniList;
        vtbl = list->list.vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, 0), list, path_words[0], path_words[1], path_words[2], path_words[3]);

        uint32_t picture = CALL(ImageList_Get, CardArt_FullList, 0);
        vtbl = *(uint32_t *)picture;
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &CardArt_FullWidth, &CardArt_FullHeight);
        picture = CALL(ImageList_Get, CardArt_MiniList, 0);
        vtbl = *(uint32_t *)picture;
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &CardArt_MiniWidth, &CardArt_MiniHeight);
    }

    Layout *pictures = &self->pictures;
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &pictures->name, alloc_mini);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->effect.vtbl = ADDR(FusionEffect_Vtable);
    uint32_t name_string = CALL(String_Construct, file, STR(0x5ebd98, "duel/effect/fusion.txt"), alloc_full);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), alloc_folder);

    CALL(String_Concat, path, folder_string, name_string);

    vtbl = *(uint32_t *)pictures;
    CALL_THIS(*(uint32_t *)vtbl, pictures, path_words[0], path_words[1], path_words[2], path_words[3]);

    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);

    int32_t index = 0;
    vtbl = *(uint32_t *)pictures;
    int32_t count = CALL_THIS(FIELD(uint32_t, vtbl, 0x24), pictures);
    if (count > 0) {
        do {
            vtbl = *(uint32_t *)pictures;
            CALL_THIS(FIELD(uint32_t, vtbl, 8), pictures, index, -1);
            index++;
            vtbl = *(uint32_t *)pictures;
            count = CALL_THIS(FIELD(uint32_t, vtbl, 0x24), pictures);
        } while (index < count);
    }

    self->effect.time = time;
    self->result_card = result_card;
    self->material_count = material_c ? 3 : 2;
    self->materials[0] = material_a;
    self->materials[1] = material_b;
    self->materials[2] = material_c;

    if (DuelTransition_Instance && !FIELD(uint8_t, DuelTransition_Instance, 4)) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 0;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }

    return self;
}

GAME_DELETE(0x4523a0, FusionEffect_Delete, FusionEffect_Destruct)

/* frees the layout's name and pictures, then gives up the shared card art lists if this was the last user */
GAME_FN(0x4523c0, THISCALL, uint32_t, FusionEffect_Destruct, (FusionEffect *self)) {
    /* the name's destructor, which the compiler wrote out here */
    uint8_t *name_text = (uint8_t *)FIELD(uint32_t, self, 0xb8);
    if (name_text != NULL) {
        uint8_t users = name_text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, name_text - 1);
        } else {
            name_text[-1] = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xbc) = 0;
    FIELD(uint32_t, self, 0xc0) = 0;

    Layout *pictures = &self->pictures;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    FIELD(uint32_t, self, 0x34) = ADDR(CardArt_Vtable);

    uint32_t remaining = CardArt_Users - 1;
    CardArt_Users = remaining;
    if (remaining == 0) {
        if (CardArt_FullList != NULL) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList != NULL) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    return CALL(ScreenObject_Destruct, self);
}

/* advances the fusion animation by four ticks */
GAME_FN(0x4524e0, THISCALL, void, FusionEffect_Update, (FusionEffect *self)) {
    self->frame += 4;
}

#define SELF(off) FIELD(int, self, off)
#define CENTRE_X GAME_VAR(int, ADDR(Screen_CentreX))
#define CENTRE_Y GAME_VAR(int, ADDR(Screen_CentreY))
#define BLIT(pic, spin, w, h, alpha) CALL(Sprite_DrawBlendedRotated, dst, pic, CENTRE_X, CENTRE_Y, spin, w, h, alpha)

/* the fusion animation: a title zooms in, symbols swirl out, the materials circle into the middle and the new card appears */
GAME_FN(0x4524f0, THISCALL, void, FusionEffect_Draw, (uint8_t *self, uint32_t dst))
{
    uint8_t *game = GAME_VAR(uint8_t *, ADDR(Game_Instance));
    int tick = SELF(0x14);
    uint32_t screen = whole_screen(game + 0x3b0);
    DRAW_PART(dst, screen, 0, 0, 0, 0);
    if (SELF(0x14) == 4) CALL(Sound_Play, 0x10000020, 0);

    int size, alpha;
    if (tick < 0x80) {
        SELF(0x18) -= (EASE(tick - 0x80) << 3) >> 16;
        alpha = (EASE(tick - 0x80) << 8) >> 16;
        size = tick << 9;
    } else if (tick < 0x180) {
        SELF(0x18) -= 8;
        size = 0x10000;
        alpha = 0x100;
    } else if (tick < 0x1c0) {
        SELF(0x18) -= 8;
        alpha = (EASE(tick * 2 - 0x100) << 8) >> 16;
        size = (0x1c0 - tick) << 10;
    } else {
        SELF(0x18) -= 8;
        size = 0;
        alpha = 0;
    }

    uint8_t *list = self + 0x38;
    int i = 1;
    uint32_t pic = picture(list, &i);
    BLIT(pic, SELF(0x18), size, size, alpha);
    if (SELF(0x14) == 0x180) CALL(Sound_Play, 0x10000021, 0);

    if (tick >= 0x180 && tick < 0x1c0) {
        i = 2;
        int flash = EASE(tick * 2 + 0x80) * 2 + 0x8000;
        int glow = EASE(tick * 2 - 0x100) >> 8;
        pic = picture(list, &i);
        BLIT(pic, SELF(0x18), flash, flash, glow);
    }

    int step = tick & ~0x1f;
    if (step > 0x100) step = 0x100;
    for (; step > 0; step -= 0x20) {
        if (tick - step >= 0x80) continue;
        int symbol = tick / 4 - step + tick;
        for (int j = 0; j < 0x800; j += 0x200, symbol++) {
            int symbol_pic = GAME_VAR(int, ADDR(Screen_SymbolPics) + symbol % 12 * 4);
            if (!symbol_pic) continue;
            int n = symbol_pic, angle = j / 4 + step * 2 - tick + SELF(0x18), radius = EASE(tick - step) >> 7, w, h;
            pic = picture(list, &n);
            PICTURE_SIZE(pic, &w, &h);
            int x = ((EASE(angle) * radius) >> 16) + CENTRE_X;
            int y = ((EASE(angle - 0x80) * radius) >> 16) + CENTRE_Y;
            n = symbol_pic;
            pic = picture(list, &n);
            DRAW_PICTURE(dst, pic, x - w / 2, y - h / 2, 0);
        }
    }

    int w = GAME_VAR(int, ADDR(CardArt_MiniWidth)), h = GAME_VAR(int, ADDR(CardArt_MiniHeight));
    if (tick < 0x20) {
        SELF(0x1c) = -0x80;
        int zoom_w = w * tick / 32, zoom_h = h * 2 - h * tick / 32;
        for (int material = 0; material < SELF(0x20); material++) {
            int angle = ((SELF(0x20) == 2) << 7) + material * 0x200 / SELF(0x20) + SELF(0x1c);
            int x = ((EASE(angle) << 8) >> 16) + CENTRE_X;
            int y = ((EASE(angle - 0x80) << 8) >> 16) + CENTRE_Y;
            int card = SELF(0x28 + material * 4);
            int zoom[2] = { zoom_w, zoom_h };
            pic = picture((void *)PICTURES, &card);
            DRAW_PART(dst, pic, x - zoom[0] / 2, y - zoom[1] / 2, 0, zoom);
        }
    } else if (tick < 0x80) {
        for (int material = 0; material < SELF(0x20); material++) {
            int angle = ((SELF(0x20) == 2) << 7) + material * 0x200 / SELF(0x20) + SELF(0x1c);
            int y = ((EASE(angle - 0x80) << 8) >> 16) + CENTRE_Y;
            int card = SELF(0x28 + material * 4);
            int x = ((EASE(angle) << 8) >> 16) + CENTRE_X;
            pic = picture((void *)PICTURES, &card);
            DRAW_PART(dst, pic, x - w / 2, y - h / 2, 0, 0);
        }
    } else if (tick < 0x180) {
        int *pull = &EASE((tick - 0x80) / 2);
        SELF(0x1c) += -1 - (((0x10000 - *pull) << 6) >> 16);
        for (int material = 0; material < SELF(0x20); material++) {
            int angle = ((SELF(0x20) == 2) << 7) + material * 0x200 / SELF(0x20) + SELF(0x1c);
            int radius = *pull >> 8;
            int x = ((EASE(angle) * radius) >> 16) + CENTRE_X;
            int y = ((EASE(angle - 0x80) * radius) >> 16) + CENTRE_Y;
            int card = SELF(0x28 + material * 4);
            pic = picture((void *)PICTURES, &card);
            DRAW_PART(dst, pic, x - w / 2, y - h / 2, 0, 0);
        }
    } else if (tick < 0x200) {
        int fade = (0x200 - tick) * 2;
        if (fade > 0xff) fade = 0xff;
        int card = SELF(0x24);
        pic = picture((void *)PICTURES, &card);
        DRAW_PART(dst, pic, CENTRE_X - w / 2, CENTRE_Y - h / 2, 0, 0);
        card = SELF(0x24);
        pic = picture((void *)PICTURES, &card);
        CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, CENTRE_X - w / 2, CENTRE_Y - h / 2, fade, 0, 0, 0);
    } else {
        int card = SELF(0x24);
        pic = picture((void *)PICTURES, &card);
        DRAW_PART(dst, pic, CENTRE_X - w / 2, CENTRE_Y - h / 2, 0, 0);
    }

    CALL(Duel_PlaySizeCue, SELF(0x10), SELF(0x14));
    if (SELF(0x14) >= 0x280) {
        FIELD(uint8_t, self, 4) = 0;
        uint32_t panel = DuelTransition_Instance;
        if (panel) FIELD(uint8_t, panel, 5) = 0;
        CALL(DuelField_UpdateMusic);
    }
}
