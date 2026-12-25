/* Deck list screen parts */
#include "../types/asset_list.h"
#include "../types/deck_table.h"
#include "../types/deck_windows.h"
#include "../types/file_finder.h"
#include "../types/font.h"
#include "../types/keys.h"
#include "../types/list_screen.h"
#include "../pictures.h"
#include "../types/text_layout.h"
#include "../types/thin_scroll_bar.h"

/* the panel is open or busy opening, switching or closing */
GAME_FN(0x448200, THISCALL, uint32_t, ListScreen_IsOpen, (ListScreen *self)) {
    return self->panel.state == PANEL_OPENING
        || self->panel.state == PANEL_SWITCHING
        || self->panel.state == PANEL_CLOSING;
}

/* builds dst from the folder, a fixed text and the text pointer at 0x2c4 */
GAME_FN(0x448220, THISCALL, uint32_t, ListScreen_GetFilePath, (ListScreen *self, String *dst)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    const char *suffix = FIELD(char *, self, 0x2c4);

    FIELD(uint32_t, frame, 4) = 0;
    if (!suffix) suffix = (const char *)ADDR(String_Empty);

    uint32_t temp = CALL(String_ConcatCStr, frame + 8, &self->folder, (const char *)ADDR(Path_Separator));
    CALL(String_ConcatCStr, dst, temp, suffix);

    /* let go of the temporary string's text, written out so it compiles like the original */
    uint8_t *text = (uint8_t *)FIELD(char *, frame, 0xc);
    if (text) {
        uint8_t *users = text - 1;
        uint8_t count = *users;
        if (count != 0 && count != 0xff) {
            *users = count - 1;
            return (uint32_t)dst;
        }
        CALL(Mem_Free, users);
    }

    return (uint32_t)dst;
}

GAME_DELETE(0x4483e0, ListScreen_Delete, ListScreen_Destruct)

static void ReleaseRef(SharedRef *ref, uint32_t vtable)
{
    ref->vtbl = vtable;
    CALL(SharedRef_Release, ref);
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* Destroys the list screen and everything it holds. */
GAME_FN(0x448400, THISCALL, uint32_t, ListScreen_Destruct, (ListScreen *self)) {
    self->panel.base.vtbl = ADDR(ListScreen_Vtable);

    ReleaseRef(&self->warning, ADDR(PanelRef_Vtable));
    ReleaseRef(&self->notice, ADDR(NoticeWindowRef_Vtable));
    ReleaseRef(&self->question, ADDR(QuestionWindowRef_Vtable));

    ReleaseRef(&self->unknown_f98.layout, ADDR(SharedRef_TextLayoutVtable));
    self->unknown_f98.vtbl = ADDR(TextLayoutRef_BaseVtable);
    ReleaseRef(&self->list_text.layout, ADDR(SharedRef_TextLayoutVtable));
    self->list_text.vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(SharedRef_DestructInput, &self->cancel.input);
    CALL(Layout_Destruct, &self->cancel.pictures);
    CALL(ScreenObject_Destruct, (uint32_t *)&self->cancel);

    CALL(SharedRef_DestructInput, &self->ok.input);
    CALL(Layout_Destruct, &self->ok.pictures);
    CALL(ScreenObject_Destruct, (uint32_t *)&self->ok);

    ReleaseRef(&self->unknown_de4, ADDR(TextLayoutRef_BaseVtable) + 0x28);
    ReleaseRef(&self->style, ADDR(TextLayoutRef_BaseVtable) + 0x28);

    CALL(Vector_DestroyAll, &self->names);

    CALL(TextInput_Destruct, &self->name.keyboard);
    CALL(TextSprite_Destruct, (uint32_t *)&self->name.sprite);
    CALL(Vector_Free, &self->name.cursor_x);
    CALL(String_Tidy, &self->name.text, 1);
    CALL(String_Tidy, &self->unknown_298, 1);
    CALL(String_Tidy, &self->folder, 1);

    CALL(Mem_Free, self->widths.first);
    self->widths.first = NULL;
    self->widths.last = NULL;
    self->widths.end = NULL;
    CALL(Surface_Destruct, &self->sheet);

    Control *scroll = (Control *)self->scroll;
    CALL(Layout_Destruct, (Layout *)((uint8_t *)scroll + 0x64));
    scroll->vtbl = ADDR(Control_Vtable);
    CALL(SharedRef_DestructMouse, &scroll->game);

    return CALL(UiObject_Destruct, (uint8_t *)self);
}

/* Destroys the pad and keyboard that belong to the key bindings. */
GAME_FN(0x4486a0, THISCALL, uint32_t, TextInput_Destruct, (void *self)) {
    CALL(Pad_Destruct, (uint8_t *)self + 0x7e0);
    CALL(DirectKeyboard_Destruct, (uint8_t *)self + 0x5cc);
    return CALL(KeyBindings_Destruct, self);
}

/* Frees the child screens, the title text and the picture list, then the base classes. */
GAME_FN(0x448700, THISCALL, uint32_t, UiObject_Destruct, (uint8_t *self)) {
    uint8_t *child = FIELD(uint8_t *, self, 0xe0);
    uint8_t *child_end = FIELD(uint8_t *, self, 0xe4);
    if (child != child_end) {
        do {
            VCALL(child, SCREEN_OBJECT_DELETE, 0);
            child += 0x10;
        } while (child != child_end);
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0xe0));
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;

    /* the title, a shared std::string */
    uint32_t text = FIELD(uint32_t, self, 0x90);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;

    /* the picture list object at self + 0x10 */
    ImageList *list = (ImageList *)(self + 0x10);
    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    uint8_t *kept = list->images.first;
    CALL(OwnVec_DestroyRange, kept, list->images.last);
    list->images.last = kept;

    OwnedPtr *picture = (OwnedPtr *)list->images.first;
    if (picture != (OwnedPtr *)kept) {
        do {
            CALL(OwnedPtr_Delete, picture, 0);
            ++picture;
        } while (picture != (OwnedPtr *)kept);
    }
    CALL(Mem_Free, list->images.first);
    list->images.first = NULL;
    list->images.last = NULL;
    list->images.end = NULL;

    CALL(AssetList_Destruct, list);
    return CALL(ScreenObject_Destruct, self);
}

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

