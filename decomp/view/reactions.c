/* Duelist bust-up reactions and sound cues */
#include "../types/anim.h"
#include "../types/bust_up.h"
#include "../types/duel.h"

GAME_EMPTY_INIT(0x402bb0, Reaction_StaticInit)

/* card-id event dispatcher: selects an event code and forwards it to BustUp_Play */
GAME_FN(0x402be0, CDECLCALL, uint32_t, BustUp_OnCardActivated, (uint32_t player, int32_t kind)) {
    uint32_t variant = 0;
    uint32_t sound = 0;
    if (player == (~Duel_Seats & 1)) {
        switch (kind) {
        case KIND_MONSTER_REBORN:
        case KIND_CALL_OF_THE_HAUNTED:
        case KIND_THE_SHALLOW_GRAVE:
            sound = 0x10000043 + (CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister)) & 1);
            break;
        case KIND_MIRROR_FORCE:
            variant = 5;
            sound = 0x10000037;
            break;
        case KIND_KUNAI_WITH_CHAIN:
        case KIND_SHIELD_SWORD:
        case KIND_MAGIC_ARM_SHIELD:
        case KIND_GIANT_TRUNADE:
        case KIND_GRAVEROBBER:
        case KIND_GRACEFUL_DICE:
        case KIND_SKULL_DICE:
        case KIND_COPYCAT:
        case KIND_SCAPEGOAT:
            break;
        default: {
            uint32_t card_id = CALL(Card_FromKind, kind);
            uint32_t type = CALL(Card_Type, card_id) & 0xffff;
            if (type == TYPE_TRAP) {
                uint32_t phase = Duel_Phase;
                uint32_t line_count = ((phase & 1) != player && (phase >> 1 & 7) == PHASE_BATTLE) ? 6 : 3;
                uint32_t pick = CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister)) % line_count;
                switch (pick) {
                case 0: variant = 2; sound = 0x10000033; break;
                case 1: sound = 0x10000036; break;
                case 2: variant = 2; sound = 0x10000038; break;
                case 3: variant = 1; sound = 0x10000034; break;
                case 4: variant = 5; sound = 0x10000037; break;
                default: variant = 10; sound = 0x10000039; break;
                }
            } else if (type == TYPE_SPELL) {
                uint32_t spell_id = CALL(Card_FromKind, kind);
                uint32_t icon = CALL(Card_SpellIcon, spell_id);
                variant = 7;
                sound = (uint16_t)icon == 2 ? 0x10000051 : 0x1000003a;
            }
            break;
        }
        }
    }
    return CALL(BustUp_Play, variant, sound);
}

/* Text_Release, keeping the user count in a local the way this function does */
static void release(uint32_t text)
{
    if (text == 0) return;
    uint8_t *users = (uint8_t *)(text - 1);
    uint8_t count = *users;
    if (count == 0 || count == 0xff) CALL(Mem_Free, users);
    else *users = count - 1;
}

/* Plays a voice line, with its bust-up animation if it has one. */
GAME_FN(0x402e00, CDECLCALL, void, BustUp_Play, (int32_t reaction, int32_t sound))
{
    String strings[3];
    String *name = &strings[0];
    String *ending = &strings[1];
    String *number = &strings[2];

    if (sound == 0) return;

    if (reaction == 0) {
        uint32_t cue = CALL(Mem_Alloc, 0x18);
        if (cue != 0) {
            CALL(ScreenObject_Construct, cue, 1);
            FIELD(uint32_t, cue, 0x10) = sound;
            FIELD(uint32_t, cue, 0x14) = 0;
            FIELD(uint32_t, cue, 0) = ADDR(SoundCue_Vtable);
            CALL(Sound_Play, sound, 0);
            CALL(DuelField_AddOverlay, cue);
            return;
        }
        CALL(DuelField_AddOverlay, 0);
        return;
    }

    FIELD(uint8_t, name, 0) = sound;
    CALL(String_Tidy, name, 0);

    const char *prefix;
    uint32_t length, i;
    prefix = (const char *)STR(0x5eb564, "bust_up/reaction");
    length = 0;
    while (prefix[length] != '\0') length++;
    if ((uint8_t)CALL(String_Reserve, name, length, 1)) {
        char *text = (char *)FIELD(uint32_t, name, 4);
        for (i = 0; i < length; i++) text[i] = prefix[i];
        CALL(String_SetLength, name, length);
    }

    uint32_t digits = CALL(String_FromInt64, number, reaction, reaction >> 31, 2);
    uint32_t file = CALL(String_ConcatCStr, ending, digits, ADDR(Text_TxtSuffix));
    CALL(String_AppendSub, name, file, 0, String_NoPosition);
    CALL(String_Tidy, ending, 1);
    release(FIELD(uint32_t, number, 4));

    uint32_t memory = CALL(Mem_Alloc, 0xbc);
    uint32_t overlay;
    if (memory != 0) {
        const char *path = String_Text(name);
        overlay = CALL(BustUpReaction_Construct, memory, path, sound, 1);
    } else {
        overlay = 0;
    }
    CALL(DuelField_AddOverlay, overlay);

    release(FIELD(uint32_t, name, 4));
}

