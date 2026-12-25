/* The messages and questions in a box */
#include "../types/cursor.h"
#include "../types/std.h"

GAME_EMPTY_INIT(0x5bf4d0, Pointer_StaticInit)

/* makes room for the dialog's text and has it freed when the program exits */
GAME_FN(0x5bf500, THISCALL, uint32_t, DuelDialog_StaticInitText, (void *self)) {
    CALL(Dialog_ConstructText, self);
    return CALL(Dialog_FreeTextAtExit);
}

/* starts the dialog's text over, remembering the top byte of the dialog pointer */
GAME_FN(0x5bf510, THISCALL, void, Dialog_ConstructText, (void *self)) {
    Dialog_NextText = (uint8_t)((uintptr_t)self >> 24);
    Dialog_NextTextStart = 0;
    Dialog_NextTextLength = 0;
    Dialog_NextTextRoom = 0;
}

/* has the dialog's text freed when the program exits */
GAME_FN(0x5bf530, CDECLCALL, uint32_t, Dialog_FreeTextAtExit, (void)) {
    return CALL(Exit_Register, AT_Dialog_FreeText);
}

/* lets go of the dialog's next text and forgets it */
GAME_FN(0x5bf540, CDECLCALL, void, Dialog_FreeText, (void)) {
    uint32_t text = Dialog_NextTextStart;

    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }

    Dialog_NextTextStart = 0;
    Dialog_NextTextLength = 0;
    Dialog_NextTextRoom = 0;
}

/* builds the text of a dialog: fetches it by index or pointer and replaces the markers in it */
typedef struct TmpStr {
    uint8_t alloc;      /* 0x00 */
    char *text;         /* 0x04 */
    uint32_t length;    /* 0x08 */
    uint32_t room;      /* 0x0c */
} TmpStr;
_Static_assert(offsetof(TmpStr, text) == 4 && offsetof(TmpStr, length) == 8, "TmpStr");

/* the length of a plain text, or of one at a fixed address of the original program */
static uint32_t text_length(uintptr_t text) {
    const char *s = (const char *)text;
    uint32_t length = 0;
    while (s[length] != '\0') length++;
    return length;
}

GAME_FN(0x5bf590, CDECLCALL, uint8_t *, Dialog_FormatText, (uint8_t *out, uint32_t arg)) {
    TmpStr formatted;
    char *source = (char *)arg;
    uint32_t length, pos, i;

    if ((arg & 0xfffe0000) == 0)
        source = (char *)CALL(Dialog_Text, arg);
    if (CALL(Crt_StrNCompare, source, 0x5efd40, 2) == 0)
        source += 2;

    formatted.alloc = (uint8_t)arg;
    CALL(String_Tidy, &formatted, 0);
    length = text_length((uintptr_t)source);
    if ((uint8_t)CALL(String_Reserve, &formatted, length, 1) != 0) {
        char *dest = formatted.text;
        for (i = 0; i < length; i++) dest[i] = source[i];
        CALL(String_SetLength, &formatted, length);
    }

    /* a two-character marker whose second character is a digit stands for the text of that digit */
    pos = String_NoPosition;
    for (;;) {
        pos = CALL(String_RFind, &formatted, 0x5efd3c, pos, text_length(0x5efd3c));
        if (pos == String_NoPosition) break;
        const char *next_char;
        if (formatted.length < pos + 1 || formatted.text == 0) {
            next_char = (const char *)ADDR(String_Empty);
        } else {
            CALL(String_Freeze, &formatted);
            next_char = formatted.text + pos + 1;
        }
        int32_t c = (int32_t)(int8_t)*next_char;
        if (c >= 0x30 && c <= 0x39) {
            char *replacement = GAME_VAR(char *, ADDR(Dialog_DigitStrings) + c * 4);
            CALL(String_Replace, &formatted, pos, 2, replacement, text_length((uintptr_t)replacement));
        }
        pos = pos - (pos != 0);
    }

    /* the other marker becomes <BR>, but only for language 0 and never inside a double-byte character */
    for (;;) {
        pos = CALL(String_RFind, &formatted, 0x5ec804, pos, text_length(0x5ec804));
        if (pos == String_NoPosition) break;
        int replace = 1;
        uint16_t language = (uint16_t)CALL(Language_Get);
        if (language == 0) {
            const char *marker;
            uint32_t len = formatted.length;
            if (len < pos || formatted.text == 0) {
                marker = (const char *)ADDR(String_Empty);
            } else {
                uint8_t users = (uint8_t)formatted.text[-1];
                if (users != 0 && users != 0xff)
                    CALL(String_Reserve, &formatted, len, 0);
                if (formatted.text != 0)
                    formatted.text[-1] = (char)0xff;
                marker = formatted.text + pos;
            }
            const char *begin = formatted.text;
            if (begin == 0) begin = (const char *)ADDR(String_Empty);
            if (CALL(Mbs_ValidateRange, begin, marker) != 0)
                replace = 0;
        }
        if (replace)
            CALL(String_Replace, &formatted, pos, 1, STR(0x5eb5d8, "<BR>"), text_length(STR(0x5eb5d8, "<BR>")));
        pos = pos - (pos != 0);
    }

    out[0] = formatted.alloc;
    FIELD(uint32_t, out, 4) = 0;
    FIELD(uint32_t, out, 8) = 0;
    FIELD(uint32_t, out, 0xc) = 0;
    CALL(String_AssignSub, out, &formatted, 0, String_NoPosition);
    if (formatted.text != 0) {
        uint8_t users = (uint8_t)formatted.text[-1];
        if (users != 0 && users != 0xff) {
            formatted.text[-1] = (char)(users - 1);
            return out;
        }
        CALL(Mem_Free, formatted.text - 1);
    }
    return out;
}

