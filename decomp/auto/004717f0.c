#include "../types/deck_table.h"
#include "../types/deck_windows.h"
#include "../types/list_screen.h"

/* lets go of the object a shared-ref slot holds */
static void RefSlot_Release(SharedRef *ref) {
    VCALL(ref, 4);
}

/* installs a freshly built object into a shared-ref slot: let the old one go, then link the new one to itself */
static void RefSlot_Replace(SharedRef *ref, uint32_t obj) {
    VCALL(ref, 4);
    if (obj) {
        ref->obj = (void *)obj;
        ref->prev = ref;
        ref->next = ref;
    }
}

/* builds "<folder><name>.ydc" and loads or saves the deck with it; returns the store's result */
static uint32_t DeckPath_SaveOrLoad(ListScreen *screen, uint32_t load) {
    uint32_t folder_text[4] = {0, 0, 0, 0};
    uint32_t name_text[4] = {0, 0, 0, 0};
    uint32_t path[4] = {0, 0, 0, 0};
    uint32_t folder, name, folder_and_name, deck_table, result;

    folder = CALL(String_ConcatCStr, folder_text, &screen->folder, ADDR(Path_Backslash));
    name = CALL(TextInput_GetText, &screen->name);
    folder_and_name = CALL(String_ConcatCStr, name_text, folder, name);
    CALL(String_ConcatCStr, path, folder_and_name, STR(0x5ebc84, ".ydc"));

    deck_table = CALL(DeckFile_GetCurrent);
    if (load) {
        result = CALL(DeckStore_LoadDeck, deck_table, 0, path[0], path[1], path[2], path[3], 1);
    } else {
        result = CALL(DeckStore_SaveDeck, deck_table, 0, path[0], path[1], path[2], path[3]);
    }

    CALL(String_Tidy, name_text, 1);
    CALL(String_Tidy, folder_text, 1);
    return result;
}

/* shows a warning whose text scrolls */
static void ShowWarning(ListScreen *screen, uint32_t id) {
    uint32_t window = CALL(Mem_Alloc, 0x348);
    uint32_t made = 0;
    if (window) {
        uint32_t text[4] = {0, 0, 0, 0};
        uint8_t empty = 0;
        uint32_t source = CALL(Dialog_Text, id);
        uint32_t mouse;
        CALL(String_Construct, text, source, &empty);
        mouse = CALL(Panel_GetMouse, screen);
        made = CALL(WarningWindow_Construct, window, mouse, text[0], text[1], text[2], text[3], 0x190, 0x12c);
    }
    RefSlot_Replace(&screen->warning, made);
}

/* shows a notice with one OK button */
static void ShowNotice(ListScreen *screen) {
    uint32_t window = CALL(Mem_Alloc, 0x1c0);
    uint32_t made = 0;
    if (window) {
        made = CALL(NoticeWindow_Construct, window, screen->panel.mouse, 0, 0x190, 0x12c);
    }
    RefSlot_Replace(&screen->notice, made);
}

/* shows a yes or no question at the given spot */
static void ShowQuestion(ListScreen *screen, uint32_t x, uint32_t y) {
    uint32_t window = CALL(Mem_Alloc, 0x288);
    uint32_t made = 0;
    if (window) {
        made = CALL(QuestionWindow_Construct, window, 0, screen->panel.mouse, x, y);
    }
    RefSlot_Replace(&screen->question, made);
}

