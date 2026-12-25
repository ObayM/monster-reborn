#include "../types/file_finder.h"
#include "../types/list_screen.h"
#include "../pictures.h"
#include "../types/text_layout.h"

/* the old std::string: allocator byte, text, length, room, with a count of sharers in the byte before the text */
#define TIDY(s, built) CALL(String_Tidy, s, built)
#define BEGIN_STRING(s, byte) (FIELD(uint8_t, s, 0) = (byte), TIDY(s, 0))
#define ASSIGN(s, data) CALL(String_AssignN, s, data, __builtin_strlen((char *)(data)))
#define COPY(s, from) CALL(String_AssignSub, s, from, 0, String_NoPosition)
#define TEXT(p) ((p) ? (uint32_t)(p) : ADDR(String_Empty))

static void release(void *string)
{
    uint8_t *text = string;
    if (!text) return;
    uint8_t sharers = text[-1];
    if (sharers && sharers != 0xff) text[-1] = sharers - 1;
    else CALL(Mem_Free, text - 1);
}

static inline void fill(void *s, const char *text)
{
    uint32_t n = __builtin_strlen(text);
    if ((uint8_t)CALL(String_Reserve, s, n, 1)) {
        __builtin_memcpy(FIELD(void *, s, 4), text, n);
        CALL(String_SetLength, s, n);
    }
}

/* lays a picture on a label object at the window's corner */
static void place(ListScreen *screen, Button *label)
{
    int at = FIELD(int, FIELD(uint32_t, label, 0x18), 4);
    CALL_THIS(VIRTUAL(label, 0x10), label, screen->panel.x + at / 1000, screen->panel.y + at % 1000);
    CALL_THIS(VIRTUAL(label, 0x18), label, -screen->panel.x, -screen->panel.y);
}

