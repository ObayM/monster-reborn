/* YGO_RIVAL=<folder>: whoever watches the folder plays the CPU's side (tools/rival.py). The CPU player is switched off
 * and the game asks that side everything it would ask a person: menus, clicks on cards, dialogs and card lists. Each
 * question goes to ask.txt with every legal answer, next to state.bin, and the game waits for answer.txt.
 * YGO_RECORD=<file>: with YGO_RIVAL_RANDOM, writes down every question of one duel, the table it was asked at and the answer (rules/README.md) */
#include "win.h"
#include "../decomp/decomp.h"
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

#define SIDE0 0xa55d64
#define SIDE_SIZE 0xd44
#define LAN (GAME_VAR(uint8_t, 0xa577fa) & 0x10)   /* the other side is somebody else's, on another computer */
#define DUEL GAME_VAR(uint16_t, 0xa54e5c)          /* bit 0 local side, bits 1-2 CPU sides */
#define CUR_SIDE GAME_VAR(uint32_t, 0xa55044)
#define CUR_ZONE GAME_VAR(uint32_t, 0xa55048)      /* 0 monsters, 5 spells, 10 field, 11 hand, 12-15 piles */
#define CUR_INDEX GAME_VAR(uint32_t, 0xa5504c)
#define BUTTONS GAME_VAR(uint32_t, 0xa54e54)
#define EVENTS_LEFT GAME_VAR(uint16_t, 0xa558a8)
#define PROMPT_SET GAME_VAR(uint8_t, 0xa53774)
#define PROMPT_KIND GAME_VAR(uint32_t, 0xa53770)
#define PROMPT_ARG GAME_VAR(uint32_t, 0xa53758)
#define RESULT GAME_VAR(uint16_t, 0xa558b4)
#define LIST_N GAME_VAR(uint16_t, 0xa585a4)
#define HINT GAME_VAR(uint32_t, 0x5ebee4)
#define TURN GAME_VAR(uint16_t, 0xa577f8)

enum { ASK_NONE, ASK_MENU, ASK_CLICK, ASK_DIALOG, ASK_LIST };
enum { GO_CLICK = 50, GO_CANCEL, GO_BATTLE = 100, GO_END, GO_MAIN2 };
static const char *const g_kind[] = { "", "menu", "card", "dialog", "list" };
static const char *const g_act[] = { "summon", "flip", "attack", "activate", "set", "defense", "offense", "next", "", "", "special-attack", "special-defense" };

struct option { char verb[16]; int act, side, zone, index; uint32_t card; };
static struct { int kind, n, def, seat, picked, want, upto; struct option o[160]; char text[400]; } g_ask;
static char g_notes[800];                  /* messages and cards shown to that side since its last question */
static int g_fresh, g_attrs;               /* the prompt belongs to the coming question, attributes picked so far */
static const char *g_dir;
static uint32_t g_seq, g_limit = 300, g_forbid[64], g_nforbid, g_last_key, g_repeat;
static int g_last_pick = -1;
static time_t g_since;
static int g_open;                         /* ask.txt is out there */
static uint32_t g_random;                  /* YGO_RIVAL_RANDOM: answers come from this seed instead of the folder */
static int g_ai, g_user;                   /* sides played from the folder (mask), the side on this screen */
static int g_in, g_seat, g_prompt_seat;    /* inside a decision step, whose choice it is */
static struct { uint32_t side, zone, index, buttons; } g_real;
static struct { int on, i, hit; } g_probe;   /* trying every place to see where a click would count */
static int g_saw, g_press, g_cancel, g_phase = -1, g_idle;
static struct option g_do;
static uint32_t g_hint; static int g_hiding;

static int is_ai(int seat) { return g_ai >> seat & 1; }
static void path(char *out, size_t n, const char *name) { snprintf(out, n, "%s/%s", g_dir, name); }
static uint32_t card_at(uint32_t side, uint32_t zone, uint32_t i) { return GAME_VAR(uint32_t, CALL_CDECL(0x5700f0, side, zone, i)) & 0xfff; }
static uint32_t pile(uint32_t side, uint32_t zone) {   /* cards in the hand or a pile */
    static const uint8_t at[] = { 4, 7, 5, 6, 8 };
    return GAME_VAR(uint8_t, SIDE0 + side * SIDE_SIZE + at[zone - 11]);
}
static void spot(int n, uint32_t *side, uint32_t *zone, uint32_t *index) {   /* every place a click can land */
    *side = n & 1; n >>= 1;
    if (n < 5) { *zone = 0; *index = n; } else if (n < 10) { *zone = 5; *index = n - 5; }
    else if (n == 10) { *zone = 10; *index = 0; } else if (n < 15) { *zone = n + 1; *index = 0; } else { *zone = 11; *index = n - 15; }
}
#define SPOTS (2 * (15 + 80))

