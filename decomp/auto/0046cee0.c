#include "../types/asset_list.h"
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../pictures.h"
#include "../types/trunk_panel.h"

static int32_t Sar32(int32_t v, unsigned n) {
    uint32_t u = (uint32_t)v;
    n &= 31u;
    if (n == 0u) return v;
    if (v < 0) u = (u >> n) | (0xffffffffu << (32u - n));
    else u >>= n;
    return (int32_t)u;
}

static int32_t Div128(int32_t v) {
    uint32_t u = (uint32_t)v;
    if (v < 0) u += 0x7fu;
    return Sar32((int32_t)u, 7);
}

/* cards in the trunk list, at most the 10 lines that fit */
static int32_t Trunk_LineCount(DeckTable *table) {
    Vector *cards = &table->shown[DECK_ROW_TRUNK];
    if (cards->first == NULL) return 0;
    uint32_t size = (uint32_t)cards->last - (uint32_t)cards->first;
    if ((int32_t)(size & 0xfffffff0u) > 0xa0) return 10;
    return Sar32((int32_t)size, 4);
}

static int32_t Trunk_CardCount(DeckTable *table) {
    Vector *cards = &table->shown[DECK_ROW_TRUNK];
    if (cards->first == NULL) return 0;
    return Sar32((int32_t)((uint32_t)cards->last - (uint32_t)cards->first), 4);
}

/* slot of the trunk scroll bar that gives the first line shown */
enum { TRUNK_BAR_VALUE = 0x2c };

/* how far the list is out, the last half of TrunkPanel.open only moves things down */
static int32_t Trunk_Across(TrunkPanel *panel) {
    int32_t open = panel->open;
    return (open < 0x80) ? open : 0x80;
}

static int NoWindowOpen(void) {
    Vector *windows = (Vector *)(DialogList_Current + 0x10);
    if (windows->first == NULL) return 1;
    return (((uint32_t)windows->last - (uint32_t)windows->first) & 0xfffffff0u) == 0;
}

/* the scratch area of TrunkPanel_Update */
typedef struct TrunkFrame {
    uint8_t unknown_00[0x12];
    uint8_t attack_alloc;       /* 0x12 */
    uint8_t defense_alloc;      /* 0x13 */
    uint32_t line;              /* 0x14  the sprite of the line being filled, or the picture to use */
    int32_t index;              /* 0x18  also the height of the sort mark */
    int32_t column;             /* 0x1c  also the width of the sort mark */
    int32_t mouse_x;            /* 0x20 */
    int32_t mouse_y;            /* 0x24 */
    uint32_t length;            /* 0x28 */
    uint32_t source;            /* 0x2c */
    String name;                /* 0x30 */
} TrunkFrame;
_Static_assert(offsetof(TrunkFrame, name) == 0x30, "TrunkFrame.name");