/* the busy flag of an effect on the animation list */
GAME_FN(0x403080, THISCALL, uint8_t, Effect_IsBusy, (uint8_t *effect)) {
    return FIELD(uint8_t, effect, EFFECT_IS_BUSY);
}

/* Plays the queued sound once the current one has finished, or stops being busy. */
GAME_FN(0x403090, THISCALL, void, SoundCue_Update, (SoundCue *self)) {
    if ((uint8_t)CALL(Audio_IsFinished, self->sound) != 0) {
        uint32_t next = self->next_sound;
        if (next != 0) {
            self->next_sound = 0;
            self->sound = next;
            CALL(Sound_Play, next, 0);
        } else {
            self->busy = 0;
        }
    }
}

/* scalar deleting destructor: runs the base destructor, then frees the object if bit 0 of flags is set */
GAME_FN(0x4030d0, THISCALL, uint32_t, SoundCue_Delete, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x445230, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* Plays a voice line for a played card: a fixed one for the player on this screen, otherwise
 * a reaction to a trap or spell by the other one. */
GAME_FN(0x4030f0, CDECLCALL, void, BustUp_OnCardPlayed, (uint32_t player, uint32_t kind))
{
    uint32_t character = 0;
    uint32_t sound = 0;

    if (player == (~Duel_Seats & 1)) {
        switch (kind) {
        case KIND_MIRROR_FORCE:       sound = 0x1000003f; break;
        case KIND_MAGIC_ARM_SHIELD:   character = 7; sound = 0x1000006c; break;
        case KIND_DARK_HOLE:          sound = 0x1000003b; break;
        case KIND_KUNAI_WITH_CHAIN:   character = 2; sound = 0x10000035; break;
        case KIND_SHIELD_SWORD:       character = 7; sound = 0x10000068; break;
        case KIND_TRAP_HOLE:          sound = 0x1000003e; break;
        case KIND_MONSTER_REBORN:     sound = 0x1000003d; break;
        case KIND_CHANGE_OF_HEART:    sound = 0x1000003c; break;
        case KIND_SKULL_DICE:         character = 7; sound = 0x1000006a; break;
        case KIND_GIANT_TRUNADE:      character = 2; sound = 0x10000069; break;
        case KIND_GRAVEROBBER:        character = 2; sound = 0x1000006b; break;
        case KIND_GRACEFUL_DICE:      character = 7; sound = 0x10000066; break;
        case KIND_COPYCAT:            character = 5; sound = 0x1000006d; break;
        case KIND_SCAPEGOAT:          character = 7; sound = 0x10000067; break;
        }
    } else {
        uint32_t id = CALL(Card_FromKind, kind);
        uint32_t type = CALL(Card_Type, id) & 0xffff;
        if (type == TYPE_TRAP) {
            character = 4;
            sound = (CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister)) & 1) + 0x10000052;
        } else if (type == TYPE_SPELL) {
            CALL(BustUp_Play, 4, 0x10000057);
            return;
        }
    }
    CALL(BustUp_Play, character, sound);
}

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

/* loads a bust up reaction from a layout file and puts it on the duel field */
static uint32_t Add_BustUpReaction(uint32_t text, uint32_t sound)
{
    uint8_t *self = (uint8_t *)CALL(Mem_Alloc, 0xbc);
    if (!self) return CALL(DuelField_AddOverlay, 0);
    return CALL(DuelField_AddOverlay, CALL(BustUpReaction_Construct, self, text, sound, 1));
}