/* ---- the folder ---- */
/* what this side may know: no opponent hand, no face-down cards of theirs, no deck order */
static void write_state(uint32_t side) {
    static uint8_t s[2 * SIDE_SIZE];
    memcpy(s, (void *)SIDE0, sizeof s);
    for (int p = 0; p < 2; p++) {
        uint8_t *q = s + p * SIDE_SIZE;
        memset(q + 0x810, 0, q[5] * 4);
        if (p == (int)side) continue;
        memset(q + 0x6d0, 0, q[4] * 4);
        memset(q + 0x950, 0, q[7] * 4);
        for (int z = 0; z < 11; z++) if (*(uint32_t *)(q + 0x10 + z * 0x90) & 0xfff && !(q[0x16 + z * 0x90] & 2)) *(uint32_t *)(q + 0x10 + z * 0x90) = 0xfff;
    }
    char p[512]; path(p, sizeof p, "state.bin");
    FILE *f = fopen(p, "wb"); if (f) { fwrite(s, 1, sizeof s, f); fclose(f); }
}
static int seen(int seat, const struct option *o) {
    if (o->side == seat || o->zone > 13) return 1;
    return o->zone <= 10 && GAME_VAR(uint8_t, SIDE0 + o->side * SIDE_SIZE + 0x16 + (o->zone + o->index) * 0x90) & 2;
}
static uint32_t cursor_card(void) {
    if (CUR_ZONE > 15 || (CUR_ZONE > 10 && CUR_INDEX >= pile(CUR_SIDE, CUR_ZONE))) return 0;
    return card_at(CUR_SIDE, CUR_ZONE, CUR_INDEX);
}
static struct option *option(const char *verb, int act, int side, int zone, int index, uint32_t card) {
    if (g_ask.n == 160) return &g_ask.o[159];
    struct option *o = &g_ask.o[g_ask.n++];
    snprintf(o->verb, sizeof o->verb, "%s", verb); o->act = act; o->side = side; o->zone = zone; o->index = index; o->card = card;
    return o;
}
static void begin_ask(int kind, int seat) {
    g_ask.kind = kind; g_ask.n = g_ask.def = 0; g_ask.seat = seat;
    if (kind != ASK_LIST) g_ask.picked = 0;
    g_ask.text[0] = 0;
}
static void prompt_text(void) {
    const char *s = GAME_VAR(const char *, 0xa53764); if (!s) return;
    size_t n = 0;
    for (; *s && n < sizeof g_ask.text - 1; s++) g_ask.text[n++] = *s == '\n' ? '|' : (uint8_t)*s < 32 ? ' ' : *s;
    g_ask.text[n] = 0;
}
static void note(const char *s) {
    size_t n = strlen(g_notes);
    snprintf(g_notes + n, sizeof g_notes - n, "%s%s", n ? " / " : "", s);
}
static FILE *g_record;
static void record_card(uint32_t word) { fprintf(g_record, " %u:%u", (word >> 24 & 0x7f) << 1 | (word >> 12 & 1), word & 0xfff); }
static void record_ask(void) {
    if (!g_record) return;
    static const uint16_t from[] = { 0x6d0, 0x810, 0x98c, 0xb08, 0x950 }, count[] = { 4, 5, 6, 8, 7 };   /* the removed cards and the fusion deck go last */
    fprintf(g_record, "Q %u %d %d %d\n", TURN, GAME_VAR(uint8_t, 0xa577fa) & 1, GAME_VAR(uint8_t, 0xa577fa) >> 1 & 7, g_ask.seat);
    for (uint32_t s = SIDE0; s <= SIDE0 + SIDE_SIZE; s += SIDE_SIZE) {
        fprintf(g_record, "P %u %x %x", GAME_VAR(uint16_t, s), GAME_VAR(uint16_t, s + 0xc), GAME_VAR(uint32_t, s + 0x10 + 11 * 0x90 + 0x8c));
        for (int k = 0; k < 3; k++) {
            fprintf(g_record, " |");
            for (int i = 0; i < GAME_VAR(uint8_t, s + count[k]); i++) record_card(GAME_VAR(uint32_t, s + from[k] + i * 4));
        }
        fprintf(g_record, " |");
        for (int z = 0; z < 5; z++) {
            uint32_t at = s + 0x10 + z * 0x90;
            if (!(GAME_VAR(uint32_t, at) & 0xfff)) { fprintf(g_record, " -"); continue; }
            record_card(GAME_VAR(uint32_t, at)); fprintf(g_record, ":%u:%x", GAME_VAR(uint16_t, at + 6) & 3, GAME_VAR(uint32_t, at + 0x8c));
            fprintf(g_record, ":%d:%d", CALL(Monster_Attack, s != SIDE0, z), CALL(Monster_Defense, s != SIDE0, z));
        }
        fprintf(g_record, " |");
        for (int z = 5; z < 11; z++) {
            uint32_t at = s + 0x10 + z * 0x90;
            if (!(GAME_VAR(uint32_t, at) & 0xfff)) { fprintf(g_record, " -"); continue; }
            record_card(GAME_VAR(uint32_t, at)); fprintf(g_record, ":%x:%x", GAME_VAR(uint16_t, at + 6), GAME_VAR(uint32_t, at + 0x8c));
        }
        for (int k = 3; k < 5; k++) {
            fprintf(g_record, " |");
            for (int i = 0; i < GAME_VAR(uint8_t, s + count[k]); i++) record_card(GAME_VAR(uint32_t, s + from[k] + i * 4));
        }
        fprintf(g_record, "\n");
    }
    fprintf(g_record, "C");
    for (int i = 0; i < Chain_Count; i++) fprintf(g_record, " %u:%x:%x", GAME_VAR(uint16_t, ADDR(Chain_Links) + i * 20), GAME_VAR(uint16_t, ADDR(Chain_Links) + i * 20 + 2), GAME_VAR(uint16_t, ADDR(Chain_Links) + i * 20 + 4));
    fprintf(g_record, "\n");
    fprintf(g_record, "O %s", g_kind[g_ask.kind]);
    for (int i = 0; i < g_ask.n; i++) fprintf(g_record, " %s:%d:%d:%d", g_ask.o[i].verb, g_ask.o[i].side, g_ask.o[i].zone, g_ask.o[i].index);
    fprintf(g_record, "\nT %.60s\n", g_ask.text);
}
/* the new order after a shuffle */
static uint32_t g_shuffle_deck, g_shuffle_hand, g_shuffling;   /* the original functions, and whether it's in one of the first two */
static void record_order(uint32_t side, char pile, uint32_t cards, uint32_t count) {
    uint32_t s = SIDE0 + (side & 1) * SIDE_SIZE;
    fprintf(g_record, "S %u %c", side & 1, pile);
    for (int i = 0; i < GAME_VAR(uint8_t, s + count); i++) record_card(GAME_VAR(uint32_t, s + cards + i * 4));
    fprintf(g_record, "\n");
}
CDECLCALL void rival_shuffle_deck(uint32_t side, int32_t times) { g_shuffling = 1; CALL_CDECL(g_shuffle_deck, side, times); g_shuffling = 0; record_order(side, 'd', 0x810, 5); }
HOST_SIG(rival_shuffle_deck, CONV_CDECL, void, (uint32_t side, int32_t times));
CDECLCALL uint32_t rival_shuffle_hand(uint32_t side) { g_shuffling = 1; uint32_t r = CALL_CDECL(g_shuffle_hand, side); g_shuffling = 0; record_order(side, 'h', 0x6d0, 4); return r; }
HOST_SIG(rival_shuffle_hand, CONV_CDECL, uint32_t, (uint32_t side));
/* coins, dice and cards picked at random */
CDECLCALL int32_t rival_rand_range(int32_t n) {
    int32_t r = CALL(Rand_Next);
    r = CALL(Duel_GetVersion) < 1000 ? r % n : r * n / 0x7fff;
    if (!g_shuffling) fprintf(g_record, "R %d:%d\n", n, r);
    return r;
}
HOST_SIG(rival_rand_range, CONV_CDECL, int32_t, (int32_t n));
static uint32_t ask_key(void) {
    uint32_t h = 2166136261u;
    #define MIX(p, n) for (size_t i = 0; i < (size_t)(n); i++) h = (h ^ ((const uint8_t *)(p))[i]) * 16777619u
    MIX((void *)SIDE0, 2 * SIDE_SIZE); MIX(g_ask.text, strlen(g_ask.text)); MIX(&g_ask.kind, 4); MIX(&g_ask.seat, 4); MIX(&g_ask.picked, 4);
    return h;
}
static void send_ask(void) {
    record_ask();
    /* an answer that keeps leading back to the same question is not really open: stop offering it */
    uint32_t key = ask_key();
    if (key != g_last_key) { g_nforbid = 0; g_repeat = 0; }
    else if (g_last_pick >= 0 && ++g_repeat >= 2 && g_nforbid < 64) {
        const struct option *o = &g_do;
        g_forbid[g_nforbid++] = o->act << 16 | o->side << 14 | o->zone << 8 | o->index;
    }
    g_last_key = key;
    struct option def = g_ask.o[g_ask.def];
    int n = 0;
    for (int i = 0; i < g_ask.n; i++) {
        struct option o = g_ask.o[i]; int bad = 0;
        for (uint32_t k = 0; k < g_nforbid; k++) bad |= g_forbid[k] == (uint32_t)(o.act << 16 | o.side << 14 | o.zone << 8 | o.index);
        if (!bad) g_ask.o[n++] = o;
    }
    if (n) g_ask.n = n; else { ylog("rival: nothing left to answer, starting over"); g_nforbid = 0; }
    g_ask.def = 0;
    for (int i = 0; i < g_ask.n; i++) if (!memcmp(&g_ask.o[i], &def, sizeof def)) g_ask.def = i;

    g_open = 1; g_since = time(NULL);
    if (g_random) { ++g_seq; g_notes[0] = 0; g_fresh = 0; return; }
    char tmp[512], ask[512], old[512];
    path(old, sizeof old, "answer.txt"); unlink(old);
    write_state(g_ask.seat);
    path(tmp, sizeof tmp, "ask.tmp"); path(ask, sizeof ask, "ask.txt");
    FILE *f = fopen(tmp, "w"); if (!f) return;
    fprintf(f, "%u %s %d %u %d %d\n%s\n%s\n", ++g_seq, g_kind[g_ask.kind], g_ask.seat, TURN, GAME_VAR(uint8_t, 0xa577fa) >> 1 & 7, g_ask.def, g_ask.text, g_notes);
    for (int i = 0; i < g_ask.n; i++) {
        struct option *o = &g_ask.o[i];
        fprintf(f, "%s %d %d %d %u\n", o->verb, o->side, o->zone, o->index, seen(g_ask.seat, o) || g_ask.kind == ASK_LIST ? o->card : 0);
    }
    fclose(f); rename(tmp, ask);
    g_notes[0] = 0; g_fresh = 0;
}
static uint32_t roll(uint32_t n) { g_random = g_random * 1103515245u + 12345; return (g_random >> 16 & 0x7fff) % n; }
static int random_answer(void) {   /* mostly something that does something */
    static const char *const dull[] = { "end", "main2", "cancel", "no", "defense", "offense" };
    int act[160], n = 0;
    for (int i = 0; i < g_ask.n; i++) {
        int d = 0;
        for (size_t k = 0; k < sizeof dull / sizeof *dull; k++) d |= !strcmp(g_ask.o[i].verb, dull[k]);
        if (!d) act[n++] = i;
    }
    return n && roll(100) < 85 ? act[roll(n)] : (int)roll(g_ask.n);
}
static int read_answer(void) {   /* the chosen option, or -1 while there is none */
    char p[512]; path(p, sizeof p, "answer.txt");
    int pick = -1;
    if (g_random) pick = random_answer();
    FILE *f = g_random ? NULL : fopen(p, "r");
    if (f) {
        unsigned seq; int k;
        if (fscanf(f, "%u %d", &seq, &k) == 2 && seq == g_seq && k >= 0 && k < g_ask.n) pick = k;
        else ylog("rival: ignored a bad answer to question %u", g_seq);
        fclose(f); unlink(p);
    }
    if (pick < 0 && time(NULL) - g_since > g_limit) { ylog("rival: no answer to question %u, taking the default", g_seq); pick = g_ask.def; }
    if (pick < 0) return -1;
    if (!g_random) { path(p, sizeof p, "ask.txt"); unlink(p); }
    struct option *o = &g_ask.o[pick];
    ylog("rival: %u turn %u side %d %s: %s %d %d %d", g_seq, TURN, g_ask.seat, g_kind[g_ask.kind], o->verb, o->side, o->zone, o->index);
    if (g_record) fprintf(g_record, "A %s:%d:%d:%d\n", o->verb, o->side, o->zone, o->index);
    g_open = 0; g_last_pick = pick; g_do = *o;
    return pick;
}

