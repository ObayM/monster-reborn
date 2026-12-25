#include "../pictures.h"

/* the old std::string: allocator byte, text, length, room, with a count of sharers in the byte before the text */
#define TIDY(s, built) CALL(RefString_Release, s, built)
#define BEGIN_STRING(s, byte) (FIELD(uint8_t, s, 0) = (byte), TIDY(s, 0))
#define ASSIGN(s, data) CALL(String_AssignN, s, data, __builtin_strlen((char *)(data)))
#define COPY(s, from) CALL(String_AssignSub, s, from, 0, GAME_VAR(uint32_t, String_NoPosition))
#define TEXT(p) ((p) ? (uint32_t)(p) : 0x5da40c)

static void release(uint8_t *text)
{
    if (!text) return;
    uint8_t sharers = text[-1];
    if (sharers && sharers != 0xff) text[-1] = sharers - 1;
    else CALL(Mem_Free, text - 1);
}

static inline void fill(void *s, const char *text)
{
    uint32_t n = __builtin_strlen(text);
    if ((uint8_t)CALL(StrBuf_Reserve, s, n, 1)) {
        __builtin_memcpy(FIELD(void *, s, 4), text, n);
        CALL(sub_402960, s, n);
    }
}

/* lays a picture on a label object at the window's corner */
static void place(uint8_t *self, uint8_t *label)
{
    int at = FIELD(int, FIELD(uint32_t, label, 0x18), 4);
    CALL_THIS(VIRTUAL(label, 0x10), label, FIELD(int, self, 0xa0) + at / 1000, FIELD(int, self, 0xa4) + at % 1000);
    CALL_THIS(VIRTUAL(label, 0x18), label, -FIELD(int, self, 0xa0), -FIELD(int, self, 0xa4));
}