/* the reaction05 cut-in, shown when the turn count has left the window since the last one */
GAME_FN(0x403700, CDECLCALL, void, BustUp_OnTurn, (uint32_t player)) {
    if (player != !SEATS.viewer) return;
    uint32_t turn = GAME_VAR(uint32_t, ADDR(Duel_Turn)) & 0xffff;
    if ((int32_t)turn < BustUp_LastTurn || BustUp_LastTurn + 8 <= (int32_t)turn) {
        BustUp_LastTurn = turn;
        Add_BustUpReaction(STR(0x5eb578, "bust_up/reaction05.txt"), 0x10000041);
    }
}

/* a card change gets a reaction: reaction05 for the player on this screen, reaction04 for the other one */
GAME_FN(0x403770, CDECLCALL, uint32_t, BustUp_OnCardChanged, (uint32_t player, uint32_t card, uint32_t won)) {
    (void)card;
    if (player == !SEATS.viewer) {
        return Add_BustUpReaction(STR(0x5eb578, "bust_up/reaction05.txt"), won != 0 ? 0x1000004f : 0x10000050);
    }
    return Add_BustUpReaction(STR(0x5eb590, "bust_up/reaction04.txt"), 0x10000058);
}

/* reacts to a summon on the side of the player not on the screen: a spoken line for a strong
 * monster, otherwise only a sound cue */
GAME_FN(0x403800, CDECLCALL, void, BustUp_OnSummon, (uint32_t player, uint32_t kind)) {
    if (player == (~Duel_Seats & 1)) {
        uint32_t card = CALL(Card_FromKind, kind);
        if ((uint16_t)CALL(Card_Attack, card) < 2000) return;
        card = CALL(Card_FromKind, kind);
        if ((uint16_t)CALL(Card_Level, card) <= 4) return;

        BustUpReaction *reaction = (BustUpReaction *)CALL(Mem_Alloc, 0xbc);
        if (reaction) {
            uint32_t res = CALL(BustUpReaction_Construct, (uint8_t *)reaction, STR(0x5eb590, "bust_up/reaction04.txt"), 0x10000058, 1);
            CALL(DuelField_AddOverlay, res);
        } else {
            CALL(DuelField_AddOverlay, 0);
        }
        return;
    }

    uint32_t card = CALL(Card_FromKind, kind);
    if ((uint16_t)CALL(Card_Attack, card) < 2400) return;

    SoundCue *cue = (SoundCue *)CALL(Mem_Alloc, 0x18);
    if (cue) {
        CALL(ScreenObject_Construct, (uint8_t *)cue, 1);
        cue->sound = 0x10000036;
        cue->next_sound = 0;
        cue->vtbl = ADDR(SoundCue_Vtable);
        CALL(Sound_Play, 0x10000036, 0);
        CALL(DuelField_AddOverlay, (uint32_t)cue);
    } else {
        CALL(DuelField_AddOverlay, 0);
    }
}

/* plays the "bust_up/reaction" voice/graphic reaction file for a life-point change, picking one of 6 levels */
GAME_FN(0x403900, CDECLCALL, void, BustUp_OnLifeLoss, (uint32_t player, uint32_t unused, int32_t delta)) {
    String name, number, file;
    uint16_t life;
    int32_t level;
    uint32_t len, i, result, value;
    uint32_t reaction;
    char *text;
    const char *prefix;

    if (player != (~Duel_Seats & 1u)) return;   /* only for the player not on this screen */
    if (delta >= 0) return;
    life = PLAYER_OF(player)->life;
    if (life == 0) return;

    if ((int32_t)((uint32_t)life + (uint32_t)delta) <= 0) {
        level = 5;
    } else if (life <= 4000) {
        int32_t loss = (int32_t)(0u - (uint32_t)delta);
        if (loss > 2000) level = 4;
        else level = (loss <= 1000) + 2;
    } else {
        level = (-1 - delta) / 500 - 1;
        if (level > 3) level = 3;
        else if (level < 0) level = 0;
    }

    name.alloc = (uint8_t)player;
    CALL(String_Tidy, &name, 0);
    prefix = (const char *)STR(0x5eb564, "bust_up/reaction");
    len = 0;
    while (prefix[len] != 0) len++;
    if ((uint8_t)CALL(String_Reserve, &name, len, 1) != 0) {
        for (i = 0; i < len; i++) name.text[i] = prefix[i];
        name.length = len;
        name.text[len] = 0;
    }

    value = (uint32_t)GAME_VAR(int32_t, ADDR(BustUp_LevelLines) + level * 4);
    result = CALL(String_FromInt64, &number, value, (uint32_t)((int32_t)value >> 31), 2);
    result = CALL(String_ConcatCStr, &file, result, ADDR(Text_TxtSuffix));
    CALL(String_AppendSub, &name, result, 0, String_NoPosition);

    text = file.text;
    if (text != 0) {
        uint8_t users = (uint8_t)text[-1];
        if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
        else text[-1] = (char)(users - 1);
    }
    text = number.text;
    file.text = 0;
    file.length = 0;
    file.room = 0;
    if (text != 0) {
        uint8_t users = (uint8_t)text[-1];
        if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
        else text[-1] = (char)(users - 1);
    }

    reaction = CALL(Mem_Alloc, 0xbc);
    if (reaction == 0) {
        result = 0;
    } else {
        const char *file_name = name.text;
        if (file_name == 0) file_name = (const char *)ADDR(String_Empty);
        result = CALL(BustUpReaction_Construct, reaction, file_name, (uint32_t)level + 0x10000045u, 1);
    }
    CALL(DuelField_AddOverlay, result);

    text = name.text;
    if (text != 0) {
        uint8_t users = (uint8_t)text[-1];
        if (users != 0 && users != 0xff) {
            text[-1] = (char)(users - 1);
            return;
        }
        CALL(Mem_Free, text - 1);
    }
}