/* the locals, with the name that was passed by value above them */
typedef struct MeasureFrame {
    uint8_t unknown_00[8];          /* 0x00 */
    volatile uint32_t width;        /* 0x08 */
    uint32_t height;                /* 0x0c */
    Font font;                      /* 0x10 */
    uint8_t unknown_5c[0x10];       /* 0x5c */
    uint32_t name_alloc;            /* 0x6c */
    volatile uint32_t name_text;    /* 0x70 */
    volatile uint32_t name_length;  /* 0x74 */
} MeasureFrame;
_Static_assert(offsetof(MeasureFrame, name_text) == 0x70, "MeasureFrame.name_text");

/* name[i] the way std::string does it: the text is made unshared before it is looked at */
static uint8_t *CharAt(MeasureFrame *frame, uint32_t *text, uint32_t *length, uint32_t i)
{
    uint32_t count = *length, chars = *text;
    if (count < i)
        return (uint8_t *)ADDR(String_Empty);
    if (!chars)
        return (uint8_t *)ADDR(String_Empty);
    uint8_t users = *(uint8_t *)(chars - 1);
    if (users != 0 && users != 0xff) {
        CALL(String_Reserve, &frame->name_alloc, count, 0);
        *length = frame->name_length;
        *text = chars = frame->name_text;
    }
    if (chars) {
        *(volatile uint8_t *)(chars - 1) = 0xff;
        *length = frame->name_length;
        *text = chars = frame->name_text;
    }
    return (uint8_t *)(chars + i);
}

/* measures the typed file name with the list's text style, one pixel less for every word in it */
GAME_FN(0x470e40, THISCALL, int32_t, ListScreen_MeasureName,
        (ListScreen *self, uint32_t name_alloc, uint32_t name_text, uint32_t name_length, uint32_t name_room)) {
    MeasureFrame *frame = (MeasureFrame *)guest_frame();
    (void)name_alloc; (void)name_text; (void)name_length; (void)name_room;

    TextStyle *style = (TextStyle *)self->style.obj;
    style->font = CALL(Language_AdjustId, 0);
    CALL(TextStyle_SetSize, self->style.obj, 14);
    ((TextStyle *)self->style.obj)->width = 228;

    CALL(Font_Construct, &frame->font);
    uint32_t name = frame->name_text;
    if (!name)
        name = ADDR(String_Empty);
    style = (TextStyle *)self->style.obj;
    VCALL(&self->list_text, 0x24, &frame->font, style, name);
    CALL(Font_Measure, &frame->font, &frame->width, &frame->height);

    uint32_t length = frame->name_length;
    uint32_t words = 0;
    uint8_t after_space = 0;
    if ((int32_t)length > 0) {
        uint32_t text = frame->name_text;
        uint32_t i = 0;
        do {
            if (after_space) {
                if (*CharAt(frame, &text, &length, i) != ' ') {
                    words++;
                    after_space = 0;
                }
            } else if (*CharAt(frame, &text, &length, i) == ' ') {
                after_space = 1;
            }
            i++;
        } while ((int32_t)i < (int32_t)length);
    }

    int32_t width = frame->width - words - 1;
    CALL(Font_Destruct, &frame->font);
    name = frame->name_text;
    if (name) {
        uint8_t users = *(volatile uint8_t *)(name - 1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, name - 1);
        else
            *(volatile uint8_t *)(name - 1) = users - 1;
    }
    return width;
}

/* how many entries the file list holds, 0 while the list was never filled (16 bytes per entry) */
static int32_t RowAtPointer_EntryCount(ListScreen *self) {
    if (self->names.first == NULL) {
        return 0;
    }
    return (int32_t)(self->names.last - self->names.first) >> 4;
}

/* the row the pointer is on, from the point the mouse call left in the original's frame */
static int32_t RowAtPointer_PointerRow(ListScreen *self, uint8_t *frame) {
    uint32_t y = *(volatile uint32_t *)(frame + 0x10);
    return (int32_t)(y - self->top - 0x4c) / 17;
}