/* sets up a message window of one of six kinds: its pictures and buttons, the heading, and the text cut into lines */
GAME_FN(0x470010, THISCALL, void, OpenMessage_470010, (uint8_t *self, uint32_t kind, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
                                                       uint32_t b0, uint32_t b1, uint32_t b2, uint32_t b3, int x, int y))
{
    uint32_t *head_text = STACK_ARGS(uint32_t, 5);   /* the by-value string b0..b3 */
    uint8_t alloc[2];
    uint32_t frame[4], yes[4], no[4], sound[4];
    BEGIN_STRING(frame, alloc[1]);
    BEGIN_STRING(yes, alloc[1]);
    BEGIN_STRING(no, alloc[1]);
    BEGIN_STRING(sound, alloc[1]);

#define NAMES(a, b, c, d) do { ASSIGN(frame, a); ASSIGN(yes, b); ASSIGN(no, c); ASSIGN(sound, d); } while (0)
    switch (kind) {
    case 0: NAMES(STR(0x5ebea4, "deck_c/import.txt"), STR(0x5ec62c, "deck_c/dlg_import_Ok_?.txt"), STR(0x5ec60c, "deck_c/dlg_import_Cancel_?.txt"), STR(0x5ec5f4, "deck_c/bar_import.txt")); break;
    case 1: NAMES(STR(0x5ebeb8, "deck_c/export.txt"), STR(0x5ec5d8, "deck_c/dlg_export_Ok_?.txt"), STR(0x5ec5b8, "deck_c/dlg_export_Cancel_?.txt"), STR(0x5ec4c0, "deck_c/bar_export.txt")); break;
    case 2: NAMES(STR(0x5ebecc, "deck_c/overwrite.txt"), STR(0x5ec5a0, "deck_c/dlg_ow_Ok.txt"), STR(0x5ec584, "deck_c/dlg_ow_Cancel.txt"), STR(0x5ec568, "deck_c/bar_overwrite.txt")); break;
    case 3:
    case 5: NAMES(STR(0x5ec550, "deck_c/replay_load.txt"), STR(0x5ec530, "deck_c/dlg_replay_load_?.txt"), STR(0x5ec510, "deck_c/dlg_replay_cancel_?.txt"), STR(0x5ec5f4, "deck_c/bar_import.txt")); break;
    case 4: NAMES(STR(0x5ec4f8, "deck_c/replay_save.txt"), STR(0x5ec4d8, "deck_c/dlg_replay_save_?.txt"), STR(0x5ec510, "deck_c/dlg_replay_cancel_?.txt"), STR(0x5ec4c0, "deck_c/bar_export.txt")); break;
    }

    FIELD(uint32_t, self, 0x260) = kind;
    uint8_t *back = self + 0x10;
    {
        uint32_t name[4], folder[4], path[4];
        uint32_t tail = CALL(String_Construct, name, TEXT(frame[1]), &alloc[1]);
        uint32_t head = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &alloc[0]);
        CALL(StrCopyAppend_40eed0, path, head, tail);
        CALL_THIS(VIRTUAL(back, 0), back, path[0], path[1], path[2], path[3]);
        TIDY(folder, 1);
        TIDY(name, 1);
    }

    int w, h;
    uint32_t pic = CALL(sub_417f40, back, 0);
    PICTURE_SIZE(pic, &w, &h);
    CALL_THIS(VIRTUAL(self + 0x1e0, 0x68), self + 0x1e0, w, h, 0);
    int left = x - w / 2;
    FIELD(int, self, 0x26c) = left;
    FIELD(int, self, 0xa0) = left;
    int top = y - h / 2;
    FIELD(int, self, 0x270) = top;
    FIELD(int, self, 0xa4) = top;

    uint8_t *yes_button = self + 0xdf4, *no_button = self + 0xebc;
    uint32_t parent = FIELD(uint32_t, self, 0x9c);
    uint32_t text = CALL(Object_GetData_44e050, yes);
    CALL(sub_462430, yes_button, text, 0x5db008, parent, 0, 0);
    parent = FIELD(uint32_t, self, 0x9c);
    text = CALL(Object_GetData_44e050, no);
    CALL(sub_462430, no_button, text, 0x5db008, parent, 0, 0);
    pic = CALL(sub_417f40, back, 0);
    CALL_THIS(VIRTUAL(pic, 0x64), pic, 0, 0);
    place(self, yes_button);
    place(self, no_button);
    FIELD(int, self, 0xe00) = FIELD(int, self, 0xc) + 1;
    FIELD(int, self, 0xec8) = FIELD(int, self, 0xc) + 1;
    self[0xeb9] = 1;
    self[0xf81] = 1;
    self[0xdf8] = 0;
    self[0xec0] = 0;
    CALL(sub_472260, self, 0, 1);
    CALL(sub_4721b0, self, FIELD(uint32_t, self, 0x268));

    uint8_t *title = self + 0xf0;
    {
        uint32_t data = CALL(Object_GetData_44e050, sound), name[4];
        BEGIN_STRING(name, alloc[0]);
        ASSIGN(name, data);
        CALL(sub_473000, title, name[0], name[1], name[2], name[3]);
    }
    if (title[0x3c] != 1) {
        title[0x3c] = 1;
        FIELD(int, title, 0x34) = -1;
    }
    CALL_THIS(VIRTUAL(title, 4), title, FIELD(int, self, 0xa0) + 0x115, FIELD(int, self, 0xa4) + 0x49);

    {
        uint32_t made[4];
        uint8_t *from = (uint8_t *)CALL(sub_41af00, made), *to = self + 0xdd4;
        if (to != from) {
            CALL_THIS(VIRTUAL(to, 4), to);
            if (FIELD(uint32_t, from, 8)) {
                FIELD(uint8_t *, to, 8) = from;
                FIELD(uint32_t, to, 0xc) = FIELD(uint32_t, from, 0xc);
                FIELD(uint8_t *, FIELD(uint32_t, from, 0xc), 8) = to;
                FIELD(uint8_t *, from, 0xc) = to;
            }
            FIELD(uint32_t, to, 4) = FIELD(uint32_t, from, 4);
        }
        made[0] = 0x5da904;
        CALL(SharedRef_Release, made);
    }

    uint8_t *heading = self + 0x288;
    if (CALL(String_CompareSub, head_text, 0, FIELD(uint32_t, head_text, 8), 0x5ebb00, __builtin_strlen((char *)0x5ebb00))) {
        COPY(heading, head_text);
    } else {
        uint32_t found[4], key[4], section[4];
        BEGIN_STRING(found, alloc[0]);
        CALL(String_Construct, key, STR(0x5eb728, "CommonDir"), &alloc[0]);
        CALL(String_Construct, section, STR(0x5eb720, "system"), &alloc[1]);
        uint32_t config = CALL(sub_470e30);
        CALL(Registry_QueryString, config, section[0], section[1], section[2], section[3], key[0], key[1], key[2], key[3], found, 0x100);
        COPY(heading, found);
        TIDY(found, 1);
    }

    uint32_t lines[0x17];
    uint8_t *reader = (uint8_t *)lines;
    CALL(sub_4a5010, reader);
    reader[0x30] = kind == 5;
    reader[0x28] = 0;
    {
        uint32_t s[4];
        const char *body = (const char *)TEXT(a1);
        BEGIN_STRING(s, alloc[0]);
        ASSIGN(s, body);
        CALL(Str_Assign_4a5230, reader, s);
        TIDY(s, 1);
    }
    {
        uint32_t s[4];
        const char *name = (const char *)TEXT(FIELD(uint32_t, heading, 4));
        BEGIN_STRING(s, alloc[0]);
        fill(s, name);
        CALL(String_AssignTrimSlash, reader, s);
        TIDY(s, 1);
    }

    uint32_t line[4], all[4];
    BEGIN_STRING(line, alloc[0]);
    BEGIN_STRING(all, alloc[0]);
    fill(all, (const char *)STR(0x5ec4a8, "<FONT color=\"#ffc600\">"));
    FIELD(uint32_t, self, 0x2b8) = 0x101010;
    while (!CALL(sub_4a5540, reader, line)) {
        uint32_t cur[4];
        BEGIN_STRING(cur, (uint8_t)line[0]);
        COPY(cur, line);
        CALL_THIS(AT_Str_ExtractFilename, self, cur);
        int wanted = 1;
        if (kind == 5) {
            wanted = 0;
            if (reader[0x31] && cur[2]) {
                if (cur[1]) CALL(sub_44ee30, cur);
                wanted = *(uint8_t *)TEXT(cur[1]) != '.';
            }
        }
        if (wanted && cur[2] <= 0x14) {
            uint8_t *kept = (uint8_t *)CALL(Mem_Alloc, 0x10);
            if (kept) {
                const char *from = (const char *)TEXT(line[1]);
                BEGIN_STRING(kept, alloc[0]);
                fill(kept, from);
            }
            uint32_t holder[4];
            CALL(Node477b60_Init, holder, 0, 0);
            CALL_THIS(VIRTUAL(holder, 4), holder);
            if (kept) {
                holder[1] = (uint32_t)kept;
                holder[3] = (uint32_t)holder;
                holder[2] = (uint32_t)holder;
            }
            uint8_t *names = self + 0xdc4;
            CALL(Vec16_Insert_478950, names, FIELD(uint32_t, names, 8), holder);
            CALL(SharedRef_Cleanup, holder);

            uint32_t copy[4], joined[4];
            BEGIN_STRING(copy, (uint8_t)cur[0]);
            COPY(copy, cur);
            uint32_t made = CALL(sub_470e40, self, copy[0], copy[1], copy[2], copy[3]);
            CALL(Vector_InsertN_43c2d0, self + 0x274, FIELD(uint32_t, self, 0x27c), 1, &made);
            uint32_t sum = CALL(String_ConcatCStr_404300, joined, cur, STR(0x5eb5d8, "<BR>"));
            CALL(String_AppendSub, all, sum, 0, GAME_VAR(uint32_t, String_NoPosition));
            TIDY(joined, 1);
        }
        TIDY(cur, 1);
    }

    {
        const char *end = (const char *)STR(0x5ebe8c, "<HR>");
        uint32_t n = __builtin_strlen(end);
        if (GAME_VAR(uint32_t, String_NoPosition) - all[2] <= n) CALL(Xlen_5c1ad6);
        if (n) {
            uint32_t total = all[2] + n;
            if ((uint8_t)CALL(StrBuf_Reserve, all, total, 0)) {
                __builtin_memcpy((uint8_t *)all[1] + all[2], end, n);
                CALL(sub_402960, all, total);
            }
        }
    }
    CALL(sub_563110, FIELD(uint32_t, self, 0xdd8), TEXT(all[1]));
    uint32_t voice = FIELD(uint32_t, self, 0xdd8);
    FIELD(uint32_t, voice, 0x1c) = CALL(sub_40f650, 0);
    CALL(sub_5630f0, FIELD(uint32_t, self, 0xdd8), 0xe);
#define BODY FIELD(uint32_t, self, 0xdd8)
    FIELD(uint32_t, BODY, 4) = 0xe5;
    FIELD(uint32_t, BODY, 8) = 0;
    FIELD(uint32_t, BODY, 0xc) = 0;
    FIELD(uint8_t, BODY, 0x58) = 0;
    uint8_t *view = self + 0xf84;
    CALL_THIS(VIRTUAL(view, 4), view, BODY);
    CALL_THIS(VIRTUAL(view, 0xc), view);
    CALL_THIS(VIRTUAL(view, 0x10), view, -1);

    release((uint8_t *)all[1]);
    release((uint8_t *)line[1]);
    CALL(sub_4a5160, reader);
    release((uint8_t *)sound[1]);
    release((uint8_t *)no[1]);
    release((uint8_t *)yes[1]);
    release((uint8_t *)frame[1]);
    release((uint8_t *)a1);
    release(FIELD(uint8_t *, head_text, 4));
}