/* formats the text of the coming dialog and takes it over into the dialog's own string */
GAME_FN(0x5bf800, CDECLCALL, void, Dialog_SetText, (uint32_t message)) {
    String formatted;
    Dialog_Answer = 0;
    Dialog_Kind = 0;
    String *source = (String *)CALL(Dialog_FormatText, (uint32_t)&formatted, message);
    String *dialog = (String *)ADDR(Dialog_NextText);
    uint32_t npos = String_NoPosition;
    uint32_t count = source->length;
    if (npos < count)
        count = npos;

    if (source == dialog) {
        /* assigned to itself: cut off what follows the first count characters */
        if (Dialog_NextTextLength < count)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, dialog);
        uint32_t length = Dialog_NextTextLength;
        uint32_t tail = npos;
        if (length - count < tail)
            tail = length - count;
        if (tail != 0) {
            uint32_t end = Dialog_NextTextStart + count;
            CALL(Mem_MoveBytes, end, end + tail, length - tail - count);
            uint32_t new_length = Dialog_NextTextLength - tail;
            if (CALL(String_Reserve, dialog, new_length, 0) & 0xff)
                CALL(String_SetLength, dialog, new_length);
        }
        CALL(String_Erase, dialog, 0, 0);
    } else {
        int shared = 0;
        if (count != 0 && count == source->length) {
            uint32_t text = FIELD(uint32_t, source, 4);
            if (text == 0)
                text = ADDR(String_Empty);
            if (*(uint8_t *)(text - 1) < 0xfe) {
                /* share the source's text and count one more user */
                CALL(String_Tidy, dialog, 1);
                uint32_t taken = FIELD(uint32_t, source, 4);
                if (taken == 0)
                    taken = ADDR(String_Empty);
                Dialog_NextTextStart = taken;
                Dialog_NextTextLength = source->length;
                Dialog_NextTextRoom = source->room;
                *(uint8_t *)(taken - 1) += 1;
                shared = 1;
            }
        }
        if (!shared && (CALL(String_Reserve, dialog, count, 1) & 0xff)) {
            uint8_t *from = (uint8_t *)source->text;
            if (from == NULL)
                from = (uint8_t *)ADDR(String_Empty);
            uint8_t *to = (uint8_t *)Dialog_NextTextStart;
            for (uint32_t i = 0; i < count; i++)
                to[i] = from[i];
            CALL(String_SetLength, dialog, count);
        }
    }

    if (formatted.text != NULL) {
        uint8_t *users = (uint8_t *)formatted.text - 1;
        uint8_t left = *users;
        if (left != 0 && left != 0xff) {
            *users = (uint8_t)(left - 1);
            Dialog_IsWaiting = 1;
            return;
        }
        CALL(Mem_Free, users);
    }
    Dialog_IsWaiting = 1;
}

