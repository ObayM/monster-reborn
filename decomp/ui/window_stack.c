/* Opening and closing the deck editor's windows */
#include "../types/deck_windows.h"
#include "../types/list_screen.h"

/* Length of a plain C string, for the texts the window is opened with. */
static uint32_t TextLength(const uint8_t *text)
{
    uint32_t length = 0;

    while (text[length] != 0) {
        ++length;
    }
    return length;
}

/* the slots of our own frame, four of them hold a string or a reference to the new window */
typedef struct OpenFrame {
    uint8_t unused_00[0x13];
    uint8_t alloc_298;          /* 0x13  the empty allocators of the screen's vectors and strings */
    uint32_t screen;            /* 0x14 */
    SharedRef ref;              /* 0x18  also the file name pattern */
    SharedRef last_ref;         /* 0x28 */
    SharedRef sort_ref;         /* 0x38  also the folder name */
    SharedRef screen_ref;       /* 0x48 */
    uint8_t unused_58[0x10];
    uint32_t value;             /* 0x68  the list kind or what was allocated */
    uint32_t alloc_288;         /* 0x6c */
    uint32_t word;              /* 0x70  an allocator, then the folder */
} OpenFrame;

/* the object of the reference added last */
static uint32_t TopWindow(WindowStack *stack)
{
    return (uint32_t)((SharedRef *)stack->windows.last)[-1].obj;
}