/* ---- whose choice it is ---- */
static void use_seat(int seat) {
    /* why a move was refused is only shown to the person at the screen */
    if (is_ai(seat) && !g_hiding) g_hint = HINT; else if (!is_ai(seat) && g_hiding) HINT = g_hint;
    g_hiding = is_ai(seat);
    g_seat = seat;
    DUEL = (DUEL & ~1) | (is_ai(seat) ? seat : g_user);
    if (!is_ai(seat)) { CUR_SIDE = g_real.side; CUR_ZONE = g_real.zone; CUR_INDEX = g_real.index; BUTTONS = g_real.buttons; return; }
    CUR_SIDE = seat; CUR_ZONE = 0xff; CUR_INDEX = 0; BUTTONS = 0;
    if (g_probe.on) spot(g_probe.i, &CUR_SIDE, &CUR_ZONE, &CUR_INDEX);
    if (g_press) { CUR_SIDE = g_do.side; CUR_ZONE = g_do.zone; CUR_INDEX = g_do.index; BUTTONS = 0x200; }
    if (g_cancel) BUTTONS = 2;
}
/* every "is this side a CPU" check in the game reports the side here */
CDECLCALL void rival_side_checked(uint32_t side) { if (g_in) use_seat(LAN ? g_user : (int)(side & 1)); }
HOST_SIG(rival_side_checked, CONV_CDECL, void, (uint32_t side));

static void ask_click(void) {
    int after = g_ask.kind, attack = after == ASK_MENU && g_do.act == 2;
    begin_ask(ASK_CLICK, g_seat);
    if (g_fresh || after == ASK_DIALOG) prompt_text(); else snprintf(g_ask.text, sizeof g_ask.text, attack ? "Choose what to attack." : "Choose a card.");
    option("cancel", GO_CANCEL, g_seat, 0, 0, 0);
}
static int waiting(void) {   /* the game waits for a click: 0 while that isn't one of the places being tried */
    g_saw = 1;
    if (g_press) return 1;
    if (!g_probe.on) { memset(&g_probe, 0, sizeof g_probe); g_probe.on = 1; g_probe.i = -1; ask_click(); return 0; }
    return g_probe.i >= 0;
}
CDECLCALL uint32_t rival_cursor_on(void) {
    if (g_in && is_ai(g_seat)) return waiting();
    return GAME_VAR(uint8_t, GAME_VAR(uint32_t, 0xa53754) + 4);
}
HOST_SIG(rival_cursor_on, CONV_CDECL, uint32_t, (void));
CDECLCALL uint32_t rival_card_under(void) {
    if (g_in && is_ai(g_seat)) return cursor_card();
    uint32_t p = GAME_VAR(uint32_t, 0x5f2fdc);
    return p ? GAME_VAR(uint16_t, p + 0x10) : 0;
}
HOST_SIG(rival_card_under, CONV_CDECL, uint32_t, (void));
CDECLCALL uint32_t rival_can_click(uint32_t mask) {
    if (g_in && is_ai(g_seat)) { if (!waiting() || (CUR_ZONE > 10 && !cursor_card())) return 0; }
    else if (!CALL_CDECL(0x5beed0)) return 0;
    return CALL_CDECL(0x5aa180, CUR_SIDE, CUR_ZONE, CUR_INDEX, mask) != 0;
}
HOST_SIG(rival_can_click, CONV_CDECL, uint32_t, (uint32_t mask));
CDECLCALL uint32_t rival_clicked(void) {
    if (g_in && is_ai(g_seat)) {
        if (g_press) return 0x200;
        if (g_probe.on) g_probe.hit = 1;
        return 0;
    }
    GAME_VAR(uint8_t, 0x5f2fe0) = 1;
    return BUTTONS & 0x201;
}
HOST_SIG(rival_clicked, CONV_CDECL, uint32_t, (void));
CDECLCALL void rival_target_cursor(void) {
    if (!(g_in && is_ai(g_seat))) FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f2fc4), 0x10) = 3;
}
HOST_SIG(rival_target_cursor, CONV_CDECL, void, (void));