GAME_FN(0x470fe0, THISCALL, int32_t, ListScreen_RowAtPointer, (ListScreen *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    /* ask the mouse where it is; the answer lands in the frame at 0x14 and 0x10 */
    void *mouse = (void *)self->panel.mouse;
    VCALL(mouse, 0x04, frame + 0x14, frame + 0x10);

    uint8_t *scroll_bar = self->scroll;
    int32_t count = RowAtPointer_EntryCount(self);

    int32_t offset = (int32_t)VCALL(scroll_bar, 0x2c);
    int32_t row = RowAtPointer_PointerRow(self, frame) + offset;
    int32_t last_row = count - 1;

    if (row < last_row) {
        offset = (int32_t)VCALL(scroll_bar, 0x2c);
        row = RowAtPointer_PointerRow(self, frame) + offset;
    } else {
        row = RowAtPointer_EntryCount(self) - 1;
    }

    if (row <= 0) {
        return 0;
    }

    count = RowAtPointer_EntryCount(self);
    offset = (int32_t)VCALL(scroll_bar, 0x2c);
    row = RowAtPointer_PointerRow(self, frame) + offset;
    last_row = count - 1;

    if (row < last_row) {
        offset = (int32_t)VCALL(scroll_bar, 0x2c);
        return RowAtPointer_PointerRow(self, frame) + offset;
    }

    if (self->names.first == NULL) {
        return -1;
    }
    return RowAtPointer_EntryCount(self) - 1;
}

/* 0 the list, 1 the name box, -1 neither. */
GAME_FN(0x471160, THISCALL, int32_t, ListScreen_HitTest, (ListScreen *self)) {
    int32_t *pos = (int32_t *)((uint8_t *)guest_frame() + 0xc); /* the mouse's x and y */
    Control *mouse = (Control *)self->panel.mouse;
    VCALL(mouse, 4, pos, pos + 1);

    int32_t x = pos[0];
    int32_t y = pos[1];
    int32_t left = self->left;
    int32_t top = self->top;

    if (x > left + 0x3c && x < left + 0x120 && y > top + 0x4c && y < top + 0xb2)
        return 0;
    if (x > left + 0x3c && x < left + 0x199 && y > top + 0xbf && y < top + 0xcd)
        return 1;
    return -1;
}

/* makes ref an empty shared reference, vtable and all fields cleared */
static void Ref_MakeEmpty(SharedRef *ref)
{
    ref->obj = NULL;
    ref->prev = NULL;
    ref->next = NULL;
    ref->vtbl = (uint32_t)ADDR(StringRef_Vtable);
}

/* returns a shared reference to the name of the list row under the pointer, or an empty one */
GAME_FN(0x471200, THISCALL, uint32_t, ListScreen_GetPointedName, (ListScreen *self, SharedRef *ref)) {
    if (CALL(ListScreen_HitTest, self) != 0) {
        Ref_MakeEmpty(ref);
        return (uint32_t)ref;
    }

    int32_t row = CALL(ListScreen_RowAtPointer, self);
    SharedRef *names = (SharedRef *)self->names.first;
    int32_t count = 0;
    if (names) count = (int32_t)(self->names.last - self->names.first) >> 4;

    if (count <= row) {
        Ref_MakeEmpty(ref);
        return (uint32_t)ref;
    }

    SharedRef *elem = &names[row];
    ref->vtbl = (uint32_t)ADDR(StringRef_Vtable);

    if (elem->next) {
        ref->next = elem;
        ref->prev = elem->prev;
        elem->prev->next = ref;
        elem->prev = ref;
    } else {
        ref->next = NULL;
        ref->prev = NULL;
    }
    ref->obj = elem->obj;
    return (uint32_t)ref;
}

/* Gets the file-name part after the last slash/backslash up to the last dot, replaces the string with it, and returns its start index. */
GAME_FN(0x4712a0, STDCALL, uint32_t, ListScreen_CutToBaseName, (String *self)) {
    String part;
    uint32_t length;
    uint32_t dot, slash, index;
    uint32_t part_ptr, part_length, no_position, count;
    uint32_t end, part_count, start, saved_start;

    length = self->length;
    if ((int32_t)length <= 0) {
        return 0;
    }

    dot = 0;
    slash = 0;
    index = 0;

    for (;;) {
        uint8_t c;
        uint32_t text;
        /* std::string's operator[]: the text is made unshared before it is looked at */
        if (length < index || (text = FIELD(uint32_t, self, 4)) == 0) {
            c = *(uint8_t *)ADDR(String_Empty);
        } else {
            uint8_t users = *(uint8_t *)(text - 1);
            if (users != 0 && users != 0xff)
                CALL(String_Reserve, self, length, 0);
            text = FIELD(uint32_t, self, 4);
            if (text != 0)
                *(uint8_t *)(text - 1) = 0xff;
            c = *(uint8_t *)(text + index);
        }

        if (c == '.')
            dot = index;
        else if (c == '/' || c == '\\')
            slash = index;

        length = self->length;
        index++;
        if ((int32_t)length <= (int32_t)index)
            break;
    }

    if (slash == 0) {
        return 0;
    }

    if ((int32_t)slash < (int32_t)dot) {
        end = dot;
    } else {
        end = length;
    }
    part_count = end - slash - 1;
    start = slash + 1;
    saved_start = start;

    part_ptr = CALL(String_Substr, self, &part, start, part_count);
    String *other = (String *)part_ptr;
    part_length = other->length;
    no_position = String_NoPosition;
    count = part_length;
    if (no_position < count) {
        count = no_position;
    }

    if ((uint32_t)self == part_ptr) {
        CALL(String_Erase, self, count, no_position);
        CALL(String_Erase, self, 0, 0);
    } else {
        int shallow = 0;
        if (count != 0 && count == part_length) {
            uint32_t source_text = (uint32_t)other->text;
            if (source_text == 0) {
                source_text = ADDR(String_Empty);
            }
            if (FIELD(uint8_t, source_text, -1) < 0xfe) {
                uint32_t shared_text;
                CALL(String_Tidy, self, 1);
                shared_text = (uint32_t)other->text;
                if (shared_text == 0) {
                    shared_text = ADDR(String_Empty);
                }
                FIELD(uint32_t, self, 4) = shared_text;
                self->length = other->length;
                self->room = other->room;
                FIELD(uint8_t, shared_text, -1) = (uint8_t)(FIELD(uint8_t, shared_text, -1) + 1);
                shallow = 1;
            }
        }
        if (!shallow) {
            uint32_t reserved;
            reserved = CALL(String_Reserve, self, count, 1);
            if ((reserved & 0xff) != 0) {
                uint32_t source_text, dest_text, copy_count, words, k;
                source_text = (uint32_t)other->text;
                if (source_text == 0) {
                    source_text = ADDR(String_Empty);
                }
                dest_text = FIELD(uint32_t, self, 4);
                copy_count = count;
                words = copy_count >> 2;
                for (k = 0; k < words; k++) {
                    FIELD(uint32_t, dest_text, k * 4) = FIELD(uint32_t, source_text, k * 4);
                }
                for (k = words * 4; k < copy_count; k++) {
                    FIELD(uint8_t, dest_text, k) = FIELD(uint8_t, source_text, k);
                }
                {
                    uint32_t dest;
                    dest = FIELD(uint32_t, self, 4);
                    self->length = count;
                    FIELD(uint8_t, dest, count) = 0;
                }
            }
        }
    }

    if (part.text != 0) {
        uint8_t *users = (uint8_t *)part.text - 1;
        uint8_t count = *users;
        if (count != 0 && count != 0xff)
            *users = (uint8_t)(count - 1);
        else
            CALL(Mem_Free, users);
    }

    return saved_start;
}

/* the name arrives as a std::string by value: cut it to its base name, show it in the name box,
 * then release its refcounted buffer */
GAME_FN(0x471460, THISCALL, void, ListScreen_SetName, (ListScreen *self, uint32_t name_0, uint32_t name_1, uint32_t name_2, uint32_t name_3)) {
    String *name = STACK_ARGS(String, 0);
    CALL(ListScreen_CutToBaseName, name);
    CALL(TextInput_SetText, &self->name, name);

    uint8_t *text = (uint8_t *)name->text;
    if (text != NULL) {
        uint8_t users = text[-1];
        if (users != 0 && users != 0xff) {
            text[-1] = users - 1;
            return;
        }
        CALL(Mem_Free, text - 1);
    }
}

/* moves the scroll bar on the mouse wheel over the window and fits it to the number of names */
GAME_FN(0x4714e0, THISCALL, uint32_t, ListScreen_HandleWheel, (ListScreen *self)) {
    int32_t number = 0, width = 0, height = 0, mouse_x = 0, mouse_y = 0;

    VCALL(self->panel.pictures.list.ref.obj, 0, &number);
    Layout *pictures = &self->panel.pictures;
    VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
    FIELD(int32_t *, pictures, 0x28)[number] = 0;
    Surface *window = (Surface *)((OwnedPtr *)pictures->list.images.first)[number].ptr;
    VCALL(window, SURFACE_GET_SIZE, &width, &height);

    int32_t top = self->top;
    int32_t left = self->left;
    int32_t bottom = height + top;
    int32_t right = left + width;
    VCALL(self->panel.mouse, 4, &mouse_x, &mouse_y);

    ThinScrollBar *bar = (ThinScrollBar *)self->scroll;
    if (mouse_x > left && mouse_x < right && mouse_y > top && mouse_y < bottom) {
        int32_t wheel = VCALL(self->panel.mouse, 0x44);
        if (wheel > 0) {
            if (bar->enabled)
                bar->value -= bar->value > bar->min;
        } else if (wheel < 0) {
            if (bar->enabled)
                bar->value += bar->value < bar->max;
        }
    }

    /* six names fit */
    int32_t count = 0;
    int too_many = 0;
    if (self->names.first != 0) {
        count = (int32_t)((uint32_t)self->names.last - (uint32_t)self->names.first) >> 4;
        too_many = (uint32_t)count > 6;
    }
    if (too_many) {
        bar->min = 0;
        bar->max = count - 6;
    } else if (bar->enabled) {
        bar->enabled = 0;
        bar->unknown_34 = -1;
    }
    return VCALL(bar, 0x34);
}

static void Release(String *s) {
    uint8_t *text = (uint8_t *)s->text;
    if (text != 0) {
        uint8_t users = text[-1];
        if (users != 0 && users != 0xff) text[-1] = (uint8_t)(users - 1);
        else CALL(Mem_Free, text - 1);
    }
}

/* 1 if a file in the list has the typed name, 2 if nothing is typed */
GAME_FN(0x471660, THISCALL, uint32_t, ListScreen_FindName, (ListScreen *self)) {
    String entry;                                   /* the base name of one file at a time */
    entry.alloc = ORIG_STACK(uint8_t, 0xf);
    CALL(String_Tidy, &entry, 0);

    if (self->name.text.length == 0) {
        CALL(String_Tidy, &entry, 1);
        return 2;
    }

    for (int32_t row = 0;; row++) {
        int32_t count = self->names.first ? (int32_t)(self->names.last - self->names.first) >> 4 : 0;
        if (row >= count) {
            Release(&entry);
            return 0;
        }

        void *name = ((SharedRef *)self->names.first)[row].obj;
        CALL(String_AssignSub, &entry, name, 0, String_NoPosition);
        CALL_THIS(AT_ListScreen_CutToBaseName, self, &entry);

        uint32_t typed = (uint32_t)self->name.text.text;
        if (typed == 0) typed = ADDR(String_Empty);
        uint32_t found = (uint32_t)entry.text;
        if (found == 0) found = ADDR(String_Empty);

        if (CALL(Crt_StrCompareNoCase, found, typed) == 0) {
            Release(&entry);
            return 1;
        }
    }
}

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

/* copies the file name of the row picked in the list into the name box */
GAME_FN(0x472060, THISCALL, void, ListScreen_TakeChosenName, (ListScreen *screen)) {
    SharedRef chosen;
    int32_t index;

    chosen.vtbl = ADDR(StringRef_Vtable);
    chosen.obj = NULL;
    chosen.next = NULL;
    chosen.prev = NULL;

    index = screen->chosen_row;
    if (index >= 0) {
        uint32_t begin = (uint32_t)screen->names.first;
        int32_t count;
        if (begin == 0) {
            count = 0;
        } else {
            count = (int32_t)((uint32_t)screen->names.last - begin) >> 4;
        }
        if (count > index) {
            SharedRef *elem = (SharedRef *)(begin + ((uint32_t)index << 4));
            if (&chosen != elem) {
                uint32_t text;
                uint32_t name[4];   /* a std::string built on the stack, passed by value */
                CALL_THIS(GAME_VAR(uint32_t, ADDR(StringRef_Vtable) + 0x4), &chosen);
                if (elem->next != NULL) {
                    chosen.next = elem;
                    chosen.prev = elem->prev;
                    elem->prev->next = &chosen;
                    elem->prev = &chosen;
                }
                chosen.obj = elem->obj;
                text = CALL(SharedRef_GetObject, &chosen);
                name[0] = *(uint8_t *)text;
                name[1] = 0;
                name[2] = 0;
                name[3] = 0;
                CALL(String_AssignSub, name, text, 0, String_NoPosition);
                CALL(ListScreen_SetName, screen, name[0], name[1], name[2], name[3]);
            } else {
                uint32_t text;
                uint32_t name[4];
                text = CALL(SharedRef_GetObject, &chosen);
                name[0] = *(uint8_t *)text;
                name[1] = 0;
                name[2] = 0;
                name[3] = 0;
                CALL(String_AssignSub, name, text, 0, String_NoPosition);
                CALL(ListScreen_SetName, screen, name[0], name[1], name[2], name[3]);
            }
        }
    }

    /* let go of the copy again */
    chosen.vtbl = ADDR(StringRef_Vtable);
    if (chosen.next != NULL) {
        if (chosen.next == &chosen) {
            if (chosen.obj != NULL) {
                CALL(String_Tidy, chosen.obj, 1);
                CALL(Mem_Free, chosen.obj);
                return;
            }
        } else {
            chosen.next->prev = chosen.prev;
            chosen.prev->next = chosen.next;
        }
    }
}

/* moves the mouse pointer to the row chosen in this list's picture */
GAME_FN(0x4721b0, THISCALL, uint32_t, ListScreen_PointAtRow, (ListScreen *self, uint32_t row)) {
    uint32_t *scratch = (uint32_t *)((uint8_t *)guest_frame() + 0x8);
    Layout *pictures = &self->panel.pictures;

    /* which picture of the shared source the chosen row is on */
    scratch[0] = 1;
    void *source = pictures->list.ref.obj;
    VCALL(source, 0, &scratch[0]);

    uint32_t index = scratch[0];
    VCALL(pictures, 8, index, 0xffffffffu);

    FIELD(uint32_t *, &pictures->list, 0x28)[scratch[0]] = 0;

    OwnedPtr *images = (OwnedPtr *)pictures->list.images.first;
    Surface *picture = images[scratch[0]].ptr;
    VCALL(picture, SURFACE_GET_SIZE, &scratch[1], &scratch[4]);

    CALL(Panel_GetPosition, self, &scratch[2], &scratch[3]);
    uint32_t pointer_x = scratch[2] - (uint32_t)((int32_t)scratch[1] / 2) + 0x3c;

    /* which row of the list is scrolled to the top */
    uint32_t top_row = VCALL(self->scroll, 0x2c);
    uint32_t rows_down = row - top_row;
    uint32_t pointer_y = rows_down + (scratch[3] + (rows_down << 4)) + 0x5d;

    return CALL(PointerGlide_Start, Pointer_Object, pointer_x, pointer_y);
}

/* Moves the focus to the list, the name box or one of the buttons, and the mouse pointer onto it.
 * part picks the element and flag says whether the focus is gained; both also serve as slots for out values. */
GAME_FN(0x472260, THISCALL, void, ListScreen_SetFocus, (ListScreen *self, uint32_t part, uint32_t gained)) {
    union {              /* a std::string built by hand: alloc byte, text, length, room */
        String string;
        uint32_t word[4];
    } copy;
    SharedRef picked;    /* the name the pointer is on in the list */
    uint32_t x, y;

    switch (part) {
    case 0:     /* the list */
        if ((uint8_t)gained != 0) {
            CALL(ListScreen_TakeChosenName, self);
            self->name.active = 0;
            return;
        }
        CALL(ListScreen_GetPointedName, self, &picked);
        if (picked.obj == NULL) {
            picked.vtbl = ADDR(StringRef_Vtable);
            CALL(SharedRef_ReleaseString, &picked);
            return;
        }
        {
            uint32_t source = CALL(SharedRef_GetObject, &picked);

            copy.string.alloc = *(uint8_t *)source;
            CALL(String_Tidy, &copy, 0);
            CALL(String_AssignSub, &copy, source, 0, String_NoPosition);
            /* the String goes on by value, as four words */
            CALL(ListScreen_SetName, self, copy.word[0], copy.word[1], copy.word[2], copy.word[3]);
            self->chosen_row = CALL(ListScreen_RowAtPointer, self);
            self->focus = 0;
            picked.vtbl = ADDR(StringRef_Vtable);
            CALL(SharedRef_ReleaseString, &picked);
            self->name.active = 0;
        }
        return;

    case 1:     /* the name box */
        if ((uint8_t)gained == 0) {
            uint32_t mouse = self->panel.mouse;
            uint32_t vtbl = FIELD(uint32_t, mouse, 0);
            /* the out values land in the argument slots */
            CALL_THIS(FIELD(uint32_t, vtbl, 4), mouse, &gained, &part);
            CALL(TextInput_SetCursorAt, &self->name, gained - self->left);
            self->focus = 1;
            self->name.active = 1;
            return;
        }
        self->name.cursor = self->name.text.length;
        {
            Surface *picture = (Surface *)CALL(ImageList_Get, &self->panel.pictures, 1);
            uint32_t vtbl = FIELD(uint32_t, picture, 0);

            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &gained, &x);
            CALL(Panel_GetPosition, &self->panel, &part, &y);
            {
                uint32_t spot_x = part - (uint32_t)((int32_t)gained / 2) + 0x3c;
                uint32_t spot_y = y + 0xd0;
                CALL(PointerGlide_Start, Pointer_Object, spot_x, spot_y);
            }
            self->name.active = 1;
        }
        return;

    case 2:     /* the OK button */
        {
            Surface *picture = (Surface *)CALL(ImageList_Get, &self->ok.pictures, 0);
            uint32_t vtbl = FIELD(uint32_t, picture, 0);
            uint32_t spot_x, spot_y;

            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &gained, &part);
            spot_x = self->ok.x + (uint32_t)((int32_t)gained / 2);
            spot_y = self->ok.y + (uint32_t)((int32_t)part / 2);
            CALL(PointerGlide_Start, Pointer_Object, spot_x, spot_y);
            self->name.active = 0;
            self->focus = 2;
        }
        return;

    case 3:     /* the cancel button */
        {
            Surface *picture = (Surface *)CALL(ImageList_Get, &self->cancel.pictures, 0);
            uint32_t vtbl = FIELD(uint32_t, picture, 0);
            uint32_t spot_x, spot_y;

            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &x, &y);
            spot_x = self->cancel.x + (uint32_t)((int32_t)x / 2);
            spot_y = self->cancel.y + (uint32_t)((int32_t)y / 2);
            CALL(PointerGlide_Start, Pointer_Object, spot_x, spot_y);
            self->name.active = 0;
            self->focus = 3;
        }
        return;

    default:
        return;
    }
}

