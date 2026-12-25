/* The screen that connects two players */
#include "../types/asset_list.h"
#include "../types/lan_screen.h"
#include "../pictures.h"
#include "../types/registry.h"
#include "../types/stage.h"
#include "../types/surface.h"
#include "../types/text_input.h"

GAME_EMPTY_INIT(0x41ff20, LanScreen_StaticInit)

static uint32_t Text_Length(const uint8_t *s) {
    uint32_t n = 0;
    while (s[n] != 0) n++;
    return n;
}

static void Text_Copy(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

static void Text_CopyAll(uint8_t *dst, const uint8_t *src) {
    for (;;) {
        uint8_t c = *src++;
        *dst++ = c;
        if (c == 0) break;
    }
}

/* Reads the player name, host name and port from the registry, with fallbacks. */
GAME_FN(0x41ff50, THISCALL, uint32_t, LanScreen_LoadSettings, (LanScreen *screen)) {
    uint32_t registry = (uint32_t)Registry_Instance;
    uint8_t user_name[256];
    uint8_t alloc = 0;
    uint32_t value_name[4] = {0, 0, 0, 0};
    uint32_t section[4] = {0, 0, 0, 0};
    uint32_t port_name[4] = {0, 0, 0, 0};

    CALL(String_Construct, value_name, STR(0x5eb978, "PlayerName"), &alloc);
    CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc);

    if (CALL(Registry_QueryString, registry,
             section[0], section[1], section[2], section[3],
             value_name[0], value_name[1], value_name[2], value_name[3],
             &screen->player_name, 0x100) != 0) {
        uint32_t size = 0x100;
        if (WIN32(GetUserNameA, user_name, &size) == 0) {
            Text_CopyAll(user_name, (const uint8_t *)STR(0x5eb96c, "Nameless"));
        }

        uint32_t len = Text_Length(user_name);
        uint8_t ok = (uint8_t)CALL(String_Reserve, &screen->player_name, len, 1);
        if (ok != 0) {
            uint8_t *dst = (uint8_t *)screen->player_name.text;
            Text_Copy(dst, user_name, len);
            screen->player_name.length = len;
            dst[len] = 0;
        }
    }

    CALL(String_Construct, value_name, STR(0x5eb960, "HostName"), &alloc);
    CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc);

    if (CALL(Registry_QueryString, registry,
             section[0], section[1], section[2], section[3],
             value_name[0], value_name[1], value_name[2], value_name[3],
             &screen->host_name, 0x100) != 0) {
        const uint8_t *src = (const uint8_t *)ADDR(String_Blank);
        uint32_t len = Text_Length(src);
        uint8_t ok = (uint8_t)CALL(String_Reserve, &screen->host_name, len, 1);
        if (ok != 0) {
            uint8_t *dst = (uint8_t *)screen->host_name.text;
            Text_Copy(dst, src, len);
            screen->host_name.length = len;
            dst[len] = 0;
        }
    }

    CALL(String_Construct, port_name, STR(0x5eb958, "PortNo"), &alloc);
    CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc);

    uint32_t failed = CALL(Registry_QueryDword, registry,
                          section[0], section[1], section[2], section[3],
                          port_name[0], port_name[1], port_name[2], port_name[3],
                          &screen->port);
    if (failed != 0) {
        screen->port = 0xa0d;
    }
    return failed;
}

