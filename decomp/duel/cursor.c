/* The cursor on the table, keys, mouse and clicks */
#include "../types/cursor.h"

/* 1 hand, 2 face-down spells and traps, 4 face-up spells, 8 face-up traps, 0x10 face-down and
 * 0x20 face-up monsters, 0x40 attack, 0x80 defense position, the other player's 16 bits higher */
GAME_FN(0x5aa180, CDECLCALL, uint32_t, Place_MatchesMask, (uint32_t player, int32_t place, int32_t index, uint32_t mask)) {
    uint8_t *spot = (uint8_t *)mask;    /* placeholders, only used once the place itself is looked up */
    uint32_t type = mask;
    uint32_t side = player & 1;
    uint32_t shift;
    uint32_t hand_count;

    if (place < 10) {
        spot = (uint8_t *)(ADDR(Place_Card) + (uint32_t)(index + place) * 0x90 + side * 0xd44);
        type = CALL(Card_Type, (uint32_t)(*(uint16_t *)spot & 0xfff));
    }

    switch (place) {
    case PLACE_MONSTER: {
        int face_ok = 0, defense_ok = 0;
        shift = (player == ((uint8_t)~Duel_Seats & 1)) << 4;
        if ((mask & (0xf0u << shift)) == 0) return 0;
        if ((*(uint32_t *)spot & 0xfff) == 0) return 0;
        if ((mask & (PICK_MONSTER << shift)) && (spot[6] & 2)) face_ok = 1;
        if ((mask & (PICK_SET_MONSTER << shift)) && !(spot[6] & 2)) face_ok = 1;
        if ((mask & (PICK_IN_DEFENSE << shift)) && (spot[6] & 1)) defense_ok = 1;
        if ((((mask & (PICK_IN_ATTACK << shift)) && !(spot[6] & 1)) || defense_ok) && face_ok) return 1;
        return 0;
    }
    case PLACE_SPELL: {
        uint32_t asked;
        shift = (player == ((uint8_t)~Duel_Seats & 1)) << 4;
        asked = ((PICK_SET_SPELL | PICK_SPELL | PICK_TRAP) << shift) & mask;
        if (asked == 0) return 0;
        if ((*(uint32_t *)spot & 0xfff) == 0) return 0;
        if ((spot[6] & 2) == 0) {
            return ((PICK_SET_SPELL << shift) & mask) != 0;
        }
        if (asked != ((PICK_SET_SPELL << shift) & 0xffffu)) {
            uint32_t kind = type & 0xffff;
            uint32_t pick;
            if (kind == TYPE_TRAP) {
                pick = PICK_TRAP;
            } else {
                pick = PICK_SPELL;
            }
            return ((pick << shift) & mask) != 0;
        }
        return 0;
    }
    case PLACE_FIELD: {
        uint32_t field_card = ADDR(FieldPlace_Card) + side * 0xd44;
        uint16_t face_up;
        int matches = 0;
        uint8_t seats = Duel_Seats;
        if ((*(uint32_t *)field_card & 0xfff) == 0) return 0;
        face_up = (uint16_t)(*(uint16_t *)(ADDR(FieldPlace_Flags) + side * 0xd44) & 2);
        if (face_up) {
            shift = (player == ((uint8_t)~seats & 1)) << 4;
            if (mask & (PICK_SPELL << shift)) matches = 1;
        }
        if (!face_up) {
            shift = (player == ((uint8_t)~seats & 1)) << 4;
            if (mask & (PICK_SET_SPELL << shift)) return 1;
        }
        if (matches) return 1;
        return 0;
    }
    case PLACE_HAND:
        shift = (player == ((uint8_t)~Duel_Seats & 1)) << 4;
        if ((mask & (PICK_HAND << shift)) == 0) return 0;
        hand_count = *(uint8_t *)(ADDR(Player_HandCount) + side * 0xd44);
        if (index < (int32_t)hand_count) return 1;
        return 0;
    }
    return 0;
}

/* whether the player clicked a card the mask allows */
GAME_FN(0x5aa440, CDECLCALL, uint32_t, Pick_ClickedOn, (uint32_t mask)) {
    if (CALL(Cursor_IsOnCard) != 0 && CALL(Place_MatchesMask, CURSOR.now.player, CURSOR.now.place, CURSOR.now.index, mask) != 0)
        return 1;
    return 0;
}