/* The window for import, export, overwrite and replay files. */
GAME_FN(0x470010, THISCALL, void, ListScreen_Open,
        (ListScreen *screen, uint32_t kind, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t b0, uint32_t b1, uint32_t b2, uint32_t b3, int x, int y))
{
    uint32_t *head_text = STACK_ARGS(uint32_t, 5);   /* the by-value string b0..b3 */
    uint8_t alloc[2];
    String frame, yes, no, sound;
    BEGIN_STRING(&frame, alloc[1]);
    BEGIN_STRING(&yes, alloc[1]);
    BEGIN_STRING(&no, alloc[1]);
    BEGIN_STRING(&sound, alloc[1]);

#define NAMES(a, b, c, d) do { ASSIGN(&frame, a); ASSIGN(&yes, b); ASSIGN(&no, c); ASSIGN(&sound, d); } while (0)
    switch (kind) {
    case LIST_SCREEN_IMPORT:
        NAMES(STR(0x5ebea4, "deck_c/import.txt"), STR(0x5ec62c, "deck_c/dlg_import_Ok_?.txt"),
              STR(0x5ec60c, "deck_c/dlg_import_Cancel_?.txt"), STR(0x5ec5f4, "deck_c/bar_import.txt"));
        break;
    case LIST_SCREEN_EXPORT:
        NAMES(STR(0x5ebeb8, "deck_c/export.txt"), STR(0x5ec5d8, "deck_c/dlg_export_Ok_?.txt"),
              STR(0x5ec5b8, "deck_c/dlg_export_Cancel_?.txt"), STR(0x5ec4c0, "deck_c/bar_export.txt"));
        break;
    case LIST_SCREEN_OVERWRITE:
        NAMES(STR(0x5ebecc, "deck_c/overwrite.txt"), STR(0x5ec5a0, "deck_c/dlg_ow_Ok.txt"),
              STR(0x5ec584, "deck_c/dlg_ow_Cancel.txt"), STR(0x5ec568, "deck_c/bar_overwrite.txt"));
        break;
    case LIST_SCREEN_REPLAY_LOAD:
    case LIST_SCREEN_REPLAY_LOAD_ALL:
        NAMES(STR(0x5ec550, "deck_c/replay_load.txt"), STR(0x5ec530, "deck_c/dlg_replay_load_?.txt"),
              STR(0x5ec510, "deck_c/dlg_replay_cancel_?.txt"), STR(0x5ec5f4, "deck_c/bar_import.txt"));
        break;
    case LIST_SCREEN_REPLAY_SAVE:
        NAMES(STR(0x5ec4f8, "deck_c/replay_save.txt"), STR(0x5ec4d8, "deck_c/dlg_replay_save_?.txt"),
              STR(0x5ec510, "deck_c/dlg_replay_cancel_?.txt"), STR(0x5ec4c0, "deck_c/bar_export.txt"));
        break;
    }

    screen->kind = kind;
    Layout *back = &screen->panel.pictures;
    {
        String name, folder, path;
        uint32_t tail = CALL(String_Construct, &name, TEXT(frame.text), &alloc[1]);
        uint32_t head = CALL(String_Construct, &folder, STR(0x5eb5e0, "Mege/y/"), &alloc[0]);
        CALL(String_Concat, &path, head, tail);
        uint32_t *words = (uint32_t *)&path;
        CALL_THIS(VIRTUAL(back, 0), back, words[0], words[1], words[2], words[3]);
        TIDY(&folder, 1);
        TIDY(&name, 1);
    }

    int w, h;
    uint32_t pic = CALL(ImageList_Get, back, 0);
    PICTURE_SIZE(pic, &w, &h);
    CALL_THIS(VIRTUAL(&screen->sheet, SURFACE_CREATE_CLEARED), &screen->sheet, w, h, 0);
    int left = x - w / 2;
    screen->left = left;
    screen->panel.x = left;
    int top = y - h / 2;
    screen->top = top;
    screen->panel.y = top;

    Button *yes_button = &screen->ok, *no_button = &screen->cancel;
    uint32_t parent = screen->panel.mouse;
    uint32_t text = CALL(SharedRef_GetNameText, &yes);
    CALL(Button_Load, yes_button, text, ADDR(InputRef_Vtable), parent, 0, 0);
    parent = screen->panel.mouse;
    text = CALL(SharedRef_GetNameText, &no);
    CALL(Button_Load, no_button, text, ADDR(InputRef_Vtable), parent, 0, 0);
    pic = CALL(ImageList_Get, back, 0);
    CALL_THIS(VIRTUAL(pic, 0x64), pic, 0, 0);
    place(screen, yes_button);
    place(screen, no_button);
    FIELD(uint32_t, &screen->ok, 0x0c) = screen->panel.base.layer + 1;
    FIELD(uint32_t, &screen->cancel, 0x0c) = screen->panel.base.layer + 1;
    screen->ok.draw_mode = 1;
    screen->cancel.draw_mode = 1;
    screen->ok.active = 0;
    screen->cancel.active = 0;
    CALL(ListScreen_SetFocus, screen, 0, 1);
    CALL(ListScreen_PointAtRow, screen, screen->chosen_row);

    uint8_t *title = screen->scroll;
    {
        uint32_t data = CALL(SharedRef_GetNameText, &sound), name[4];
        BEGIN_STRING(name, alloc[0]);
        ASSIGN(name, data);
        CALL(ListScrollBar_Load, title, name[0], name[1], name[2], name[3]);
    }
    if (title[0x3c] != 1) {
        title[0x3c] = 1;
        FIELD(int, title, 0x34) = -1;
    }
    CALL_THIS(VIRTUAL(title, 4), title, screen->panel.x + 0x115, screen->panel.y + 0x49);

    {
        uint32_t made[4];
        SharedRef *from = (SharedRef *)CALL(TextLayout_CreateStyle, made), *to = &screen->style;
        if (to != from) {
            CALL_THIS(VIRTUAL(to, 4), to);
            if (from->next) {
                to->next = from;
                to->prev = from->prev;
                from->prev->next = to;
                from->prev = to;
            }
            to->obj = from->obj;
        }
        made[0] = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
        CALL(SharedRef_Release, made);
    }

    String *heading = &screen->folder;
    if (CALL(String_CompareSub, head_text, 0, FIELD(uint32_t, head_text, 8), ADDR(Shared_CurrentDirName),
             __builtin_strlen((char *)ADDR(Shared_CurrentDirName)))) {
        COPY(heading, head_text);
    } else {
        String found;
        uint32_t key[4], section[4];
        BEGIN_STRING(&found, alloc[0]);
        CALL(String_Construct, key, STR(0x5eb728, "CommonDir"), &alloc[0]);
        CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc[1]);
        uint32_t config = CALL(Registry_Get);
        CALL(Registry_QueryString, config, section[0], section[1], section[2], section[3],
             key[0], key[1], key[2], key[3], &found, 0x100);
        COPY(heading, &found);
        TIDY(&found, 1);
    }

    uint32_t space[0x17];
    FileFinder *finder = (FileFinder *)space;
    CALL(FileFinder_Construct, finder);
    finder->unknown_30 = kind == LIST_SCREEN_REPLAY_LOAD_ALL;
    finder->recurse = 0;
    {
        String pattern;
        const char *body = (const char *)TEXT(a1);
        BEGIN_STRING(&pattern, alloc[0]);
        ASSIGN(&pattern, body);
        CALL(FileFinder_SetPattern, finder, &pattern);
        TIDY(&pattern, 1);
    }
    {
        String folder;
        const char *name = (const char *)TEXT(heading->text);
        BEGIN_STRING(&folder, alloc[0]);
        fill(&folder, name);
        CALL(FileFinder_SetFolder, finder, &folder);
        TIDY(&folder, 1);
    }

    String line, all;
    BEGIN_STRING(&line, alloc[0]);
    BEGIN_STRING(&all, alloc[0]);
    fill(&all, (const char *)STR(0x5ec4a8, "<FONT color=\"#ffc600\">"));
    screen->name.color = 0x101010;
    while (!CALL(FileFinder_Next, finder, &line)) {
        String current;
        uint32_t *words = (uint32_t *)&current;
        BEGIN_STRING(&current, line.alloc);
        COPY(&current, &line);
        CALL_THIS(AT_ListScreen_CutToBaseName, screen, &current);
        int wanted = 1;
        if (kind == LIST_SCREEN_REPLAY_LOAD_ALL) {
            wanted = 0;
            if (FIELD(uint8_t, finder, 0x31) && current.length) {
                if (words[1]) CALL(String_Freeze, words);
                wanted = *(uint8_t *)TEXT(words[1]) != '.';
            }
        }
        if (wanted && current.length <= 20) {
            uint8_t *kept = (uint8_t *)CALL(Mem_Alloc, 0x10);
            if (kept) {
                const char *from = (const char *)TEXT(line.text);
                BEGIN_STRING(kept, alloc[0]);
                fill(kept, from);
            }
            uint32_t holder[4];
            CALL(SharedRef_ConstructString, holder, 0, 0);
            CALL_THIS(VIRTUAL(holder, 4), holder);
            if (kept) {
                holder[1] = (uint32_t)kept;
                holder[3] = (uint32_t)holder;
                holder[2] = (uint32_t)holder;
            }
            CALL(Vector_InsertStringRef, &screen->names, screen->names.last, holder);
            CALL(SharedRef_DestructString, holder);

            uint32_t copy[4], joined[4];
            BEGIN_STRING(copy, current.alloc);
            COPY(copy, &current);
            uint32_t made = CALL(ListScreen_MeasureName, screen, copy[0], copy[1], copy[2], copy[3]);
            CALL(Vector_InsertN32, &screen->widths, screen->widths.last, 1, &made);
            uint32_t sum = CALL(String_ConcatCStr, joined, &current, STR(0x5eb5d8, "<BR>"));
            CALL(String_AppendSub, &all, sum, 0, String_NoPosition);
            TIDY(joined, 1);
        }
        TIDY(&current, 1);
    }

    {
        const char *end = (const char *)STR(0x5ebe8c, "<HR>");
        uint32_t n = __builtin_strlen(end);
        if (String_NoPosition - all.length <= n) CALL(String_ThrowLengthError);
        if (n) {
            uint32_t total = all.length + n;
            if ((uint8_t)CALL(String_Reserve, &all, total, 0)) {
                __builtin_memcpy(all.text + all.length, end, n);
                CALL(String_SetLength, &all, total);
            }
        }
    }
    CALL(TextStyle_SetText, screen->style.obj, TEXT(all.text));
    TextStyle *font_style = (TextStyle *)screen->style.obj;
    font_style->font = CALL(Language_AdjustId, 0);
    CALL(TextStyle_SetSize, screen->style.obj, 14);
#define BODY ((uint32_t)screen->style.obj)
    ((TextStyle *)BODY)->width = 229;
    ((TextStyle *)BODY)->line_gap = 0;
    ((TextStyle *)BODY)->min_line_height = 0;
    ((TextStyle *)BODY)->bold = 0;
    TextLayoutRef *view = &screen->list_text;
    CALL_THIS(VIRTUAL(view, 4), view, BODY);
    CALL_THIS(VIRTUAL(view, 0xc), view);
    CALL_THIS(VIRTUAL(view, 0x10), view, -1);

    release(all.text);
    release(line.text);
    CALL(FileFinder_Destruct, finder);
    release(sound.text);
    release(no.text);
    release(yes.text);
    release(frame.text);
    release((uint8_t *)a1);
    release(FIELD(uint8_t *, head_text, 4));
}
