#include "../types/bust_up.h"
#include "../types/duel.h"

/* lets go of a string's text */
static void Release_String_Text(uint8_t *text) {
    uint8_t users = text[-1];
    if (users == 0 || users == 0xff) {
        CALL(Mem_Free, (uint32_t)(text - 1));
    } else {
        text[-1] = (uint8_t)(users - 1);
    }
}

/* picks the bust-up, reaction or voice line for a card result and plays it */
GAME_FN(0x403310, CDECLCALL, void, BustUp_OnCardResult, (uint32_t player, int32_t kind, int32_t how)) {
    uint32_t sound = 0;
    uint32_t bust_up = 0;
    uint32_t special = 0;
    int32_t shown_kind, shown_how;
    String file_name;
    String suffix;
    String number;

    /* this player isn't on the screen: only a few plain voice lines */
    if (player != (((uint8_t)~Duel_Seats) & 1)) {
        uint32_t step = (uint32_t)(how - 1);
        if (step <= 4) {
            switch (step) {
            case 0:
            case 1: {
                uint32_t attack = CALL(Card_FromKind, (uint32_t)kind);
                attack = CALL(Card_Attack, attack);
                if ((uint16_t)attack >= 2000) bust_up = 1;
                sound = 0x10000054;
                break;
            }
            case 3:
                CALL(Sound_Play, 0x10000058, 0);
                break;
            case 4:
                bust_up = 1;
                sound = 0x10000055;
                break;
            default:
                break;
            }
        }
        goto play;
    }

    shown_kind = kind;
    shown_how = how;

    if (shown_kind > KIND_JINZO) {
        if (shown_kind > KIND_ROCKET_WARRIOR) {
            if (shown_kind == KIND_THE_LEGENDARY_FISHERMAN) special = 1;
            goto maybe_voice;
        }
        if (shown_kind == KIND_ROCKET_WARRIOR) {
            sound = 0x10000062;
            goto build_reaction;
        }
        if (shown_kind == KIND_ALLIGATORS_SWORD) {
            sound = 0x10000063;
            goto build_reaction;
        }
        if (shown_kind == KIND_INSECT_QUEEN) {
            special = 1;
            sound = 0x1000002e;
            goto build_reaction;
        }
        goto maybe_voice;
    }
    if (shown_kind == KIND_JINZO) {
        special = 1;
        if (shown_how == 1 || shown_how == 2) sound = 0x10000065;
        else sound = 0x1000002f;
        goto build_reaction;
    }
    if (shown_kind > KIND_RED_EYES_B_DRAGON) {
        if (shown_kind == KIND_PANTHER_WARRIOR) goto show_summon;
        goto maybe_voice;
    }
    if (shown_kind == KIND_RED_EYES_B_DRAGON) goto show_summon;
    if (shown_kind == KIND_TIME_WIZARD) {
        sound = 0x10000061;
        goto build_reaction;
    }
    if (shown_kind == KIND_THOUSAND_DRAGON) {
        bust_up = 2;
        sound = 0x10000032;
        goto build_reaction;
    }
    goto maybe_voice;

show_summon: {
        uint32_t summon = CALL(Mem_Alloc, sizeof(BustUpSummon));
        if (summon == bust_up) {   /* bust_up is still 0 here */
            CALL(DuelField_AddOverlay, 0);
            return;
        }
        summon = CALL(BustUpSummon_Construct, summon, (uint32_t)(shown_kind == KIND_PANTHER_WARRIOR));
        CALL(DuelField_AddOverlay, summon);
        return;
    }

maybe_voice:
    if (shown_how == 3) {
        sound = 0x1000004d;
        goto play;
    }

build_reaction:
    if (shown_how == 1 || shown_how == 2) {
        uint32_t attack = CALL(Card_FromKind, shown_kind);
        attack = CALL(Card_Attack, attack);
        if ((uint16_t)attack >= 1850) {
            uint32_t roll, length, index;
            const char *src = (const char *)STR(0x5eb564, "bust_up/reaction");
            uint32_t voice;
            uint32_t digits, suffix_text;

            roll = CALL(Random_Next, ADDR(Rand_Twister));
            bust_up = 13;
            voice = (roll & 1) * 2 + 0x10000028;
            how = (int32_t)voice;
            if (sound == 0) {
                sound = 0x1000002c + (uint32_t)(-(int32_t)(shown_how != 1));
            }
            if (special) {
                bust_up = 8;
                how = 0x10000029;
            }
            if (sound == 0x10000065) {
                how = 0x10000065;
                sound = 0;
            }
            CALL(Sound_Play, 0x2000000c, 0);
            file_name.alloc = (uint8_t)how;
            CALL(String_Tidy, &file_name, 0);

            length = 0;
            while (src[length] != 0) length++;
            if ((CALL(String_Reserve, &file_name, length, 1) & 0xff) != 0) {
                uint8_t *dst = (uint8_t *)file_name.text;
                for (index = 0; index < (length >> 2) * 4; index++) dst[index] = (uint8_t)src[index];
                for (; index < length; index++) dst[index] = (uint8_t)src[index];
                file_name.length = length;
                file_name.text[length] = 0;
            }

            digits = CALL(String_FromInt64, &number, bust_up, (uint32_t)((int32_t)bust_up >> 31), 2);
            suffix_text = CALL(String_ConcatCStr, &suffix, digits, ADDR(Text_TxtSuffix));
            CALL(String_AppendSub, &file_name, suffix_text, 0, String_NoPosition);

            if (suffix.text != 0) Release_String_Text((uint8_t *)suffix.text);
            suffix.text = 0;
            suffix.length = 0;
            suffix.room = 0;
            if (number.text != 0) Release_String_Text((uint8_t *)number.text);

            {
                uint32_t reaction = CALL(Mem_Alloc, sizeof(BustUpReaction));
                uint32_t overlay;
                if (reaction != 0) {
                    const char *text = file_name.text;
                    if (text == 0) text = (const char *)ADDR(String_Empty);
                    overlay = CALL(BustUpReaction_ConstructTwoSounds, reaction, text, (uint32_t)how, sound, 1);
                } else {
                    overlay = 0;
                }
                CALL(DuelField_AddOverlay, overlay);
            }
            if (file_name.text != 0) Release_String_Text((uint8_t *)file_name.text);
            return;
        }
    }

play:
    CALL(BustUp_Play, bust_up, sound);
}
