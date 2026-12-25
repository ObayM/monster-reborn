#include "../types/janken.h"
#include "../pictures.h"

/* Sets up the rock paper scissors screen and its pictures. A network game shows both player names,
 * and a finished match goes straight to the result. */
GAME_FN(0x45e670, THISCALL, void, Janken_Init, (Janken *self)) {
    uint8_t file_alloc, folder_alloc;
    uint32_t file[4], folder[4], path[4];
    String copy;
    uint8_t *game;
    uint32_t random, width;
    uint32_t *name_entry;
    uint8_t *picture;

    game = FIELD(uint8_t *, self, 0xc);
    CALL(KeyBindings_IgnoreUntilUpdate, game + 0x410);
    game = FIELD(uint8_t *, self, 0xc);
    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, game, 0x248), 0x18), game + 0x248);

    uint32_t file_string = CALL(String_Construct, file, STR(0x5ebefc, "janken/janken.txt"), &file_alloc);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &folder_alloc);
    CALL(String_Concat, path, folder_string, file_string);
    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, self, 0x10), 0), (uint8_t *)self + 0x10,
              path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);

    self->unknown_e8 = 0;
    self->left = 200;
    self->right = 600;
    self->upper_top = 50;
    self->upper_bottom = 250;
    self->lower_top = 350;
    self->lower_bottom = 550;

    picture = (uint8_t *)CALL(ImageList_Get, (uint8_t *)self + 0x10, 0x19);
    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, picture, 0), 0x38), picture,
              &self->card_width, &self->card_height);

    self->speed = 0;
    random = CALL(Random_Next, ADDR(Rand_Twister));
    width = self->card_width;
    self->rounds = 0;
    self->their_scroll = ((random % 3 + 5) * width) << 8;
    self->my_scroll = (width * 5) << 8;
    self->other_pick = -1;
    self->pick = -1;
    self->net_stage = 0;
    self->other_requested = -1;
    self->turn_choice = -1;
    self->net_done = 0;
    CALL(Sound_Play, 0x20000002, 0xf);

    int has_previous_result = 0;
    uint32_t duel_count = 0;
    uint32_t previous_result = 0;
    if (CALL(Duel_IsMatch) != 0) {
        duel_count = Match_DuelCount;
        if (duel_count > 1) {
            previous_result = GAME_VAR(uint8_t, 0x5f3256 + duel_count);
            if ((int32_t)previous_result > 0 && (int32_t)previous_result <= 2) has_previous_result = 1;
        }
    }
    if (has_previous_result) {
        int32_t card_width = self->card_width;
        int32_t gap = 800 - card_width;
        int32_t scroll;
        gap = (gap - (gap >> 31)) >> 1;
        scroll = (int32_t)((uint32_t)(card_width * 8 - card_width - gap) << 8);
        self->unknown_9c = 0x190;
        self->result = (previous_result - 1 != 0) ? 1 : 2;
        self->my_scroll = (uint32_t)scroll;
        self->their_scroll = (uint32_t)scroll;
        self->other_pick = 7;
        self->pick = 7;
        random = CALL(Random_Next, ADDR(Rand_Twister));
        self->state = 6;
        self->turn_choice = random & 1;
    } else {
        if (CALL(Duel_IsNetGame) != 0) {
            uint8_t *label = (uint8_t *)self + 0x184;
            name_entry = (uint32_t *)ADDR(Lan_MyNameText);
            do {
                uint32_t text_addr, length, char_index;
                uint32_t language = CALL(Language_AdjustId, 1);
                CALL(Font_SetFaceByIndex, label, language);
                CALL(Font_SetColor, label, 0xffff);
                CALL(Font_SetShadowColor, label, 0xffffffff);
                CALL(Font_SetWeight, label, 700);
                CALL(Font_SetHeight, label, 18);
                text_addr = ADDR(String_Empty);
                if (*name_entry != 0) text_addr = *name_entry;
                copy.alloc = folder_alloc;
                copy.text = NULL;
                copy.length = 0;
                copy.room = 0;
                length = 0;
                while (((const uint8_t *)text_addr)[length] != 0) length++;
                if ((uint8_t)CALL(String_Reserve, &copy, length, 1) != 0) {
                    for (char_index = 0; char_index < length; char_index++)
                        ((uint8_t *)copy.text)[char_index] = ((const uint8_t *)text_addr)[char_index];
                    CALL(String_SetLength, &copy, length);
                }
                CALL(String_Assign, label, &copy);
                if (copy.text != NULL) {
                    uint8_t *refcount = (uint8_t *)copy.text - 1;
                    uint8_t users = *refcount;
                    if (users == 0 || users == 0xff) {
                        CALL(Mem_Free, refcount);
                    } else {
                        *refcount = (uint8_t)(users - 1);
                    }
                }
                copy.text = NULL;
                copy.length = 0;
                copy.room = 0;
                CALL(TextSprite_Draw, label - 0x80);
                name_entry += 4;
                label += 0xdc;
            } while ((int32_t)(uintptr_t)name_entry < ADDR(Duel_Version));
        }
        self->state = 0;
    }
    self->timer = 0;
}