/* whether the player confirmed his pick */
GAME_FN(0x5aa480, CDECLCALL, uint32_t, Pick_IsConfirmed, (void)) {
    CALL(CardView_EnableHoverGlow);
    return Input_Pressed & INPUT_CONFIRM;
}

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

/* with place 0 the third number is a zone: 5 to 9 mean the spell zone, 10 the field spell */
GAME_FN(0x5bdbd0, CDECLCALL, uint32_t, Cursor_Set, (uint32_t player, int32_t place, int32_t index)) {
    Cursor_WantedPlayer = player;
    Cursor_WantedPlace = place;
    Cursor_WantedIndex = index;
    if (place == 0) {
        if (index == 10) {
            Cursor_WantedPlace = index;
            Cursor_WantedIndex = place;
            return CALL(Cursor_MovePointer, player, place, index);
        }
        if (index >= 5) {
            Cursor_WantedIndex = index - 5;
            Cursor_WantedPlace = 5;
        }
    }
    return CALL(Cursor_MovePointer, player, place, index);
}

/* On its way to the card picked with the keys. */
GAME_FN(0x5bee70, CDECLCALL, uint32_t, Pointer_IsMoving, (void)) {
    return FIELD(uint8_t, Pointer_Object, 0x40);
}

GAME_FN(0x5bee80, CDECLCALL, void, Cursor_MovePointer, (uint32_t x, uint32_t y, uint32_t param)) {
    if (FIELD(uint8_t, Game_Instance, 0x1068) != 0) {
        CALL(Pointer_MoveTo, Duel_Pointer, x, y, param);
    }
}

GAME_FN(0x5beeb0, CDECLCALL, uint32_t, Cursor_GetCard, (void)) {
    uint32_t object = Cursor_CardObject;
    if (object == 0) return 0;
    return (object & 0xffff0000u) | (uint32_t)FIELD(uint16_t, object, 0x10);
}

GAME_FN(0x5beed0, CDECLCALL, uint32_t, Cursor_IsOnCard, (void)) {
    return FIELD(uint8_t, Duel_Pointer, 4);
}

