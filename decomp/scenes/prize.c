/* Prize cards after winning */
#include "../types/asset_list.h"
#include "../types/duel.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../types/match.h"
#include "../pictures.h"
#include "../types/screen_object.h"

/* constructor for the main game object; initializes embedded arrays and objects and the one-time global card lists */
GAME_FN(0x444eb0, THISCALL, uint32_t, Prize_Construct, (Prize *self)) {
    /* the std::allocator byte MSVC leaves on the stack */
    uint8_t allocator = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);

    self->leave_time = 0;
    self->running = 1;
    self->again = 0;

    CALL(Array_ConstructEach, (uint8_t *)self + 0x40, 0xdc, 3, AT_TextSprite_Init, AT_TextSprite_Destruct);
    CALL(Array_ConstructEach, &self->sparks, 0x20, 8, AT_Spark_Construct, 0x445230);
    self->card_pictures = ADDR(CardArt_Vtable);

    if (CardArt_Users++ == 0) {
        Layout *full = (Layout *)CALL(Mem_Alloc, 0x8c);
        if (full) {
            CALL(ImageList_Construct, &full->list);
            full->name.alloc = allocator;
            CALL(String_Tidy, &full->name, 0);
            full->list.vtbl = ADDR(Layout_Vtable);
        }
        CardArt_FullList = full;

        Layout *mini = (Layout *)CALL(Mem_Alloc, 0x8c);
        if (mini) {
            CALL(ImageList_Construct, &mini->list);
            CALL(Vector_ConstructWithAlloc, &mini->name, &allocator);
            mini->list.vtbl = ADDR(Layout_Vtable);
        }
        CardArt_MiniList = mini;

        const char *card_list_file = (const char *)STR(0x5eb89c, "Mege/card/list_card.txt");
        String full_list_name = {0};
        full_list_name.alloc = allocator;
        CALL(String_Tidy, &full_list_name, 0);
        CALL(String_AssignN, &full_list_name, card_list_file, __builtin_strlen(card_list_file));
        Layout *full_list = CardArt_FullList;
        VCALL(full_list, ASSETLIST_LOAD_FROM_FILE, *(uint32_t *)&full_list_name,
              full_list_name.text, full_list_name.length, full_list_name.room);

        const char *mini_list_file = (const char *)STR(0x5eb884, "Mege/mini/list_card.txt");
        String mini_list_name = {0};
        mini_list_name.alloc = allocator;
        CALL(String_Tidy, &mini_list_name, 0);
        CALL(String_AssignN, &mini_list_name, mini_list_file, __builtin_strlen(mini_list_file));
        Layout *mini_list = CardArt_MiniList;
        VCALL(mini_list, ASSETLIST_LOAD_FROM_FILE, *(uint32_t *)&mini_list_name,
              mini_list_name.text, mini_list_name.length, mini_list_name.room);

        Surface *picture = (Surface *)CALL(ImageList_Get, full_list, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        Surface *mini_picture = (Surface *)CALL(ImageList_Get, mini_list, 0);
        VCALL(mini_picture, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    CALL(Surface_Construct, &self->title);
    CALL(Surface_Construct, &self->new_mark);

    Layout *pictures = &self->pictures;
    CALL(AssetList_Construct, &pictures->list);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_ConstructWithAlloc, &pictures->list.images, &allocator);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = allocator;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->vtbl = ADDR(Prize_Vtable);
    CALL(Prize_PickCards, self);
    CALL(Prize_InitCardList, self);

    return (uint32_t)self;
}

/* constructor for a prize-card spark */
GAME_FN(0x445140, THISCALL, uint32_t, Spark_Construct, (Spark *self)) {
    ScreenObject *object = (ScreenObject *)self;

    CALL(ScreenObject_Construct, object, 1);
    object->vtbl = ADDR(Spark_Vtable);
    self->time = 0;
    object->active = 0;
    object->layer = 0x701;
    return (uint32_t)self;
}

/* advances the spark's clock and draws it, its size following how far the clock is from its middle */
GAME_FN(0x445170, THISCALL, uint32_t, Spark_Draw, (Spark *spark, uint8_t *screen)) {
    int32_t time = spark->time + 0x10;
    spark->time = time;
    spark->active = time < 0x100;

    int32_t offset = time - 0x80;
    uint32_t distance = offset < 0 ? -offset : offset;
    int32_t alpha = (int32_t)((0x80u - distance) << 1);

    Surface *picture = (Surface *)spark->picture;
    uint32_t width, height;
    VCALL(picture, SURFACE_GET_SIZE, &width, &height);

    int32_t size[2];
    size[0] = (int32_t)(width * (uint32_t)alpha) / 256;
    size[1] = (int32_t)(height * (uint32_t)alpha) / 256;
    if (alpha > 0xff) {
        alpha = 0xff;
    }

    uint32_t y = spark->y - (uint32_t)(size[1] / 2);
    uint32_t x = spark->x - (uint32_t)(size[0] / 2);

    return VCALL(screen, 0x10, spark->picture, x, y, alpha, 0u, size, 0u);
}

GAME_DELETE(0x445240, Prize_Delete, Prize_Destruct)

/* deletes one of the shared card picture lists */
static void Prize_DeleteCardList(Layout **slot)
{
    Layout *list = *slot;
    if (list) {
        VCALL(list, IMAGELIST_DELETE, 1);
        *slot = NULL;
    }
}

GAME_FN(0x445260, THISCALL, uint32_t, Prize_Destruct, (Prize *self)) {
    char *text = self->pictures.name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    String_Reset(&self->pictures.name);

    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);
    Vector *images = &self->pictures.list.images;
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, &self->pictures.list);
    CALL(Surface_Destruct, &self->new_mark);
    CALL(Surface_Destruct, &self->title);

    self->card_pictures = ADDR(CardArt_Vtable);
    CardArt_Users = CardArt_Users - 1;
    if (CardArt_Users == 0) {
        Prize_DeleteCardList(&CardArt_FullList);
        Prize_DeleteCardList(&CardArt_MiniList);
    }

    CALL(Array_DestructEach, self->sparks, 0x20, 8, 0x445230);
    /* the three text sprites of the card names */
    CALL(Array_DestructEach, (uint8_t *)self + 0x40, 0xdc, 3, AT_TextSprite_Destruct);

    return CALL(ScreenObject_Destruct, self);
}

