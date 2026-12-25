#include "../types/chain.h"

/* Beast of Gilfer: watches the posted triggers for its own, then picks an opposing monster to sit on as an equip card */
static uint8_t VR8(uint32_t a) { return *(volatile uint8_t *)&GAME_VAR(uint8_t, a); }
static uint16_t VR16(uint32_t a) { return *(volatile uint16_t *)&GAME_VAR(uint16_t, a); }
static uint32_t VR32(uint32_t a) { return *(volatile uint32_t *)&GAME_VAR(uint32_t, a); }
static void VXor16(uint32_t a, uint16_t v) { *(volatile uint16_t *)&GAME_VAR(uint16_t, a) ^= v; }

static uint16_t PR16(const void *p, uint32_t off) { return *(const volatile uint16_t *)((const uint8_t *)p + off); }
static uint8_t PR8(const void *p, uint32_t off) { return *(const volatile uint8_t *)((const uint8_t *)p + off); }
static void PW16(void *p, uint32_t off, uint16_t v) { *(volatile uint16_t *)((uint8_t *)p + off) = v; }

GAME_FN(0x5965e0, CDECLCALL, int32_t, Ask_BeastOfGilfer, (Effect *effect)) {
    uint8_t buf[256] = {0};
    uint8_t state = (uint8_t)VR16(ADDR(Ask_TargetStep));

    if (state == 0) {
        int32_t matched = 0;
        int32_t i = 0;
        PW16(effect, 4, (uint16_t)(PR16(effect, 4) & 0x1fff));
        if ((VR32(ADDR(Trigger_State)) & 0x7f00u) != 0) {
            do {
                uint8_t kind = VR8(ADDR(Trigger_Kinds) + (uint32_t)i);
                uint16_t from = PR16(effect, 2);
                PW16(effect, 2, (uint16_t)((from & 0xf03f) | ((uint16_t)(kind & 0x3f) << 6)));
                uint8_t kind_check = VR8(ADDR(Trigger_Kinds) + (uint32_t)i);
                if (kind_check == TRIGGER_DESTROYED_IN_BATTLE || kind_check == TRIGGER_LEFT_TABLE) {
                    uint32_t id = CALL(Card_IdFromSerial, (uint32_t)VR8(ADDR(Trigger_Places) + 4u * (uint32_t)i));
                    if ((uint32_t)PR16(effect, 0) == id) matched = 1;
                } else if (kind_check == TRIGGER_DECK_TO_GRAVE || kind_check == TRIGGER_DISCARDED
                           || kind_check == TRIGGER_HAND_TO_GRAVE) {
                    matched = 1;
                }
                i++;
            } while (i < (int32_t)((VR32(ADDR(Trigger_State)) >> 8) & 0x7fu));
        }
        if (matched) {
            int32_t zone = (int32_t)CALL(Field_FindFreeSpellZone, (uint32_t)(PR8(effect, 2) & 1));
            if (zone == -1) return -1;
            zone = (int32_t)CALL(Effect_CountTargets, effect);
            if (zone == 0) return -1;
            uint8_t step = (uint8_t)VR16(ADDR(Ask_TargetStep));
            uint8_t flip = (uint8_t)((uint8_t)(step + 1) ^ step);
            VXor16(ADDR(Ask_TargetStep), (uint16_t)flip);
            return 0;
        }
        {
            uint32_t allowed = ((uint32_t)VR8(ADDR(Duel_Seats)) >> 1) & 3u;
            uint32_t player = (uint32_t)(PR8(effect, 2) & 1);
            uint16_t mask = (uint16_t)allowed;
            mask = (uint16_t)(mask >> (player & 31u));
            if ((mask & 1u) == 0) CALL(Dialog_SetText, STR(0x107, "Missed your chance! Cannot activate effect."));
            return -1;
        }
    } else if (state == 1) {
        uint32_t player = (uint32_t)(PR16(effect, 2) & 1);
        uint32_t allowed = ((uint32_t)VR8(ADDR(Duel_Seats)) >> 1) & 3u;
        uint32_t bit = (allowed >> (player & 31u)) & 1u;
        if (bit == 0) {
            uint32_t name = CALL(Card_Name, (uint32_t)PR16(effect, 0));
            CALL(Format_ExpandString, buf, 0x42, name);
            CALL(Dialog_SetText, buf);
            CALL(Dialog_SetKind, 1, 0);
            uint8_t step = (uint8_t)VR16(ADDR(Ask_TargetStep));
            uint8_t flip = (uint8_t)((uint8_t)(step + 1) ^ step);
            VXor16(ADDR(Ask_TargetStep), (uint16_t)flip);
            return 0;
        }
        {
            int32_t place = (int32_t)CALL(Cpu_PickEquipTarget, effect, 1u - player, 0xffffffffu, 1);
            if (place < 0) return -1;
            uint32_t target_player = 1u - (uint32_t)(PR8(effect, 2) & 1);
            uint32_t card_addr = (uint32_t)(uintptr_t)&PLAYER_OF(target_player)->places[place].card;
            uint16_t cell = VR16(card_addr);
            uint32_t kind = CALL(Card_Kind, (uint32_t)(cell & 0xfff));
            if ((uint16_t)kind == KIND_GEARFRIED_THE_IRON_KNIGHT) return -1;
            uint32_t picked_player = 1u - (uint32_t)(PR8(effect, 2) & 1);
            CALL(Effect_AddTarget, effect, picked_player, (uint32_t)place);
            return 1;
        }
    } else if (state == 2) {
        if (VR16(ADDR(Dialog_Answer)) == 0) return -1;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0u) != 0) {
            uint32_t player = VR32(ADDR(Cursor_Player));
            uint32_t spot = VR32(ADDR(Cursor_Place)) + VR32(ADDR(Cursor_Index));
            uint32_t hit = CALL(Effect_IsTarget, effect, player, spot);
            if (hit != 0) {
                hit = CALL(Ask_ConfirmTarget, effect, player, spot);
                if (hit != 0) {
                    CALL(Sound_PlayMenu, 1);
                    return 1;
                }
            }
        }
        if ((VR32(ADDR(Input_Pressed)) & 0x102u) == 0) return 0;
        uint8_t step = (uint8_t)VR16(ADDR(Ask_TargetStep));
        uint8_t flip = (uint8_t)((uint8_t)(step - 1) ^ step);
        VXor16(ADDR(Ask_TargetStep), (uint16_t)flip);
        return 0;
    }
    return 1;
}