/* Ground Collapse wants two empty zones and reads the mouse itself */
CDECLCALL uint32_t rival_pick_zones(uint32_t effect) {
    if (g_in && is_ai(g_seat) && (Ask_TargetStep == 1 || Ask_TargetStep == 3) && waiting() && !g_press && CUR_ZONE == 0 && CALL(Zone_IsFree, CUR_SIDE, CUR_INDEX))
        g_probe.hit = Ask_TargetStep == 1 || FIELD(uint16_t, effect, 6) != (CUR_INDEX << 8 | CUR_SIDE);
    return CALL_CDECL(0x596d70, effect);
}
HOST_SIG(rival_pick_zones, CONV_CDECL, uint32_t, (uint32_t effect));

/* ---- the card menu and the phase buttons ---- */
static uint32_t g_menu_step;   /* the original menu under the cursor, its actions are bits in 0xa57806 */
CDECLCALL uint32_t rival_menu_step(void) {
    if (!(g_in && is_ai(g_seat))) return CALL_CDECL(g_menu_step);
    uint32_t can = GAME_VAR(uint16_t, 0xa57806) & 0xcff;
    if (g_press && g_do.act < 12 && can >> g_do.act & 1) {
        GAME_VAR(uint16_t, 0xa57804) = (GAME_VAR(uint16_t, 0xa57804) & 0xff80) | g_do.act << 3 | 1;
        GAME_VAR(uint16_t, 0xa57808) = (GAME_VAR(uint16_t, 0xa57808) & 0xff00) | 1;
        return CALL_CDECL(g_menu_step);
    }
    int others_hand = CUR_ZONE == 11 && CUR_SIDE != g_seat;   /* the game lets you answer with a card in the other player's hand */
    if (g_probe.on && !others_hand) for (int a = 0; a < 12; a++) if (can >> a & 1) option(g_act[a], a, CUR_SIDE, CUR_ZONE, CUR_INDEX, cursor_card());
    GAME_VAR(uint16_t, 0xa57804) &= ~3;
    return 0;
}
HOST_SIG(rival_menu_step, CONV_CDECL, uint32_t, (void));
/* YGO_RIVAL_RESUME=<file>: puts a saved duel (the bytes from DUEL_FROM on) on the table at the first question */
#define DUEL_FROM 0xa55b00
#define DUEL_TO 0xa585a4
static void resume_table(void) {   /* the cards on screen are separate objects, so make them again from the saved duel */
    uint32_t table = GAME_VAR(uint32_t, 0x5f300c), hand_look[2];
    for (uint32_t side = 0; side < 2; side++) {
        uint32_t *cards = (uint32_t *)(table + side * 0x460 + 4);
        for (uint32_t n = (cards[1] - cards[0]) / 16; n--;) {
            hand_look[side] = GAME_VAR(uint16_t, GAME_VAR(uint32_t, cards[0] + n * 16 + 4) + 0x24) & 0xc000;
            uint16_t at = side | 11 << 1 | n << 6;
            CALL_THIS(0x41d3f0, table, &at);
        }
        uint32_t n = pile(side, 11);
        for (uint32_t i = 0; i < n; i++) CALL_CDECL(0x45c640, side);
        for (uint32_t i = 0; i < n; i++) {
            uint16_t at = side | 11 << 1 | i << 6 | hand_look[side];
            CALL_THIS(0x41d160, table, card_at(side, 11, i), &at);
        }
        for (uint32_t zone = 0; zone < 11; zone++) {
            uint32_t base = zone < 10 ? zone / 5 * 5 : 10, i = zone - base, card = card_at(side, base, i);
            if (!card) continue;
            uint16_t at = side | base << 1 | i << 6 | GAME_VAR(uint16_t, 0xa55d7a + side * 0xd44 + zone * 0x90) << 14;
            CALL_THIS(0x41d160, table, card, &at);
        }
    }
    CALL_THIS(0x41e5d0, table);
    for (uint32_t side = 0; side < 2; side++) CALL_THIS(0x47c4d0, GAME_VAR(uint32_t, 0x5f3280) + 0xe68 + side * 0x40, GAME_VAR(uint16_t, SIDE0 + side * SIDE_SIZE));
    for (uint32_t side = 0; side < 2; side++) if (pile(side, 14)) {
        uint32_t grave = table + side * 0x460 + 0x2e0;
        uint16_t at = GAME_VAR(uint16_t, grave + 0x24) | 0x8000;
        CALL_THIS(0x4189d0, grave, &at);
        CALL_THIS(0x418a80, grave);
    }
}
static void resume(void) {
    static int done;
    const char *name = getenv("YGO_RIVAL_RESUME");
    if (done++ || !name || !*name) return;
    static uint8_t d[DUEL_TO - DUEL_FROM];
    FILE *f = fopen(name, "rb");
    if (!f || fread(d, 1, sizeof d, f) != sizeof d) yfatal("rival: can't read the saved duel %s", name);
    fclose(f);
    if ((d[0xa577fa - DUEL_FROM] & 1) != g_seat) yfatal("rival: it's the other side's turn in the saved duel");
    memcpy((void *)DUEL_FROM, d, sizeof d);
    resume_table();
    ylog("rival: resumed the duel at turn %u", TURN);
}
static void ask_menu(void) {
    resume();
    int phase = GAME_VAR(uint8_t, 0xa577fa) >> 1 & 7;
    begin_ask(ASK_MENU, g_seat);
    for (int side = 0; side < 2; side++) for (int zone = 0; zone < 16; zone++) {
        if (zone > 0 && zone < 10 && zone != 5) continue;
        int count = zone < 10 ? 5 : zone == 10 ? 1 : zone == 11 ? (int)pile(side, 11) : 1;
        for (int i = 0; i < count; i++) {
            uint32_t card = zone < 12 || pile(side, zone) ? card_at(side, zone, i) : 0;
            if (!card) continue;
            CUR_SIDE = side; CUR_ZONE = zone; CUR_INDEX = i;
            uint32_t can = CALL_CDECL(0x5a0150, card) & 0xcff;
            for (int a = 0; a < 12; a++) if (can >> a & 1) option(g_act[a], a, side, zone, i, card);
        }
    }
    if (phase == 3) option("main2", GO_MAIN2, g_seat, 0, 0, 0);
    else {
        if (phase == 2 && CALL_CDECL(0x5a0dd0, g_seat)) option("battle", GO_BATTLE, g_seat, 0, 0, 0);
        option("end", GO_END, g_seat, 0, 0, 0);
    }
    g_ask.def = g_ask.n - 1;
    use_seat(g_seat);
    send_ask();
}
CDECLCALL uint32_t rival_menu(void) {
    if (!is_ai(g_seat)) return CALL_CDECL(0x5a0cd0);
    g_saw = 1;
    if (!g_press) { if (!EVENTS_LEFT) ask_menu(); return 1; }
    if (g_do.act >= GO_BATTLE) { g_phase = g_do.act == GO_BATTLE ? 3 : g_do.act == GO_END ? 5 : 4; BUTTONS = 0; return 0; }
    uint32_t can = CALL_CDECL(0x5a0150, card_at(CUR_SIDE, CUR_ZONE, CUR_INDEX)) & 0xcff;
    if (!(can >> g_do.act & 1)) return 1;
    CALL_CDECL(0x5b88a0);
    GAME_VAR(uint16_t, 0xa57806) = can;
    if (rival_menu_step()) GAME_VAR(uint8_t, 0xa57804) |= 4;
    return 1;
}
HOST_SIG(rival_menu, CONV_CDECL, uint32_t, (void));
CDECLCALL uint32_t rival_phase_button(void) {
    if (!(g_in && is_ai(g_seat))) return CALL_THIS(0x481a20, GAME_VAR(uint32_t, 0x5f33f0));
    int p = g_phase; g_phase = -1;
    return p;
}
HOST_SIG(rival_phase_button, CONV_CDECL, uint32_t, (void));