/* gets the card list's window ready: its pictures, the two buttons' sizes, and a line of text for each card */
GAME_FN(0x4453d0, THISCALL, void, Prize_InitCardList, (Prize *self))
{
    String text, buttons, folder;
    ImageList *lists = &self->pictures.list;
    uint8_t *unset = (uint8_t *)guest_frame() + 0x12;
    int w, h;

    self->time = 0;
    uint32_t file = CALL(String_Construct, &folder, ADDR(Prize_YouGetPath), unset);
    uint32_t base = CALL(String_Construct, &buttons, STR(0x5eb5e0, "Mege/y/"), unset + 1);
    uint32_t *path = (uint32_t *)(guest_frame() - 16);   /* a string passed by value */
    guest_shift(-16);
    CALL(String_Concat, path, base, file);
    guest_shift(16);
    VCALL(lists, 0x00, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &buttons, 1);
    CALL(String_Tidy, &folder, 1);

    int one = self->count == 1;
    FIELD(uint32_t, self, 0xc) = 0x700;
    PICTURE_SIZE(CALL(ImageList_Get, lists, one ? 2 : 5), &w, &h);
    VCALL(&self->title, SURFACE_CREATE_CLEARED, w, h, 1);
    PICTURE_SIZE(CALL(ImageList_Get, lists, 10), &w, &h);
    VCALL(&self->new_mark, SURFACE_CREATE_CLEARED, w, h, 1);

    for (int i = 0; i < self->count; i++) {
        uint8_t *font = (uint8_t *)self + 0xc0 + i * 0xdc;
        CALL(Font_SetFaceByIndex, font, CALL(Language_AdjustId, 1));
        CALL(Font_SetShadowColor, font, -1);
        CALL(Font_SetColor, font, 0xffff);
        CALL(Font_SetHeight, font, 14);
        CALL(Font_SetWeight, font, 700);

        const char *name = (const char *)CALL(Card_Name, (uint16_t)self->cards[i]);
        uint32_t length = 0;
        text.alloc = unset[1];
        text.text = NULL;
        text.length = text.room = 0;
        while (name[length]) {
            length++;
        }
        if ((uint8_t)CALL(String_Reserve, &text, length, 1)) {
            __builtin_memcpy(text.text, name, length);
            CALL(String_SetLength, &text, length);
        }
        CALL(String_Assign, font, &text);
        if (text.text) {
            uint8_t *users = (uint8_t *)text.text - 1;
            if (*users && *users != 0xff) {
                --*users;
            } else {
                CALL(Mem_Free, users);
            }
        }
        CALL(TextSprite_Draw, font - 0x80);
    }
}

