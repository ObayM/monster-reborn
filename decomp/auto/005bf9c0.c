#include "../types/cursor.h"
#include "../types/std.h"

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