/* Records which dialog to show and its parameter, see enum dialog_kind */
GAME_FN(0x5bf9a0, CDECLCALL, void, Dialog_SetKind, (uint32_t kind, uint32_t param)) {
    Dialog_Kind = kind;
    Dialog_Param = param;
}

/* the shared ref in the duel screen that holds the open dialog */
static SharedRef *Dialog_Slot(void)
{
    return &FIELD(SharedRef, DuelField_Instance, 0x1304);
}

/* the text the dialog should show, or the empty one */
static char *Dialog_Text(void)
{
    char *text = (char *)Dialog_NextTextStart;
    return text ? text : &String_Empty;
}

/* opens the waiting window, 1 while one is open */
GAME_FN(0x5bf9c0, CDECLCALL, uint32_t, Dialog_Run, (void)) {
    SharedRef *slot = Dialog_Slot();

    if (slot->obj != NULL && FIELD(uint8_t, slot->obj, 4) != 0) {   /* the open dialog is still up */
        return 1;
    }
    if (Dialog_IsWaiting == 0) {
        return 0;
    }

    uint32_t dialog = 0;
    switch (Dialog_Kind) {
    case DIALOG_MESSAGE:
        dialog = CALL(Mem_Alloc, 0x120);
        if (dialog) dialog = CALL(OkDialog_Construct, dialog, Dialog_Text());
        break;
    case DIALOG_TWO_CHOICES:
        dialog = CALL(Mem_Alloc, 0x104);
        if (dialog) dialog = CALL(ChoiceDialog_Construct, dialog, Dialog_Text(), 2, 0xffffffff);
        break;
    case DIALOG_THREE_CHOICES:
        dialog = CALL(Mem_Alloc, 0x104);
        if (dialog) dialog = CALL(ChoiceDialog_Construct, dialog, Dialog_Text(), 3, Dialog_Param);
        break;
    case DIALOG_MONSTER_TYPE:
        dialog = CALL(Mem_Alloc, 0x194);
        if (dialog) dialog = CALL(TypeDialog_Construct, dialog, Dialog_Text());
        break;
    case DIALOG_ATTRIBUTES:
        dialog = CALL(Mem_Alloc, 0x1a0);
        if (dialog) {
            char *text = Dialog_Text();
            uint32_t param = Dialog_Param;
            dialog = CALL(AttributeDialog_Construct, dialog, text, param & 0xff, (param >> 8) & 0xff);
        }
        break;
    case DIALOG_POSITION:
        dialog = CALL(Mem_Alloc, 0x25c);
        if (dialog) {
            char *text = Dialog_Text();
            uint32_t param = Dialog_Param;
            uint32_t marked_first = (param & 0xffff0000) == 0;
            uint32_t kind = CALL(Card_FromKind, param) & 0xffff;
            dialog = CALL(PositionDialog_Construct, dialog, text, kind, marked_first);
        }
        break;
    case DIALOG_COIN:
        dialog = CALL(Mem_Alloc, 0x17c);
        if (dialog) dialog = CALL(CoinDialog_Construct, dialog, Dialog_Text());
        break;
    case DIALOG_DISCARD:
        dialog = CALL(Mem_Alloc, 0xec);
        if (dialog) dialog = CALL(DiscardDialog_Construct, dialog, Dialog_Text());
        break;
    case DIALOG_RITUAL_LEVELS:
        dialog = CALL(Mem_Alloc, 0x178);
        if (dialog) dialog = CALL(RitualDialog_Construct, dialog, Dialog_Text(), Dialog_Param);
        break;
    default:    /* DIALOG_YES_NO */
        dialog = CALL(Mem_Alloc, 0x158);
        if (dialog) dialog = CALL(YesNoDialog_Construct, dialog, Dialog_Text());
        break;
    }

    slot = Dialog_Slot();
    VCALL(slot, 4);
    if (dialog != 0) {
        slot->obj = (void *)dialog;
        slot->next = slot->prev = slot;
    }
    Dialog_IsWaiting = 0;
    return 1;
}

GAME_FN(0x5bfcc0, CDECLCALL, uint32_t, Dialog_SetAnswer, (uint32_t answer)) {
    Dialog_Answer = (uint16_t)answer;
    return CALL(Cursor_Set, Cursor_Player, Cursor_Place, Cursor_Index);
}

GAME_EMPTY_INIT(0x5bfe80, DuelDialog_StaticInit)