/* Picks the cards won after a duel, preferring ones the player does not own yet, and sets how long until they are shown. */
GAME_FN(0x445640, THISCALL, void, Prize_PickCards, (Prize *self)) {
    uint32_t owned_count, total_count;
    uint32_t picked[3];
    uint32_t new_flags[3];
    uint32_t any_new;
    uint32_t tries;
    int32_t attempt;
    int32_t percent_owned;
    int32_t i;
    uint32_t remaining;
    uint32_t entry;

    /* a slot that never got a card keeps whatever the caller left on the stack */
    picked[0] = ORIG_STACK(uint32_t, 0x28);
    picked[1] = ORIG_STACK(uint32_t, 0x2c);
    picked[2] = ORIG_STACK(uint32_t, 0x30);

    self->count = (CALL(Duel_IsMatch) != 0) ? 3 : 1;

    CALL(CardAlbum_CountCards, &owned_count, &total_count);

    percent_owned = (int32_t)(owned_count * 100u) / (int32_t)total_count;
    tries = 1u + (uint32_t)(percent_owned >= 80) + (uint32_t)(percent_owned >= 90);

    any_new = 0;
    attempt = 0;

    if ((int32_t)tries > 0) {
        do {
            i = 0;
            any_new = 0;
            if (self->count > 0) {
                while (i < self->count) {
                    if (total_count == 0) {
                        remaining = 0;
                    } else {
                        remaining = CALL(Random_Next, (void *)ADDR(Rand_Twister)) % total_count;
                    }
                    entry = 1;
                    for (;;) {
                        uint16_t entry_bits = (uint16_t)CALL(CardPack_GetEntry, entry);
                        uint16_t pack_mask = (uint16_t)CALL(CardPack_GetMask);
                        if ((uint16_t)(entry_bits & pack_mask) != 0) {
                            uint32_t before = remaining;
                            remaining = remaining - 1;
                            if (before == 0) {
                                picked[i] = entry;
                                break;
                            }
                        }
                        entry = entry + 1;
                        if ((int32_t)entry >= 0x45b)
                            break;
                    }
                    int32_t j = i - 1;
                    int32_t duplicate = 0;
                    while (j >= 0) {
                        if (picked[i] == picked[j]) {
                            duplicate = 1;
                            break;
                        }
                        j--;
                    }
                    /* the same slot is drawn again when the card is already picked */
                    if (duplicate)
                        continue;
                    uint8_t owned = GAME_VAR(uint8_t, ADDR(Trunk_Cards) + picked[i] * 2u);
                    new_flags[i] = (owned == 0) ? 1u : 0u;
                    any_new |= new_flags[i];
                    i = i + 1;
                }
                if (any_new != 0)
                    break;
            }
            attempt = attempt + 1;
        } while (attempt < (int32_t)tries);
    }

    for (i = 0; i < self->count; i = i + 1) {
        self->cards[i] = picked[i];
        self->is_new[i] = new_flags[i];
    }

    self->dry_count = Prize_DryCount;

    if (self->again != 0) {
        self->dry_count = 0;
        self->again = 0;
        return;
    }

    if (CALL(Duel_IsMatch) != 0) {
        uint32_t roll = CALL(Random_Next, (void *)ADDR(Rand_Twister));
        self->dry_count = self->dry_count + (roll & 7) + 3;
    } else {
        uint32_t roll = CALL(Random_Next, (void *)ADDR(Rand_Twister));
        self->dry_count = self->dry_count + (roll % 10) + 1;
    }

    if (self->dry_count >= 0x14) {
        if (any_new != 0) {
            self->dry_count = 0x11;
            self->again = 0;
        } else {
            self->dry_count = 0;
            self->again = 1;
        }
    } else {
        self->again = 0;
    }
}

