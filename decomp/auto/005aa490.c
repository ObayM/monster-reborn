#include "../types/cursor.h"

/* move the cursor and play the menu sound */
static void MoveCursor(uint32_t side, uint32_t place, uint32_t index) {
    CALL(Cursor_Set, side, place, index);
    CALL(Sound_PlayMenu, 0);
}

static uint32_t HandCount(uint32_t side) {
    return PLAYER_OF(side)->hand_count;
}

static void MoveDown(uint32_t side, uint32_t place, int32_t index) {
    uint32_t count;
    switch (place) {
    case PLACE_MONSTER:
        if (index < 4) MoveCursor(side, PLACE_MONSTER, index + 1);
        else MoveCursor(side, PLACE_GRAVE, 0);
        break;
    case PLACE_SPELL:
        if (index < 4) MoveCursor(side, PLACE_SPELL, index + 1);
        else MoveCursor(side, PLACE_DECK, 0);
        break;
    case PLACE_FIELD:
        MoveCursor(side, PLACE_MONSTER, 0);
        break;
    case PLACE_HAND:
        count = HandCount(side);
        if (count == 0) return;
        if (index < (int32_t)(count - 1)) MoveCursor(side, PLACE_HAND, index + 1);
        else MoveCursor(side, PLACE_HAND, 0);
        break;
    case PLACE_FUSION:
        MoveCursor(side, PLACE_SPELL, 0);
        break;
    case PLACE_DECK:
        MoveCursor(side, PLACE_FUSION, 0);
        break;
    case PLACE_GRAVE:
    case PLACE_BANISHED:
        MoveCursor(side, PLACE_FIELD, 0);
        break;
    }
}

static void MoveUp(uint32_t side, uint32_t place, int32_t index) {
    uint32_t count;
    switch (place) {
    case PLACE_MONSTER:
        if (index < 1) MoveCursor(side, PLACE_FIELD, 0);
        else MoveCursor(side, PLACE_MONSTER, index - 1);
        break;
    case PLACE_SPELL:
        if (index < 1) MoveCursor(side, PLACE_FUSION, 0);
        else MoveCursor(side, PLACE_SPELL, index - 1);
        break;
    case PLACE_FIELD:
        MoveCursor(side, PLACE_GRAVE, 0);
        break;
    case PLACE_HAND:
        count = HandCount(side);
        if (count == 0) return;
        if (index > 0) MoveCursor(side, PLACE_HAND, index - 1);
        else MoveCursor(side, PLACE_HAND, count - 1);
        break;
    case PLACE_FUSION:
        MoveCursor(side, PLACE_DECK, 0);
        break;
    case PLACE_DECK:
        MoveCursor(side, PLACE_SPELL, 4);
        break;
    case PLACE_GRAVE:
    case PLACE_BANISHED:
        MoveCursor(side, PLACE_MONSTER, 4);
        break;
    }
}

static void Confirm(uint32_t side, uint32_t place, uint32_t index) {
    uint32_t nearest;
    switch (place) {
    case PLACE_MONSTER:
        MoveCursor(side, PLACE_SPELL, index);
        break;
    case PLACE_SPELL:
        nearest = CALL(Cursor_FindNearest, side, PLACE_SPELL, index, side, PLACE_HAND);
        MoveCursor(side, PLACE_HAND, nearest);
        break;
    case PLACE_FIELD:
        MoveCursor(side, PLACE_FUSION, 0);
        break;
    case PLACE_HAND:
        nearest = CALL(Cursor_FindNearest, side, PLACE_HAND, index, 1 - side, PLACE_HAND);
        MoveCursor(1 - side, PLACE_HAND, nearest);
        break;
    case PLACE_FUSION:
        nearest = CALL(Cursor_FindNearest, side, PLACE_FUSION, index, side, PLACE_HAND);
        MoveCursor(side, PLACE_HAND, nearest);
        break;
    case PLACE_DECK:
        nearest = CALL(Cursor_FindNearest, side, PLACE_DECK, index, side, PLACE_HAND);
        MoveCursor(side, PLACE_HAND, nearest);
        break;
    case PLACE_GRAVE:
        MoveCursor(side, PLACE_DECK, 0);
        break;
    case PLACE_BANISHED:
        MoveCursor(side, PLACE_GRAVE, 0);
        break;
    }
}

