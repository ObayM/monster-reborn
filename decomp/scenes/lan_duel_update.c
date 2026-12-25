/* One frame of the screen that connects two players */
#include "../types/asset_list.h"
#include "../types/game_mouse.h"
#include "../types/lan_screen.h"
#include "../types/surface.h"
#include "../types/text_input.h"

static int32_t sar32(int32_t v, uint32_t n)
{
    uint32_t u = (uint32_t)v;
    n &= 31;
    if (v < 0) {
        return (int32_t)~((~u) >> n);
    }
    return (int32_t)(u >> n);
}

static uint32_t TextLength(const uint8_t *s)
{
    uint32_t n = 0;
    while (s[n] != 0) {
        n++;
    }
    return n;
}

static int TextCompare(const uint8_t *a, const uint8_t *b)
{
    for (;;) {
        uint8_t ca = *a;
        uint8_t cb = *b;
        if (ca != cb) {
            return ca < cb ? -1 : 1;
        }
        if (ca == 0) {
            return 0;
        }
        a++;
        b++;
    }
}

static void CopyBytes(uint32_t dst, uint32_t src, uint32_t len)
{
    uint32_t i;
    for (i = 0; i < len; i++) {
        *(uint8_t *)(dst + i) = *(uint8_t *)(src + i);
    }
}

static void enter_state(LanScreen *self, uint32_t state, int32_t substate)
{
    self->state = state;
    self->substate = substate;
    self->time = 0;
}

/* a mouse button or its key */
#define LAN_BACK() \
    ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED1) || (uint8_t)CALL(Keys_IsPressed, Keys_Object, 0x14))
#define LAN_OK() \
    ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED2) || (uint8_t)CALL(Keys_IsPressed, Keys_Object, 6))
#define RELEASE_THEIR_NAME(name) do { \
        uint32_t text = FIELD(uint32_t, name, 4); \
        if (text != 0) { \
            uint8_t users = *(uint8_t *)(text - 1); \
            if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1); \
            else *(uint8_t *)(text - 1) = (uint8_t)(users - 1); \
        } \
        FIELD(uint32_t, name, 4) = 0; \
        FIELD(uint32_t, name, 8) = 0; \
        FIELD(uint32_t, name, 12) = 0; \
    } while (0)