/* logs every card the player owns into the trunk while holding the save mutex, then records the dry count */
typedef struct SaveCtx SaveCtx;

struct SaveCtx {
    uint8_t pad00[0x1c];   /* 0x00 */
    int32_t count;         /* 0x1c */
    uint8_t cards[6][4];   /* 0x20  the card in the low half of each entry */
    uint8_t dry_count;     /* 0x38 */
};
_Static_assert(offsetof(SaveCtx, count) == 0x1c && offsetof(SaveCtx, dry_count) == 0x38, "SaveCtx");

/* the std::string MSVC builds on the stack, its padding byte included */
typedef struct StackString StackString;

struct StackString {
    uint8_t alloc;         /* 0x00 */
    uint8_t pad[3];        /* 0x01 */
    char *text;            /* 0x04 */
    uint32_t length;       /* 0x08 */
    uint32_t room;         /* 0x0c */
};
_Static_assert(sizeof(StackString) == 0x10, "StackString");

GAME_FN(0x445840, THISCALL, uint32_t, Prize_SaveCards, (SaveCtx *self)) {
    uint32_t mutex[2];
    StackString title;
    const uint8_t *text = (const uint8_t *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!");
    uint32_t len = 0;
    uint32_t i;

    CALL(Mutex_Construct, mutex);

    while (text[len] != 0) len++;

    title.alloc = ORIG_STACK(uint8_t, 0x13);
    title.pad[0] = 0;
    title.pad[1] = 0;
    title.pad[2] = 0;
    title.text = NULL;
    title.length = 0;
    title.room = 0;

    if ((uint8_t)CALL(String_Reserve, &title, len, 1) != 0) {
        uint8_t *dst = (uint8_t *)title.text;
        for (i = 0; i < len; i++) dst[i] = text[i];
        title.length = len;
        dst[len] = 0;
    }

    CALL(Mutex_CreateAndWait, mutex, title.alloc, (uint32_t)title.text, title.length, title.room);

    CALL(Save_Reload);

    int32_t count = self->count;
    for (i = 0; (int32_t)i < count; i++) {
        uint16_t card = *(const uint16_t *)self->cards[i];
        CALL(Trunk_AddCard, ((uint32_t)count & 0xffff0000u) | card);
        count = self->count;
    }

    Prize_DryCount = self->dry_count;
    CALL_CDECL(0x5be090);
    CALL_THIS(0x54d660, mutex);
    return CALL(Mutex_Destruct, mutex);
}

/* points the mouse at the button belonging to one of the prize card pictures */
GAME_FN(0x445950, THISCALL, uint32_t, Prize_PointAtButton, (Prize *self, uint32_t button)) {
    uint32_t idx = button * 2 + 0xd;
    uint8_t *name_table = (uint8_t *)self->pictures.list.names;
    int32_t spot = (int32_t)(*(uint32_t *)(name_table + idx * 8 + 4) + *(uint32_t *)(name_table + 0x64));

    uint8_t *ref_object = self->pictures.list.ref.obj;
    uint32_t *ref_vtable = *(uint32_t **)ref_object;
    CALL_THIS(ref_vtable[0], ref_object, &idx);

    uint8_t *pictures = (uint8_t *)&self->pictures;
    uint32_t *pictures_vtable = *(uint32_t **)pictures;
    CALL_THIS(pictures_vtable[2], pictures, idx, 0xffffffffu);

    uint32_t *per_picture = FIELD(uint32_t *, self, 0x500);
    per_picture[idx] = 0;

    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    Surface *surface = images[idx].ptr;
    uint32_t *surface_vtable = *(uint32_t **)surface;
    uint32_t width = 0;
    uint32_t height = 0;
    CALL_THIS(surface_vtable[SURFACE_GET_SIZE / 4], surface, &width, &height);

    uint32_t x = (uint32_t)(spot / 1000 + (int32_t)width / 2);
    uint32_t y = (uint32_t)(spot % 1000 + (int32_t)height / 2);
    uint32_t edx_arg = (int32_t)height < 0 ? 0xffffffffu : 0u;
    return CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, edx_arg, x, y);
}

