#include "../types/std.h"

/* copies a card view reference, releasing the destination's old view first */
static void Ref_CopyFrom(SharedRef *dst, SharedRef *src) {
    if (dst != src) {
        CALL_THIS(GAME_VAR(uint32_t, ADDR(CardViewRef_Vtable) + 0x4), dst);
        if (src->next != NULL) {
            dst->next = src;
            dst->prev = src->prev;
            src->prev->next = dst;
            src->prev = dst;
        }
        dst->obj = src->obj;
    }
}

/* returns the table reference belonging to a packed card spot */
static SharedRef *Ref_Slot(uint8_t *self, uint16_t spot) {
    uint32_t index;
    if ((spot & 0x3e) < 0x14)
        index = ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f);
    else
        index = (spot >> 1) & 0x1f;
    return (SharedRef *)(self + (index + 1 + (spot & 1) * 0x46) * 16);
}

/* moves a card view between two packed spots, updating hand vectors and table references */
GAME_FN(0x41d6c0, THISCALL, void, CardViews_Move, (uint8_t *self, uint16_t *from, uint16_t *to)) {
    SharedRef *moved = (SharedRef *)((uint8_t *)guest_frame() + 0x14);
    SharedRef *entry;
    uint16_t spot;

    moved->obj = NULL;
    moved->vtbl = ADDR(CardViewRef_Vtable);
    moved->prev = NULL;
    moved->next = NULL;

    spot = *from;
    if ((spot & 0x3e) == 0x16) {
        uint32_t player = spot & 1;
        uint32_t index = (spot >> 6) & 0xff;
        entry = (SharedRef *)((uint8_t *)FIELD(uint32_t, self, player * 0x460 + 4) + index * 16);
        Ref_CopyFrom(moved, entry);

        player = spot & 1;
        index = (spot >> 6) & 0xff;
        {
            uint8_t *hand = self + player * 0x460;
            uint8_t *p = (uint8_t *)FIELD(uint32_t, hand, 4) + index * 16 + 0x10;
            uint8_t *end = (uint8_t *)FIELD(uint32_t, hand, 8);
            while (p != end) {
                CALL(SharedRef_Assign, p - 0x10, p);
                p += 0x10;
            }
            end = (uint8_t *)FIELD(uint32_t, hand, 8);
            CALL_THIS(AT_Vector_DestroyRefs, hand, end - 0x10, end);
            FIELD(uint32_t, hand, 8) = (uint32_t)(FIELD(uint32_t, hand, 8) - 0x10);
        }
        CALL(Hand_RemoveCardPos, (uint32_t)(spot & 1), (uint32_t)((spot >> 6) & 0xff));
        CALL(CardViews_RenumberHands, self);
    } else if ((spot & 0x3e) < 10 && (spot & 0x3fc0) >= 0x400) {
        entry = (SharedRef *)(self + (((spot >> 1) & 0x1f) + 0x11 + (uint32_t)(spot & 1) * 0x46) * 16);
        Ref_CopyFrom(moved, entry);
        entry = (SharedRef *)(self + (((spot >> 1) & 0x1f) + 0x11 + (uint32_t)(spot & 1) * 0x46) * 16);
        CALL_THIS(((uint32_t *)entry->vtbl)[1], entry);
    } else {
        entry = Ref_Slot(self, spot);
        Ref_CopyFrom(moved, entry);
        entry = Ref_Slot(self, spot);
        CALL_THIS(((uint32_t *)entry->vtbl)[1], entry);
    }

    spot = *to;
    if ((spot & 0x3e) == 0x16) {
        uint32_t pushed[4];
        SharedRef *slot = (SharedRef *)((uint8_t *)guest_frame() - 0x10);
        pushed[0] = ADDR(CardViewRef_Vtable);
        if (moved->next != NULL) {
            pushed[2] = (uint32_t)moved;
            pushed[3] = (uint32_t)moved->prev;
            moved->prev->next = slot;
            moved->prev = slot;
        } else {
            pushed[2] = 0;
            pushed[3] = 0;
        }
        pushed[1] = (uint32_t)moved->obj;
        CALL(Vector_PushCardView, self + (*(uint8_t *)to & 1) * 0x460, pushed[0], pushed[1], pushed[2], pushed[3]);
        CALL(Hand_AddCardPos, (uint32_t)(*(uint8_t *)to & 1));
        CALL(CardViews_RenumberHands, self);
    } else {
        if ((spot & 0x3e) < 10 && (spot & 0x3fc0) >= 0x400) {
            entry = (SharedRef *)(self + (((spot >> 1) & 0x1f) + 0x11 + (uint32_t)(spot & 1) * 0x46) * 16);
        } else {
            entry = Ref_Slot(self, spot);
        }
        if (entry != moved) {
            CALL_THIS(((uint32_t *)entry->vtbl)[1], entry);
            if (moved->next != NULL) {
                entry->next = moved;
                entry->prev = moved->prev;
                moved->prev->next = entry;
                moved->prev = entry;
            }
            entry->obj = moved->obj;
        }
    }

    CALL(CardView_MoveTo, moved->obj, to);

    moved->vtbl = ADDR(CardViewRef_Vtable);
    if (moved->next != NULL) {
        if (moved->next == moved) {
            if (moved->obj != NULL) {
                CALL_THIS(((uint32_t *)*(uint32_t *)moved->obj)[0], moved->obj, 1);
            }
        } else {
            moved->next->prev = moved->prev;
            moved->prev->next = moved->next;
        }
    }
}