#define KEYS (uint32_t)Keys_Object
#define PRESSED(key) (uint8_t)CALL(Keys_IsPressed, KEYS, key)
#define HELD(key) (uint8_t)CALL(Keys_IsHeld, KEYS, key)
#define INT(off) FIELD(int, self, off)
#define LEFT INT(0x26c)
#define TOP INT(0x270)
#define HELD_FOR INT(0x284)
#define CHOSEN INT(0x268)       /* the line of the list */
#define FOCUS INT(0xfe8)        /* 0 the list, 1 its button, 2 and 3 the panels */
#define PANEL ((Panel *)self)
#define LIST (self + 0xf0)
#define PANEL_A ((Button *)(self + 0xdf4))
#define PANEL_B ((Button *)(self + 0xebc))

static int repeats(uint8_t *self, int key) { return PRESSED(key) || HELD(key) && HELD_FOR > 10; }

static void line_up(uint8_t *self)
{
    if (CHOSEN <= (int)CALL_THIS(VIRTUAL(LIST, 0x2c), LIST) && LIST[0x3c]) INT(0x144) -= INT(0x144) > INT(0x148);
    if (CHOSEN > 0) CHOSEN--;
}

static void line_down(uint8_t *self)
{
    int top = CALL_THIS(VIRTUAL(LIST, 0x2c), LIST);
    if (CHOSEN >= top + 5 && LIST[0x3c]) INT(0x144) += INT(0x144) < INT(0x14c);
    int lines = INT(0xdc8) ? (INT(0xdcc) - INT(0xdc8)) >> 4 : 0;
    if (CHOSEN < lines - 1) CHOSEN++;
}