/* Makes the window of the given kind and puts it on top. */
GAME_FN(0x4757c0, THISCALL, uint32_t, WindowStack_Open,
        (WindowStack *stack, int32_t selector, uint32_t x, uint32_t y))
{
    OpenFrame *frame = (OpenFrame *)guest_frame();

    switch (selector) {
    case WINDOW_IMPORT:
    case WINDOW_EXPORT:
    case WINDOW_REPLAY_LOAD:
    case WINDOW_REPLAY_SAVE: {
        uint32_t list_kind = 0;
        uint32_t allocation;
        uint32_t store_copy[4] = {0, 0, 0, 0};
        uint32_t file_copy[4] = {0, 0, 0, 0};

        if (selector == WINDOW_IMPORT) {
            list_kind = LIST_SCREEN_IMPORT;
        } else if (selector == WINDOW_EXPORT) {
            list_kind = LIST_SCREEN_EXPORT;
        } else if (selector == WINDOW_REPLAY_LOAD) {
            list_kind = LIST_SCREEN_REPLAY_LOAD;
        } else {
            list_kind = LIST_SCREEN_REPLAY_SAVE;
        }
        frame->value = list_kind;

        allocation = CALL(Mem_Alloc, 0xfec);
        ListScreen *screen = (ListScreen *)allocation;
        frame->screen = allocation;

        if (allocation != 0) {
            uint32_t mouse = (uint32_t)Mouse_Object;

            CALL(Panel_Construct, screen);
            CALL(ScrollBar_Construct, screen->scroll);
            CALL(Surface_Construct, &screen->sheet);

            screen->state = 0;
            screen->chosen_row = 0xffffffff;
            CALL(Vector_ConstructWithAlloc, &screen->widths, &frame->word);
            CALL(Vector_ConstructWithAlloc, &screen->folder, &frame->alloc_288);
            CALL(Vector_ConstructWithAlloc, &screen->unknown_298, &frame->alloc_298);

            CALL(TextInput_Construct, &screen->name);
            CALL(Vector_Construct, &screen->names);

            CALL(SharedRef_ConstructTextStyle, &screen->style, 0, 0);
            CALL(SharedRef_ConstructTextStyle, &screen->unknown_de4, 0, 0);

            CALL(Button_Construct, &screen->ok);
            CALL(Button_Construct, &screen->cancel);

            CALL(TextStyle_ConstructHolder, &screen->list_text);
            CALL(TextStyle_ConstructHolder, &screen->unknown_f98);

            CALL(SharedRef_ConstructQuestionWindow, &screen->question, 0, 0);
            CALL(SharedRef_ConstructNoticeWindow, &screen->notice, 0, 0);
            CALL(SharedRef_ConstructPanel, &screen->warning, 0, 0);

            screen->panel.base.vtbl = ADDR(ListScreen_Vtable);
            screen->focus = 0;
            screen->panel.mouse = mouse;
            screen->held_frames = 0;
            screen->unknown_fe4 = 1;
        }

        *(uint8_t *)&frame->ref = *(uint8_t *)&frame->word;
        CALL(String_Tidy, &frame->ref, 0);

        uint32_t length = TextLength((const uint8_t *)ADDR(WindowStack_StarText));
        CALL(String_AssignN, &frame->ref, (const uint8_t *)ADDR(WindowStack_StarText), length);

        length = TextLength((const uint8_t *)STR(0x5ebc84, ".ydc"));
        CALL(String_AppendN, &frame->ref, (const uint8_t *)STR(0x5ebc84, ".ydc"), length);

        uint32_t store_path;
        if (CALL(Save_IsReadOnly) == 0) {
            store_path = ADDR(Shared_CurrentDirName);
        } else {
            store_path = FIELD(uint32_t, DeckStore_Instance, 0x7c);
            if (store_path == 0)
                store_path = ADDR(String_Empty);
        }
        frame->word = store_path;

        *(uint8_t *)&frame->sort_ref = *(uint8_t *)&frame->word;
        CALL(String_Tidy, &frame->sort_ref, 0);

        length = TextLength((const uint8_t *)store_path);
        CALL(String_AssignN, &frame->sort_ref, (const uint8_t *)store_path, length);

        CALL(String_CopyConstruct, store_copy, &frame->sort_ref);
        CALL(String_CopyConstruct, file_copy, &frame->ref);
        CALL(ListScreen_Open, screen, frame->value,
             file_copy[0], file_copy[1], file_copy[2], file_copy[3],
             store_copy[0], store_copy[1], store_copy[2], store_copy[3],
             0x190, 0x12c);

        screen->panel.base.layer = 0xbba;
        screen->panel.progress = 0;
        screen->panel.state = PANEL_OPENING;

        CALL(SharedRef_ConstructPanel, &frame->screen_ref, 0, 0);
        CALL(SharedRef_Set, &frame->screen_ref, screen);
        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, &frame->screen_ref);
        CALL(SharedRef_DestructPanel, &frame->screen_ref);

        CALL(String_Tidy, &frame->sort_ref, 1);
        CALL(String_Tidy, &frame->ref, 1);

        return (uint32_t)screen;
    }

    case WINDOW_NOTICE_DECK_ERROR:
    case WINDOW_NOTICE_SWAP_ERROR:
    case WINDOW_NOTICE_15_ERROR: {
        uint32_t notice_kind = 0;
        uint32_t allocation;
        uint32_t window = 0;

        if (selector == WINDOW_NOTICE_DECK_ERROR) {
            notice_kind = NOTICE_DECK_ERROR;
        } else if (selector == WINDOW_NOTICE_SWAP_ERROR) {
            notice_kind = NOTICE_SWAP_ERROR;
        } else {
            notice_kind = NOTICE_15_ERROR;
        }

        allocation = CALL(Mem_Alloc, 0x1c0);
        frame->value = allocation;

        if (allocation != 0) {
            window = CALL(NoticeWindow_Construct, allocation, (uint32_t)Mouse_Object, notice_kind, x, y);
        }

        CALL(SharedRef_ConstructPanel, &frame->screen_ref, 0, 0);
        CALL(SharedRef_Set, &frame->screen_ref, window);
        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, &frame->screen_ref);
        CALL(SharedRef_DestructPanel, &frame->screen_ref);

        return TopWindow(stack);
    }

    case WINDOW_SORT: {
        uint32_t allocation;
        uint32_t window = 0;

        allocation = CALL(Mem_Alloc, 0x670);
        frame->value = allocation;

        if (allocation != 0) {
            window = CALL(SortPanel_Construct, allocation, (uint32_t)Mouse_Object, x, y);
        }

        CALL(SharedRef_ConstructPanel, &frame->sort_ref, 0, 0);
        CALL(SharedRef_Set, &frame->sort_ref, window);
        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, &frame->sort_ref);
        frame->sort_ref.vtbl = ADDR(PanelRef_Vtable);
        CALL(SharedRef_Release, &frame->sort_ref);

        return TopWindow(stack);
    }

    case WINDOW_REPLAY_QUESTION:
    case WINDOW_NOTICE_BANNED_1: {
        uint32_t allocation;
        uint32_t window = 0;

        if (selector == WINDOW_REPLAY_QUESTION) {
            allocation = CALL(Mem_Alloc, 0x288);
            frame->value = allocation;
            if (allocation != 0) {
                window = CALL(QuestionWindow_Construct, allocation, 1, (uint32_t)Mouse_Object, x, y);
            }
        } else {
            allocation = CALL(Mem_Alloc, 0x1c0);
            frame->value = allocation;
            if (allocation != 0) {
                window = CALL(NoticeWindow_Construct, allocation, (uint32_t)Mouse_Object, NOTICE_BANNED_1, x, y);
            }
        }

        CALL(SharedRef_ConstructPanel, &frame->ref, 0, 0);

        VCALL(&frame->ref, 4);

        if (window != 0) {
            frame->ref.obj = (void *)window;
            frame->ref.prev = &frame->ref;
            frame->ref.next = &frame->ref;
        }

        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, &frame->ref);
        CALL(SharedRef_DestructPanel, &frame->ref);

        return TopWindow(stack);
    }

    case WINDOW_NOTICE_BANNED_2: {
        uint32_t allocation;
        uint32_t window = 0;

        allocation = CALL(Mem_Alloc, 0x1c0);
        frame->value = allocation;

        if (allocation != 0) {
            window = CALL(NoticeWindow_Construct, allocation, (uint32_t)Mouse_Object, NOTICE_BANNED_2, x, y);
        }

        frame->last_ref.obj = NULL;
        frame->last_ref.vtbl = ADDR(PanelRef_Vtable);
        frame->last_ref.prev = NULL;
        frame->last_ref.next = NULL;

        CALL(SharedRef_Set, &frame->last_ref, window);
        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, &frame->last_ref);
        CALL(SharedRef_DestructPanel, &frame->last_ref);

        return TopWindow(stack);
    }

    default:
        return 0;
    }
}

/* removes every window that has finished closing (state 4) from the stack's vector of windows, closing up the gap */
GAME_FN(0x475fd0, THISCALL, void, WindowStack_RemoveClosed, (WindowStack *self)) {
    SharedRef *cur = (SharedRef *)self->windows.first;
    if (cur == (SharedRef *)self->windows.last) return;
    do {
        if (((Panel *)cur->obj)->state == PANEL_CLOSED) {
            SharedRef *last = (SharedRef *)self->windows.last;
            SharedRef *src = cur + 1;
            if (src != last) {
                do {
                    SharedRef *dst = src - 1;
                    VCALL(dst, 0x04);
                    if (src->next != NULL) {
                        dst->next = src;
                        dst->prev = src->prev;
                        src->prev->next = dst;
                        src->prev = dst;
                    }
                    dst->obj = src->obj;
                    src++;
                } while (src != last);
            }
            last = (SharedRef *)self->windows.last;
            /* the slot that became surplus holds a duplicate now, destroy its ref */
            for (SharedRef *ref = last - 1; ref != last; ref++)
                VCALL(ref, 0x00, 0);
            self->windows.last -= sizeof(SharedRef);
        } else {
            cur++;
        }
    } while (cur != (SharedRef *)self->windows.last);
}
