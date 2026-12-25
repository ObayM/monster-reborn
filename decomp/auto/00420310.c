#include "../types/lan_screen.h"
#include "../types/text_input.h"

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
            uint8_t *dst = folder_copy.text;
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