static void show_chosen(uint8_t *self)
{
    CALL(ListScreen_TakeChosenName, self);
    CALL(ListScreen_PointAtRow, self, CHOSEN);
}

static void place_panel(uint8_t *self, Button *panel)
{
    int at = FIELD(int, panel->pictures.list.names, 4);
    CALL_THIS(VIRTUAL(panel, BUTTON_SET_POS), panel, at / 1000 + LEFT, at % 1000 + TOP);
    CALL_THIS(VIRTUAL(panel, BUTTON_SET_OFFSET), panel, -LEFT, -TOP);
}

/* puts the mouse in the middle of a panel */
static void go_to_panel(uint8_t *self, Button *panel, int focus)
{
    int w, h;
    FOCUS = focus;
    uint32_t pic = CALL(ImageList_Get, &panel->pictures.list, 0);
    PICTURE_SIZE(pic, &w, &h);
    CALL(PointerGlide_Start, Pointer_Object, panel->x + w / 2, panel->y + h / 2);
    self[0x2bc] = 0;
}

/* a frame of the screen with a list to scroll and two panels: keys, mouse, and what was chosen */
GAME_FN(0x472560, THISCALL, void, ListScreen_Update, (uint8_t *self))
{
    CALL(ListScreen_UpdateAnswer, self);
    CALL(Panel_GetPosition, self, &LEFT, &TOP);
    if (INT(0xfb8) || INT(0xfc8) || INT(0xfd8)) return;
    guest_shift(-4);   /* ebp is only saved from here on */
    CALL_THIS(VIRTUAL(LIST, 4), LIST, LEFT + 0x115, TOP + 0x49);
    CALL(ListScreen_HandleWheel, self);
    place_panel(self, PANEL_A);
    place_panel(self, PANEL_B);
    CALL_THIS(VIRTUAL(PANEL_A, BUTTON_UPDATE), PANEL_A);
    CALL_THIS(VIRTUAL(PANEL_B, BUTTON_UPDATE), PANEL_B);
    int under_mouse = CALL(ListScreen_HitTest, self);
    uint32_t pad = CALL(KeyBindings_GetDevice, KEYS, 0);
    if ((uint8_t)CALL_THIS(VIRTUAL(pad, 0xc), pad, 0xf)) {
        if (HELD(KEY_SHIFT)) { if (!FOCUS--) FOCUS = 3; }
        else FOCUS = (FOCUS + 1) % 4;
        CALL(ListScreen_SetFocus, self, FOCUS, 1);
        if (!FOCUS) CALL(ListScreen_PointAtRow, self, CHOSEN);
    }
    if ((uint8_t)CALL_THIS(VIRTUAL(PANEL->mouse, 0x2c), PANEL->mouse)) CALL(ListScreen_SetFocus, self, under_mouse, 0);
    CALL(TextInput_HandleKeys, self + 0x2a8);
    if (under_mouse >= 0 && under_mouse <= 1) PANEL->dragging = 0;
    if (!(uint8_t)CALL_THIS(VIRTUAL(self, PANEL_IS_ANIMATING), self)) {
        switch (FOCUS) {
        case 0:
            HELD_FOR = HELD(KEY_UP) || HELD(KEY_DOWN) || HELD(KEY_RIGHT) || HELD(KEY_LEFT) ? (HELD_FOR + 1) & 0xff : 0;
            if (repeats(self, KEY_UP)) { line_up(self); show_chosen(self); }
            if (repeats(self, KEY_DOWN)) { line_down(self); show_chosen(self); }
            if (repeats(self, KEY_RIGHT)) { for (int i = 0; i < 6; i++) line_down(self); show_chosen(self); }
            if (repeats(self, KEY_LEFT)) { for (int i = 0; i < 6; i++) line_up(self); show_chosen(self); }
            break;
        case 1:
            if (PRESSED(KEY_RIGHT)) CALL(Panel_PointAtNextButton, self);
            if (PRESSED(KEY_LEFT)) CALL(Panel_PointAtPrevButton, self);
            break;
        case 2: if (PRESSED(KEY_RIGHT) || PRESSED(KEY_LEFT)) go_to_panel(self, PANEL_B, 3); break;
        case 3: if (PRESSED(KEY_RIGHT) || PRESSED(KEY_LEFT)) go_to_panel(self, PANEL_A, 2);
        }
        if (PANEL_A->clicked || !under_mouse && PANEL->unknown_d8 || (FOCUS == 1 || !FOCUS) && PRESSED(KEY_CONFIRM)) {
            if (INT(0x2c8)) {
                PANEL->dragging = 0;
                INT(0x264)++;
                CALL(Sound_Play, 0x10000001, 0);
            } else CALL(Sound_Play, 0x10000003, 0);
        }
        if (PANEL_B->clicked || (uint8_t)CALL_THIS(VIRTUAL(PANEL->mouse, 0x28), PANEL->mouse) || PRESSED(0)) {
            if (!PANEL->unknown_c8 && !(uint8_t)CALL_THIS(VIRTUAL(self, PANEL_IS_ANIMATING), self)) {
                PANEL->progress = 0;
                PANEL->state = PANEL_CLOSING;
                CALL(PointerGlide_Start, Pointer_Object, PANEL->return_x, PANEL->return_y);
            }
            CALL(Sound_Play, 0x10000002, 0);
        }
    }
    CALL(Panel_Update, self);
}

