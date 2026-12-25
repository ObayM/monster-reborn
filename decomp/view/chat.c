/* Chat balloons in a network duel */
#include "../types/tutorial.h"

/* constructs the object: runs two initialization calls, sets its vtable, registers it globally, and initializes table fields */
GAME_FN(0x48d8f0, THISCALL, Chat *, Chat_Construct, (Chat *self)) {
    CALL(ScreenObject_Construct, self, 3);
    CALL(Array_ConstructEach, &self->balloons[0], 0xc4, 2, AT_Balloon_Construct, AT_Balloon_Destruct);
    CALL(Array_ConstructEach, &self->lines[0], 0x10, 2, AT_Vector_ConstructElement, AT_RefString_Tidy);

    self->object.vtbl = ADDR(Chat_Vtable);
    Chat_Instance = (uint32_t)self;
    self->object.layer = 0xffffff00u;

    for (int i = 0; i < 2; i++) {
        self->time_left[i] = 0;
        FIELD(uint32_t, &self->balloons[i], 0x08) = 4;
    }

    return self;
}

/* always false */
GAME_FN(0x48d9a0, THISCALL, uint8_t, Chat_IsBusy, (uint8_t *self))
{
    return 0;
}

GAME_DELETE(0x48d9b0, Chat_Delete, Chat_Destruct)

/* destroys the two embedded containers and then the base subobject */
GAME_FN(0x48d9d0, THISCALL, uint32_t, Chat_Destruct, (Chat *self)) {
    CALL(Array_DestructEach, &self->lines[0], 0x10, 2, AT_RefString_Tidy);
    CALL(Array_DestructEach, &self->balloons[0], 0xc4, 2, AT_Balloon_Destruct);
    return CALL(ScreenObject_Destruct, self);
}

/* the length of a plain text, read one byte at a time */
static uint32_t text_length(const char *text)
{
    const volatile uint8_t *p = (const volatile uint8_t *)text;
    uint32_t count = 0;
    while (p[count] != 0) {
        count++;
    }
    return count;
}

static void copy_bytes(void *dst, const void *src, uint32_t count)
{
    volatile uint8_t *d = (volatile uint8_t *)dst;
    const volatile uint8_t *s = (const volatile uint8_t *)src;
    uint32_t i;
    for (i = 0; i < count; i++) {
        d[i] = s[i];
    }
}

/* builds a font-tagged line from a player's name and text, stores it as that player's chat line and shows it in the player's balloon */
GAME_FN(0x48da50, THISCALL, void, Chat_ShowLine, (uint32_t self, uint32_t player, const char *text)) {
    String line;
    uint32_t count;
    uint32_t old_length;
    uint32_t total;
    uint32_t target;
    uint32_t shown;
    uint32_t balloon_scale;
    uint32_t balloon;
    uint32_t width;
    uint32_t text_addr;

    line.alloc = (uint8_t)player;
    CALL(String_Tidy, &line, 0);

    count = text_length((const char *)STR(0x5ec870, "<FONT color=\"#0000FF\">"));
    if ((CALL(String_Reserve, &line, count, 1) & 0xff) != 0) {
        char *dst = line.text;
        char *end;
        copy_bytes(dst, (const void *)STR(0x5ec870, "<FONT color=\"#0000FF\">"), count);
        end = line.text;
        line.length = count;
        end[count] = '\0';
    }

    {
        const char *name = (const char *)CALL(Lan_GetName, player);
        count = text_length(name);
        old_length = line.length;
        if (String_NoPosition - old_length <= count) {
            CALL(String_ThrowLengthError);
        }
        if (count != 0) {
            old_length = line.length;
            total = old_length + count;
            if ((CALL(String_Reserve, &line, total, 0) & 0xff) != 0) {
                char *dst;
                old_length = line.length;
                dst = line.text + old_length;
                copy_bytes(dst, name, count);
                CALL(String_SetLength, &line, total);
            }
        }
    }

    count = text_length((const char *)STR(0x5ec860, "</FONT><BR> "));
    old_length = line.length;
    if (String_NoPosition - old_length <= count) {
        CALL(String_ThrowLengthError);
    }
    if (count != 0) {
        old_length = line.length;
        total = old_length + count;
        if ((CALL(String_Reserve, &line, total, 0) & 0xff) != 0) {
            char *dst;
            old_length = line.length;
            dst = line.text + old_length;
            copy_bytes(dst, (const void *)STR(0x5ec860, "</FONT><BR> "), count);
            CALL(String_SetLength, &line, total);
        }
    }

    count = text_length(text);
    old_length = line.length;
    if (String_NoPosition - old_length <= count) {
        CALL(String_ThrowLengthError);
    }
    if (count != 0) {
        old_length = line.length;
        total = old_length + count;
        if ((CALL(String_Reserve, &line, total, 0) & 0xff) != 0) {
            char *dst;
            old_length = line.length;
            dst = line.text + old_length;
            copy_bytes(dst, text, count);
            CALL(String_SetLength, &line, total);
        }
    }

    target = self + 0x198 + (player << 4);
    CALL(String_AssignSub, target, &line, 0, String_NoPosition);

    shown = *(uint32_t *)(target + 4);
    if (shown == 0) {
        shown = ADDR(String_Empty);
    }

    /* balloons[player]: player * 0xc4 + 0x10 */
    balloon_scale = player + player * 2;
    balloon_scale <<= 4;
    balloon_scale += player;
    balloon = self + balloon_scale * 4 + 0x10;
    width = ((uint32_t)(-(int32_t)(player != 0)) & 0xfffffe70) + 0x1f4;

    CALL(Balloon_Show, balloon, 0x104, width, shown, 9 - player, 0);

    text_addr = (uint32_t)line.text;
    *(uint32_t *)(self + 0x1b8 + player * 4) = 0x20;

    if (text_addr != 0) {
        uint8_t *bytes = (uint8_t *)text_addr;
        uint8_t users = *(bytes - 1);
        if (users != 0 && users != 0xff) {
            *(bytes - 1) = (uint8_t)(users - 1);
        } else {
            CALL(Mem_Free, (uint32_t)(bytes - 1));
        }
    }
}

/* counts down both chat line timers and hides a balloon when its timer runs out */
GAME_FN(0x48dcd0, THISCALL, uint32_t, Chat_Update, (Chat *self)) {
    for (uint32_t player = 0; player < 2; player++) {
        if (self->time_left[player] != 0 && --self->time_left[player] == 0) {
            self->balloons[player].active = 0;
        }
    }
    return (uint32_t)(self + 1);
}

GAME_FN(0x48dd00, CDECLCALL, void, Chat_AddLine, (uint32_t player, const char *text)) {
    if (CALL(Duel_IsNetGame) != 0) {
        CALL(Chat_ShowLine, Chat_Instance, player, text);
    }
}

/* returns whether a net-game player still has time left on a chat line */
GAME_FN(0x48dd20, CDECLCALL, uint32_t, Chat_IsLineShown, (int32_t index)) {
    if (CALL(Duel_IsNetGame) == 0) {
        return 0;
    }
    Chat *chat = (Chat *)(uintptr_t)Chat_Instance;
    return (int32_t)chat->time_left[index] > 0;
}

GAME_EMPTY_INIT(0x48dd50, Chat_StaticInit)
