#include "../types/deck_windows.h"

/* Length of a plain C string, for the texts the window is opened with. */
static uint32_t CStrLen_4757c0(const uint8_t *text)
{
    uint32_t length = 0;

    while (text[length] != 0) {
        ++length;
    }
    return length;
}

/* Makes the window of the given kind and puts it on top. */
GAME_FN(0x4757c0, THISCALL, uint32_t, WindowStack_Open,
        (WindowStack *stack, int32_t selector, uint32_t x, uint32_t y))
{
    uint8_t *fr = (uint8_t *)guest_frame();

    switch (selector) {
    case WINDOW_IMPORT:
    case WINDOW_EXPORT:
    case WINDOW_REPLAY_LOAD:
    case WINDOW_REPLAY_SAVE: {
        uint32_t list_kind = 0;
        uint32_t allocation;
        uint32_t mouse;
        uint8_t *screen;
        uint8_t file_alloc;
        uint8_t store_alloc;
        uint32_t length;
        uint32_t store_path;
        uint32_t read_only;
        uint32_t deck_store;
        uint32_t store_text;
        uint32_t unused;
        uint32_t store_copy[4] = {0, 0, 0, 0};
        uint32_t file_copy[4] = {0, 0, 0, 0};

        if (selector == WINDOW_IMPORT) {
            list_kind = 0;
        } else if (selector == WINDOW_EXPORT) {
            list_kind = 1;
        } else if (selector == WINDOW_REPLAY_LOAD) {
            list_kind = 3;
        } else {
            list_kind = 4;
        }
        FIELD(uint32_t, fr, 0x68) = list_kind;

        allocation = CALL(Mem_Alloc, 0xfec);
        screen = (uint8_t *)allocation;
        FIELD(uint32_t, fr, 0x14) = allocation;

        if (allocation != 0) {
            mouse = (uint32_t)Mouse_Object;

            CALL(Panel_Construct, screen);
            CALL(ScrollBar_Construct, screen + 0xf0);
            CALL(Surface_Construct, screen + 0x1e0);

            FIELD(uint32_t, screen, 0x264) = 0;
            FIELD(uint32_t, screen, 0x268) = 0xffffffff;
            CALL(Vector_ConstructWithAlloc, screen + 0x274, fr + 0x70);
            CALL(Vector_ConstructWithAlloc, screen + 0x288, fr + 0x6c);
            CALL(Vector_ConstructWithAlloc, screen + 0x298, fr + 0x13);

            CALL(TextInput_Construct, screen + 0x2a8);
            CALL(Vector_Construct, screen + 0xdc4);

            CALL(SharedRef_ConstructTextStyle, screen + 0xdd4, 0, 0);
            CALL(SharedRef_ConstructTextStyle, screen + 0xde4, 0, 0);

            CALL(Button_Construct, screen + 0xdf4);
            CALL(Button_Construct, screen + 0xebc);

            CALL(TextStyle_ConstructHolder, screen + 0xf84);
            CALL(TextStyle_ConstructHolder, screen + 0xf98);

            CALL(SharedRef_ConstructQuestionWindow, screen + 0xfb4, 0, 0);
            CALL(SharedRef_ConstructNoticeWindow, screen + 0xfc4, 0, 0);
            CALL(SharedRef_ConstructPanel, screen + 0xfd4, 0, 0);

            FIELD(uint32_t, screen, 0x000) = ADDR(ListScreen_Vtable);
            FIELD(uint32_t, screen, 0xfe8) = 0;
            FIELD(uint32_t, screen, 0x09c) = mouse;
            FIELD(uint32_t, screen, 0x284) = 0;
            FIELD(uint32_t, screen, 0xfe4) = 1;
        }

        file_alloc = FIELD(uint8_t, fr, 0x70);
        FIELD(uint8_t, fr, 0x18) = file_alloc;
        CALL(String_Tidy, fr + 0x18, 0);

        length = CStrLen_4757c0((const uint8_t *)ADDR(WindowStack_StarText));
        CALL(String_AssignN, fr + 0x18, (const uint8_t *)ADDR(WindowStack_StarText), length);

        length = CStrLen_4757c0((const uint8_t *)STR(0x5ebc84, ".ydc"));
        CALL(String_AppendN, fr + 0x18, (const uint8_t *)STR(0x5ebc84, ".ydc"), length);

        read_only = CALL(Save_IsReadOnly);
        if (read_only == 0) {
            store_path = ADDR(Shared_CurrentDirName);
        } else {
            deck_store = (uint32_t)DeckStore_Instance;
            store_text = FIELD(uint32_t, (uint8_t *)deck_store, 0x7c);
            if (store_text != 0) {
                store_path = store_text;
            } else {
                store_path = ADDR(String_Empty);
            }
        }
        FIELD(uint32_t, fr, 0x70) = store_path;

        store_alloc = FIELD(uint8_t, fr, 0x70);
        FIELD(uint8_t, fr, 0x38) = store_alloc;
        CALL(String_Tidy, fr + 0x38, 0);

        length = CStrLen_4757c0((const uint8_t *)store_path);
        CALL(String_AssignN, fr + 0x38, (const uint8_t *)store_path, length);

        CALL(String_CopyConstruct, store_copy, fr + 0x38);
        CALL(String_CopyConstruct, file_copy, fr + 0x18);
        CALL(ListScreen_Open, screen, FIELD(uint32_t, fr, 0x68),
             file_copy[0], file_copy[1], file_copy[2], file_copy[3],
             store_copy[0], store_copy[1], store_copy[2], store_copy[3],
             0x190, 0x12c);

        FIELD(uint32_t, screen, 0x0c) = 0xbba;
        FIELD(uint32_t, screen, 0xc0) = 0;
        FIELD(uint32_t, screen, 0xc4) = 1;

        CALL(SharedRef_ConstructPanel, fr + 0x48, 0, 0);
        CALL(SharedRef_Set, fr + 0x48, screen);
        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, fr + 0x48);
        CALL(SharedRef_DestructPanel, fr + 0x48);

        CALL(String_Tidy, fr + 0x38, 1);
        CALL(String_Tidy, fr + 0x18, 1);

        (void)unused;
        return (uint32_t)screen;
    }

    case WINDOW_NOTICE_DECK_ERROR:
    case WINDOW_NOTICE_SWAP_ERROR:
    case WINDOW_NOTICE_15_ERROR: {
        uint32_t notice_kind = 0;
        uint32_t allocation;
        uint32_t window = 0;
        uint32_t last;

        if (selector == WINDOW_NOTICE_DECK_ERROR) {
            notice_kind = NOTICE_DECK_ERROR;
        } else if (selector == WINDOW_NOTICE_SWAP_ERROR) {
            notice_kind = NOTICE_SWAP_ERROR;
        } else {
            notice_kind = NOTICE_15_ERROR;
        }

        allocation = CALL(Mem_Alloc, 0x1c0);
        FIELD(uint32_t, fr, 0x68) = allocation;

        if (allocation != 0) {
            window = CALL(NoticeWindow_Construct, (uint8_t *)allocation,
                          (uint32_t)Mouse_Object, notice_kind, x, y);
        }

        CALL(SharedRef_ConstructPanel, fr + 0x48, 0, 0);
        CALL(SharedRef_Set, fr + 0x48, window);
        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, fr + 0x48);
        CALL(SharedRef_DestructPanel, fr + 0x48);

        last = FIELD(uint32_t, stack, 0x18);
        return FIELD(uint32_t, (uint8_t *)(last - 0xc), 0);
    }

    case WINDOW_SORT: {
        uint32_t allocation;
        uint32_t window = 0;
        uint32_t last;

        allocation = CALL(Mem_Alloc, 0x670);
        FIELD(uint32_t, fr, 0x68) = allocation;

        if (allocation != 0) {
            window = CALL(SortPanel_Construct, (uint8_t *)allocation,
                          (uint32_t)Mouse_Object, x, y);
        }

        CALL(SharedRef_ConstructPanel, fr + 0x38, 0, 0);
        CALL(SharedRef_Set, fr + 0x38, window);
        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, fr + 0x38);
        FIELD(uint32_t, fr, 0x38) = ADDR(PanelRef_Vtable);
        CALL(SharedRef_Release, fr + 0x38);

        last = FIELD(uint32_t, stack, 0x18);
        return FIELD(uint32_t, (uint8_t *)(last - 0xc), 0);
    }

    case WINDOW_REPLAY_QUESTION:
    case WINDOW_NOTICE_BANNED_1: {
        uint32_t allocation;
        uint32_t window = 0;
        uint32_t vtbl;
        uint32_t fn;
        uint32_t last;

        if (selector == WINDOW_REPLAY_QUESTION) {
            allocation = CALL(Mem_Alloc, 0x288);
            FIELD(uint32_t, fr, 0x68) = allocation;
            if (allocation != 0) {
                window = CALL(QuestionWindow_Construct, (uint8_t *)allocation,
                              1, (uint32_t)Mouse_Object, x, y);
            }
        } else {
            allocation = CALL(Mem_Alloc, 0x1c0);
            FIELD(uint32_t, fr, 0x68) = allocation;
            if (allocation != 0) {
                window = CALL(NoticeWindow_Construct, (uint8_t *)allocation,
                              (uint32_t)Mouse_Object, NOTICE_BANNED_1, x, y);
            }
        }

        CALL(SharedRef_ConstructPanel, fr + 0x18, 0, 0);

        vtbl = FIELD(uint32_t, fr, 0x18);
        fn = FIELD(uint32_t, (uint8_t *)vtbl, 4);
        CALL_THIS(fn, fr + 0x18);

        if (window != 0) {
            FIELD(uint32_t, fr, 0x1c) = window;
            FIELD(uint32_t, fr, 0x24) = (uint32_t)(fr + 0x18);
            FIELD(uint32_t, fr, 0x20) = (uint32_t)(fr + 0x18);
        }

        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, fr + 0x18);
        CALL(SharedRef_DestructPanel, fr + 0x18);

        last = FIELD(uint32_t, stack, 0x18);
        return FIELD(uint32_t, (uint8_t *)(last - 0xc), 0);
    }

    case WINDOW_NOTICE_BANNED_2: {
        uint32_t allocation;
        uint32_t window = 0;
        uint32_t last;

        allocation = CALL(Mem_Alloc, 0x1c0);
        FIELD(uint32_t, fr, 0x68) = allocation;

        if (allocation != 0) {
            window = CALL(NoticeWindow_Construct, (uint8_t *)allocation,
                          (uint32_t)Mouse_Object, NOTICE_BANNED_2, x, y);
        }

        FIELD(uint32_t, fr, 0x2c) = 0;
        FIELD(uint32_t, fr, 0x28) = ADDR(PanelRef_Vtable);
        FIELD(uint32_t, fr, 0x34) = 0;
        FIELD(uint32_t, fr, 0x30) = 0;

        CALL(SharedRef_Set, fr + 0x28, window);
        CALL(Vector_InsertPanelRef, &stack->windows, stack->windows.last, fr + 0x28);
        CALL(SharedRef_DestructPanel, fr + 0x28);

        last = FIELD(uint32_t, stack, 0x18);
        return FIELD(uint32_t, (uint8_t *)(last - 0xc), 0);
    }

    default:
        return 0;
    }
}