/* writes network settings (PlayerName, HostName, PortNo) to the "system" config section */
GAME_FN(0x420190, THISCALL, uint32_t, LanScreen_SaveSettings, (LanScreen *self)) {
    /* Registry_SetString takes the three strings by value: section, key, value, twelve words in all */
    uint32_t scratch[12] = {0};
    uint8_t *section = (uint8_t *)scratch;
    uint8_t *key = (uint8_t *)scratch + 0x10;
    uint8_t *value = (uint8_t *)scratch + 0x20;
    Registry *manager = Registry_Instance;
    /* the empty-allocator slots of the temporary strings, on the original's stack frame */
    uint8_t *alloc = (uint8_t *)guest_frame() + 0x10;

    value[0] = self->player_name.alloc;
    CALL(String_Tidy, value, 0);

    CALL(String_AssignSub, value, (uint8_t *)&self->player_name, 0, String_NoPosition);

    CALL(String_Construct, key, (const char *)STR(0x5eb978, "PlayerName"), alloc + 0);
    CALL(String_Construct, section, (const char *)STR(0x5eb720, "system"), alloc + 1);

    CALL(Registry_SetString, manager,
              scratch[0], scratch[1], scratch[2], scratch[3],
              scratch[4], scratch[5], scratch[6], scratch[7],
              scratch[8], scratch[9], scratch[10], scratch[11]);

    value[0] = self->host_name.alloc;
    scratch[9] = 0;
    scratch[10] = 0;
    scratch[11] = 0;

    CALL(String_AssignSub, value, (uint8_t *)&self->host_name, 0, String_NoPosition);

    CALL(String_Construct, key, (const char *)STR(0x5eb960, "HostName"), alloc + 1);
    CALL(String_Construct, section, (const char *)STR(0x5eb720, "system"), alloc + 0);

    CALL(Registry_SetString, manager,
              scratch[0], scratch[1], scratch[2], scratch[3],
              scratch[4], scratch[5], scratch[6], scratch[7],
              scratch[8], scratch[9], scratch[10], scratch[11]);

    scratch[11] = (uint32_t)(uintptr_t)&self->port;
    uint8_t *port_key = (uint8_t *)scratch + 0x1c;
    uint8_t *port_section = (uint8_t *)scratch + 0x0c;

    CALL(String_Construct, port_key, (const char *)STR(0x5eb958, "PortNo"), alloc + 2);
    CALL(String_Construct, port_section, (const char *)STR(0x5eb720, "system"), alloc + 3);

    return CALL(Registry_SetDword, manager,
                     scratch[3], scratch[4], scratch[5], scratch[6],
                     scratch[7], scratch[8], scratch[9], scratch[10],
                     scratch[11]);
}

/* Opens the LAN connect screen, loads its layout and restores the player name. */
GAME_FN(0x420310, THISCALL, uint32_t, LanScreen_Open, (LanScreen *self))
{
    uint32_t game = self->game;
    CALL(KeyBindings_IgnoreUntilUpdate, (void *)(game + 0x410));
    VCALL((void *)(game + 0x248), 0x18);

    String file_name = {0};
    String folder_name = {0};
    uint32_t full_path[4] = {0, 0, 0, 0};
    uint8_t file_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t folder_alloc = ORIG_STACK(uint8_t, 0x13);

    uint32_t file_parts = CALL(String_Construct, &file_name, STR(0x5eb984, "lan_duel/connect.txt"), &file_alloc);
    uint32_t folder_parts = CALL(String_Construct, &folder_name, STR(0x5eb5e0, "Mege/y/"), &folder_alloc);
    CALL(String_Concat, full_path, folder_parts, file_parts);

    VCALL(&self->pictures, 0, full_path[0], full_path[1], full_path[2], full_path[3]);

    CALL(String_Tidy, &folder_name, 1);
    CALL(String_Tidy, &file_name, 1);

    self->state = 0;
    self->substate = 0;
    self->time = 0;
    self->pointed_game = -1;
    self->side = -1;
    self->next_scene = -1;

    {
        uint32_t layout = FIELD(uint32_t, self, 0x18);
        int32_t slide = FIELD(int32_t, (void *)layout, 0xc);
        self->slide_y = (int32_t)(0u - (uint32_t)slide) % 1000;
    }

    CALL(LanScreen_LoadSettings, self);

    if (CALL(Save_IsReadOnly) != 0) {
        const char *path = (const char *)FIELD(uint32_t, DeckStore_Instance, 0x7c);
        if (!path) path = (const char *)ADDR(String_Empty);

        String folder_copy = {0};
        folder_copy.alloc = folder_alloc;
        CALL(String_Tidy, &folder_copy, 0);

        uint32_t len = 0;
        while (path[len] != '\0') len++;

        uint32_t reserved = CALL(String_Reserve, &folder_copy, len, 1);
        if ((reserved & 0xffu) != 0) {
            uint8_t *dst = (uint8_t *)folder_copy.text;
            for (uint32_t i = 0; i < len; i++) dst[i] = (uint8_t)path[i];
            CALL(String_SetLength, &folder_copy, len);
        }

        uint32_t no_position = String_NoPosition;
        uint8_t slash = '/';
        uint32_t slash_at = CALL(String_RFind, &folder_copy, &slash, no_position, 1);
        uint32_t end_position = String_NoPosition;
        if (slash_at != end_position) {
            String name_string = {0};
            uint32_t name_parts = CALL(String_Substr, &folder_copy, &name_string, slash_at + 1, end_position);
            uint32_t name_end = String_NoPosition;
            CALL(String_AssignSub, &self->player_name, name_parts, 0, name_end);
            CALL(String_Tidy, &name_string, 1);
        }
        CALL(String_Tidy, &folder_copy, 1);
    }

    {
        uint32_t layout = FIELD(uint32_t, self, 0x18);
        TextInput *input = (TextInput *)self->name_input;
        int32_t x = FIELD(int32_t, (void *)layout, 0x24);
        int32_t y = FIELD(int32_t, (void *)layout, 0x2c);
        int32_t x_whole = x / 1000;
        int32_t x_part = x % 1000;
        int32_t sum = (int32_t)((uint32_t)x + (uint32_t)y);
        input->x = x_whole;
        input->y = x_part;
        input->width = sum / 1000;
        input->height = sum % 1000;
        input->color = 0xff;
    }

    CALL(TextInput_SetText, (TextInput *)self->name_input, &self->player_name);
    return CALL(Sound_Play, 0x20000003, 0xf);
}

