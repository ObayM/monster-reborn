/* Card list screen */
#include "../types/asset_list.h"
#include "../types/card_album.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/pointer_glide.h"
#include "../types/transition.h"

/* counts the card kinds the pack data marks, and how many of those have their flag byte set */
GAME_FN(0x47da30, CDECLCALL, uint32_t, CardAlbum_CountCards, (uint32_t *outFlagged, uint32_t *outMatched))
{
    uint32_t matched = 0;
    uint32_t flagged = 0;
    uint8_t *flag = (uint8_t *)ADDR(Trunk_CardFlags);

    for (int32_t kind = 1; flag < (uint8_t *)ADDR(Trunk_CardFlagsEnd); kind++, flag += 2) {
        uint32_t entry = CALL(CardPack_GetEntry, kind);
        uint32_t mask = CALL(CardPack_GetMask);

        if ((uint16_t)(entry & mask) != 0) {
            matched++;
            if (*flag != 0)
                flagged++;
        }
    }

    *outFlagged = flagged;
    *outMatched = matched;
    return (uint32_t)(uintptr_t)outMatched;
}

/* scene list screen init: reset list control, load list/list_scene.txt, clear state fields */
GAME_FN(0x47daa0, THISCALL, uint32_t, CardAlbum_Start, (CardAlbum *self)) {
    uint8_t *game = (uint8_t *)self->game;
    CALL(KeyBindings_IgnoreUntilUpdate, game + 0x410);
    game = (uint8_t *)self->game;
    VCALL(game + 0x248, 0x18);

    ImageList *list = &self->pictures.list;
    CALL(ImageList_LoadGameFile, list, STR(0x5ec700, "list/list_scene.txt"));

    int32_t i = 0;
    int32_t count = (int32_t)VCALL(list, 0x24);
    while (i < count) {
        VCALL(list, 0x8, i, -1);
        i++;
        count = (int32_t)VCALL(list, 0x24);
    }

    self->still_frames = 0;
    self->sparkle_time = 0;
    self->pointed = -9;
    self->opening = 0;
    self->page = -1;
    CALL(CardAlbum_SetPage, self, 0, 1);

    uint8_t *names = (uint8_t *)self->pictures.list.names;
    self->grid_x = FIELD(int32_t, names, 0x4c) / 1000;
    self->grid_y = FIELD(int32_t, names, 0x4c) % 1000;

    CALL(Save_Reload);
    GAME_VAR(uint8_t, 0xa53ccd) |= 0x40;
    self->has_older = CALL(Trunk_HasOlderCards) != 0;
    self->filter = 0;
    CALL(CardAlbum_BuildList, self);
    return CALL(Sound_Play, 0x20000003, 0xf);
}

/* builds the sorted list of card ids matching the filter mask, counting entries and pages of 50 */
GAME_FN(0x47dbb0, THISCALL, uint32_t, CardAlbum_BuildList, (CardAlbum *self)) {
    uint32_t mask;
    int32_t off = 0;

    if (self->filter == 0) {
        mask = CALL(CardPack_GetMask);
    } else {
        mask = CALL(CardPack_GetMaskUpTo);
    }
    self->count = 0;
    for (int32_t id = 1; id <= 0x45a; id++) {
        if ((CALL(CardPack_GetEntry, id) & mask) & 0xffff) {
            self->count++;
        }
    }
    self->page_count = (self->count + 49) / 50;
    CALL(AutoArray_Allocate, &self->cards_vtbl, self->count);
    self->owned_count = 0;
    for (int32_t id = 1; id <= 0x45a; id++) {
        if ((CALL(CardPack_GetEntry, id) & mask) & 0xffff) {
            uint32_t cards = (uint32_t)self->cards;
            off += 4;
            FIELD(int32_t, cards, off - 4) = id;
            self->owned_count = self->owned_count + (GAME_VAR(uint8_t, ADDR(Trunk_CardFlags) + 2 * (id - 1)) != 0 ? 1 : 0);
        }
    }
    return CALL(Qsort_Sort, self->cards, self->count, 4, AT_Card_CompareOrder);
}

/* orders two card ids by their sort rank */
GAME_FN(0x47dcb0, CDECLCALL, uint32_t, Card_CompareOrder, (const uint32_t *a, const uint32_t *b)) {
    uint32_t rank_a = CALL(Card_SortRank, *a) & 0xffff;
    uint32_t rank_b = CALL(Card_SortRank, *b) & 0xffff;
    return rank_a - rank_b;
}

/* the box Mutex_Construct fills in; its last field points at the title string shown while waiting */
typedef struct WaitBox {
    uint32_t f0;                /* 0x00 */
    uint32_t f4;                /* 0x04 */
    String *title;              /* 0x08 */
} WaitBox;
_Static_assert(offsetof(WaitBox, title) == 8, "WaitBox.title");

