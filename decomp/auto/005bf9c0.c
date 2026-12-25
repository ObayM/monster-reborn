#include "../types/cursor.h"
#include "../types/std.h"

/* the text the dialog should show, or the empty one */
static char *Dialog_Text(void)
{
    char *text = (char *)Dialog_NextTextStart;
    return text ? text : &String_Empty;
}

/* opens the waiting window, 1 while one is open */
GAME_FN(0x5bf9c0, CDECLCALL, uint32_t, Dialog_Run, (void)) {
    SharedRef *slot = &FIELD(SharedRef, DuelField_Instance, 0x1304);

    if (slot->obj != NULL && FIELD(uint8_t, slot->obj, 4) != 0) {
        return 1;
    }
    if (Dialog_IsWaiting == 0) {
        return 0;
    }

    void *obj = NULL;
    switch (Dialog_Kind) {
    case DIALOG_MESSAGE:
        obj = (void *)CALL(Mem_Alloc, 0x120);
        if (obj) {
            obj = (void *)CALL(OkDialog_Construct, obj, Dialog_Text());
        }
        break;
    case DIALOG_TWO_CHOICES:
        obj = (void *)CALL(Mem_Alloc, 0x104);
        if (obj) {
            obj = (void *)CALL(ChoiceDialog_Construct, obj, Dialog_Text(), 2, 0xffffffff);
        }
        break;
    case DIALOG_THREE_CHOICES:
        obj = (void *)CALL(Mem_Alloc, 0x104);
        if (obj) {
            obj = (void *)CALL(ChoiceDialog_Construct, obj, Dialog_Text(), 3, Dialog_Param);
        }
        break;
    case DIALOG_MONSTER_TYPE:
        obj = (void *)CALL(Mem_Alloc, 0x194);
        if (obj) {
            obj = (void *)CALL(TypeDialog_Construct, obj, Dialog_Text());
        }
        break;
    case DIALOG_ATTRIBUTES: {
        obj = (void *)CALL(Mem_Alloc, 0x1a0);
        if (obj) {
            char *text = Dialog_Text();
            uint32_t param = Dialog_Param;
            obj = (void *)CALL(AttributeDialog_Construct, obj, text, param & 0xff, (param >> 8) & 0xff);
        }
        break;
    }
    case DIALOG_POSITION: {
        obj = (void *)CALL(Mem_Alloc, 0x25c);
        if (obj) {
            char *text = Dialog_Text();
            uint32_t param = Dialog_Param;
            uint32_t marked_first = (param & 0xffff0000) == 0;
            uint32_t kind = CALL(Card_FromKind, param) & 0xffff;
            obj = (void *)CALL(PositionDialog_Construct, obj, text, kind, marked_first);
        }
        break;
    }
    case DIALOG_COIN:
        obj = (void *)CALL(Mem_Alloc, 0x17c);
        if (obj) {
            obj = (void *)CALL(CoinDialog_Construct, obj, Dialog_Text());
        }
        break;
    case DIALOG_DISCARD:
        obj = (void *)CALL(Mem_Alloc, 0xec);
        if (obj) {
            obj = (void *)CALL(DiscardDialog_Construct, obj, Dialog_Text());
        }
        break;
    case DIALOG_RITUAL_LEVELS:
        obj = (void *)CALL(Mem_Alloc, 0x178);
        if (obj) {
            obj = (void *)CALL(RitualDialog_Construct, obj, Dialog_Text(), Dialog_Param);
        }
        break;
    default:    /* DIALOG_YES_NO */
        obj = (void *)CALL(Mem_Alloc, 0x158);
        if (obj) {
            obj = (void *)CALL(YesNoDialog_Construct, obj, Dialog_Text());
        }
        break;
    }

    slot = &FIELD(SharedRef, DuelField_Instance, 0x1304);
    VCALL(slot, 4);
    if (obj != NULL) {
        slot->obj = obj;
        slot->next = slot->prev = slot;
    }
    Dialog_IsWaiting = 0;
    return 1;
}