/* Loads or saves once confirmed, asking first where needed. */
GAME_FN(0x4717f0, THISCALL, void, ListScreen_UpdateAnswer, (ListScreen *screen)) {
    uint32_t state = screen->state;
    uint32_t kind, found, result, center_x, center_y;
    QuestionWindow *question;
    WarningWindow *warning;
    NoticeWindow *notice;

    if (state - 1 > 3) return;

    switch (state) {
    case 1:
        kind = screen->kind;
        switch (kind) {
        case LIST_SCREEN_IMPORT:
            found = CALL(ListScreen_FindName, screen);
            if (found == 0) goto clear_state;
            result = DeckPath_SaveOrLoad(screen, 1);
            ((DeckTable *)DeckTable_Current)->undo.newest = 0;
            DeckTable_Current->undo.oldest = 0;
            DeckTable_Current->undo.current = 0;
            DeckTable_Current->cursor[1] = 0;
            DeckTable_Current->cursor_row = 0;
            if (result == 0) {
                screen->panel.progress = 0;
                screen->panel.state = PANEL_SWITCHING;
                CALL(PointerGlide_Start, Pointer_Object, screen->panel.return_x, screen->panel.return_y);
                DeckTable_Current->anim_state = 10;
                goto clear_state;
            }
            if (result == 10) {
                ShowWarning(screen, 0x102b);
                screen->state = 3;
            } else if (result == 11) {
                ShowWarning(screen, 0x102a);
                screen->state = 4;
            } else {
                ShowWarning(screen, 0x1029);
                screen->state = 3;
            }
            return;
        case LIST_SCREEN_EXPORT:
            found = CALL(ListScreen_FindName, screen);
            if (found == 0) {
                CALL(DeckTable_StoreDeck, DeckTable_Current);
                DeckPath_SaveOrLoad(screen, 0);
                ShowNotice(screen);
                screen->state = screen->state + 2;
                return;
            }
            center_x = 0;
            center_y = 0;
            CALL(Panel_GetCenter, screen, &center_x, &center_y);
            ShowQuestion(screen, center_x, center_y);
            screen->state = screen->state + 1;
            return;
        case LIST_SCREEN_REPLAY_LOAD:
        case LIST_SCREEN_REPLAY_LOAD_ALL:
            found = CALL(ListScreen_FindName, screen);
            if (found == 0) goto clear_state;
            screen->unknown_fe4 = 0;
            goto close_panel;
        case LIST_SCREEN_REPLAY_SAVE:
            found = CALL(ListScreen_FindName, screen);
            if (found == 0) {
                screen->state = screen->state + 2;
                return;
            }
            center_x = 0;
            center_y = 0;
            CALL(Panel_GetCenter, screen, &center_x, &center_y);
            ShowQuestion(screen, center_x, center_y);
            screen->state = screen->state + 1;
            return;
        default:
            return;
        }
    case 2:
        kind = screen->kind;
        if (kind == LIST_SCREEN_EXPORT) {
            question = screen->question.obj;
            if (question == NULL) return;
            if (question->panel.state != PANEL_CLOSED) return;
            if (question->chosen == 0) {
                CALL(DeckTable_StoreDeck, DeckTable_Current);
                result = DeckPath_SaveOrLoad(screen, 0);
                if (result == 0) {
                    ShowNotice(screen);
                    screen->state = screen->state + 1;
                    RefSlot_Release(&screen->question);
                    return;
                }
            } else {
                screen->state = 0;
            }
            RefSlot_Release(&screen->question);
            return;
        }
        if (kind != LIST_SCREEN_REPLAY_SAVE) return;
        question = screen->question.obj;
        if (question == NULL) return;
        if (question->panel.state != PANEL_CLOSED) return;
        if (question->chosen == 0) {
            screen->state = state + 1;
        } else {
            screen->state = 0;
        }
        RefSlot_Release(&screen->question);
        return;
    case 3:
        kind = screen->kind;
        if (kind == LIST_SCREEN_IMPORT) {
            warning = screen->warning.obj;
            if (warning == NULL) return;
            if (warning->panel.state != PANEL_CLOSED) return;
            RefSlot_Release(&screen->warning);
            goto clear_state;
        }
        if (kind == LIST_SCREEN_EXPORT) {
            notice = screen->notice.obj;
            if (notice == NULL) return;
            if (notice->panel.state != PANEL_CLOSED) return;
            screen->panel.progress = 0;
            screen->panel.state = PANEL_SWITCHING;
            CALL(PointerGlide_Start, Pointer_Object, screen->panel.return_x, screen->panel.return_y);
            RefSlot_Release(&screen->notice);
            goto clear_state;
        }
        if (kind != LIST_SCREEN_REPLAY_SAVE) return;
        screen->unknown_fe4 = 0;
        goto close_panel;
    default: /* 4 */
        if (screen->kind != LIST_SCREEN_IMPORT) return;
        warning = screen->warning.obj;
        if (warning == NULL) return;
        if (warning->panel.state != PANEL_CLOSED) return;
        RefSlot_Release(&screen->warning);
        DeckTable_Current->anim_state = 1;
        goto close_panel;
    }

close_panel:
    screen->panel.progress = 0;
    screen->panel.state = PANEL_SWITCHING;
    CALL(PointerGlide_Start, Pointer_Object, screen->panel.return_x, screen->panel.return_y);
clear_state:
    screen->state = 0;
}
