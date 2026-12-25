#include "../cards.h"
#include "../types/std.h"

/* one entry of the duel screen's list of dialogs */
typedef struct DialogNode {
    uint32_t unused;        /* 0x00 */
    void *dialog;           /* 0x04 */
    uint32_t tail[2];       /* 0x08 */
} DialogNode;

/* the two pointers the duel screen keeps its dialogs between */
typedef struct DialogList {
    DialogNode *first;      /* 0x132c */
    DialogNode *end;        /* 0x1330  one past the last entry */
} DialogList;

/* runs the duel screen's reaction to a changed card once, then waits while any of its dialogs is busy with it */
GAME_FN(0x407440, CDECLCALL, void, Command_ReactToCardChange, (void)) {
    uint32_t current = Event_Current;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t id = CALL(Card_FromKind, current >> 16) & 0xffff;
    uint32_t place = Event_Arg2 & 0xffff;
    uint8_t state = Command_State;

    if ((state & 0x7f) == 0) {
        uint32_t kind = CALL(Card_Kind, id) & 0xffff;
        CALL(Reaction_OnCardChanged, player, kind, place);
        uint32_t next = Command_State;
        Command_State = next ^ (((next + 1) ^ next) & 0x7f);
    }

    DialogList *dialogs = &FIELD(DialogList, (void *)(uintptr_t)DuelField_Instance, 0x132c);
    for (DialogNode *node = dialogs->first; node != dialogs->end; node++)
        if ((uint8_t)VCALL(node->dialog, 0x04))     /* the dialog is still busy with the card */
            return;

    END_COMMAND();
}