static void Cancel(uint32_t side, uint32_t place, uint32_t index) {
    uint32_t nearest;
    switch (place) {
    case PLACE_MONSTER:
        MoveCursor(1 - side, PLACE_MONSTER, 4 - index);
        break;
    case PLACE_SPELL:
        MoveCursor(side, PLACE_MONSTER, index);
        break;
    case PLACE_FIELD:
        MoveCursor(1 - side, PLACE_BANISHED, 0);
        break;
    case PLACE_HAND:
        nearest = CALL(Cursor_FindNearest, side, PLACE_HAND, index, side, PLACE_SPELL);
        MoveCursor(side, PLACE_SPELL, nearest);
        break;
    case PLACE_FUSION:
        MoveCursor(side, PLACE_FIELD, 0);
        break;
    case PLACE_DECK:
        MoveCursor(side, PLACE_GRAVE, 0);
        break;
    case PLACE_GRAVE:
        MoveCursor(side, PLACE_BANISHED, 0);
        break;
    case PLACE_BANISHED:
        MoveCursor(1 - side, PLACE_FIELD, 0);
        break;
    }
}

GAME_FN(0x5aa490, CDECLCALL, uint32_t, Cursor_MoveByKeys, (void)) {
    uint32_t pressed = Input_Pressed;
    uint32_t side = CURSOR.now.player;
    uint32_t place = CURSOR.now.place;
    int32_t index = CURSOR.now.index;
    uint32_t other_side;

    if (CALL(Pointer_IsMoving)) {
        side = CURSOR.wanted.player;
        place = CURSOR.wanted.place;
        index = CURSOR.wanted.index;
    }
    other_side = (side == (SEATS.viewer ^ 1));
    GAME_VAR(uint8_t, ADDR(Cursor_WasMoved)) |= 1;

    if (CALL(Duel_IsNetGame) == 0) {
        if (pressed & 0x10000) {
            if (place == PLACE_DECK) side ^= 1;
            CALL(Cursor_Set, side, PLACE_DECK, 0);
            return 0;
        }
        if (pressed & 0x20000) {
            if (place == PLACE_GRAVE) side ^= 1;
            CALL(Cursor_Set, side, PLACE_GRAVE, 0);
            return 0;
        }
        if (pressed & 0x40000) {
            if (place == PLACE_FUSION) side ^= 1;
            CALL(Cursor_Set, side, PLACE_FUSION, 0);
            return 0;
        }
        if (pressed & 0x80000) {
            if (place == PLACE_BANISHED) side ^= 1;
            CALL(Cursor_Set, side, PLACE_BANISHED, 0);
            return 0;
        }
    } else {
        /* the view pile keys: tell the other player which pile is being looked at */
        if (CALL(Chat_IsLineShown, 0) == 0 && (pressed & 0xfff0000) != 0) {
            uint32_t key = 0;
            if ((pressed & 0x10000) == 0) {
                do {
                    key++;
                } while (((pressed >> (key & 31)) & 0x10000) == 0);
            }
            if (CALL(GameKeys_IsShiftHeld)) key += 0xc;
            const char *text = (const char *)CALL(Dialog_Text, (key & 0xffff) + 0x9c4);
            CALL(Chat_AddLine, 0, text);
            CALL(Net_Send, 0xf006, (uint32_t)&key, 2);
        }
    }

    if (pressed & INPUT_LEFT) {
        if (other_side == 0) MoveUp(side, place, index);
        else MoveDown(side, place, index);
        return 0;
    }
    if (pressed & INPUT_RIGHT) {
        if (other_side == 0) MoveDown(side, place, index);
        else MoveUp(side, place, index);
        return 0;
    }
    if (pressed & INPUT_UP) {
        if (other_side == 0) Cancel(side, place, index);
        else Confirm(side, place, index);
        return 0;
    }
    if (pressed & INPUT_DOWN) {
        if (other_side == 0) Confirm(side, place, index);
        else Cancel(side, place, index);
        return 0;
    }
    return 0;
}