/* ---- dialogs ---- */
static void ask_dialog(void) {
    static const char *const yes_no[] = { "no", "yes" }, *const place[] = { "attack-position", "defense-position" }, *const coin[] = { "heads", "tails" };
    begin_ask(ASK_DIALOG, g_seat); prompt_text();
    int n = 2; const char *const *names = NULL;
    switch (PROMPT_KIND) {
    case 1: names = yes_no; break;
    case 2: break;
    case 3: n = 3; break;
    case 4: n = 20; break;
    case 5: n = 6; break;   /* as many attributes as the low byte says, out of the mask above it */
    case 6: names = place; break;
    case 7: names = coin; break;
    }
    for (int i = 0; i < n; i++) {
        if (PROMPT_KIND == 5 && !((PROMPT_ARG >> 8 & ~g_attrs) >> i & 1)) continue;
        option(names ? names[i] : PROMPT_KIND == 4 ? "type" : PROMPT_KIND == 5 ? "attribute" : "button", i, g_seat, 0, i, 0);
    }
    if ((int32_t)PROMPT_ARG > 0 && PROMPT_KIND == 3) g_ask.def = 2;
    send_ask();
}
static void close_dialog(uint32_t v) { RESULT = v; PROMPT_SET = 0; PROMPT_KIND = 0; }
CDECLCALL uint32_t rival_dialog(void) {
    if (!PROMPT_SET || !is_ai(g_seat)) return CALL_CDECL(0x5bf9c0);
    if (PROMPT_KIND == 0) { prompt_text(); note(g_ask.text); close_dialog(1); return 1; }
    if (PROMPT_KIND == 8 || PROMPT_KIND == 9) {   /* these stay open while cards are clicked */
        if (PROMPT_KIND == 8 ? CALL_CDECL(0x5a9060) : CALL_THIS(0x5995e0, 0)) close_dialog(0);
        return 1;
    }
    g_saw = 1;
    if (g_press && PROMPT_KIND == 5) {
        g_attrs |= 1 << g_do.act; g_press = 0;
        if (__builtin_popcount(g_attrs) < (int)(PROMPT_ARG & 0xff)) { ask_dialog(); return 1; }
        close_dialog(g_attrs); g_attrs = 0;
    } else if (!g_press) { g_attrs = 0; ask_dialog(); } else close_dialog(g_do.act);
    return 1;
}
HOST_SIG(rival_dialog, CONV_CDECL, uint32_t, (void));

/* ---- card lists ---- */
static uint32_t g_list_open;   /* the original list function, for the person at the screen */
static void ask_list(void) {
    begin_ask(ASK_LIST, g_ask.seat); prompt_text();
    for (int i = 0; i < LIST_N; i++) {
        if (GAME_VAR(uint8_t, 0xa584a5 + i * 2)) continue;
        uint32_t v = GAME_VAR(uint32_t, 0xa582a4 + i * 4);
        option("pick", 0, v >> 12 & 1, 0, i, v & 0xfff);
    }
    if (g_ask.upto && g_ask.picked) option("done", 1, g_ask.seat, 0, 0, 0);
    send_ask();
}
CDECLCALL void rival_list(uint32_t side, uint32_t type, uint32_t card, uint32_t arg) {
    int seat = g_in ? g_seat : (int)(side & 1);
    if (!is_ai(seat)) { CALL_CDECL(g_list_open, side, type, card, arg); return; }
    GAME_VAR(uint16_t, 0xa582a0) = type << 1 | (side & 1);
    GAME_VAR(uint16_t, 0xa582a2) = 0;
    memset((void *)0xa582a4, 0, 0x300);
    CALL_CDECL(0x599e30, side, card, arg);
    if (type < 6 || !LIST_N) {
        char s[400] = "you were shown:"; size_t n = strlen(s);
        for (int i = 0; i < LIST_N && n < sizeof s - 8; i++) n += snprintf(s + n, sizeof s - n, " #%u", GAME_VAR(uint32_t, 0xa582a4 + i * 4) & 0xfff);
        if (LIST_N) note(s);
        RESULT = 0; return;
    }
    int n = type == 6 ? 1 : type < 0x17 ? type - 6 : type - 0x17;
    g_ask.seat = seat; g_ask.picked = 0; g_ask.upto = type >= 0x17; g_ask.want = n < 1 ? 1 : n < LIST_N ? n : LIST_N;
    ask_list();
}
HOST_SIG(rival_list, CONV_CDECL, void, (uint32_t side, uint32_t type, uint32_t card, uint32_t arg));
static void list_answer(void) {
    if (g_do.act == 0) {
        CALL_CDECL(0x40caa0, g_do.index);
        CALL_CDECL(0x40cc60, g_do.index, ++g_ask.picked);
        if (g_ask.picked < g_ask.want) { ask_list(); return; }
    }
    RESULT = GAME_VAR(uint16_t, 0xa582a0) >> 1 == 6 ? GAME_VAR(uint16_t, 0xa582a2) : g_ask.picked;
}