/* Moves the mouse pointer onto one of the screen's buttons. */
GAME_FN(0x420590, THISCALL, void, LanScreen_PointAtButton, (LanScreen *self, uint32_t button)) {
    /* first and second take picture sizes; which of them is the width swaps with the row.
     * the original also uses its argument slot as scratch and as an output */
    int32_t first, second;
    uint32_t x, y, half;

    if (button == 0) {
        int32_t *spots = (int32_t *)self->pictures.list.names;
        int32_t sum = spots[11] + spots[9];
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, sum / 1000, sum / 1000, sum % 1000);
        return;
    }

    if (button == 1) {
        uint32_t picture = CALL(ImageList_Get, &self->pictures.list, 6);
        VCALL(picture, SURFACE_GET_SIZE, &first, &button);

        int32_t spot = FIELD(int32_t, self->pictures.list.names, 0x34);
        y = spot % 1000 + (int32_t)button / 2;
        x = spot / 1000 + first / 2;
        half = (uint32_t)(first >> 31);
    } else {
        uint32_t row;
        if (button == 2 || button == 3) {
            row = button == 2 ? 9 : 10;
        } else {
            if ((int32_t)button < 4)
                return;
            SharedRef *games = (SharedRef *)self->games.first;
            uint32_t count = games != NULL ? (SharedRef *)self->games.last - games : 0;
            if (button >= count + 4)
                return;
            row = 14;
        }

        Layout *pictures = &self->pictures;
        uint32_t picked = row;
        VCALL(pictures->list.ref.obj, 0, &picked);
        VCALL(pictures, ASSETLIST_USE, picked, 0xffffffff);
        ((int32_t *)((AssetList *)pictures)->age.data)[picked] = 0;

        void *item = ((OwnedPtr *)pictures->list.images.first)[picked].ptr;
        int32_t *first_out = row == 14 ? &first : &second;
        int32_t *second_out = row == 14 ? &second : &first;
        VCALL(item, SURFACE_GET_SIZE, first_out, second_out);

        int32_t *spots = (int32_t *)self->pictures.list.names;
        int32_t spot = spots[row == 14 ? 29 : row * 2 + 1];
        int32_t sum = spots[3] + spot;
        int32_t height = row == 14 ? second : first;
        int32_t width = row == 14 ? first : second;
        y = spot % 1000 + self->slide_y + height / 2;
        x = sum / 1000 + width / 2;
        half = (uint32_t)(width >> 31);
    }

    CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, half, x, y);
}

/* the layout table of the screen's pictures */
#define TABLE(off) FIELD(int32_t, (uint8_t *)self->pictures.list.names, off)