/* plays the second reaction line when it concerns the player not on the screen */
GAME_FN(0x403b20, CDECLCALL, void, BustUp_PlayLine02, (uint32_t player)) {
    if (player != (~Duel_Seats & 1)) return;

    BustUpReaction *reaction = (BustUpReaction *)CALL(Mem_Alloc, 0xbc);
    if (reaction) {
        uint32_t res = CALL(BustUpReaction_Construct, (uint8_t *)reaction, STR(0x5eb5a8, "bust_up/reaction02.txt"), 0x10000040, 1);
        CALL(DuelField_AddOverlay, res);
    } else {
        CALL(DuelField_AddOverlay, 0);
    }
}

/* Plays the reaction cut-in of the player this screen doesn't show. */
GAME_FN(0x403b70, CDECLCALL, uint32_t, BustUp_PlayLine08, (uint32_t player)) {
    uint32_t expected = SEATS.viewer ^ 1;

    if (player != expected) {
        return expected;
    }

    BustUpReaction *reaction = (BustUpReaction *)CALL(Mem_Alloc, sizeof(BustUpReaction));
    if (!reaction) {
        return CALL(DuelField_AddOverlay, 0);
    }
    uint32_t shown = CALL(BustUpReaction_Construct, reaction, STR(0x5eb5c0, "bust_up/reaction08.txt"), 0x10000030, 1);
    return CALL(DuelField_AddOverlay, shown);
}

/* hands a card activation to the reaction callback, unless the duel is mode 6 or over the net */
GAME_FN(0x403bc0, CDECLCALL, uint32_t, Reaction_OnCardActivated, (uint32_t arg1, uint32_t arg2)) {
    uint32_t skip = CALL(Duel_IsMode6);
    if (skip != 0) return skip;
    skip = CALL(Duel_IsNetGame);
    if (skip != 0) return skip;
    return CALL_CDECL(GAME_VAR(uint32_t, ADDR(Reaction_Table)), arg1, arg2, 0);
}

/* hands a played card to the reaction callback, unless the duel is mode 6 or over the net */
GAME_FN(0x403bf0, CDECLCALL, uint32_t, Reaction_OnCardPlayed, (uint32_t arg1, uint32_t arg2)) {
    uint32_t skip = CALL(Duel_IsMode6);
    if (skip != 0) return skip;
    skip = CALL(Duel_IsNetGame);
    if (skip != 0) return skip;
    return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3dc), arg1, arg2, 0);
}

/* forwards the result of a card question to the reaction handler, except in a net or demo game */
GAME_FN(0x403c20, CDECLCALL, void, Reaction_OnCardResult, (uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e0), arg1, arg2, arg3);
}

/* tells the reaction handler the turn has passed, except in a net or demo game */
GAME_FN(0x403c50, CDECLCALL, void, Reaction_OnTurn, (uint32_t arg1, uint32_t arg2)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e4), arg1, arg2, 0);
}