/* reads the mouse and the keys of this frame into Input_Pressed and Input_Held */
GAME_FN(0x5beee0, CDECLCALL, void, Input_Update, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t duel = Duel_Pointer;
    uint32_t game = (uint32_t)Game_Instance;
    uint32_t mouse = game + 0x248;
    uint32_t keys = game + 0x410;
    uint32_t card_view = Cursor_CardObject;
    uint32_t pressed = 0;

    *(volatile uint32_t *)(frame + 0x1c) = duel;
    *(volatile uint8_t *)(frame + 0x12) = 0;
    *(volatile uint8_t *)(frame + 0x13) = 0;
    *(volatile uint32_t *)(frame + 0x14) = 0;
    *(volatile uint32_t *)(frame + 0x18) = 0;

    {
        uint32_t methods = *(volatile uint32_t *)mouse;
        uint32_t get_clicks = *(volatile uint32_t *)(methods + 0x14);
        CALL_THIS(get_clicks, mouse, frame + 0x12, frame + 0x13);
    }

    if (card_view != 0) {
        uint32_t found = CALL(CardView_GetSpot, card_view, frame + 0x14);
        *(volatile uint16_t *)(frame + 0x14) = *(volatile uint16_t *)found;
        uint32_t spot = *(volatile uint32_t *)(frame + 0x14) & 0xffff;
        Cursor_Player = spot & 1;
        Cursor_Index = (spot >> 6) & 0xff;
        Cursor_Place = (spot >> 1) & 0x1f;
        ((volatile uint8_t *)duel)[4] = 1;
    } else {
        uint32_t methods = *(volatile uint32_t *)mouse;
        uint32_t get_position = *(volatile uint32_t *)(methods + 4);
        CALL_THIS(get_position, mouse, frame + 0x24, frame + 0x20);
        uint32_t x = *(volatile uint32_t *)(frame + 0x24);
        uint32_t y = *(volatile uint32_t *)(frame + 0x20);
        uint32_t under = CALL(Place_FromScreenPoint, x, y);
        if ((int32_t)under >= 0) {
            Cursor_Player = under & 0xff;
            uint16_t high = (uint16_t)under >> 8;
            uint32_t place = high & 0xff;
            if (place < 10) {
                Cursor_Place = place / 5 * 5;
                Cursor_Index = place % 5;
            } else {
                Cursor_Place = place;
                Cursor_Index = 0;
            }
            pressed = *(volatile uint32_t *)(frame + 0x14);
        }
        ((volatile uint8_t *)duel)[4] = 0;
    }

    if (*(volatile uint8_t *)(frame + 0x12) != 0) {
        *(volatile uint32_t *)(frame + 0x14) = INPUT_CLICK;
        pressed = *(volatile uint32_t *)(frame + 0x14);
    }

    {
        uint32_t methods = *(volatile uint32_t *)mouse;
        uint32_t is_right_click = *(volatile uint32_t *)(methods + 0x34);
        if ((uint8_t)CALL_THIS(is_right_click, mouse))
            pressed |= INPUT_RIGHT_CLICK;
    }

    if ((uint8_t)CALL(Keys_IsPressed, keys, 0))
        pressed |= INPUT_CANCEL_KEY;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 1))
        pressed |= INPUT_UP;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 2))
        pressed |= INPUT_DOWN;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 3))
        pressed |= INPUT_LEFT;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 4))
        pressed |= INPUT_RIGHT;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 5))
        pressed |= INPUT_SPACE;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 6))
        pressed |= INPUT_CONFIRM_KEY;
    for (int32_t i = 0; i < 12; i++) {
        if ((uint8_t)CALL(Keys_IsPressed, keys, i + 7))
            pressed |= 0x10000u << (i & 31);
    }
    if ((uint8_t)CALL(Keys_IsPressed, keys, 0x13))
        pressed |= INPUT_NEXT_ACTION;
    if ((uint8_t)CALL(Keys_IsPressed, keys, 0x14))
        pressed |= INPUT_RIGHT_CLICK;

    Input_Pressed = pressed;

    if ((uint8_t)CALL(Keys_IsHeld, keys, 0))
        *(volatile uint32_t *)(frame + 0x18) = INPUT_CANCEL_KEY;
    uint8_t up = (uint8_t)CALL(Keys_IsHeld, keys, 1);
    uint32_t held = *(volatile uint32_t *)(frame + 0x18);
    if (up)
        held |= INPUT_UP;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 2))
        held |= INPUT_DOWN;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 3))
        held |= INPUT_LEFT;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 4))
        held |= INPUT_RIGHT;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 5))
        held |= INPUT_SPACE;
    if ((uint8_t)CALL(Keys_IsHeld, keys, 6))
        held |= INPUT_CONFIRM_KEY;
    GAME_VAR(uint16_t, ADDR(Input_Held)) = (uint16_t)held;
}

GAME_FN(0x5bf180, CDECLCALL, uint32_t, Input_HasConfirm, (void)) {
    return (Input_Pressed & INPUT_CONFIRM) != 0;
}

GAME_FN(0x5bf1a0, CDECLCALL, uint32_t, Input_HasCancel, (void)) {
    return (Input_Pressed & (INPUT_CANCEL | INPUT_NEXT_ACTION)) != 0;
}

/* half a card's size in each direction, mirrored for the player on this screen */
GAME_FN(0x5bf1c0, STDCALL, int *, Cursor_GetHandOffset, (int *out, uint32_t player)) {
    int width = CardArt_FullWidth;
    int height = CardArt_FullHeight;
    int direction = 1;
    int inset = -1;
    if (player == SEATS.viewer) {
        direction = -1;
        inset = 0;
    }
    out[0] = (width / 2 / 2 + inset) * direction;
    out[1] = (height / 2 / 2 + inset) * direction;
    return out;
}