/* ---- the game's steps ---- */
CDECLCALL uint32_t rival_step(void) {
    if (g_open) {
        if (read_answer() < 0) return 0;
        if (g_ask.kind == ASK_LIST) { list_answer(); if (g_open) return 0; }
        else if (g_do.act == GO_CANCEL) g_cancel = 1;
        else g_press = 1;
    }
    uint32_t r = CALL_CDECL(0x5bc700);
    static int over;
    int won = GAME_VAR(uint8_t, 0xa577fa) >> 6 & 3;   /* 1 the side on the screen, 2 the other one, 3 a draw */
    if (won && !over) ylog("rival: duel over, %s, life points %u and %u", won == 3 ? "a draw" : (won == 1) == (g_user == 0) ? "side 0 wins" : "side 1 wins", GAME_VAR(uint16_t, SIDE0), GAME_VAR(uint16_t, SIDE0 + SIDE_SIZE));
    if (won && !over && g_record) {
        fprintf(g_record, "E %d %u %u %u\n", won == 3 ? 2 : (won == 1) == (g_user == 0) ? 0 : 1, GAME_VAR(uint16_t, SIDE0), GAME_VAR(uint16_t, SIDE0 + SIDE_SIZE), TURN);
        exit(fclose(g_record));
    }
    over = won;
    return r;
}
HOST_SIG(rival_step, CONV_CDECL, uint32_t, (void));

CDECLCALL uint32_t rival_decide(void) {
    uint32_t r = 0, fields = 0xa577fa;
    if ((DUEL & 6) == 6 && !LAN && !g_random && !getenv("YGO_RIVAL_BOTH")) return CALL_CDECL(0x5bc620);   /* the menu's demo duel */
    g_real.side = CUR_SIDE; g_real.zone = CUR_ZONE; g_real.index = CUR_INDEX; g_real.buttons = BUTTONS;
    uint16_t cpu = DUEL & 6;
    g_user = DUEL & 1; g_ai = LAN ? 1 << g_user : g_random || getenv("YGO_RIVAL_BOTH") ? 3 : cpu >> 1;
    DUEL &= ~6;
    if (LAN) g_seat = g_user; else if (PROMPT_SET) g_seat = g_prompt_seat;
    g_in = 1; g_saw = 0;
    for (int tries = 0; tries < SPOTS + 2; tries++) {
        int had_prompt = PROMPT_SET;
        g_saw = 0;
        use_seat(g_seat);
        r = CALL_CDECL(0x5bc620);
        if (PROMPT_SET && !had_prompt) { g_prompt_seat = g_seat; g_fresh = 1; }
        g_press = g_cancel = 0;
        if (g_open || !g_probe.on) break;
        if (!g_saw || r || EVENTS_LEFT) { g_probe.on = 0; break; }
        uint32_t side, zone, i;
        if (g_probe.i >= 0 && g_probe.hit) { spot(g_probe.i, &side, &zone, &i); option("card", GO_CLICK, side, zone, i, card_at(side, zone, i)); }
        g_probe.hit = 0;
        do { if (++g_probe.i >= SPOTS) break; spot(g_probe.i, &side, &zone, &i); } while (zone > 10 && i >= pile(side, zone));
        if (g_probe.i >= SPOTS) { g_probe.on = 0; send_ask(); break; }
    }
    if (g_saw || LAN || !is_ai(g_seat) || EVENTS_LEFT) g_idle = 0;
    else if (++g_idle == 900) { ylog("rival: stuck, state %08x %08x prompt %s", GAME_VAR(uint32_t, fields), GAME_VAR(uint32_t, fields + 4), GAME_VAR(const char *, 0xa53764)); g_idle = 0; g_do = (struct option){ .side = g_seat }; g_press = 1; }
    g_in = 0;
    if (g_hiding) HINT = g_hint;
    g_hiding = 0;
    DUEL = (DUEL & ~7) | cpu | g_user;
    CUR_SIDE = g_real.side; CUR_ZONE = g_real.zone; CUR_INDEX = g_real.index; BUTTONS = g_real.buttons;
    return r;
}
HOST_SIG(rival_decide, CONV_CDECL, uint32_t, (void));
/* who won is worked out from the side on the screen */
static uint32_t g_win_check;
CDECLCALL uint32_t rival_check_win(void) {
    if (!g_in) return CALL_CDECL(g_win_check);
    int local = DUEL & 1;
    DUEL = (DUEL & ~1) | g_user; g_in = 0;
    uint32_t r = CALL_CDECL(g_win_check);
    DUEL = (DUEL & ~1) | local; g_in = 1;
    return r;
}
HOST_SIG(rival_check_win, CONV_CDECL, uint32_t, (void));

/* ---- test games ---- YGO_CPUS=1: the game's own CPU plays both sides. YGO_CHAOS=seed: nobody runs out of life points,
 * and cards in both hands keep turning into random others. YGO_EFFECTS=seed: nobody runs out either, and whenever the duel
 * is idle, one card's effect after the other goes on the list of those waiting to start. YGO_EVENTS=seed: the same with
 * the steps a duel is shown in (draw, summon, attack..), with values that are only more or less right */
static uint32_t g_test;
static uint32_t roll_test(uint32_t n) { g_test = g_test * 1103515245u + 12345; return (g_test >> 8) % n; }
static uint32_t file_in_memory(uint32_t at) { return GAME_VAR(uint32_t, at + 8) + (GAME_VAR(uint8_t, at + 0x24) ? 4 : 0); }
static uint32_t card_prop(uint32_t card) { return GAME_VAR(uint32_t, file_in_memory(0x5f2480) + card * 4); }
#define ALL_CARDS 0x45c
#define EFFECTS 0x1bb
static uint32_t set_hand(uint32_t side, uint32_t card) {   /* turns a card in the hand into this one, returns where or 80 */
    uint32_t s = SIDE0 + side * SIDE_SIZE, n = GAME_VAR(uint8_t, s + 4), at;
    if (!n || n >= 80) return 80;
    at = roll_test(n); s += 0x6d0 + at * 4; GAME_VAR(uint32_t, s) = (GAME_VAR(uint32_t, s) & ~0xfff) | card;
    return at;
}
static void start_effect(uint32_t which) {
    uint32_t id = GAME_VAR(uint16_t, 0x5ed0a8 + which * 0x18), ids = file_in_memory(0x5f2448), card = 1, side = roll_test(2), at = 11, index = 0;
    while (card < ALL_CARDS && GAME_VAR(uint16_t, ids + card * 2) != id) card++;
    if (card == ALL_CARDS) return;
    uint32_t zones = (card_prop(card) >> 20 & 31) < 21 ? 0 : 5, first = roll_test(5);
    for (uint32_t i = 0; i < 5; i++) {
        uint32_t z = zones + (first + i) % 5, p = SIDE0 + side * SIDE_SIZE + 0x10 + z * 0x90;
        if (GAME_VAR(uint32_t, p) & 0xfff) { GAME_VAR(uint32_t, p) = (GAME_VAR(uint32_t, p) & ~0xfff) | card; at = z; break; }
    }
    if (at == 11 && (index = set_hand(side, card)) == 80) return;
    uint16_t *e = &GAME_VAR(uint16_t, 0xa558c0);
    memset(e, 0, 20);
    e[0] = card; e[1] = side | at << 1 | index << 6 | (roll_test(4) ? 0 : roll_test(3)) << 12;
    if (!roll_test(4)) e[2] = roll_test(256) << 5;
    if (CALL_CDECL(0x59dd90, (uint32_t)(uintptr_t)e, 0, 0) || !roll_test(8)) GAME_VAR(uint16_t, 0xa55c84) = 1;
}
/* the steps no other test game gets to; the first ones want a place on the table, the others a card, or a place and a card */
static const uint8_t g_places[] = { 0x7a, 0x58, 0x59, 0x5a, 0xe8, 0xe9, 0xb5, 0x84, 0x38, 0x78, 0x7b, 0x81, 0x82, 0x85, 0x8a, 0x8d, 0xa2, 0x63, 0xd8,
                                  0xc0, 0xc1, 0xc3, 0xc4, 0xc5, 0xcc, 0xcd, 0xb0, 0xa7, 0x4d, 0x05, 0x06, 0x07 };