/* dispatches to a function pointer only when both state checks report idle */
GAME_FN(0x403c80, CDECLCALL, uint32_t, Reaction_OnCardChanged, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t r = CALL(Duel_IsMode6);
    if (r == 0) {
        r = CALL(Duel_IsNetGame);
        if (r == 0) {
            r = CALL_CDECL(GAME_VAR(uint32_t, 0x5da3e8), a, b, c);
        }
    }
    return r;
}

/* tells the reaction handler a summon happened, except in a net or demo game */
GAME_FN(0x403cb0, CDECLCALL, uint32_t, Reaction_OnSummon, (uint32_t arg1, uint32_t arg2)) {
    uint32_t mode = CALL(Duel_IsMode6);
    if (mode != 0) {
        return mode;
    }
    uint32_t net = CALL(Duel_IsNetGame);
    if (net != 0) {
        return net;
    }
    return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3ec), arg1, arg2, 0);
}

/* tells the reaction handler life points were lost, except in a net or demo game */
GAME_FN(0x403ce0, CDECLCALL, void, Reaction_OnLifeLoss, (uint32_t arg1, uint32_t arg2)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f0), arg1, 0, arg2);
}

/* asks the reaction handler to play voice line 02 and passes its answer on, unless in a net or demo game */
GAME_FN(0x403d10, CDECLCALL, uint32_t, Reaction_PlayLine02, (uint32_t arg1)) {
    uint32_t result = CALL(Duel_IsMode6);
    if (result == 0) {
        result = CALL(Duel_IsNetGame);
        if (result == 0) {
            return CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f4), arg1, 0, 0);
        }
    }
    return result;
}

/* asks the reaction handler to play voice line 08, except in a net or demo game */
GAME_FN(0x403d40, CDECLCALL, void, Reaction_PlayLine08, (uint32_t arg1, uint32_t arg2)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    CALL_CDECL(GAME_VAR(uint32_t, 0x5da3f8), arg1, arg2, 0);
}

/* plays a cue for a packet of the expected or unexpected size arriving from the other seat */
GAME_FN(0x403d70, CDECLCALL, void, Duel_PlaySizeCue, (uint32_t seat, int32_t size)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    uint32_t expected = (~Duel_Seats) & 1;
    if (seat == expected) {
        if (size == 0x40) {
            CALL(Sound_Play, 0x10000031, 0);
            return;
        }
    } else if (size == 0x80) {
        CALL(Sound_Play, 0x10000056, 0);
    }
}

/* plays a cue when a message comes from the seat the viewer isn't sitting in */
GAME_FN(0x403dd0, CDECLCALL, void, Duel_PlaySeatCue, (uint32_t seat)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    uint32_t expected = (~(uint32_t)Duel_Seats) & 1;
    if (seat == expected) {
        CALL(Sound_Play, 0x1000004e, 0);
    }
}

/* builds a sound cue overlay for the other seat and puts it on the duel field */
GAME_FN(0x403e10, CDECLCALL, void, Sound_CreateEventObject, (uint32_t seat, uint32_t kind)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    if (seat != ((~Duel_Seats) & 1u)) {
        return;
    }

    SoundCue *cue = (SoundCue *)CALL(Mem_Alloc, 0x18u);
    if (cue == NULL) {
        CALL(DuelField_AddOverlay, 0u);
        return;
    }

    uint32_t id = 0x1000004b + (kind != 0);
    CALL(ScreenObject_Construct, (uint8_t *)cue, 1u);

    cue->sound = id;
    cue->next_sound = 0;
    cue->vtbl = ADDR(SoundCue_Vtable);

    if (id != 0) {
        CALL(Sound_Play, id, 0);
    } else {
        cue->busy = 0;
    }

    CALL(DuelField_AddOverlay, (uint32_t)cue);
}

/* outside mode 6 and net games, play the turn cue for the player who is not on this screen */
GAME_FN(0x403ec0, CDECLCALL, void, Duel_PlayTurnCue, (uint32_t player)) {
    if (CALL(Duel_IsMode6) == 0 && CALL(Duel_IsNetGame) == 0 && player == (uint32_t)!SEATS.viewer) {
        CALL(Sound_Play, 0x10000042, 0);
    }
}

/* the same check as Duel_PlayTurnCue, but the cue played is 0 */
GAME_FN(0x403f00, CDECLCALL, void, Duel_PlayNullCue, (uint32_t player)) {
    if (CALL(Duel_IsMode6) == 0 && CALL(Duel_IsNetGame) == 0 && player == (uint32_t)!SEATS.viewer) {
        CALL(Sound_Play, 0, 0);
    }
}