/* per-frame update of visual/UI state, timing entries and display objects */
GAME_FN(0x421630, THISCALL, void, LanScreen_Draw, (LanScreen *self, Surface *target))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL(LanScreen_Update, self);

    uint32_t target_vtbl = target->vtbl;
    uint32_t background = CALL(ImageList_Get, &self->pictures, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)target_vtbl, 0xc), target, background, 0, 0, 0, 0, 0);

    int32_t title_pos = TABLE(0xc);
    uint32_t title = CALL(ImageList_Get, &self->pictures, 1);
    uint32_t title_vtbl = target->vtbl;
    FIELD(uint32_t, frame, 0x24) = title_vtbl;
    int32_t title_x = title_pos / 1000;
    uint32_t title_y = self->slide_y;
    CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, frame, 0x24), 0xc), target, title, (uint32_t)title_x, title_y, 0, 0, 0);

    CALL(TextInput_Draw, self->name_input, target);

    uint32_t bar = CALL(ImageList_Get, &self->pictures, 6);
    VCALL(bar, 0x38, frame + 0x24, frame + 0x30);

    int32_t bar_pos = TABLE(0x34);
    FIELD(uint32_t, frame, 0x10) = (uint32_t)bar_pos;

    int32_t state = (int32_t)self->state;
    int32_t range;
    if (state < 2) {
        range = 4;
    } else if (state == 2) {
        int32_t half_time = (int32_t)self->time / 2;
        int32_t capped = (half_time > 3) ? 3 : half_time;
        range = 3 - capped;
    } else {
        range = 0;
    }
    uint32_t range_low = *(uint32_t *)(uint32_t)(ADDR(LanScreen_RangeLowTable) + range * 4);
    uint32_t range_high = *(uint32_t *)(uint32_t)(ADDR(LanScreen_RangeHighTable) + range * 4);
    uint32_t bar_width = FIELD(uint32_t, frame, 0x24);

    FIELD(uint32_t, frame, 0x38) = range_low;
    FIELD(uint32_t, frame, 0x34) = 0;
    FIELD(uint32_t, frame, 0x3c) = bar_width;
    FIELD(uint32_t, frame, 0x40) = range_high;

    uint32_t bar_picture = CALL(ImageList_Get, &self->pictures, 6);
    FIELD(uint32_t, frame, 0x20) = bar_picture;

    int32_t bar_x = bar_pos / 1000;
    int32_t bar_y = (int32_t)((uint32_t)(bar_pos % 1000) + range_low);
    VCALL(target, 0x8,
              FIELD(uint32_t, frame, 0x20), (uint32_t)bar_x, (uint32_t)bar_y,
              frame + 0x34, 0, 0);

    int32_t side = (int32_t)self->side;
    if (side >= 0) {
        uint32_t side_index = (side == 0) ? 10u : 9u;
        FIELD(uint32_t, frame, 0x24) = side_index;
        uint32_t side_picture = CALL(ImageList_Get, &self->pictures, side_index);
        VCALL(side_picture, 0x38,
                  frame + 0x2c, frame + 0x30);

        uint32_t table = self->pictures.list.names;
        int32_t side_pos = (int32_t)FIELD(uint32_t, (uint8_t *)table, side_index * 8 + 4);
        FIELD(uint32_t, frame, 0x10) = (uint32_t)side_pos;

        int32_t left = (int32_t)FIELD(uint32_t, (uint8_t *)table, 0xc) / 1000;
        int32_t side_x = side_pos / 1000 + left;
        uint32_t side_y = (uint32_t)(side_pos % 1000) + self->slide_y;

        uint32_t side_vtbl = target->vtbl;
        FIELD(uint32_t, frame, 0x24) = side_vtbl;
        uint32_t side_again = CALL(ImageList_Get, &self->pictures, side_index);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, frame, 0x24), 0xc), target, side_again,
                  (uint32_t)side_x, side_y, 0, 0, 0);
    }

    int32_t list_state = (int32_t)self->state;
    if (list_state >= 5) {
        int32_t host_side = (int32_t)self->side;
        if (host_side == 0) {
            uint32_t list_table = self->pictures.list.names;
            FIELD(uint32_t, frame, 0x10) = 0xe;
            FIELD(uint32_t, frame, 0x24) = 0;

            int32_t list_x = (int32_t)FIELD(uint32_t, (uint8_t *)list_table, 0xc) / 1000;
            uint32_t ref = (uint32_t)self->pictures.list.ref.obj;
            FIELD(uint32_t, frame, 0x34) = (uint32_t)list_x;
            FIELD(uint32_t, frame, 0x38) = self->slide_y;

            VCALL(ref, 0, frame + 0x10);

            uint32_t id = FIELD(uint32_t, frame, 0x10);
            VCALL(&self->pictures, 0x8, id, 0xffffffff);

            uint32_t *used = FIELD(uint32_t *, &self->pictures, 0x28);
            used[id] = 0;

            uint32_t images = (uint32_t)self->pictures.list.images.first;
            uint32_t row_picture = FIELD(uint32_t, (uint8_t *)(images + id * 8 + 4), 0);
            VCALL(row_picture, 0x38,
                      frame + 0x2c, frame + 0x1c);

            FIELD(uint32_t, frame, 0x20) = 0;
            FIELD(uint32_t, frame, 0x18) = 0;

            for (;;) {
                uint32_t begin = (uint32_t)self->games.first;
                if (begin == 0) break;
                uint32_t end = (uint32_t)self->games.last;
                uint32_t count = (uint32_t)((int32_t)(end - begin) >> 4);
                uint32_t row = FIELD(uint32_t, frame, 0x18);
                if (row >= count) break;

                uint32_t entry = FIELD(uint32_t,
                    (uint8_t *)(begin + FIELD(uint32_t, frame, 0x20) + 4), 0);
                FIELD(uint32_t, frame, 0x30) = entry;

                if (FIELD(uint32_t, (uint8_t *)entry, 0) != 0) {
                    int32_t row_pos = TABLE(0x74);
                    uint32_t pointed = self->pointed_game;
                    FIELD(uint32_t, frame, 0x10) = (uint32_t)row_pos;

                    if (row == pointed) {
                        if (self->state == 6 ||
                            (GAME_VAR(uint8_t, ADDR(Game_FrameCount)) & 2) != 0) {
                            uint32_t ref2 = (uint32_t)self->pictures.list.ref.obj;
                            uint32_t ref2_vtbl = FIELD(uint32_t, (uint8_t *)ref2, 0);
                            FIELD(uint32_t, frame, 0x14) = 0xe;
                            CALL_THIS(FIELD(uint32_t, (uint8_t *)ref2_vtbl, 0),
                                      (uint8_t *)ref2, frame + 0x14);

                            uint32_t mark_id = FIELD(uint32_t, frame, 0x14);
                            VCALL(&self->pictures, 0x8, mark_id, 0xffffffff);

                            uint32_t *used2 = FIELD(uint32_t *, &self->pictures, 0x28);
                            used2[mark_id] = 0;

                            uint32_t mark_vtbl = target->vtbl;
                            FIELD(uint32_t, frame, 0x28) = mark_vtbl;
                            int32_t mark_pos_x = row_pos / 1000;
                            int32_t mark_pos_y = row_pos % 1000;
                            uint32_t mark_row = FIELD(uint32_t, frame, 0x18);
                            uint32_t mark_offset = mark_row * FIELD(uint32_t, frame, 0x1c);
                            uint32_t mark_y = (uint32_t)mark_pos_y +
                                            FIELD(uint32_t, frame, 0x38) + mark_offset;
                            uint32_t mark_x = (uint32_t)mark_pos_x +
                                             FIELD(uint32_t, frame, 0x34);

                            uint32_t images2 = (uint32_t)self->pictures.list.images.first;
                            uint32_t mark_picture = FIELD(uint32_t,
                                (uint8_t *)(images2 + mark_id * 8 + 4), 0);
                            uint32_t saved_vtbl = FIELD(uint32_t, frame, 0x28);
                            uint32_t mark_target = FIELD(uint32_t, frame, 0x48);
                            CALL_THIS(FIELD(uint32_t, (uint8_t *)saved_vtbl, 0x4c),
                                      (uint8_t *)mark_target, mark_picture,
                                      mark_x, mark_y, 0, 0, 0);
                        }
                    }

                    uint32_t row_now = FIELD(uint32_t, frame, 0x18);
                    int32_t pos_now = (int32_t)FIELD(uint32_t, frame, 0x10);
                    int32_t row_height = (int32_t)FIELD(uint32_t, frame, 0x1c);
                    int32_t row_width = (int32_t)FIELD(uint32_t, frame, 0x2c);
                    int32_t base_x = (int32_t)FIELD(uint32_t, frame, 0x34);
                    uint32_t base_y = FIELD(uint32_t, frame, 0x38);
                    int32_t pos_x = pos_now / 1000;
                    int32_t pos_y = pos_now % 1000;
                    uint32_t row_offset = row_now * (uint32_t)row_height;
                    uint32_t name_y = (uint32_t)(row_height / 2) + base_y +
                                      (uint32_t)pos_y + row_offset;
                    uint32_t name_x = (uint32_t)(row_width / 2) +
                                      (uint32_t)base_x + (uint32_t)pos_x;

                    uint32_t game_entry = FIELD(uint32_t, frame, 0x30);
                    uint32_t name_vtbl = target->vtbl;
                    uint32_t name_target = FIELD(uint32_t, frame, 0x48);
                    CALL_THIS(FIELD(uint32_t, (uint8_t *)name_vtbl, 0x50),
                              (uint8_t *)name_target,
                              game_entry + 0x14, name_x, name_y, 0, 0x100);

                    FIELD(uint32_t, frame, 0x24) =
                        FIELD(uint32_t, frame, 0x24) + 1;
                }

                FIELD(uint32_t, frame, 0x18) =
                    FIELD(uint32_t, frame, 0x18) + 1;
                FIELD(uint32_t, frame, 0x20) =
                    FIELD(uint32_t, frame, 0x20) + 0x10;
            }

            if (FIELD(uint32_t, frame, 0x24) == 0) {
                uint32_t empty_table = self->pictures.list.names;
                uint32_t ref3 = (uint32_t)self->pictures.list.ref.obj;
                FIELD(uint32_t, frame, 0x48) = 0xd;
                int32_t empty_pos = (int32_t)FIELD(uint32_t, (uint8_t *)empty_table, 0x6c);
                FIELD(uint32_t, frame, 0x10) = (uint32_t)empty_pos;

                VCALL(ref3, 0, frame + 0x48);

                uint32_t empty_id = FIELD(uint32_t, frame, 0x48);
                VCALL(&self->pictures, 0x8, empty_id, 0xffffffff);

                uint32_t *used3 = FIELD(uint32_t *, &self->pictures, 0x28);
                used3[empty_id] = 0;

                int32_t empty_x = empty_pos / 1000;
                int32_t empty_y = empty_pos % 1000;
                uint32_t empty_vtbl = target->vtbl;
                FIELD(uint32_t, frame, 0x30) = empty_vtbl;
                uint32_t images3 = (uint32_t)self->pictures.list.images.first;
                uint32_t empty_picture = FIELD(uint32_t,
                    (uint8_t *)(images3 + empty_id * 8 + 4), 0);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)empty_vtbl, 0x8), target,
                          empty_picture, (uint32_t)empty_x, (uint32_t)empty_y, 0, 0, 0);
            }
        } else if (list_state == 7) {
            int32_t wait_pos = TABLE(0x64);
            FIELD(uint32_t, frame, 0x10) = (uint32_t)wait_pos;

            uint32_t wait_vtbl = target->vtbl;
            FIELD(uint32_t, frame, 0x48) = wait_vtbl;
            int32_t wait_x = wait_pos / 1000;
            int32_t wait_y = wait_pos % 1000;
            uint32_t wait_picture = CALL(ImageList_Get, &self->pictures, 0xc);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, frame, 0x48), 0x8), target, wait_picture,
                      (uint32_t)wait_x, (uint32_t)wait_y, 0, 0, 0);
        }
    }

    uint32_t scene_state = self->state;
    if (scene_state == 1 || scene_state == 3) {
        uint32_t message_index = (scene_state == 1) ? 3u : 8u;
        FIELD(uint32_t, frame, 0x48) = message_index;
                int32_t message_pos = TABLE(message_index * 8 + 4);
        FIELD(uint32_t, frame, 0x10) = (uint32_t)message_pos;

        uint32_t ref4 = (uint32_t)self->pictures.list.ref.obj;
        VCALL(ref4, 0, frame + 0x48);

        uint32_t message_id = FIELD(uint32_t, frame, 0x48);
        VCALL(&self->pictures, 0x8, message_id, 0xffffffff);

        uint32_t *used4 = FIELD(uint32_t *, &self->pictures, 0x28);
        used4[message_id] = 0;

        int32_t message_x = message_pos / 1000;
        int32_t message_y = message_pos % 1000;
        uint32_t message_vtbl = target->vtbl;
        FIELD(uint32_t, frame, 0x30) = message_vtbl;
        uint32_t images4 = (uint32_t)self->pictures.list.images.first;
        uint32_t message_picture = FIELD(uint32_t, (uint8_t *)(images4 + message_id * 8 + 4), 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)message_vtbl, 0xc), target,
                  message_picture, (uint32_t)message_x, (uint32_t)message_y, 0, 0, 0);
    }

    if (self->next_scene >= 0) {
        Stage *stage = (Stage *)(self->game + 0x38c);
        SharedRef *back = &stage->layers[1];

        if (back->obj == NULL) {
            uint32_t made = CALL(Surface_MakeNew);
            FIELD(uint32_t, frame, 0x48) = made;
            VCALL(back, 4);
            made = FIELD(uint32_t, frame, 0x48);
            if (made != 0) {
                back->obj = (void *)made;
                back->prev = back;
                back->next = back;
            }
            VCALL(back->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
            ((Surface *)back->obj)->keep_pixels = 1;
        }
        VCALL(back->obj, SURFACE_DRAW, target, 0, 0, 0, 0, 0);

        if (self->next_scene == 4) {
            SharedRef *front = &stage->layers[2];

            if (front->obj == NULL) {
                uint32_t made = CALL(Surface_MakeNew);
                FIELD(uint32_t, frame, 0x48) = made;
                VCALL(front, 4);
                made = FIELD(uint32_t, frame, 0x48);
                if (made != 0) {
                    front->obj = (void *)made;
                    front->prev = front;
                    front->next = front;
                }
                VCALL(front->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
                ((Surface *)front->obj)->keep_pixels = 1;
            }
            VCALL(front->obj, SURFACE_DRAW, target, 0, 0, 0, 0, 0);

            stage = (Stage *)(self->game + 0x38c);
            front = &stage->layers[2];
            if (front->obj == NULL) {
                uint32_t made = CALL(Surface_MakeNew);
                VCALL(front, 4);
                if (made != 0) {
                    front->obj = (void *)made;
                    front->prev = front;
                    front->next = front;
                }
                VCALL(front->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
                ((Surface *)front->obj)->keep_pixels = 1;
            }
            CALL(Surface_FadeRect, front->obj, 0x80, 0);
        }

        CALL(Transition_Start, self->game + 0x38c, 0x20, 0x10, 0, 0x100);
        VCALL(self->scenes, 0, self->next_scene);

        if (CALL(Save_IsReadOnly) == 0)
            CALL(LanScreen_SaveSettings, self);
        CALL(Save_Reload);
    }
}

/* destructor: puts the text sprite's base vtable on, destroys its font part and the sprite itself, then frees the name's text */
GAME_FN(0x422030, THISCALL, void, LanGame_Destruct, (uint32_t *self)) {
    FIELD(uint32_t, self, 0x14) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);

    CALL(Font_Destruct, (uint32_t *)((char *)self + 0x94));
    CALL(Surface_Destruct, (uint32_t *)((char *)self + 0x14));

    {
        uint32_t text = FIELD(uint32_t, self, 0x08);
        if (text != 0) {
            char *block = (char *)(text - 1);
            char uses = *block;
            if (uses == 0 || uses == (char)0xff) {
                CALL(Mem_Free, block);
            } else {
                *block = (char)(uses - 1);
            }
        }
    }

    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
}