static const uint8_t g_cards[] = { 0x64, 0x65, 0x66, 0x67, 0x68, 0xd0, 0xd1, 0x6a, 0x6b, 0xdc, 0xdd, 0xde, 0xd2, 0xd3, 0xd4, 0xd7, 0xc2, 0xcb, 0x7d, 0x7e, 0x71, 0x77, 0xa6 };
#define EVENTS (sizeof g_places + sizeof g_cards)
static void start_event(uint32_t which) {
    uint32_t code, player = roll_test(2), hand = SIDE0 + player * SIDE_SIZE, n = GAME_VAR(uint8_t, hand + 4);
    uint32_t card = n && n < 80 && roll_test(2) ? GAME_VAR(uint32_t, hand + 0x6d0 + roll_test(n) * 4) & 0xfff : 1 + roll_test(ALL_CARDS - 1), at = roll_test(3) ? roll_test(5) : roll_test(11), a = at, b = roll_test(4) ? roll_test(2) : roll_test(5), c = roll_test(4) ? 0 : roll_test(3);
    if (which < sizeof g_places) code = g_places[which];
    else { code = g_cards[which - sizeof g_places]; if (code == 0x71 || code == 0x77 || code == 0xa6) b = card; else a = card, b = at; }
    code |= player << 15;
    ylog("event %04x %x %x %x", code, a, b, c);
    CALL_CDECL(0x5b9170, code, a, b, c);
}
void duel_test(void) {
    static int cpus = -1, chaos, effects, events; static uint32_t next, which, began;
    if (cpus < 0) {
        cpus = getenv("YGO_CPUS") != NULL; chaos = getenv("YGO_CHAOS") != NULL; effects = getenv("YGO_EFFECTS") != NULL; events = getenv("YGO_EVENTS") != NULL;
        if (chaos || effects || events) { which = atoi(getenv(events ? "YGO_EVENTS" : effects ? "YGO_EFFECTS" : "YGO_CHAOS")); g_test = which * 2 + 1; which = which * 97 % (events ? EVENTS : EFFECTS); }
    }
    if (!(cpus || chaos || effects || events) || !GAME_VAR(uint16_t, SIDE0) || !GAME_VAR(uint16_t, SIDE0 + SIDE_SIZE)) return;
    if (cpus) DUEL |= 6;
    if (!(chaos || effects || events)) return;
    for (int p = 0; p < 2; p++) if (GAME_VAR(uint16_t, SIDE0 + p * SIDE_SIZE) < 4000) GAME_VAR(uint16_t, SIDE0 + p * SIDE_SIZE) = 8000;
    if (now_ms() < next || !(GAME_VAR(uint8_t, 0x5f24b0) & 1) || !(GAME_VAR(uint8_t, 0x5f2478) & 1)) return;
    if (chaos) for (uint32_t side = 0; side < 2; side++) {
        uint32_t card = 1 + roll_test(ALL_CARDS - 1), race = card_prop(card) >> 20 & 31, fusion = race < 21 && (card_prop(card) >> 18 & 3) == 2;
        if (race && race < 23 && !fusion) set_hand(side, card);
    }
    if (events) {
        if (EVENTS_LEFT || PROMPT_SET || GAME_VAR(uint16_t, 0xa5780e) >> 8) {
            if (now_ms() - began < 15000) return;   /* waits for something that never comes */
            GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000; EVENTS_LEFT = 0; PROMPT_SET = 0; GAME_VAR(uint16_t, 0xa5780e) &= 0xff;
        }
        start_event(which); which = (which + 1) % EVENTS; began = now_ms();
    } else if (effects) {
        if (GAME_VAR(uint16_t, 0xa55c84) || GAME_VAR(uint8_t, 0xa55c86) & 1 || GAME_VAR(uint8_t, 0xa55c88) & 1) {
            if (now_ms() - began < 20000) return;   /* asks for something that isn't there */
            GAME_VAR(uint16_t, 0xa55c80) = GAME_VAR(uint16_t, 0xa55c84) = 0; GAME_VAR(uint16_t, 0xa55c86) &= ~1; GAME_VAR(uint16_t, 0xa55c88) &= ~1; PROMPT_SET = 0;
        }
        if (EVENTS_LEFT || PROMPT_SET) return;
        start_effect(which); which = (which + 1) % EFFECTS; began = now_ms();
    }
    next = now_ms() + (effects || events ? 500 : 1500);
}