static uint32_t prize_picture(uint8_t *list, int frame)
{
    return picture(list, &frame);
}

/* the result screen: the title comes in one of three ways as time goes on, then one, two or three columns show
 * the prizes with sparks, and last the two buttons slide up */
GAME_FN(0x445a10, THISCALL, void, Prize_Draw, (uint8_t *self, uint32_t dst))
{
#define PUT(pic, x, y) CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x, y, 0, 0, 0)
#define PLAIN(pic, x, y) CALL_THIS(VIRTUAL(dst, 0xc), dst, pic, x, y, 0, 0, 0)
    int limit = (((Prize *)self)->count + 4) * 0x100;
    if (FIELD(int, self, 0x14)) {
        FIELD(int, self, 0x14) -= 8;
        if (!FIELD(int, self, 0x14)) {
            CALL(Prize_PickCards, self);
            CALL(Prize_InitCardList, self);
            self[0x3c] = 0;
        }
    } else if (FIELD(int, self, 0x10) != limit) FIELD(int, self, 0x10) += 8;

    int t = FIELD(int, self, 0x10), slide = 0;
    if (t < 0) return;
    if (self[0x3c] && t >= limit) {
        slide = 0x100;
        if ((t - limit) * 4 <= 0x100) slide = (t - limit) * 4;
    }
    if (t == 8) CALL(Sound_Play, 0x2000000d, 0);

    uint8_t *list = self + 0x4d8, *title = self + 0x3d8;
    int w, h;
    PICTURE_SIZE((uint32_t)title, &w, &h);
    int x = 0x190 - w / 2, two = ((Prize *)self)->count != 1;
    int y = FIELD(int, FIELD(uint32_t, self, 0x4e0), two * 24 + 4) - h / 2;
#define KIND_FRAME(n) ((((Prize *)self)->count != 1) * 3 + (n))
    if (t <= 0x80) {
        uint32_t pic = prize_picture(list, two * 3);
        CALL(Wipe_RippleWide, dst, pic, x, y, t * 2, 3, 0xff, 0);
    } else if (t < 0x100) {
        int u = t - 0x80;
        uint32_t pic = prize_picture(list, two * 3 + 1);
        PUT(pic, x, y);
        pic = prize_picture(list, KIND_FRAME(0));
        DRAW_FADED(dst, pic, x, y, (0x80 - u) * 2, 0, 0);
    } else if (t < 0x200) {
        int u = t - 0x100;
        uint32_t pic = prize_picture(list, two * 3 + 2);
        int pw, ph;
        PICTURE_SIZE(pic, &pw, &ph);
        CALL(Surface_FillRect, title, 0);
        pic = prize_picture(list, 6);
        CALL(Surface_BlitConvert, title, pic, (pw + w) * u / 256 - pw, 0, 0, 0, 0);
        pic = prize_picture(list, KIND_FRAME(2));
        CALL_THIS(VIRTUAL(title, 0x94), title, pic, 0, 0xff, 0, 0xff, 0);
        pic = prize_picture(list, KIND_FRAME(1));
        PUT(pic, x, y);
        CALL_THIS(VIRTUAL(dst, 0xa0), dst, title, x, y, 0, 0, 0);
    } else if (FIELD(int, self, 0x14)) {
        uint32_t pic = prize_picture(list, two * 3 + 1);
        DRAW_FADED(dst, pic, x, y - 50, FIELD(int, self, 0x14) * 4, 0, 0);
    } else {
        uint32_t pic = prize_picture(list, two * 3 + 1);
        PUT(pic, x, y - slide * 50 / 256);
    }

    int column[3] = { 160, 400, 640 };
    for (int k = 0; k < ((Prize *)self)->count; k++) {
        int cx = ((Prize *)self)->count == 1 ? 400 : column[k];
        int now = FIELD(int, self, 0x10), cy = FIELD(int, FIELD(uint32_t, self, 0x4e0), 0x4c);
        int id = FIELD(int, self, 0x20 + k * 4), t1 = now - k * 0x100, t2 = now - k * 0x40;
        if (t2 <= 0x80) continue;
        if (t2 < 0x100) {
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight, alpha = (t2 - 0x80) * 2;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, 0);
            CALL_THIS(VIRTUAL(dst, 0x18), dst, pic, cx - gw / 2, cy - gh / 2, alpha, 0, 0, 0);
        } else if (t1 <= 0x180) {
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, 0);
            PLAIN(pic, cx - gw / 2, cy - gh / 2);
        } else if (t1 <= 0x200) {
            /* the card turns over: the back, then its own face */
            int turn = t1 * 2 - 0x300;
            int gw = CardArt_FullWidth, shown = (EASE(turn) * gw) >> 16;
            int size[2] = { __builtin_abs(shown), CardArt_FullHeight };
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, turn < 0x80 ? 0 : id);
            DRAW_PART(dst, pic, cx - size[0] / 2, cy - size[1] / 2, 0, size);
        } else if (t1 <= 0x300) {
            /* its name comes out from under it */
            int u = t1 - 0x200;
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight, hx, hy;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, id);
            hy = gh / 2;
            hx = gw / 2;
            int left = cx - hx, top = cy - hy;
            PLAIN(pic, left, top);
            pic = prize_picture(list, 8);
            int sw, sh;
            PICTURE_SIZE(pic, &sw, &sh);
            int clip[4] = { left, top, hx + cx, hy + cy };
            pic = prize_picture(list, 8);
            CALL_THIS(VIRTUAL(dst, 0xa0), dst, pic, (gw + sw) * u / 256 - hx - sw + cx, top, 0, 0, clip);
        } else if (FIELD(int, self, 0x14)) {
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight;
            int drop = ((0x10000 - EASE(FIELD(int, self, 0x14) * 2 - 0x80)) * 600) >> 16;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, id);
            PLAIN(pic, cx - gw / 2, drop - gh / 2 + cy - 90);
        } else {
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, id);
            int rise = -(gh / 2) - slide * 90 / 256, top = cy + rise;
            PLAIN(pic, cx - gw / 2, top);
            if ((uint16_t)CALL(Language_Get) != 1)
                CALL_THIS(VIRTUAL(dst, 0x50), dst, self + 0x40 + k * 0xdc, cx, top - 16, 0, 0x100);
        }
    }

    for (int k = 0; k < ((Prize *)self)->count; k++) {
        if (!FIELD(uint32_t, self, 0x2c + k * 4)) continue;
        int t1 = FIELD(int, self, 0x10) - k * 0x100;
        int cx = ((Prize *)self)->count == 1 ? 400 : column[k];
        int cy = FIELD(int, FIELD(uint32_t, self, 0x4e0), 0x4c);
        if (t1 > 0x300 && t1 <= 0x500) {
            /* the "new" mark: comes in from the left, flashes, then shrinks to where it stays */
            uint8_t *mark = self + 0x458;
            int bw, bh, pw, ph, a = t1 & 0xff;
            PICTURE_SIZE((uint32_t)mark, &bw, &bh);
            uint32_t pic = prize_picture(list, 0xb);
            PICTURE_SIZE(pic, &pw, &ph);
            int gone = (0x100 - a) * pw / 256;
            pic = prize_picture(list, 0xb);
            CALL(Surface_BlitConvert, mark, pic, -gone, 0, 0, 0, 0);
            if (pw - gone < bw) {
                pic = prize_picture(list, 0xb);
                CALL(Surface_BlitConvert, mark, pic, pw - gone, 0, 0, 0, 0);
            }
            pic = prize_picture(list, 0xa);
            CALL_THIS(VIRTUAL(mark, 0x94), mark, pic, 0, 0xff, 0, 0xff, 0);
            int size[2] = { bw, bh };
            if (t1 > 0x480) {
                size[0] = (a - 0x40) * bw / 64;
                size[1] = (a - 0x40) * bh / 64;
            }
            int glow = EASE(a - 0x80) >> 8, alpha = 0xff;
            if (t1 > 0x380 && t1 < 0x480) glow = 0xff;
            else if (glow <= 0xff) alpha = glow;
            pic = prize_picture(list, 9);
            CALL_THIS(VIRTUAL(dst, 0x10), dst, pic, cx - size[0] / 2, cy - size[1] / 2, alpha, 0, size, 0);
            DRAW_FADED(dst, (uint32_t)mark, cx - size[0] / 2, cy - size[1] / 2, glow > 0xff ? 0xff : glow, 0, size);
        }
        if (t1 >= 0x280 && t1 < 0x300 && !((t1 - 0x280) % 16)) {
            /* a spark somewhere on the card */
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight;
            uint32_t sx = gw ? (uint32_t)CALL(Random_Next, ADDR(Rand_Twister)) % (uint32_t)gw : 0;
            int at_x = sx - gw / 2 + cx;
            uint32_t sy = gh ? (uint32_t)CALL(Random_Next, ADDR(Rand_Twister)) % (uint32_t)gh : 0;
            int at_y = sy - gh / 2 + cy;
            uint32_t pic = prize_picture(list, 7);
            uint8_t *spark = self + 0x2d4 + (t1 - 0x280) / 16 % 8 * 0x20;
            FIELD(int, spark, 0x10) = at_x;
            FIELD(uint32_t, spark, 0x1c) = pic;
            FIELD(int, spark, 0x14) = at_y;
            FIELD(uint32_t, spark, 0x18) = 0;
            spark[4] = 1;
        }
    }

    if (FIELD(int, self, 0x10) == limit
        && ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED2) || (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM))) {
        if (self[0x3c]) {
            CALL(Sound_Play, 0x10000001, 0);
            FIELD(int, self, 0x10) += 8;
        } else {
            CALL(Prize_SaveCards, self);
            self[0x18] = 0;
        }
    }
    if (!self[0x3c]) return;
    int after = FIELD(int, self, 0x10);
    if (after <= limit) return;
    if (FIELD(int, self, 0x14)) slide = FIELD(int, self, 0x14) * 4;
    else if (after == limit + 0x40) CALL(Prize_PointAtButton, self, 0);

    int mx, my;
    VCALL(Mouse_Object, 4, &mx, &my);
    uint8_t held = VCALL(Mouse_Object, 0xc);
    int place = FIELD(int, FIELD(uint32_t, self, 0x4e0), 0x64);
    int left = place / 1000, top = 600 - (600 - place % 1000) * slide / 256;
    uint32_t pic = prize_picture(list, 0xc);
    PUT(pic, left, top);
    if (slide != 0x100) return;

    int choice = -1;
    for (int k = 0; k < 2; k++) {
        int at = FIELD(int, FIELD(uint32_t, self, 0x4e0), 0x6c + k * 0x10), bw, bh;
        pic = prize_picture(list, 0xd + k * 2);
        PICTURE_SIZE(pic, &bw, &bh);
        int bx = left + at / 1000, by = top + at % 1000;
        if (mx >= bx && mx < bw + left + at / 1000 && my >= by && my < bh + top + at % 1000) {
            pic = prize_picture(list, held + 0xd + k * 2);
            PUT(pic, bx, by);
            if ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_RELEASED2) || (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM))
                choice = k;
        }
    }
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT)) CALL(Prize_PointAtButton, self, 0);
    else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT)) CALL(Prize_PointAtButton, self, 1);
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CANCEL)) choice = 1;
    if (choice == 0) {
        FIELD(int, self, 0x14) = 0x40;
        CALL(Audio_FadeOutMusic, 8);
    } else if (choice == 1) {
        CALL(Prize_SaveCards, self);
        self[0x18] = 0;
    }
}

GAME_FN(0x446de0, THISCALL, uint32_t, Prize_ResetTimers, (Prize *self)) {
    self->time = 0;
    self->leave_time = 0;
    return 0;
}