/* buttons, sliding in and out, and redrawing the visible lines of the list */
GAME_FN(0x46cee0, THISCALL, void, TrunkPanel_Update, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    TrunkFrame *scratch = (TrunkFrame *)frame;
    TrunkPanel *panel = (TrunkPanel *)self;

    if (DeckTable_CardsMoving == 0) {
        if (((DeckTable *)DeckTable_Current)->anim_state == 0) {
            int enable = NoWindowOpen();

            if (!enable) {
                int32_t i;
                for (i = 0; i < 8; i++) {
                    panel->buttons[i].enabled = 0;
                }
                panel->sort_order.unknown_b8[0x1d] = 0;
                return;
            }

            {
                int32_t i;
                for (i = 0; i < 8; i++) {
                    panel->buttons[i].enabled = 1;
                }
            }
            panel->sort_order.unknown_b8[0x1d] = 1;

            if (panel->buttons[7].clicked != 0) {
                CALL(TrunkPanel_Toggle, self);
            }

            if (panel->buttons[0].clicked != 0) {
                CALL(TrunkPanel_SortBy, self, 0xffffffffu, 1u);
                TrunkPanel_ListStale = 1;
                TrunkPanel_ScrollPending = 1;
                CALL(Sound_Play, 0x10000001u, 0u);
            }
            if (panel->buttons[1].clicked != 0) {
                CALL(TrunkPanel_SortBy, self, 0u, 1u);
                CALL(Sound_Play, 0x10000001u, 0u);
            }
            if (panel->buttons[2].clicked != 0) {
                CALL(TrunkPanel_SortBy, self, 1u, 1u);
                CALL(Sound_Play, 0x10000001u, 0u);
            }
            if (panel->buttons[3].clicked != 0) {
                CALL(TrunkPanel_SortBy, self, 2u, 1u);
                CALL(Sound_Play, 0x10000001u, 0u);
            }
            if (panel->buttons[4].clicked != 0) {
                CALL(TrunkPanel_SortBy, self, 7u, 1u);
                CALL(Sound_Play, 0x10000001u, 0u);
            }
            if (panel->buttons[5].clicked != 0) {
                CALL(TrunkPanel_SortBy, self, 8u, 1u);
                CALL(Sound_Play, 0x10000001u, 0u);
            }
            if (panel->buttons[6].clicked != 0) {
                CALL(TrunkPanel_SortBy, self, 3u, 1u);
                CALL(Sound_Play, 0x10000001u, 0u);
            }
            if (panel->sort_order.unknown_b8[8] != 0 &&
                panel->sort_order.unknown_b8[0xb] != 0) {
                CALL(TrunkPanel_SortBy, self, panel->sort, 1u);
                CALL(Sound_Play, 0x10000001u, 0u);
            }
        }
    }

    {
        int32_t mode = panel->sliding;
        if (mode == 1) {
            int32_t v = panel->open + 0x19;
            panel->open = v;
            if (v >= 0x100) {
                panel->sliding = 0;
                panel->open = 0x100;
            }
        } else if (mode == 2) {
            int32_t v = panel->open - 0x19;
            panel->open = v;
            if (v <= 0) {
                panel->sliding = 0;
                panel->open = 0;
            }
        }
    }

    {
        int32_t prod = (int32_t)(0u - 100u * (uint32_t)Trunk_Across(panel));
        TrunkPanel_SlideX = Div128(prod);
    }

    {
        int32_t scaled = Div128((int32_t)(100u * (uint32_t)Trunk_Across(panel)));
        uint32_t arg1 = (uint32_t)TrunkPanel_ButtonPositions[14] - (uint32_t)scaled + 0x64u;
        uint32_t arg2 = (uint32_t)TrunkPanel_ButtonPositions[15];
        VCALL(&panel->buttons[7], BUTTON_SET_POS, arg1, arg2);
    }

    {
        int32_t i;
        for (i = 0; i < 7; i++) {
            int32_t c = panel->open;
            int32_t excess = c - 0x80;
            int32_t cmin;
            int32_t sy;
            int32_t sx;

            if (excess <= 0) excess = 0;
            cmin = (c < 0x80) ? c : 0x80;

            sy = TrunkPanel_ButtonPositions[i * 2 + 1]
               + Div128((int32_t)(40u * (uint32_t)excess)) - 0x28;
            sx = TrunkPanel_ButtonPositions[i * 2]
               - Div128((int32_t)(100u * (uint32_t)cmin)) + 0x64;

            VCALL(&panel->buttons[i], BUTTON_SET_POS, (uint32_t)sx, (uint32_t)sy);
        }
    }

    {
        int32_t c = panel->open;
        int32_t excess = c - 0x80;
        int32_t cmin;

        if (excess <= 0) excess = 0;
        cmin = (c < 0x80) ? c : 0x80;

        panel->sort_order.x =
            (int32_t)(0x342u - (uint32_t)Div128((int32_t)(100u * (uint32_t)cmin)));
        panel->sort_order.y =
            Div128((int32_t)(40u * (uint32_t)excess)) - 0x1f;
    }

    {
        int32_t c = panel->open;
        int32_t excess = c - 0x80;
        int32_t cmin;

        if (excess <= 0) excess = 0;
        cmin = (c < 0x80) ? c : 0x80;

        panel->sort_kind.x =
            (int32_t)(0x2ddu - (uint32_t)Div128((int32_t)(100u * (uint32_t)cmin)));
        panel->sort_kind.y =
            Div128((int32_t)(40u * (uint32_t)excess)) - 0x1b;
    }

    {
        VCALL(Mouse_Object, 4, &scratch->mouse_y, &scratch->mouse_x);
    }

    {
        int32_t base = 100 - Div128((int32_t)(100u * (uint32_t)Trunk_Across(panel)));
        int32_t mouse_x = scratch->mouse_x;
        int32_t mouse_y = scratch->mouse_y;
        int32_t blend = panel->blend;
        int32_t v;
        int32_t clamped;

        if (mouse_x < 0x23 && mouse_y > base + 0x26c && mouse_y < base + 0x2da) {
            v = blend - 0x10;
        } else {
            v = blend + 0x10;
        }
        panel->blend = v;

        if (v >= 0x80) clamped = 0x80;
        else if (v <= 0) clamped = 0;
        else clamped = v;
        panel->blend = clamped;

        if (clamped == 0) {
            panel->sort_kind.base.active = 0;
        } else {
            panel->sort_kind.base.active = 1;
            if (clamped == 0x80) {
                panel->sort_kind.unknown_b8[0x1c] = 0;
            } else {
                uint32_t idx = ((uint32_t)clamped - 0x80u) & 0x1ffu;
                int32_t wave = Math_Cosines[idx];
                if (wave == 0x10000) {
                    panel->sort_kind.unknown_b8[0x1c] = 0;
                } else {

                    int32_t width;
                    int32_t height;
                    int32_t center_x;
                    int32_t center_y;

                    VCALL(&panel->sort_kind.surface, SURFACE_GET_SIZE, &scratch->column, &scratch->index);

                    width = (int32_t)((uint32_t)scratch->column * (uint32_t)wave);
                    height = (int32_t)((uint32_t)scratch->index * (uint32_t)wave);
                    width = Sar32(width, 16);
                    height = Sar32(height, 16);
                    width = (int32_t)((uint32_t)width & 0xfffffffeu);
                    height = (int32_t)((uint32_t)height & 0xfffffffeu);

                    panel->sort_kind.scale_x = width;
                    panel->sort_kind.scale_y = height;

                    center_x = (int32_t)(0u - (uint32_t)Sar32(width, 1));
                    center_y = (int32_t)(0u - (uint32_t)Sar32(height, 1));
                    *(int32_t *)&panel->sort_kind.unknown_b8[0] = center_x;
                    *(int32_t *)&panel->sort_kind.unknown_b8[4] = center_y;
                    panel->sort_kind.unknown_b8[0x1c] = 1;
                }
            }
        }
    }

    {
        uint32_t now = VCALL(&panel->scroll, TRUNK_BAR_VALUE);

        if (panel->time == now &&
            TrunkPanel_ListStale == 0) {
            if (DeckTable_TrunkChanged != 0) {
                int32_t idx = 0;
                int32_t hidden;
                uint32_t offset;

                while (idx < Trunk_LineCount((DeckTable *)panel->table)) {
                    CALL(TrunkPanel_FillRow, self, (uint32_t)idx);
                    idx++;
                }

                offset = (uint32_t)idx << 4;
                hidden = 0;
                for (;;) {
                    uint32_t obj = panel->table;
                    int32_t cnt = Trunk_CardCount((DeckTable *)obj);
                    int32_t spare = 10 - cnt;
                    uint32_t tiles;
                    uint32_t p;

                    if (spare <= 0) spare = 0;
                    if (hidden >= spare) break;

                    tiles = (uint32_t)((DeckTable *)obj)->rows[DECK_ROW_TRUNK].first;
                    p = (uint32_t)((SharedRef *)((uint8_t *)tiles + offset))->obj;
                    ((CardTile *)p)->base.active = 0;
                    CALL(TrunkPanel_SetCount, self, (uint32_t)idx, 0u);

                    idx++;
                    offset += 0x10u;
                    hidden++;
                }
                DeckTable_TrunkChanged = 0;
            }
        } else {
            uint32_t column;
            uint32_t sprite;
            int32_t idx = 0;

            if (TrunkPanel_ScrollPending != 0) {
                uint32_t flag = (((DeckTable *)panel->table)->held != 0) ? 1u : 0u;
                CALL(TrunkPanel_ScrollToSelection, self, flag);
            }

            column = (uint32_t)&panel->columns[1][0];
            sprite = (uint32_t)(panel->names[0] + 0x80);

            scratch->index = 0;
            scratch->column = column;
            scratch->line = sprite;

            for (;;) {
                uint32_t table = panel->table;
                int32_t cnt = Trunk_LineCount((DeckTable *)table);
                uint32_t top;
                uint32_t begin;
                uint32_t entryIndex;
                uint32_t entryPtr;
                uint32_t card;
                uint32_t lookup;
                uint32_t value;
                uint32_t line;
                uint32_t name;
                uint32_t len;
                uint32_t res;
                uint8_t *tmp;
                uint32_t attack;
                uint32_t defense;
                uint32_t v;
                int32_t cell;
                uint8_t *icon;

                if (idx >= cnt) break;

                top = VCALL(&panel->scroll, TRUNK_BAR_VALUE);

                begin = (uint32_t)((DeckTable *)table)->shown[DECK_ROW_TRUNK].first;
                entryIndex = top + (uint32_t)idx;
                card = ((CardEntry *)((SharedRef *)begin)[entryIndex].obj)->card;

                lookup = CALL(Card_GetLimit, card);
                value = (lookup == 0) ? 0xf4u : 0x47daffu;
                line = scratch->line;
                CALL(Font_SetColor, (void *)line, value);

                name = CALL(Card_Name, card);

                scratch->source = name;
                scratch->name.alloc = ORIG_STACK(uint8_t, 0x12);
                CALL(String_Tidy, &scratch->name, 0u);

                len = 0;
                while (((const char *)name)[len] != '\0') len++;
                scratch->length = len;

                res = CALL(String_Reserve, &scratch->name, len, 1u);
                if ((res & 0xffu) != 0) {
                    uint32_t src = scratch->source;
                    uint32_t dst = (uint32_t)scratch->name.text;
                    uint32_t n = scratch->length;
                    uint32_t k;
                    for (k = 0; k < n; k++) {
                        ((char *)dst)[k] = ((const char *)src)[k];
                    }
                    CALL(String_SetLength, &scratch->name, n);
                }

                line = scratch->line;
                CALL(String_Assign, (void *)line, &scratch->name);
                CALL(String_Tidy, &scratch->name, 1u);

                CALL(TextSprite_Draw, (void *)(line - 0x80u));

                attack = CALL(Card_Attack, card) & 0xffffu;
                tmp = frame - 0x14;
                *(uint32_t *)(frame - 4) = attack;
                scratch->source = (uint32_t)tmp;
                CALL(String_Construct, (void *)tmp, STR(0x5ec408, "%4d"), &scratch->attack_alloc);
                CALL(Label_SetNumber, (Label *)column - 10,
                          ((uint32_t *)tmp)[0],
                          ((uint32_t *)tmp)[1],
                          ((uint32_t *)tmp)[2],
                          ((uint32_t *)tmp)[3],
                          attack);

                defense = CALL(Card_Defense, card) & 0xffffu;
                tmp = frame - 0x14;
                *(uint32_t *)(frame - 4) = defense;
                scratch->source = (uint32_t)tmp;
                CALL(String_Construct, (void *)tmp, STR(0x5ec408, "%4d"), &scratch->defense_alloc);
                CALL(Label_SetNumber, (Label *)column,
                          ((uint32_t *)tmp)[0],
                          ((uint32_t *)tmp)[1],
                          ((uint32_t *)tmp)[2],
                          ((uint32_t *)tmp)[3],
                          defense);

                v = CALL(Card_Attribute, card);
                cell = (int32_t)((v & 0xffffu) - 1u);
                CALL(Label_SetCell, (Label *)column + 10, (uint32_t)cell);

                if (CALL(Card_IsMonster, card) != 0) {
                    icon = (uint8_t *)((Label *)column + 20);
                    CALL(Label_SetPicture, icon, 8u, 0x10u);

                    v = CALL(Card_Type, card);
                    cell = (int32_t)((v & 0xffffu) - 1u);
                    CALL(Label_SetCell, icon, (uint32_t)cell);

                    v = CALL(Card_Level, card);
                    cell = (int32_t)((v & 0xffffu) - 1u);
                    CALL(Label_SetCell, (Label *)column + 30, (uint32_t)cell);

                    ((Label *)column)[20].unknown_ac = 1;
                    ((Label *)column)[30].unknown_ac = 1;
                } else {
                    v = CALL(Card_SpellIcon, card);
                    if ((uint16_t)v != 0) {
                        icon = (uint8_t *)((Label *)column + 20);
                        CALL(Label_SetPicture, icon, 9u, 0x10u);

                        v = CALL(Card_SpellIcon, card);
                        cell = (int32_t)((v & 0xffffu) - 1u);
                        CALL(Label_SetCell, icon, (uint32_t)cell);

                        ((Label *)column)[20].unknown_ac = 1;
                    } else {
                        ((Label *)column)[20].unknown_ac = 0;
                    }
                }

                idx = (int32_t)scratch->index;
                CALL(TrunkPanel_FillRow, self, (uint32_t)idx);

                line = scratch->line;
                idx++;
                line += sizeof(panel->names[0]);
                column += sizeof(Label);

                scratch->index = (uint32_t)idx;
                scratch->line = line;
                scratch->column = column;
            }

            if (idx < 10) {
                uint32_t offset = (uint32_t)idx << 4;
                uint8_t *limit_active = &panel->limits[idx].base.active;

                for (;;) {
                    uint32_t obj = panel->table;
                    uint32_t tiles = (uint32_t)((DeckTable *)obj)->rows[DECK_ROW_TRUNK].first;
                    uint32_t p = (uint32_t)((SharedRef *)((uint8_t *)tiles + offset))->obj;

                    ((CardTile *)p)->base.active = 0;
                    CALL(TrunkPanel_SetCount, self, (uint32_t)idx, 0u);
                    *limit_active = 0;

                    offset += 0x10u;
                    idx++;
                    limit_active += sizeof(Label);

                    if (offset >= 0xa0) break;
                }
            }
        }
    }

    {
        uint32_t was_open = panel->was_open;
        uint32_t nonzero = (panel->open != 0) ? 1u : 0u;
        int skip = 0;

        if (nonzero == was_open) {
            uint32_t now = VCALL(&panel->scroll, TRUNK_BAR_VALUE);
            if (panel->time == now &&
                TrunkPanel_ListStale == 0) {
                skip = 1;
            }
        }

        if (!skip) {
            uint32_t obj16c = (uint32_t)panel->pictures.list.ref.obj;
            uint32_t vt0 = VIRTUAL(obj16c, 0);
            uint32_t index;
            uint32_t idx2;
            uint32_t entryPtr;
            uint32_t mode;
            uint32_t top;

            scratch->line = 0;
            CALL_THIS(vt0, (void *)obj16c, &scratch->line);
            index = scratch->line;

            VCALL(&panel->pictures, ASSETLIST_USE, index, 0xffffffffu);

            ((uint32_t *)((AssetList *)&panel->pictures)->age.data)[index] = 0;

            idx2 = scratch->line;
            entryPtr = (uint32_t)((OwnedPtr *)panel->pictures.list.images.first)[idx2].ptr;
            CALL(Surface_CopyKeyed, &panel->surface,
                      entryPtr, 0u, 0u, 0u, 0u, 0u);

            mode = (panel->open == 0) ? 1u : 0u;
            CALL(TrunkPanel_DrawRows, self, &panel->surface, mode);

            panel->was_open = (panel->open != 0) ? 1u : 0u;

            top = VCALL(&panel->scroll, TRUNK_BAR_VALUE);
            panel->time = top;

            TrunkPanel_ListStale = 0;
            TrunkPanel_ScrollPending = 1;
        }
    }

    {
        uint32_t obj = panel->table;
        Vector *cards = &((DeckTable *)obj)->shown[DECK_ROW_TRUNK];
        int full = 0;
        uint8_t state;

        if (cards->first != NULL) {
            int32_t masked = (int32_t)(((uint32_t)cards->last - (uint32_t)cards->first) & 0xfffffff0u);
            if (masked > 0xa0) full = 1;
        }

        state = panel->scroll.enabled;
        if (full) {
            if (state != 1) {
                panel->scroll.enabled = 1;
                panel->scroll.unknown_34 = -1;
            }
        } else {
            if (state != 0) {
                panel->scroll.enabled = 0;
                panel->scroll.unknown_34 = -1;
            }
        }
    }

    {
        uint32_t obj = panel->table;
        int32_t cnt = Trunk_CardCount((DeckTable *)obj);

        panel->scroll.min = 0;
        panel->scroll.max = (int32_t)((uint32_t)cnt - 10u);

        {
            int doCall = NoWindowOpen();

            if (doCall && DeckTable_Dragging == 0) {
                VCALL(&panel->scroll, 0x34);
            }
        }

        {
            uint32_t result = VCALL(&panel->scroll, TRUNK_BAR_VALUE);
            GAME_VAR(uint32_t, ADDR(TrunkPanel_ScrollTop)) = result;
        }
    }
}