/* ---- patching ---- (thunk_of, since hook_stub addresses depend on how many functions are hooked) */
static uint8_t *g_code;
static void jump(uint8_t *at, uint32_t to) { uint32_t rel = to - ((uint32_t)(uintptr_t)at + 5); *at = 0xe9; memcpy(at + 1, &rel, 4); }
static void swap_ptr(uint32_t at, uint32_t was, void *fn, const char *name) {
    if (GAME_VAR(uint32_t, at) != was) yfatal("rival: unexpected code pointer at %08x", at);
    GAME_VAR(uint32_t, at) = thunk_of(fn, name);
}
static void swap_entry(uint32_t at, void *fn, const char *name) { jump((uint8_t *)(uintptr_t)at, thunk_of(fn, name)); }
static void swap_call(uint32_t at, uint32_t was, void *fn, const char *name) {
    if ((GAME_VAR(uint8_t, at) & 0xfe) != 0xe8 || at + 5 + GAME_VAR(uint32_t, at + 1) != was) yfatal("rival: unexpected call at %08x", at);
    GAME_VAR(uint32_t, at + 1) = thunk_of(fn, name) - (at + 5);
}
/* moves the first n bytes of a function away so it can still be called */
static uint32_t keep_entry(uint32_t at, int n) {
    uint8_t *p = g_code; g_code += n + 5;
    if (*(uint8_t *)(uintptr_t)at == 0xe9) { jump(p, at + 5 + GAME_VAR(uint32_t, at + 1)); return (uint32_t)(uintptr_t)p; }   /* hooked already */
    memcpy(p, (void *)(uintptr_t)at, n); jump(p + n, at + n);
    return (uint32_t)(uintptr_t)p;
}
/* "shr reg,cl" is where the game picks the CPU bit of the side in cl */
static void watch_side_check(uint32_t at, int n, uint32_t report) {
    static const uint8_t save[] = { 0x9c, 0x60, 0x51 }, load[] = { 0x83, 0xc4, 4, 0x61, 0x9d };
    uint8_t *p = g_code;
    memcpy(p, save, 3); p += 3;
    uint32_t rel = report - ((uint32_t)(uintptr_t)p + 5); *p = 0xe8; memcpy(p + 1, &rel, 4); p += 5;
    memcpy(p, load, 5); p += 5;
    memcpy(p, (void *)(uintptr_t)at, n); p += n;
    jump(p, at + n); p += 5;
    jump((uint8_t *)(uintptr_t)at, (uint32_t)(uintptr_t)g_code);
    g_code = p;
}
static const struct { uint32_t at; uint8_t n; } g_checks[] = {
#include "rival_checks.h"
};
/* the functions patched somewhere in the middle: their C versions can't be used along with this */
static const uint32_t g_patched[] = {
    0x40c940, 0x568d80, 0x57c6e0, 0x57c910, 0x57cb80, 0x57cd40, 0x57ce80, 0x57d420, 0x57d560, 0x57d6a0, 0x57d8f0, 0x57da50,
    0x57dc40, 0x5835f0, 0x583d20, 0x584390, 0x5846b0, 0x585420, 0x585540, 0x585640, 0x585730, 0x585b10, 0x587a90, 0x5883c0,
    0x589030, 0x5892d0, 0x589610, 0x589eb0, 0x58a2c0, 0x58a690, 0x58ac10, 0x58add0, 0x58b040, 0x58bb10, 0x58da80, 0x58e3a0,
    0x58ed20, 0x58f640, 0x590080, 0x5901a0, 0x5904b0, 0x590a20, 0x591040, 0x5914a0, 0x5921c0, 0x592b00, 0x593530, 0x593740,
    0x593970, 0x593a20, 0x593ba0, 0x593bf0, 0x593cf0, 0x593f80, 0x594200, 0x5944d0, 0x594520, 0x594810, 0x594860, 0x5948b0,
    0x594a10, 0x594b70, 0x594bb0, 0x594c00, 0x594f00, 0x5952c0, 0x595310, 0x595360, 0x595530, 0x595780, 0x595d60, 0x595f20,
    0x5961c0, 0x5963e0, 0x5965e0, 0x596910, 0x596be0, 0x596d70, 0x597030, 0x597270, 0x5974d0, 0x597520, 0x597570, 0x5976f0,
    0x597e90, 0x5999d0, 0x59df40, 0x5a1240, 0x5a1580, 0x5a1a00, 0x5a4f00, 0x5a5a40, 0x5a7100, 0x5a7a50, 0x5a7c50, 0x5a7e50,
    0x5a8090, 0x5a90e0, 0x5a91f0, 0x5a9500, 0x5a9750, 0x5a9870, 0x5a99c0, 0x5a9b50, 0x5a9bbd, 0x5a9d20, 0x5a9f50, 0x5aa020,
    0x5ac870, 0x5ad210, 0x5baab0, 0x5bc620, 0x5bc7d0, 0x5c0000,
};
int rival_patches(uint32_t addr) {
    if (!getenv("YGO_RIVAL") && !getenv("YGO_RIVAL_RANDOM")) return 0;
    for (size_t i = 0; i < sizeof g_patched / sizeof *g_patched; i++) if (g_patched[i] == addr) return 1;
    return 0;
}
void rival_init(void) {
    if (getenv("YGO_PROCESSOR")) GAME_VAR(uint32_t, 0x5f351c) = atoi(getenv("YGO_PROCESSOR"));   /* 1..3: from before 1997, with drawing code of its own */
    if (getenv("YGO_RIVAL_RANDOM")) g_random = atoi(getenv("YGO_RIVAL_RANDOM"));
    if (!(g_dir = getenv("YGO_RIVAL")) || !*g_dir) g_dir = g_random ? "random moves" : NULL;
    if (!g_dir) return;
    if (g_random && getenv("YGO_RECORD") && !(g_record = fopen(getenv("YGO_RECORD"), "w"))) yfatal("rival: can't write %s", getenv("YGO_RECORD"));
    if (getenv("YGO_RIVAL_LIMIT")) g_limit = atoi(getenv("YGO_RIVAL_LIMIT"));
    if (!g_random) { char p[512]; path(p, sizeof p, "ask.txt"); unlink(p); }
    g_code = mmap(NULL, 0x4000, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (g_code == MAP_FAILED) yfatal("rival: no memory for code");
    if (g_interp) interp_patch_area((uint32_t)(uintptr_t)g_code, 0x4000);
    #define FN(f) (void *)f, #f
    uint32_t report = thunk_of(FN(rival_side_checked));
    for (size_t i = 0; i < sizeof g_checks / sizeof *g_checks; i++) {
        if (GAME_VAR(uint8_t, g_checks[i].at) != 0x66) yfatal("rival: unexpected side check at %08x", g_checks[i].at);
        watch_side_check(g_checks[i].at, g_checks[i].n, report);
    }
    swap_call(0x5c0005, 0x5bc700, FN(rival_step));
    swap_ptr(0x5efbb4, 0x5bc620, FN(rival_decide));
    g_win_check = keep_entry(0x5bc050, 6);
    swap_entry(0x5bc050, FN(rival_check_win));
    swap_call(0x5bc669, 0x5bf9c0, FN(rival_dialog));
    swap_call(0x5a13f3, 0x5a0cd0, FN(rival_menu));
    swap_call(0x5a5c23, 0x5a0cd0, FN(rival_menu));
    swap_entry(0x481a10, FN(rival_phase_button));
    swap_entry(0x5beed0, FN(rival_cursor_on));
    swap_entry(0x5beeb0, FN(rival_card_under));
    swap_entry(0x5aa440, FN(rival_can_click));
    swap_entry(0x5aa480, FN(rival_clicked));
    swap_entry(0x413b20, FN(rival_target_cursor));
    g_list_open = keep_entry(0x40c940, 5);
    swap_entry(0x40c940, FN(rival_list));
    for (uint32_t at = 0x5ed0a8; at < 0x5ed0a8 + 0x1bb * 0x18; at += 4) if (GAME_VAR(uint32_t, at) == 0x596d70) swap_ptr(at, 0x596d70, FN(rival_pick_zones));
    g_menu_step = keep_entry(0x5b8910, 7);
    swap_entry(0x5b8910, FN(rival_menu_step));
    if (g_record) {
        g_shuffle_deck = keep_entry(0x568d80, 7); swap_entry(0x568d80, FN(rival_shuffle_deck));
        g_shuffle_hand = keep_entry(0x56d460, 6); swap_entry(0x56d460, FN(rival_shuffle_hand));
        swap_entry(0x5bddb0, FN(rival_rand_range));
    }
    ylog("rival: the CPU's side is played from %s", g_dir);
}