/* One tick of the screen that connects the two players. A position in the layout file is x * 1000 + y. */
GAME_FN(0x4207d0, THISCALL, void, LanScreen_Update, (LanScreen *self))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    TextInput *input = (TextInput *)self->name_input;

    VCALL(Mouse_Object, 4, frame + 0x1c, frame + 0x20);

    switch (self->state) {
    case 0:
        enter_state(self, 1, 0);
        input->active = 1;
        input->cursor = input->text.length;
        CALL(LanScreen_PointAtButton, self, 0);
        break;

    case 1: {
        CALL(TextInput_HandleKeys, input);

        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 1)) {
            CALL(LanScreen_PointAtButton, self, 0);
        }
        else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 2)) {
            CALL(LanScreen_PointAtButton, self, 1);
        }

        /* layout entry 4 is where the name box is, entry 5 its size */
        if ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED2)) {
            int32_t corner = FIELD(int32_t, (uint8_t *)self->pictures.list.names, 0x24);
            int32_t size = FIELD(int32_t, (uint8_t *)self->pictures.list.names, 0x2c);
            int32_t far_corner = corner + size;
            int32_t left = corner / 1000;
            int32_t right = far_corner / 1000;
            int32_t x = FIELD(int32_t, frame, 0x1c);
            int32_t y = FIELD(int32_t, frame, 0x20);
            if (x >= left && x < right) {
                int32_t top = corner % 1000;
                int32_t bottom = far_corner % 1000;
                if (y >= top && y < bottom) CALL(TextInput_SetCursorAt, input, x);
            }
        }

        uint32_t confirm = (uint8_t)CALL(Keys_IsPressed, Keys_Object, 6);
        int pressed = 0;
        uint8_t *layout = (uint8_t *)self->pictures.list.names;

        if ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED2)) {
            uint32_t button = CALL(ImageList_Get, &self->pictures, 6);
            int32_t corner;
            int32_t left;
            int32_t top;
            int32_t width;
            int32_t height;
            int32_t x;
            int32_t y;
            VCALL(button, SURFACE_GET_SIZE, frame + 0x18, frame + 0x14);
            corner = FIELD(int32_t, layout, 0x34);
            left = corner / 1000;
            top = corner % 1000;
            width = FIELD(int32_t, frame, 0x18);
            height = FIELD(int32_t, frame, 0x14);
            x = FIELD(int32_t, frame, 0x1c);
            y = FIELD(int32_t, frame, 0x20);
            if (x >= left &&
                x < left + width &&
                y >= top &&
                y < top + height) {
                pressed = 1;
            }
            else if (confirm != 0) {
                pressed = 1;
            }
        }
        else if (confirm != 0) {
            pressed = 1;
        }

        if (pressed && input->text.length != 0) {
            const char *text = String_Text(&input->text);
            uint32_t length = TextLength((const uint8_t *)text);
            CALL(String_AssignN, (uint32_t)&self->player_name, text, length);
            input->active = 0;
            enter_state(self, 2, 0);
            CALL(Sound_Play, 0x10000001, 0);
        }

        if (LAN_BACK()) {
            self->next_scene = 2;
            CALL(Sound_Play, 0x10000002, 0);
        }
        break;
    }

    case 2: {
        AssetEntry *layout = (AssetEntry *)self->pictures.list.names;
        int32_t time = self->time;
        int32_t cosine = Math_Cosines[((uint32_t)time << 3) & 0x1ff];
        int32_t origin = layout[1].priority;
        int32_t spot = layout[7].priority;
        int32_t distance = (-spot) % 1000 + origin % 1000;
        self->slide_y = sar32((0x10000 - cosine) * distance, 17) + (-origin) % 1000;
        self->time = time + 1;
        if (time + 1 > 31) enter_state(self, 3, 0);
        break;
    }

    case 3: {
        uint32_t i;

        if (self->time == 0) {
            self->time = 1;
            if (CALL(NetPeer_Initialize, Net_Object) != 0) {
                CALL(Window_HideCursor, CALL(ThreadTable_GetApp) + 0x14, 0);
                uint32_t window = CALL(WinApp_GetCurrentWindow);
                WIN32(MessageBoxA, window, STR(0x5eb99c, "Please Install DirectX9"),
                      STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"), 0);
                CALL(Window_HideCursor, CALL(ThreadTable_GetApp) + 0x14, 1);
                self->next_scene = 2;
                return;
            }
            CALL(LanScreen_PointAtButton, self, 2);
        }

        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 3)) {
            CALL(LanScreen_PointAtButton, self, 2);
            CALL(Sound_Play, 0x10000000, 0);
        }
        else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 4)) {
            CALL(LanScreen_PointAtButton, self, 3);
            CALL(Sound_Play, 0x10000000, 0);
        }

        self->side = -1;
        AssetEntry *layout = (AssetEntry *)self->pictures.list.names;
        /* the two buttons are entries 9 and 10; frame + 0x10 is the entry's offset in the layout */
        FIELD(uint32_t, frame, 0x10) = 9 * sizeof(AssetEntry);
        i = 0;
        do {
            uint32_t button = CALL(ImageList_Get, &self->pictures, i + 9);
            VCALL(button, SURFACE_GET_SIZE, frame + 0x18, frame + 0x14);

            int32_t corner = FIELD(int32_t, layout, FIELD(uint32_t, frame, 0x10) + offsetof(AssetEntry, priority));
            int32_t left = corner / 1000 + layout[7].priority / 1000;
            int32_t top = corner % 1000 + self->slide_y;
            int32_t width = FIELD(int32_t, frame, 0x18);
            int32_t height = FIELD(int32_t, frame, 0x14);
            int32_t x = FIELD(int32_t, frame, 0x1c);
            int32_t y = FIELD(int32_t, frame, 0x20);
            if (x >= left && x < left + width && y >= top && y < top + height) {
                self->side = i == 0;
                if (LAN_OK()) {
                    enter_state(self, 4, 0);
                    CALL(Sound_Play, 0x10000001, 0);
                }
            }

            i++;
            FIELD(uint32_t, frame, 0x10) += sizeof(AssetEntry);
        } while ((int32_t)FIELD(uint32_t, frame, 0x10) < (int32_t)(11 * sizeof(AssetEntry)));

        if (LAN_BACK()) {
            self->next_scene = 2;
            CALL(Sound_Play, 0x10000002, 0);
        }
        break;
    }

    case 4: {
        AssetEntry *layout = (AssetEntry *)self->pictures.list.names;
        int32_t first = layout[7].priority % 1000;
        int32_t second = layout[11].priority % 1000;
        int32_t time = self->time;
        int32_t direction = self->substate;     /* below 0 slides back */
        int32_t from = first;
        int32_t to = second;
        if (direction < 0) {
            from = second;
            to = first;
        }
        int32_t cosine = Math_Cosines[((uint32_t)time << 3) & 0x1ff];
        self->slide_y = sar32((0x10000 - cosine) * (from - to), 17) - from;
        self->time = time + 1;
        if (time + 1 > 31) {
            self->substate = 0;
            self->time = 0;
            self->state = direction >= 0 ? 5 : 3;
        }
        break;
    }

    case 5:
        if (self->side == 0) {
            if (CALL(NetPeer_FindHosts, Net_Object, String_Text(&self->host_name), self->port) == 0) {
                enter_state(self, 6, 0);
                return;
            }
        } else {
            if (CALL(NetPeer_Host, Net_Object, String_Text(&self->player_name), self->port) == 0) {
                enter_state(self, 7, 0);
                return;
            }
        }
        enter_state(self, 4, -1);
        return;

    case 6: {
        uint32_t head;
        uint32_t node;

        if (self->time == 0) {
            CALL(LanScreen_PointAtButton, self, 4);
            self->time++;
        }

        head = CALL(NetPeer_LockHostList, Net_Object);
        FIELD(uint32_t, frame, 0x14) = head;

        if (head != 0) {
            node = FIELD(uint32_t, head, 0x18);
            if (node != head) {
                FIELD(uint32_t, frame, 0x2c) = 0;
                FIELD(uint32_t, frame, 0x18) = node;
                FIELD(uint32_t, frame, 0x28) = 0;

                do {
                    uint32_t lines = (uint32_t)self->games.first;
                    int32_t count_s = (lines == 0)
                        ? 0
                        : sar32((int32_t)((uint32_t)self->games.last - lines), 4);
                    uint32_t count = (uint32_t)count_s;

                    if ((int32_t)FIELD(uint32_t, frame, 0x2c) == (int32_t)count) {
                        uint32_t added;
                        CALL(SharedRef_InitLanGame, frame + 0x48, 0, 0);
                        added = CALL(Mem_Alloc, sizeof(LanGame));
                        FIELD(uint32_t, frame, 0x10) = added;
                        if (added != 0) {
                            *(uint32_t *)added = 0;
                            CALL(Vector_ConstructWithAlloc, added + offsetof(LanGame, name), frame + 0x27);
                            CALL(TextSprite_Init, added + offsetof(LanGame, text_sprite));
                        }
                        else {
                            added = 0;
                        }
                        CALL(SharedRef_Set, frame + 0x48, added);
                        CALL(Vector_InsertLanGame, &self->games,
                                  (uint32_t)self->games.last, frame + 0x48);
                        CALL(SharedRef_DestructLanGame, frame + 0x48);
                    }

                    lines = (uint32_t)self->games.first;
                    {
                        LanGame *game = FIELD(LanGame *, lines + FIELD(uint32_t, frame, 0x28), 4);
                        FIELD(LanGame *, frame, 0x10) = game;

                        game->unknown_00 = FIELD(uint32_t, node, 0x10) != 0 ? FIELD(uint32_t, node, 0x14) : 0;

                        if (FIELD(uint32_t, node, 0x10) != 0) {
                            uint32_t wide = FIELD(uint32_t, FIELD(uint32_t, node, 0), 0x30);
                            uint32_t shown;
                            uint32_t j;
                            uint8_t *name = frame + 0x58;
                            name[0] = String_Blank;
                            for (j = 1; j < 0x104; j++) {
                                name[j] = 0;
                            }
                            if (wide != 0) {
                                CALL(String_WideToAnsiChecked, (uint32_t)name, wide, 0x104);
                            }
                            shown = FIELD(uint32_t, &game->name, 4);
                            if (shown == 0) {
                                shown = ADDR(String_Empty);
                            }
                            if (TextCompare((const uint8_t *)(uint32_t)shown, name) != 0) {
                                uint32_t len = TextLength(name);
                                if ((uint8_t)CALL(String_Reserve, &game->name, len, 1)) {
                                    CopyBytes((uint32_t)game->name.text, (uint32_t)name, len);
                                    CALL(String_SetLength, &game->name, len);
                                }
                                {
                                    uint32_t idx = CALL(Language_AdjustId, 1);
                                    CALL(Font_SetFaceByIndex, (uint8_t *)game + 0x94, idx);
                                    CALL(Font_SetColor, (uint8_t *)game + 0x94, 0xff);
                                    CALL(Font_SetShadowColor, (uint8_t *)game + 0x94, 0xffffffff);
                                    CALL(Font_SetWeight, (uint8_t *)game + 0x94, 700);
                                    CALL(Font_SetHeight, (uint8_t *)game + 0x94, 18);
                                    CALL(String_Assign, (uint8_t *)game + 0x94, &game->name);
                                    CALL(TextSprite_Draw, game->text_sprite);
                                }
                            }
                        }
                    }

                    node = FIELD(uint32_t, node, 0x18);
                    FIELD(uint32_t, frame, 0x2c)++;
                    FIELD(uint32_t, frame, 0x28) += sizeof(SharedRef);
                    FIELD(uint32_t, frame, 0x18) = node;
                } while (node != head);
            }
        }

        CALL(NetPeer_UnlockHostList, Net_Object);

        if (LAN_BACK()) {
            CALL(NetPeer_StopSearch, Net_Object);
            CALL(NetPeer_Close, Net_Object);
            enter_state(self, 4, -1);
            CALL(Sound_Play, 0x10000002, 0);
            return;
        }

        self->pointed_game = -1;
        FIELD(uint32_t, frame, 0x10) = 0x0e;
        {
            uint32_t index;
            uint32_t line;
            VCALL(self->pictures.list.ref.obj, 0, frame + 0x10);
            index = FIELD(uint32_t, frame, 0x10);
            VCALL(&self->pictures, ASSETLIST_USE, index, 0xffffffff);

            FIELD(uint32_t *, self, 0x38)[index] = 0;

            line = (uint32_t)((OwnedPtr *)self->pictures.list.images.first)[index].ptr;
            VCALL(line, SURFACE_GET_SIZE, frame + 0x40, frame + 0x44);
        }

        {
            uint8_t *layout = (uint8_t *)self->pictures.list.names;
            int32_t corner = ((AssetEntry *)layout)[14].priority;
            int32_t origin = ((AssetEntry *)layout)[1].priority;
            int32_t left = corner / 1000 + origin / 1000;
            int32_t mx = FIELD(int32_t, frame, 0x1c);
            int32_t width = FIELD(int32_t, frame, 0x40);

            if (mx >= left &&
                mx < left + width) {
                int32_t y = corner % 1000;
                uint32_t idx = 0;
                uint32_t off = 0;
                int32_t h = FIELD(int32_t, frame, 0x44);
                int32_t my = FIELD(int32_t, frame, 0x20);

                for (;;) {
                    uint32_t lines = (uint32_t)self->games.first;
                    uint32_t total;
                    if (lines == 0) {
                        break;
                    }
                    total = (uint32_t)sar32(
                        (int32_t)((uint32_t)self->games.last - lines), 4);
                    if (idx >= total) {
                        break;
                    }
                    LanGame *game = FIELD(LanGame *, lines + off, 4);
                    if (game->unknown_00 != 0 &&
                        my >= y &&
                        my < y + h) {
                        self->pointed_game = idx;
                        break;
                    }
                    idx++;
                    off += sizeof(SharedRef);
                    y = y + h;
                }
            }
        }

        {
            int32_t pointed = self->pointed_game;
            uint32_t lines = (uint32_t)self->games.first;
            uint32_t total = (lines == 0)
                ? 0
                : (uint32_t)sar32(
                    (int32_t)((uint32_t)self->games.last - lines), 4);

            if (((uint32_t)(pointed + 1) < total) &&
                ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 2))) {
                CALL(LanScreen_PointAtButton, self, pointed + 5);
                CALL(Sound_Play, 0x10000000, 0);
            }
            else if ((pointed - 1) >= 0 &&
                     ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 1))) {
                CALL(LanScreen_PointAtButton, self, pointed + 3);
                CALL(Sound_Play, 0x10000000, 0);
            }

            if (pointed >= 0) {
                if (LAN_OK()) {
                    uint32_t ptr = (uint32_t)self->player_name.text;
                    LanGame *game;
                    uint32_t ret;
                    if (ptr == 0) {
                        ptr = ADDR(String_Empty);
                    }
                    lines = (uint32_t)self->games.first;
                    game = FIELD(LanGame *, lines + pointed * sizeof(SharedRef), 4);
                    ret = CALL(NetPeer_Join, Net_Object, ptr, game->unknown_00);
                    if (ret == 0) {
                        enter_state(self, 7, 0);
                        CALL(Sound_Play, 0x10000001, 0);
                    }
                }
            }
        }
        break;
    }

    case 7: {
        switch (self->time) {
        case 0:
            CALL(Net_Reset);
            self->time++;
            break;

        case 1: {
            if (LAN_BACK()) {
                CALL(NetPeer_Close, Net_Object);
                enter_state(self, 4, -1);
                CALL(Sound_Play, 0x10000002, 0);
                return;
            }
            if (CALL(NetPeer_HasBothPlayers) != 0) {
                self->time++;
            }
            return;
        }

        case 2: {
            uint32_t len_orig = self->player_name.length;
            uint32_t maxlen = String_NoPosition;
            uint32_t ebx = len_orig;
            if (maxlen < ebx) {
                ebx = maxlen;
            }

            if ((uint32_t)&self->player_name == ADDR(Lan_MyName)) {
                uint32_t node;
                uint32_t rem;
                uint32_t move;
                if (Lan_MyNameLength < ebx) {
                    CALL(String_ThrowOutOfRange);
                }
                CALL(Str_Unshare, ADDR(Lan_MyName));
                node = Lan_MyNameLength;
                rem = (uint32_t)(node - ebx);
                move = maxlen;
                if (rem < move) {
                    move = rem;
                }
                if (move != 0) {
                    uint32_t data = Lan_MyNameText;
                    uint32_t dst = (uint32_t)(data + ebx);
                    uint32_t src = (uint32_t)(dst + move);
                    uint32_t count = (uint32_t)(rem - move);
                    uint32_t newlen;
                    CALL(Mem_MoveBytes, dst, src, count);
                    newlen = Lan_MyNameLength - move;
                    if ((uint8_t)CALL(String_Reserve, ADDR(Lan_MyName), newlen, 0)) {
                        CALL(String_SetLength, ADDR(Lan_MyName), newlen);
                    }
                }
                CALL(String_Erase, ADDR(Lan_MyName), 0, 0);
            }
            else {
                int optimized = 0;
                uint32_t srcptr = 0;
                if (ebx != 0 && ebx == len_orig) {
                    srcptr = (uint32_t)self->player_name.text;
                    if (srcptr == 0) {
                        srcptr = ADDR(String_Empty);
                    }
                    if (*(uint8_t *)(srcptr - 1) < 0xfe) {
                        optimized = 1;
                    }
                }

                if (optimized) {
                    uint32_t ptr;
                    CALL(String_Tidy, ADDR(Lan_MyName), 1);
                    ptr = (uint32_t)self->player_name.text;
                    if (ptr == 0) {
                        ptr = ADDR(String_Empty);
                    }
                    Lan_MyNameText = ptr;
                    Lan_MyNameLength = self->player_name.length;
                    Lan_MyRecordText = self->player_name.room;
                    *(uint8_t *)(ptr - 1) = (uint8_t)(*(uint8_t *)(ptr - 1) + 1);
                }
                else {
                    if ((uint8_t)CALL(String_Reserve, ADDR(Lan_MyName), ebx, 1)) {
                        uint32_t src = (uint32_t)self->player_name.text;
                        uint32_t dst = Lan_MyNameText;
                        if (src == 0) {
                            src = ADDR(String_Empty);
                        }
                        CopyBytes(dst, src, ebx);
                        Lan_MyNameLength = ebx;
                        *(uint8_t *)(Lan_MyNameText + ebx) = 0;
                    }
                }
            }

            CALL(NetPeer_GetPlayerName, Net_Object,
                      frame + 0x30, 1);

            {
                uint32_t len2 = FIELD(uint32_t, frame, 0x38);
                uint32_t max2 = String_NoPosition;
                uint32_t ebx2 = len2;
                int optimized2 = 0;
                uint32_t srcptr = 0;
                if (max2 < ebx2) {
                    ebx2 = max2;
                }
                if (ebx2 != 0 && ebx2 == len2) {
                    srcptr = FIELD(uint32_t, frame, 0x34);
                    if (srcptr == 0) {
                        srcptr = ADDR(String_Empty);
                    }
                    if (*(uint8_t *)(srcptr - 1) < 0xfe) {
                        optimized2 = 1;
                    }
                }

                if (optimized2) {
                    uint32_t ptr;
                    CALL(String_Tidy, ADDR(Lan_TheirName), 1);
                    ptr = FIELD(uint32_t, frame, 0x34);
                    if (ptr == 0) {
                        ptr = ADDR(String_Empty);
                    }
                    Lan_TheirNameText = ptr;
                    Lan_TheirNameLength = FIELD(uint32_t, frame, 0x38);
                    Lan_TheirRecordText = FIELD(uint32_t, frame, 0x3c);
                    *(uint8_t *)(ptr - 1) = (uint8_t)(*(uint8_t *)(ptr - 1) + 1);
                }
                else {
                    if ((uint8_t)CALL(String_Reserve, ADDR(Lan_TheirName), ebx2, 1)) {
                        uint32_t src = FIELD(uint32_t, frame, 0x34);
                        uint32_t dst = Lan_TheirNameText;
                        if (src == 0) {
                            src = ADDR(String_Empty);
                        }
                        CopyBytes(dst, src, ebx2);
                        Lan_TheirNameLength = ebx2;
                        *(uint8_t *)(Lan_TheirNameText + ebx2) = 0;
                    }
                }
            }

            RELEASE_THEIR_NAME((String *)(frame + 0x30));
            CALL(Duel_SetUp, 3, 0);
            self->time++;
            break;
        }

        case 3:
            if (CALL(Net_ExchangeDecks) != 0) {
                self->time++;
            }
            if (CALL(Net_IsLost) != 0) {
                CALL(NetPeer_Close, Net_Object);
                enter_state(self, 8, 0);
            }
            break;

        case 4:
            self->next_scene = 7;
            break;
        }
        break;
    }

    case 8:
        CALL(NetPeer_Close, Net_Object);
        self->next_scene = 4;
        break;
    }
}
