#include "../types/duel.h"

static uint32_t ShowCardMsg(uint32_t id) {
    return CALL(Dialog_SetText, id);
}
/* the line that asks for this card's target */
GAME_FN(0x592bb0, CDECLCALL, uint32_t, Dialog_AskTarget, (const uint16_t *code)) {
    uint16_t kind = (uint16_t)CALL(Card_Kind, *code);

    switch (kind) {
    case 0x43a: return ShowCardMsg(0x87);
    case KIND_BARREL_DRAGON:
    case KIND_DREAM_CLOWN: return ShowCardMsg(0x62);
    case KIND_TRAP_MASTER:
    case KIND_TOY_MAGICIAN: return ShowCardMsg(0x5f);
    case KIND_CRASS_CLOWN: return ShowCardMsg(0x61);
    case KIND_STOP_DEFENSE: return ShowCardMsg(0x66);
    case KIND_SPELLBINDING_CIRCLE:
    case KIND_DARK_EYES_ILLUSIONIST:
    case 0x4dc:
    case 0x534: return ShowCardMsg(100);
    case KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA:
    case 0x3f1: return ShowCardMsg(0x6b);
    case KIND_DARK_MAGICIAN_KNIGHT: {
        char buf[256];
        CALL(Format_ExpandString, buf, 0x6c, 0x1f5);
        return CALL(Dialog_SetText, buf);
    }
    case KIND_OLD_VINDICTIVE_MAGICIAN:
    case 0x3ff:
    case 0x4bb:
    case 0x515: return ShowCardMsg(0x6d);
    case KIND_EVILSWARM_HRAESVELG: return ShowCardMsg(0x6e);
    case KIND_MILLA_THE_TEMPORAL_MAGICIAN: return ShowCardMsg(0x70);
    case KIND_MUTANT_MINDMASTER: return ShowCardMsg(0x76);
    case KIND_ACID_TRAP_HOLE: return ShowCardMsg(0x7a);
    case KIND_RELINQUISHED:
    case 0x536: return ShowCardMsg(0x63);
    case 0x3ab:
    case 0x5ab: return ShowCardMsg(0x7b);
    case 0x3de: return ShowCardMsg(0x80);
    case 0x3ec: return ShowCardMsg(0x81);
    case 0x3f7:
    case 0x433:
    case 0x5fe: return ShowCardMsg(0x85);
    case 0x3f8:
    case 0x434: return ShowCardMsg(0x86);
    case 0x403: return ShowCardMsg(0x77);
    case 0x413: return ShowCardMsg(0x88);
    case 0x42c:
    case 0x5ea: return ShowCardMsg(0x78);
    case 0x430: return ShowCardMsg(0x89);
    case 0x437:
    case 0x46e:
    case 0x46f: return ShowCardMsg(0x8d);
    case 0x446: return ShowCardMsg(0x8e);
    case 0x485: return ShowCardMsg(0x8f);
    case 0x486: return ShowCardMsg(0x90);
    case 0x4c4: return ShowCardMsg(0x96);
    case 0x4de: return ShowCardMsg(0x44);
    case 0x4e0: {
        char buf1[256];
        char buf2[256];
        uint32_t name = CALL(Card_Name, CALL(Card_FromKind, KIND_SUMMONED_SKULL));
        CALL(Format_ExpandString, buf2, 0x97, name);
        CALL(Format_ExpandString, buf1, buf2, 0x207);
        return CALL(Dialog_SetText, buf1);
    }
    case 0x4e7: {
        char buf[256];
        CALL(Format_ExpandString, buf, 0x98, 0x1fb);
        return CALL(Dialog_SetText, buf);
    }
    case 0x524: return ShowCardMsg(0x7d);
    case 0x527: return ShowCardMsg(0x7e);
    case 0x539: return ShowCardMsg(0x9d);
    case 0x589: return ShowCardMsg(0x9e);
    case 0x594: {
        char buf[256];
        uint32_t name = CALL(Card_Name, CALL(Card_FromKind, 0x57d));
        CALL(Format_ExpandString, buf, 0x99, name);
        return CALL(Dialog_SetText, buf);
    }
    case 0x5ed:
    case 0x5ef: return ShowCardMsg(0x57);
    case 0x5f9: return ShowCardMsg(0xa3);
    case 0x603: return ShowCardMsg(0xa6);
    case 0x609: return ShowCardMsg(0xa7);
    case 0x60a: return ShowCardMsg(0xa8);
    default: return ShowCardMsg(0x6f);
    }
}