/* Reloads the trunk but keeps which cards were already looked at. */
GAME_FN(0x47dce0, CDECLCALL, uint32_t, CardAlbum_ReloadTrunk, (void)) {
    uint16_t seen[1115];
    uint16_t *cards = &Trunk_Cards;
    WaitBox box;
    String title;
    uint32_t len;
    uint32_t ok;
    uint32_t allocbyte;
    int32_t off;

    for (off = 0; off < 1115; off++) {
        seen[off] = cards[off];
    }

    CALL(Mutex_Construct, &box);

    /* the byte of MSVC's empty std::allocator: whatever earlier calls left in that stack slot */
    allocbyte = (uint32_t)ORIG_STACK(uint8_t, 0x13);

    title.alloc = (uint8_t)allocbyte;
    title.text = NULL;
    title.length = 0;
    title.room = 0;
    box.title = &title;

    len = 0;
    while (((const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!"))[len] != '\0') {
        len++;
    }

    ok = CALL(String_Reserve, &title, len, 1u);
    if ((ok & 0xffu) != 0) {
        uint8_t *dst = (uint8_t *)title.text;
        const char *src = (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!");
        uint32_t i;
        for (i = 0; i < len; i++) {
            dst[i] = (uint8_t)src[i];
        }
        title.length = len;
        dst[len] = 0;
    }

    CALL(Mutex_CreateAndWait, &box, allocbyte, title.text, title.length, title.room);

    CALL(Save_Reload);

    for (off = 0; off < 0x8b6; off += 2) {
        if ((seen[off >> 1] & 0x4000u) != 0) {
            cards[off >> 1] |= 0x4000u;
        }
    }

    CALL_CDECL(0x5be090);
    CALL_THIS(0x54d660, &box);
    return CALL(Mutex_Destruct, &box);
}

/* checks whether point (x, y) lies inside a rectangle derived from entry `idx` */
GAME_FN(0x47ddc0, THISCALL, uint8_t, CardAlbum_IsInButton, (CardAlbum *self, int32_t x, int32_t y, int32_t idx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    Layout *pictures = &self->pictures;
    uint32_t *names = (uint32_t *)pictures->list.names;
    int32_t packed = (int32_t)names[idx * 2 + 1];
    void *ref_object = pictures->list.ref.obj;

    FIELD(uint32_t, frame, 0x1c) = (uint32_t)idx;
    VCALL(ref_object, 0, frame + 0x1c);
    idx = FIELD(int32_t, frame, 0x1c);

    VCALL(pictures, 8, idx, -1);
    uint32_t *picture_flags = FIELD(uint32_t *, pictures, 0x28);
    picture_flags[idx] = 0;

    OwnedPtr *images = (OwnedPtr *)pictures->list.images.first;
    /* the size call answers through those two slots */
    VCALL(images[idx].ptr, SURFACE_GET_SIZE, frame + 8, frame + 0xc);

    int32_t left = packed / 1000;
    if (x < left) return 0;
    int32_t right = left + FIELD(int32_t, frame, 8);
    if (x >= right) return 0;

    int32_t top = packed % 1000;
    if (y < top) return 0;
    int32_t bottom = top + FIELD(int32_t, frame, 0xc);
    if (y >= bottom) return 0;
    return 1;
}

/* works out which button or card on the page the pointer is over, into self->pointed;
 * after it rests on a card for a moment, that card is shown in the detail panel */
GAME_FN(0x47de80, THISCALL, uint32_t, CardAlbum_UpdatePointed, (CardAlbum *self)) {
    PointerGlide *pointer = GAME_VAR(PointerGlide *, ADDR(Pointer_Object));
    uint8_t *fr = (uint8_t *)guest_frame();
    int32_t *px = (int32_t *)(fr + 0x10);
    int32_t *py = (int32_t *)(fr + 0x14);
    uint32_t hit;

    if (pointer->moving == 0) {
        uint8_t *mouse_source = (uint8_t *)(self->game + 0x248);
        VCALL(mouse_source, 4, px, py);
    } else {
        *px = pointer->from_x + pointer->dx;
        *py = pointer->from_y + pointer->dy;
    }

    int32_t x = *px;
    int32_t y = *py;

    if (x == self->last_mouse_x && y == self->last_mouse_y) {
        int32_t frames = self->still_frames;
        self->still_frames = frames + 1;
        if (frames == 3) {
            int32_t grid_place = self->pointed;
            if (grid_place >= 0 && grid_place < 50) {
                int32_t card_index = grid_place + self->page * 50;
                if (card_index >= 0 && card_index < self->count) {
                    uint32_t card = self->cards[card_index];
                    if (GAME_VAR(uint8_t, ADDR(Trunk_Cards) + card * 2) == 0) card = 0;
                    VCALL(&self->card_info, CARDINFO_SET_CARD, card);
                    x = *px;
                    y = *py;
                }
            }
        }
    } else {
        self->still_frames = 0;
    }

    self->last_mouse_x = x;
    self->last_mouse_y = y;
    self->pointed = (int32_t)0xfffffff7;

    if (self->has_older) {
        hit = CALL(CardAlbum_IsInButton, self, x, y, 0xd);
        if ((uint8_t)hit) {
            self->pointed = ALBUM_NEWEST;
            return hit;
        }
        hit = CALL(CardAlbum_IsInButton, self, x, y, 0x10);
        if ((uint8_t)hit) {
            self->pointed = ALBUM_ALL;
            return hit;
        }
    }

    hit = CALL(CardAlbum_IsInButton, self, x, y, 1);
    if ((uint8_t)hit) {
        self->pointed = ALBUM_BACK;
        return hit;
    }
    hit = CALL(CardAlbum_IsInButton, self, x, y, 1);
    if ((uint8_t)hit) {
        self->pointed = ALBUM_BACK;
        return hit;
    }
    hit = CALL(CardAlbum_IsInButton, self, x, y, 5);
    if ((uint8_t)hit) {
        self->pointed = ALBUM_PREVIOUS;
        return hit;
    }
    hit = CALL(CardAlbum_IsInButton, self, x, y, 7);
    if ((uint8_t)hit) {
        self->pointed = ALBUM_NEXT;
        return hit;
    }

    x = *px;
    y = *py;

    /* a 10 by 5 grid of card thumbnails, 55 x 87 pixels to a cell */
    int32_t dx = x - self->grid_x;
    int32_t dy = y - self->grid_y;
    if (dx < 0 || dy < 0) return hit;

    int32_t column = dx / 55;
    int32_t row = dy / 87;
    if (column < 0 || column >= 10 || row < 0 || row >= 5) return 0;
    if (dx % 55 >= CardArt_MiniWidth) return (uint32_t)column;
    if (dy % 87 >= CardArt_MiniHeight) return (uint32_t)row;

    hit = (uint32_t)(column + row * 10);
    self->pointed = (int32_t)hit;
    return hit;
}

/* moves the pointer onto one of the pictures of the list scene; the layout's name table
 * stores each picture's place packed behind its file name as x * 1000 + y */
GAME_FN(0x47e0f0, THISCALL, uint32_t, CardAlbum_PointAtButton, (CardAlbum *self, uint32_t button)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index_slot = (uint32_t *)(frame + 0x14);
    int32_t *width_out = (int32_t *)(frame + 0x8);
    int32_t *height_out = (int32_t *)(frame + 0xc);

    uint8_t *name_table = (uint8_t *)self->pictures.list.names;
    int32_t packed = FIELD(int32_t, name_table, button * 8 + 4);

    /* the shared list object turns the button number into an index into its arrays */
    uint8_t *shared = (uint8_t *)self->pictures.list.ref.obj;
    *index_slot = button;
    VCALL(shared, 0, index_slot);
    uint32_t index = *index_slot;

    VCALL(&self->pictures, 8, index, 0xffffffffu);

    uint8_t *array = FIELD(uint8_t *, &self->pictures, 0x28);
    FIELD(uint32_t, array, index * 4) = 0;

    uint8_t *entry_table = FIELD(uint8_t *, &self->pictures, 0x60);
    uint8_t *picture = FIELD(uint8_t *, entry_table, index * 8 + 4);
    VCALL(picture, SURFACE_GET_SIZE, width_out, height_out);
    int32_t width = *width_out;
    int32_t height = *height_out;

    int32_t x = packed / 1000 + width / 2;
    int32_t y = packed % 1000 + height / 2;

    uint32_t height_negative = (height < 0) ? 0xffffffffu : 0u;
    return CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, height_negative, (uint32_t)x, (uint32_t)y);
}

/* moves the pointer to a grid card, or to a button for the special indices */
GAME_FN(0x47e1a0, THISCALL, void, CardAlbum_PointAt, (CardAlbum *self, int32_t idx)) {
    if (self->has_older && idx == ALBUM_NEWEST) {
        CALL(CardAlbum_PointAtButton, self, 13);
        return;
    }
    if (self->has_older && idx == ALBUM_ALL) {
        CALL(CardAlbum_PointAtButton, self, 16);
        return;
    }
    if (idx < 0) {
        CALL(CardAlbum_PointAtButton, self, 1);
        return;
    }
    if (idx < ALBUM_PREVIOUS) {
        int32_t x = (idx % 10) * 55 + self->grid_x + CardArt_MiniWidth / 2;
        int32_t y = (idx / 10) * 87 + self->grid_y + CardArt_MiniHeight / 2;
        CALL_THIS(AT_PointerGlide_StartIfKeysUsed, Pointer_Object, x, y);
        return;
    }
    if (idx == ALBUM_PREVIOUS) {
        CALL(CardAlbum_PointAtButton, self, 5);
        return;
    }
    if (idx == ALBUM_NEXT)
        CALL(CardAlbum_PointAtButton, self, 7);
}

/* moves the album's selection with the arrow keys */
GAME_FN(0x47e280, THISCALL, void, CardAlbum_HandleKeys, (CardAlbum *self)) {
#define PRESSED(action) ((uint8_t)CALL(Keys_IsPressed, Keys_Object, (action)))
#define POINT_AT(index) CALL(CardAlbum_PointAt, self, (uint32_t)(index))
    int32_t sel = self->pointed;
    if (sel == ALBUM_NEWEST) {
        if (PRESSED(KEY_LEFT)) POINT_AT(ALBUM_NEXT);
        if (PRESSED(KEY_UP)) POINT_AT(49);
        return;
    }
    if (sel == ALBUM_ALL) {
        if (PRESSED(KEY_RIGHT)) POINT_AT(ALBUM_PREVIOUS);
        if (PRESSED(KEY_UP)) POINT_AT(40);
        return;
    }
    if (sel < 0) {
        if (PRESSED(KEY_RIGHT)) POINT_AT(ALBUM_BACK);
        if (PRESSED(KEY_UP)) POINT_AT(ALBUM_BACK);
        if (PRESSED(KEY_DOWN)) POINT_AT(9);
        return;
    }
    if (sel < ALBUM_PREVIOUS) {
        if (PRESSED(KEY_LEFT)) sel--;
        if (PRESSED(KEY_RIGHT)) sel++;
        if (PRESSED(KEY_UP)) sel -= 10;
        if (PRESSED(KEY_DOWN)) sel += 10;
        if (sel < 0)
            sel = ALBUM_BACK;
        else if (sel >= ALBUM_PREVIOUS)
            sel = (sel % 10 >= 5) + ALBUM_PREVIOUS;
        if (sel == self->pointed) return;
        POINT_AT(sel);
        return;
    }
    if (sel == ALBUM_NEXT) {
        if (PRESSED(KEY_LEFT)) POINT_AT(ALBUM_PREVIOUS);
        if (PRESSED(KEY_RIGHT)) POINT_AT(ALBUM_NEWEST);
    } else {
        if (PRESSED(KEY_LEFT)) POINT_AT(ALBUM_ALL);
        if (PRESSED(KEY_RIGHT)) POINT_AT(ALBUM_NEXT);
    }
    if (PRESSED(KEY_UP)) {
        int32_t cur = self->pointed;
        POINT_AT(ALBUM_PREVIOUS - (cur != ALBUM_PREVIOUS ? 1 : 10));
    }
#undef PRESSED
#undef POINT_AT
}

/* draws the animated "new" mark on the grid cell of a card, growing and shrinking */
GAME_FN(0x47e490, THISCALL, uint32_t, CardAlbum_DrawNewMark, (CardAlbum *self, Surface *dest, int32_t index)) {
    int32_t column = index % 10;
    int32_t row = index / 10;

    uint32_t scale = 0x100;
    uint32_t time = (Game_FrameCount * 4) & 0xff;
    if (time < 0x40)
        scale = EASE(time * 2 - 0x80) >> 8;
    else if (time > 0xc0)
        scale = EASE(time * 2 + 0x80) >> 8;

    int32_t cell_width = CardArt_MiniWidth;
    int32_t cell_height = CardArt_MiniHeight;
    Layout *pictures = &self->pictures;

    int slot = 0xa;
    uint32_t strip = picture(pictures, &slot);
    int32_t width;
    VCALL(strip, SURFACE_GET_SIZE, &width, &index);   /* the height comes back in index */

    int32_t frames = FIELD(int32_t, pictures->list.names, 0x54);
    index /= frames;
    uint32_t frame = (Game_FrameCount >> 2) % (uint32_t)frames;
    struct rect part = { 0, frame * (uint32_t)index, width, (frame + 1) * (uint32_t)index };

    int plain = scale == 0x100;
    slot = 0xa;
    strip = picture(pictures, &slot);

    uint32_t y = self->grid_y + cell_height / 2 + (uint32_t)row * 87 - index / 2;
    uint32_t x = self->grid_x + cell_width / 2 - width / 2 + (uint32_t)column * 55;
    if (plain)
        return VCALL(dest, SURFACE_COPY_KEYED, strip, x, y, &part, 0, 0);
    return VCALL(dest, 0x10, strip, x, y, scale, &part, 0, 0);
}

/* ImageList_Get written out: has the picture loaded and notes that it was just used */
static inline Surface *Layout_Picture(Layout *layout, int32_t *index) {
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
    return ((OwnedPtr *)layout->list.images.first)[*index].ptr;
}

/* draws the fifty cards of the album page (sliding to the new one while slide runs),
 * marks the card under the pointer and cards not seen yet, then advances the slide */
GAME_FN(0x47e750, THISCALL, void, CardAlbum_DrawCards, (CardAlbum *self, Surface *dest)) {
    int32_t previous_page = self->previous_page;
    uint8_t *trunk = (uint8_t *)&Trunk_Cards;
    /* sweep_x and sweep_y are the card's distance across and down the page for the wipe */
    int32_t row = 0, row_place = 0, row_y = 0, sweep_y = 0;
    for (;;) {
        int32_t col = 0, col_x = 0, sweep_x = 0;
        do {
            int32_t slide = self->slide;
            int32_t sweep;
            if (slide < 0)
                sweep = slide - (sweep_x + sweep_y) / 320 + 0x100;
            else
                sweep = (sweep_x - sweep_y - 0xb640) / 320 - slide + 0x100;

            /* above the sweep line the new page shows, below it the old one */
            int32_t page;
            if (sweep > 0x40) {
                sweep = 0x40;
                page = self->page;
            } else if (sweep < 0) {
                sweep = 0;
                page = previous_page;
            } else if (sweep >= 0x20) {
                page = self->page;
            } else {
                page = previous_page;
            }
            int32_t index = (page + row + page * 4) * 10 + col;
            if (sweep > 0x20) {
                int32_t old_index = (previous_page + row + previous_page * 4) * 10 + col;
                if (old_index >= 0 && old_index < self->count) {
                    Layout *list = CardArt_MiniList;
                    VCALL(list, ASSETLIST_UNLOAD, self->cards[old_index]);
                }
            }

            if (index >= 0 && index < self->count) {
                int32_t card = self->cards[index];
                if (trunk[card * 2] == 0)
                    card = 0;
                int32_t width = CardArt_MiniWidth;
                int32_t height = CardArt_MiniHeight;
                int32_t center_x = col_x + width / 2 + self->grid_x;
                int32_t center_y = row_y + height / 2 + self->grid_y;

                if (sweep % 0x40 != 0) {
                    /* half turned: squeezed and lifted */
                    struct { int32_t width, height; } size;
                    int32_t turned = (Math_Cosines[(sweep * 4) & 0x1ff] * width) >> 16;
                    size.width = (turned ^ (turned >> 31)) - (turned >> 31);
                    size.height = CardArt_MiniHeight;
                    center_y -= (Math_Cosines[(sweep * 4 - 0x80) & 0x1ff] * 32) >> 16;
                    Surface *picture = Layout_Picture(CardArt_MiniList, &card);
                    VCALL(dest, SURFACE_DRAW, picture, center_x - size.width / 2, center_y - size.height / 2, 0, &size, 0);
                } else {
                    int32_t number = card;
                    Surface *picture = Layout_Picture(CardArt_MiniList, &number);
                    int32_t x = center_x - width / 2;
                    int32_t y = center_y - height / 2;
                    VCALL(dest, SURFACE_DRAW, picture, x, y, 0, 0, 0);

                    int32_t place = row_place + col;
                    if (self->pointed == place) {
                        number = card;
                        picture = Layout_Picture(CardArt_MiniList, &number);
                        VCALL(dest, SURFACE_ADD_MIX, picture, x, y, 0x40, 0, 0, 0);

                        number = 9;
                        picture = Layout_Picture(&self->pictures, &number);
                        VCALL(dest, SURFACE_COPY_KEYED, picture, col_x + self->grid_x - 4, row_y + self->grid_y - 4,
                              0, 0, 0);
                    }
                    if ((trunk[card * 2 + 1] & 0x40) == 0)
                        CALL_FAST(AT_CardAlbum_DrawNewMark, self, dest, dest, place);
                }
            }
            sweep_x += 0x1440;
            col++;
            col_x += 0x37;
        } while (sweep_x < 0xca80);
        sweep_y += 0x780;
        row++;
        row_y += 0x57;
        row_place += 10;
        if (sweep_y >= 0x2580)
            break;
    }

    int32_t slide = self->slide;
    int32_t direction = slide > 0 ? 1 : (slide >= 0) - 1;
    int32_t moved = slide + (-direction << 3);
    self->slide = moved;
    if (moved == 0 && self->page < 0) {
        self->filter = !self->filter;
        CALL(CardAlbum_BuildList, self);
        CALL(CardAlbum_SetPage, self, 0, 1);
    }
}

/* the slots of the original frame that the arrow pictures are looked up in */
typedef struct ArrowFrame {
    uint32_t unused_00;
    uint32_t left_slot;
    int32_t left_position;
    uint32_t unused_0c;
    uint32_t right_slot;    /* holds the target's vtable while the left arrow is drawn */
} ArrowFrame;

/* draws the two page arrows where the scene layout puts them, each packed there as x * 1000 + y */
GAME_FN(0x47ebf0, THISCALL, void, CardAlbum_DrawPageArrows, (CardAlbum *self, uint32_t dest)) {
    if (!self->has_older)
        return;

    ArrowFrame *frame = (ArrowFrame *)(uintptr_t)guest_frame();
    Layout *pictures = &self->pictures;

    uint32_t look = self->filter == 0 ? 2 : self->pointed == ALBUM_NEWEST;
    int32_t position = FIELD(int32_t, pictures->list.names, look * 8 + 0x6c);
    frame->left_slot = look + 13;
    frame->left_position = position;
    VCALL(pictures->list.ref.obj, 0, &frame->left_slot);
    VCALL(pictures, 8, frame->left_slot, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[frame->left_slot] = 0;
    frame->right_slot = FIELD(uint32_t, dest, 0);
    CALL_THIS(FIELD(uint32_t, frame->right_slot, SURFACE_DRAW), dest,
              ((OwnedPtr *)pictures->list.images.first)[frame->left_slot].ptr,
              position / 1000, position % 1000, 0, 0, 0);

    look = self->filter != 0 ? 2 : self->pointed == ALBUM_ALL;
    uint32_t entry = look + 16;
    uint8_t *names = (uint8_t *)pictures->list.names;
    frame->right_slot = entry;
    position = FIELD(int32_t, names, entry * 8 + 4);
    VCALL(pictures->list.ref.obj, 0, &frame->right_slot);
    VCALL(pictures, 8, frame->right_slot, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[frame->right_slot] = 0;
    VCALL(dest, SURFACE_DRAW, ((OwnedPtr *)pictures->list.images.first)[frame->right_slot].ptr,
          position / 1000, position % 1000, 0, 0, 0);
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

/* draws the album's page arrows, the sparkle over the newest card and the page numbers */
GAME_FN(0x47ed50, THISCALL, uint32_t, CardAlbum_DrawDecorations, (CardAlbum *self, Surface *target)) {
    /* which extra picture the sparkle shows in each step of its 32 step cycle, 0 for none */
    int32_t sparkle[32] = {
        0, 0, 0, 0, 0, 0, 0, 0,
        2, 2, 0, 1, 0, 1, 0, 1,
        1, 0, 1, 0, 1, 0, 1, 0,
        2, 2, 2, 2, 0, 2, 1, 2
    };
    Layout *layout = &self->pictures;

    self->sparkle_time++;
    if ((uint8_t)self->sparkle_time == 0x10) {
        uint32_t roll_a = CALL(Random_Next, Rand_Twister);
        uint32_t roll_b = CALL(Random_Next, Rand_Twister);
        self->sparkle_time += ((roll_a & 3) << 8) + (roll_b & 0x7f);
    }
    int32_t time = self->sparkle_time;
    int32_t entry = 0;
    if ((time & 0xff) < 0x10) {
        int32_t step = ((time >> 1) & 0x7f) + (((time + ((time >> 31) & 0xff)) >> 8) & 3) * 8;
        if (sparkle[step] != 0)
            entry = sparkle[step] + 0x12;
    }

    /* the list file gives a position with each name, x * 1000 + y */
    struct { int32_t picture, x, alpha, y; } draw;
    draw.picture = entry;
    draw.alpha = entry;
    int32_t position = ((AssetList *)layout)->entries[entry].priority;
    Layout_Load(layout, &draw.picture);
    draw.y = position % 1000;
    draw.x = position / 1000;
    VCALL(target, SURFACE_DRAW, Layout_Image(layout, draw.picture), position / 1000, position % 1000, 0, 0, 0);

    if (draw.alpha == 0) {
        draw.alpha = 0xff;
        int32_t wave = (EASE((int32_t)Game_FrameCount * 8 - 0x80) >> 9) + 0x80;
        if (wave <= 0xff)
            draw.alpha = wave;
        draw.picture = 0x13;
        Layout_Load(layout, &draw.picture);
        VCALL(target, 0x18, Layout_Image(layout, draw.picture), draw.x, draw.y, draw.alpha, 0, 0, 0);
    }

    int32_t pointed = self->pointed;
    draw.alpha = ((AssetList *)layout)->entries[1].priority;
    draw.picture = (pointed == ALBUM_BACK) + 1;
    Layout_Load(layout, &draw.picture);
    VCALL(target, SURFACE_DRAW, Layout_Image(layout, draw.picture), draw.alpha / 1000, draw.alpha % 1000, 0, 0, 0);

    if (self->pointed == ALBUM_PREVIOUS && self->page > 0) {
        position = ((AssetList *)layout)->entries[5].priority;
        GameMouse *mouse = Mouse_Object;
        draw.x = position;
        draw.picture = (VCALL(mouse, 0xc) & 0xff) + 5;
        Layout_Load(layout, &draw.picture);
        int32_t x = draw.x / 1000;
        draw.x = target->vtbl;
        VCALL(target, SURFACE_COPY_KEYED, Layout_Image(layout, draw.picture), x, position % 1000, 0, 0, 0);
    }

    if (self->pointed == ALBUM_NEXT && self->page < self->page_count - 1) {
        position = ((AssetList *)layout)->entries[7].priority;
        GameMouse *mouse = Mouse_Object;
        draw.x = position;
        draw.picture = (VCALL(mouse, 0xc) & 0xff) + 7;
        Layout_Load(layout, &draw.picture);
        int32_t x = draw.x / 1000;
        draw.x = target->vtbl;
        VCALL(target, SURFACE_COPY_KEYED, Layout_Image(layout, draw.picture), x, position % 1000, 0, 0, 0);
    }

    /* the strip of digit pictures for the two numbers, then the page and the card count */
    draw.picture = 3;
    Layout_Load(layout, &draw.picture);
    Surface *digits = Layout_Image(layout, draw.picture);
    self->digits.columns = 10;
    self->digits.glyphs = digits;

    int32_t page_position = ((AssetList *)layout)->entries[3].priority;
    int32_t page = self->page;
    if (page < 0)
        page = self->previous_page;
    CALL(NumberFont_DrawCentered, &self->digits, target, page_position / 1000, page_position % 1000, page + 1, 0, 0);

    int32_t count_position = ((AssetList *)layout)->entries[4].priority;
    int32_t page_count = self->page_count;
    return CALL(NumberFont_DrawCentered, &self->digits, target, count_position / 1000, count_position % 1000,
                page_count, 0, 0);
}

/* draws the album's counter: how many cards are owned out of all, or every other 64 frames the percentage */
GAME_FN(0x47f240, THISCALL, uint32_t, CardAlbum_DrawCounter, (CardAlbum *self, uint32_t arg)) {
    NumberFont *font = &self->digits;
    Layout *pictures = &self->pictures;
    uint32_t x, slot, height, strip, width;
    struct rect part;

    /* picture() written out: the original sets the next slot in the middle of it */
    x = 0xb;            /* first the slot of the digit strip, the original has both in one local */
    VCALL(pictures->list.ref.obj, 0, &x);
    VCALL(pictures, 8, x, 0xffffffff);
    slot = 0xc;
    FIELD(uint32_t *, pictures, 0x28)[x] = 0;
    strip = (uint32_t)((OwnedPtr *)pictures->list.images.first)[(int)x].ptr;
    FIELD(uint32_t, font, 8) = 10;
    FIELD(uint32_t, font, 4) = strip;

    int32_t position = FIELD(int32_t, pictures->list.names, 0x5c);
    int32_t widths = FIELD(int32_t, pictures->list.names, 0x64);
    x = position / 1000;
    int32_t y = position % 1000;
    int32_t part_width = widths / 10000;
    int32_t middle_width = (widths / 100) % 100;
    int32_t last_width = widths % 100;

    uint32_t sheet = picture(pictures, (int *)&slot);
    VCALL(sheet, SURFACE_GET_SIZE, &width, &height);
    int32_t digit_height = CALL(NumberFont_GetHeight, font);
    int32_t text_y = -(((int32_t)height - digit_height) / 2);

    uint32_t target = arg;
    if (Game_FrameCount & 0x40) {
        int32_t end = CALL_FAST(AT_NumberFont_Draw, font, target, target, x, y, self->count, 0, 0);
        x = end - part_width;
        WIN32(SetRect, &part, 0, 0, part_width, height);
        slot = 0xc;
        sheet = picture(pictures, (int *)&slot);
        VCALL(target, SURFACE_COPY_KEYED, sheet, x, text_y + y, &part, 0, 0);
        return CALL_FAST(AT_NumberFont_Draw, font, target, target, x, y, self->owned_count, 0, 0);
    }

    int32_t percent_tenths = (int32_t)((uint32_t)self->owned_count * 1000u) / self->count;
    x -= last_width;
    int32_t left = middle_width + part_width;
    int32_t right = last_width + middle_width + part_width;
    WIN32(SetRect, &part, left, 0, right, height);
    slot = 0xc;
    sheet = picture(pictures, (int *)&slot);
    text_y += y;
    VCALL(target, SURFACE_COPY_KEYED, sheet, x, text_y, &part, 0, 0);
    int32_t end = CALL_FAST(AT_NumberFont_Draw, font, x, target, x, y, percent_tenths % 10, 0, 0);
    x = end - middle_width;
    WIN32(SetRect, &part, part_width, 0, left, height);
    arg = 0xc;      /* the last lookup uses the argument's slot */
    sheet = picture(pictures, (int *)&arg);
    VCALL(target, SURFACE_COPY_KEYED, sheet, x, text_y, &part, 0, 0);
    return CALL_FAST(AT_NumberFont_Draw, font, percent_tenths / 10, target, x, y, percent_tenths / 10, 0, 0);
}

/* opens the album one frame's worth: sets the opening animation going, points at the next page arrow and draws everything once */
GAME_FN(0x47f5c0, THISCALL, uint32_t, CardAlbum_FirstFrame, (CardAlbum *self, uint32_t arg)) {
    self->opening = 0x100;
    CALL(CardAlbum_PointAt, self, ALBUM_NEXT);
    CALL(ScreenObject_UpdateAll, 1);
    CALL(ScreenObject_DrawAll, arg, 1);
    CALL(CardAlbum_DrawPageArrows, self, arg);
    CALL(CardAlbum_DrawDecorations, self, arg);
    CALL(CardAlbum_DrawCards, self, arg);
    return CALL(CardAlbum_DrawCounter, self, arg);
}

/* remembers the previous page and starts a slide of 0x100 or -0x100 towards the new one */
GAME_FN(0x47f610, THISCALL, void, CardAlbum_SetPage, (CardAlbum *self, uint32_t page, uint32_t flag)) {
    self->previous_page = self->page;
    self->page = page;
    self->slide = (uint8_t)flag != 0 ? 0x100 : -0x100;
}

static __attribute__((noinline)) uint32_t ZeroOf(uint32_t x) {
    volatile uint32_t t = x;
    return t - x;
}

/* reacts to a click on the trunk screen: switch the filter, turn a page, or show the pointed card */
GAME_FN(0x47f650, THISCALL, uint8_t, CardAlbum_Click, (CardAlbum *self)) {
    if (self->slide != 0)
        return 0;

    if (self->filter != 0 && self->pointed == ALBUM_NEWEST) {
        CALL(CardAlbum_SetPage, self, 0xffffffffu, 1u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
    }
    if (self->filter == 0 && self->pointed == ALBUM_ALL) {
        CALL(CardAlbum_SetPage, self, 0xffffffffu, 1u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
    }

    int32_t pointed = self->pointed;
    if (pointed == ALBUM_BACK) {
        (void)CALL(Sound_Play, 0x10000001u, 0);
        return 1;
    }

    if (pointed >= 0 && pointed < 50) {
        uint32_t index = (uint32_t)pointed + (uint32_t)self->page * 50u;
        if ((int32_t)index < 0 || (int32_t)index >= self->count)
            return 0;
        int32_t card = self->cards[index];
        uint16_t *flags = (uint16_t *)(uintptr_t)(ADDR(Trunk_Cards) + (uint32_t)card * 2u);
        if (*(volatile uint8_t *)flags == 0)
            return 0;
        VCALL(&self->card_info, CARDINFO_SET_CARD, card);
        uint16_t bits = *flags;
        if ((bits & 0x4000u) == 0)
            *flags = bits | 0x4000u;
        return 0;
    }

    if (pointed == ALBUM_PREVIOUS) {
        int32_t page = self->page;
        if (page <= 0)
            return 0;
        uint32_t new_page = (uint32_t)(page - 1);
        CALL(CardAlbum_SetPage, self, new_page, 0u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
        (void)ZeroOf(new_page);
        return 0;
    }

    if (pointed == ALBUM_NEXT) {
        int32_t page = self->page;
        if (page >= self->page_count - 1)
            return 0;
        uint32_t new_page = (uint32_t)(page + 1);
        CALL(CardAlbum_SetPage, self, new_page, 1u);
        (void)CALL(Sound_Play, 0x10000001u, 0);
        (void)ZeroOf(new_page);
        return 0;
    }

    return 0;
}

/* one frame of the album: input, drawing, and on confirm or cancel the switch to the trunk view */
GAME_FN(0x47f790, THISCALL, uint32_t, CardAlbum_Update, (CardAlbum *self, uint32_t arg)) {
    if (self->opening < 0x100) {
        return CALL(CardAlbum_FirstFrame, self, arg);
    }
    CALL(CardAlbum_UpdatePointed, self);
    CALL(CardAlbum_HandleKeys, self);
    CALL(ScreenObject_UpdateAll, 1);

    uint32_t clicked = 0;
    if (CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) & 0xff) {
        clicked = CALL(CardAlbum_Click, self) & 0xff;
    } else if (VCALL(Mouse_Object, MOUSE_IS_RELEASED2) & 0xff) {
        clicked = CALL(CardAlbum_Click, self) & 0xff;
    }

    CALL(ScreenObject_DrawAll, arg, 1);
    CALL(CardAlbum_DrawPageArrows, self, arg);
    CALL(CardAlbum_DrawDecorations, self, arg);
    CALL(CardAlbum_DrawCards, self, arg);
    CALL(CardAlbum_DrawCounter, self, arg);

    if (clicked == 0) {
        uint32_t pressed = CALL(Keys_IsPressed, self->game + 0x410, KEY_CANCEL);
        if ((pressed & 0xff) == 0) {
            return pressed;
        }
    }
    CALL(CardAlbum_ReloadTrunk);

    Transition *transition = (Transition *)(self->game + 0x38c);
    SharedRef *ref = &transition->pictures[1];
    if (ref->obj == NULL) {
        uint32_t surface = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, ref->vtbl, 4), ref);
        if (surface != 0) {
            ref->obj = (void *)surface;
            ref->next = ref;
            ref->prev = ref;
        }
        Surface *picture = (Surface *)ref->obj;
        VCALL(picture, SURFACE_CREATE_CLEARED, 0x320, 0x258, 0);
        picture = (Surface *)ref->obj;
        picture->keep_pixels = 1;
    }
    Surface *picture = (Surface *)ref->obj;
    VCALL(picture, SURFACE_DRAW, arg, 0, 0, 0, 0, 0);
    CALL(Transition_Start, self->game + 0x38c, 0x13, 0x10, 0, 0x100);

    uint32_t object = FIELD(uint32_t, self, 4);
    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, object, 0), 0), object, 2);
}
