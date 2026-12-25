#include "../decomp.h"

/* Opens the LAN connect screen, loads its layout and restores the player name. */
GAME_FN(0x420310, THISCALL, uint32_t, LanScreen_Open, (uint8_t *self))
{
    uint32_t game = FIELD(uint32_t, self, 0xc);
    CALL(KeyBindings_IgnoreUntilUpdate, (void *)(game + 0x410));

    uint32_t session_vtbl = FIELD(uint32_t, (void *)(game + 0x248), 0);
    uint32_t session_reset = FIELD(uint32_t, (void *)session_vtbl, 0x18);
    CALL_THIS(session_reset, (void *)(game + 0x248));

    uint32_t file_string[4] = {0, 0, 0, 0};
    uint32_t folder_string[4] = {0, 0, 0, 0};
    uint32_t full_path[4] = {0, 0, 0, 0};
    uint8_t file_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t folder_alloc = ORIG_STACK(uint8_t, 0x13);

    uint32_t file_parts = CALL(String_Construct, file_string, (const char *)STR(0x5eb984, "lan_duel/connect.txt"), &file_alloc);
    uint32_t folder_parts = CALL(String_Construct, folder_string, (const char *)STR(0x5eb5e0, "Mege/y/"), &folder_alloc);

    CALL(String_Concat, full_path, folder_parts, file_parts);

    uint32_t pictures_vtbl = FIELD(uint32_t, self, 0x10);
    uint32_t load_pictures = FIELD(uint32_t, (void *)pictures_vtbl, 0);
    CALL_THIS(load_pictures, self + 0x10, full_path[0], full_path[1], full_path[2], full_path[3]);

    CALL(String_Tidy, folder_string, 1);
    CALL(String_Tidy, file_string, 1);

    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xd0) = 0xffffffffu;
    FIELD(uint32_t, self, 0xd4) = 0xffffffffu;
    FIELD(uint32_t, self, 0xd8) = 0xffffffffu;

    {
        uint32_t layout = FIELD(uint32_t, self, 0x18);
        int32_t slide = FIELD(int32_t, (void *)layout, 0xc);
        int32_t negated_slide = (int32_t)(0u - (uint32_t)slide);
        FIELD(int32_t, self, 0xcc) = negated_slide % 1000;
    }

    CALL(LanScreen_LoadSettings, self);

    if (CALL(Save_IsReadOnly) != 0) {
        const char *path = (const char *)ADDR(String_Empty);
        uint32_t store = (uint32_t)DeckStore_Instance;
        uint32_t saved_path = FIELD(uint32_t, (void *)store, 0x7c);
        if (saved_path != 0) path = (const char *)saved_path;

        uint32_t folder_copy[4] = {0, 0, 0, 0};
        ((uint8_t *)folder_copy)[0] = folder_alloc;
        CALL(String_Tidy, folder_copy, 0);

        uint32_t len = 0;
        while (path[len] != '\0') len++;

        uint32_t reserved = CALL(String_Reserve, folder_copy, len, 1);
        if ((reserved & 0xffu) != 0) {
            uint8_t *dst = (uint8_t *)FIELD(uint32_t, folder_copy, 4);
            for (uint32_t i = 0; i < len; i++) dst[i] = (uint8_t)path[i];
            CALL(String_SetLength, folder_copy, len);
        }

        uint32_t no_position = String_NoPosition;
        uint8_t slash = 0x2f;
        uint32_t slash_at = CALL(String_RFind, folder_copy, &slash, no_position, 1);
        uint32_t end_position = String_NoPosition;
        if (slash_at != end_position) {
            uint32_t name_string[4] = {0, 0, 0, 0};
            uint32_t name_parts = CALL(String_Substr, folder_copy, name_string, slash_at + 1, end_position);
            uint32_t name_end = String_NoPosition;
            CALL(String_AssignSub, self + 0xa8, name_parts, 0, name_end);
            CALL(String_Tidy, name_string, 1);
        }
        CALL(String_Tidy, folder_copy, 1);
    }

    {
        uint32_t layout = FIELD(uint32_t, self, 0x18);
        int32_t x = FIELD(int32_t, (void *)layout, 0x24);
        int32_t y = FIELD(int32_t, (void *)layout, 0x2c);
        int32_t x_whole = x / 1000;
        int32_t x_part = x % 1000;
        int32_t sum = (int32_t)((uint32_t)x + (uint32_t)y);
        int32_t sum_whole = sum / 1000;
        int32_t sum_part = sum % 1000;
        FIELD(int32_t, self, 0xdc) = x_whole;
        FIELD(int32_t, self, 0xe0) = x_part;
        FIELD(int32_t, self, 0xe4) = sum_whole;
        FIELD(int32_t, self, 0xe8) = sum_part;
    }
    FIELD(uint32_t, self, 0xec) = 0xff;

    CALL(TextInput_SetText, self + 0xdc, self + 0xa8);
    return CALL(Sound_Play, 0x20000003, 0xf);
}