/* has the list load picture number *slot and returns it */
static Surface *LoadPicture(Layout *pictures, uint32_t *slot)
{
    VCALL(pictures->list.ref.obj, ASSETLIST_LOAD_FROM_FILE, slot);
    uint32_t number = *slot;
    VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
    ((int32_t *)((AssetList *)pictures)->age.data)[number] = 0;
    return (Surface *)((OwnedPtr *)pictures->list.images.first)[number].ptr;
}

/* the first row the scroll bar shows */
static int32_t ScrollTop(ListScreen *self)
{
    return VCALL(self->scroll, 0x2c);
}

static Surface *ListText(ListScreen *self)
{
    return (Surface *)VCALL(&self->list_text, 8);
}

/* draws an arrow level with the chosen row */
static void DrawArrow(ListScreen *self, Surface *target, Surface *picture, int32_t x, struct rect *part)
{
    uint32_t *vtable = FIELD(uint32_t *, target, 0);    /* read before the scroll bar is asked */
    int32_t top = ScrollTop(self);
    int32_t y = (self->chosen_row - top) * 17 + 75;
    CALL_THIS(vtable[SURFACE_COPY_KEYED / 4], target, picture, x, y, part, 0, 0);
}

/* redraws the file list rows, the arrows beside the chosen row, the name box and the two buttons */
GAME_FN(0x472ca0, THISCALL, uint32_t, ListScreen_DrawContents, (ListScreen *self, Surface *target)) {
    Layout *pictures = &self->panel.pictures;
    uint32_t height = 0;
    uint32_t slot = 0;
    uint32_t width = 0;     /* also the number of the background picture */

    Surface *background = LoadPicture(pictures, &width);
    VCALL(target, SURFACE_DRAW, background, 0, 0, 0, 0, 0);
    VCALL(self->scroll, CONTROL_DRAW, target);

    Surface *text = ListText(self);
    struct rect shown;
    shown.left = text->clip_left;
    shown.top = text->clip_top;
    shown.right = text->clip_right;
    shown.bottom = text->clip_bottom;
    shown.top = ScrollTop(self) * 17;
    if (shown.bottom >= shown.top + 102)
        shown.bottom = shown.top + 102;
    if (shown.right >= 0xe4)
        shown.right = 0xe4;
    uint32_t *vtable = FIELD(uint32_t *, target, 0);    /* read before ListText is called */
    Surface *list = ListText(self);
    CALL_THIS(vtable[0x4c / 4], target, list, 0x3c, 0x4c, &shown, 0, 0);

    if (self->chosen_row != -1) {
        int32_t top = ScrollTop(self);
        if (self->chosen_row - top >= 0) {
            int32_t row = self->chosen_row;
            top = ScrollTop(self);
            if (row - top < 6) {
                int32_t name_width = ((int32_t *)self->widths.first)[row];

                slot = 1;
                Surface *arrows = LoadPicture(pictures, &slot);
                VCALL(arrows, SURFACE_GET_SIZE, &width, &height);
                int32_t half = (int32_t)width / 2;
                struct rect left = {0, 0, half, height};
                struct rect right = {half, 0, width, height};

                uint32_t wanted = 1 + (self->focus != 0);
                slot = wanted;
                Surface *picture = LoadPicture(pictures, &slot);
                DrawArrow(self, target, picture, 57 - half, &left);

                if (name_width <= 230) {
                    slot = wanted;
                    picture = LoadPicture(pictures, &slot);
                    DrawArrow(self, target, picture, name_width + 61, &right);
                }
            }
        }
    }

    self->name.x = 60;
    self->name.y = 191;
    self->name.width = 409;
    self->name.height = 205;
    CALL(TextInput_Draw, &self->name, target);

    VCALL(&self->ok, BUTTON_DRAW, target);
    return VCALL(&self->cancel, BUTTON_DRAW, target);
}

/* draws the panel into target unless page 1 is set */
GAME_FN(0x472fe0, THISCALL, void, ListScreen_Draw, (ListScreen *self, uint8_t *target)) {
    if (self->panel.page != 1) {
        CALL(Panel_DrawWindow, self, target, &self->sheet);
    }
}