/* moves the pointer to where a place on the table is drawn */
GAME_FN(0x5bf230, THISCALL, uint32_t, Pointer_MoveTo, (uint32_t self, uint32_t player, uint32_t place, uint32_t index)) {
    uint32_t slots[7];      /* the glide object, the mouse's position, a zone's position, the hand's offset */
    uint32_t mouse = (uint32_t)Mouse_Object;
    uint32_t get_position = FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 4);
    uint64_t pos;

    slots[0] = Pointer_Object;
    CALL_THIS(get_position, mouse, &slots[2], &slots[1]);

    if (place - PLACE_HAND > 3) {
        pos = CALL64(Place_GetScreenPos, player, place, index);
    } else if (place == PLACE_HAND) {
        pos = CALL64(Place_GetZonePos, player, place, index);
        uint32_t x = (uint32_t)pos;
        uint32_t y = (uint32_t)(pos >> 32);
        slots[3] = x;
        uint32_t *offset = (uint32_t *)CALL_THIS(AT_Cursor_GetHandOffset, self, &slots[5], player);
        return CALL_THIS(AT_PointerGlide_StartIfKeysUsed, slots[0], offset[0] + x, y + offset[1]);
    } else if (place == PLACE_DECK) {
        pos = CALL64(Place_GetScreenPos, player, place, 0);
    } else {
        pos = CALL64(Place_GetScreenPos, player, place, 1);
    }
    return CALL_THIS(AT_PointerGlide_StartIfKeysUsed, slots[0], (uint32_t)pos, (uint32_t)(pos >> 32));
}

GAME_FN(0x5bf300, CDECLCALL, uint32_t, Cursor_FindNearest,
        (uint32_t player, uint32_t place, uint32_t index, uint32_t to_player, uint32_t to_place)) {
    return CALL(Pointer_FindNearest, Duel_Pointer, player, place, index, to_player, to_place);
}

/* the spot on screen nearest to a given one, among the cards of another place */
GAME_FN(0x5bf330, THISCALL, int32_t, Pointer_FindNearest,
        (void *self, int32_t player, int32_t place, int32_t index, int32_t to_player, int32_t to_place))
{
    uint32_t buf[2];
    uint32_t base;
    uint32_t hand_shift = 0;
    int32_t count;
    int32_t result = 0;
    int32_t best = 9999;
    int32_t i;

    if (place == to_place && player == to_player)
        return index;

    base = CALL(Place_GetScreenPos, player, place, index);

    if (place == PLACE_HAND) {
        uint32_t offsets = CALL_THIS(AT_Cursor_GetHandOffset, self, buf, player);
        base += *(uint32_t *)offsets;
        (void)*(uint32_t *)(offsets + 4);
    }

    switch (to_place) {
    case PLACE_MONSTER: case 1: case 2: case 3: case 4:
    case PLACE_SPELL: case 6: case 7: case 8: case 9:
        count = 5;
        break;
    case PLACE_FIELD: case PLACE_FUSION: case PLACE_DECK: case PLACE_GRAVE: case PLACE_BANISHED:
        count = 1;
        break;
    case PLACE_HAND: {
        /* the cards just drawn: a vector of 16-byte views at Duel_CardViews + to_player * 0x460 */
        uint32_t views = (uint32_t)to_player * 0x460u + Duel_CardViews;
        uint32_t offsets;
        uint32_t begin = FIELD(uint32_t, (void *)views, 4);

        if (begin == 0) {
            count = 0;
        } else {
            uint32_t end = FIELD(uint32_t, (void *)views, 8);
            uint32_t diff = end - begin;
            count = (int32_t)((diff >> 4) | ((diff & 0x80000000u) ? 0xf0000000u : 0u));
        }

        offsets = CALL_THIS(AT_Cursor_GetHandOffset, self, buf, to_player);
        hand_shift = *(uint32_t *)offsets;
        (void)*(uint32_t *)(offsets + 4);
        break;
    }
    default:
        count = to_player;
        break;
    }

    for (i = 0; i < count; ++i) {
        uint32_t spot = CALL(Place_GetScreenPos, to_player, to_place, i);
        uint32_t delta = spot - base + hand_shift;
        uint32_t mask = (delta & 0x80000000u) ? 0xffffffffu : 0u;
        uint32_t distance = (delta ^ mask) - mask;

        if ((int32_t)distance < best) {
            result = i;
            best = (int32_t)distance;
        }
    }

    return result;
}

/* shows the number of the menu action the pointer stands for */
GAME_FN(0x5bf490, CDECLCALL, void, Pointer_ShowAction, (int32_t action)) {
    void *self = (void *)(uintptr_t)Pointer_Object;
    FIELD(uint32_t, self, 0x108) = action + 1;
    FIELD(uint8_t, self, 0x10c) = 1;
}

GAME_FN(0x5bf4b0, CDECLCALL, void, Pointer_HideAction, (void)) {
    void *self = (void *)(uintptr_t)Pointer_Object;
    FIELD(uint32_t, self, 0x108) = 0;
    FIELD(uint8_t, self, 0x10c) = 1;
}
