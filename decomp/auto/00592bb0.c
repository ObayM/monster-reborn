#include "../decomp.h"

/* maps a 16-bit card code to a message id (or formatted message) and displays it */
static uint32_t ShowCardMsg_592bb0(uint32_t id) {
    return CALL(Dialog_SetText, id);
}

/* the line that asks for this card's target */
GAME_FN(0x592bb0, CDECLCALL, uint32_t, Dialog_AskTarget, (const uint16_t *code)) {
    uint32_t id = CALL(Card_Kind, (uint32_t)*code) & 0xffffu;
    uint8_t buf1[256];
    uint8_t buf2[256];
    uint32_t v;

    switch (id) {
    case 0x43a: return ShowCardMsg_592bb0(0x87);
    case 0x2e6:
    case 0x77:  return ShowCardMsg_592bb0(0x62);
    case 0xdf:
    case 0x53:  return ShowCardMsg_592bb0(0x5f);
    case 0x5e:  return ShowCardMsg_592bb0(0x61);
    case 0x13f: return ShowCardMsg_592bb0(0x66);
    case 0x15c:
    case 0x2d9:
    case 0x4dc:
    case 0x534: return ShowCardMsg_592bb0(100);
    case 0x1d4:
    case 0x3f1: return ShowCardMsg_592bb0(0x6b);
    case 0x1f3:
        CALL(Format_ExpandString, (uint32_t)buf1, 0x6c, 0x1f5);
        return CALL(Dialog_SetText, (uint32_t)buf1);
    case 0x1f4:
    case 0x3ff:
    case 0x4bb:
    case 0x515: return ShowCardMsg_592bb0(0x6d);
    case 0x21c: return ShowCardMsg_592bb0(0x6e);
    case 0x243: return ShowCardMsg_592bb0(0x70);
    case 0x280: return ShowCardMsg_592bb0(0x76);
    case 0x2ac: return ShowCardMsg_592bb0(0x7a);
    case 0x2da:
    case 0x536: return ShowCardMsg_592bb0(0x63);
    case 0x3ab:
    case 0x5ab: return ShowCardMsg_592bb0(0x7b);
    case 0x3de: return ShowCardMsg_592bb0(0x80);
    case 0x3ec: return ShowCardMsg_592bb0(0x81);
    case 0x3f7:
    case 0x433:
    case 0x5fe: return ShowCardMsg_592bb0(0x85);
    case 0x3f8:
    case 0x434: return ShowCardMsg_592bb0(0x86);
    case 0x403: return ShowCardMsg_592bb0(0x77);
    case 0x413: return ShowCardMsg_592bb0(0x88);
    case 0x42c:
    case 0x5ea: return ShowCardMsg_592bb0(0x78);
    case 0x430: return ShowCardMsg_592bb0(0x89);
    case 0x437:
    case 0x46e:
    case 0x46f: return ShowCardMsg_592bb0(0x8d);
    case 0x446: return ShowCardMsg_592bb0(0x8e);
    case 0x485: return ShowCardMsg_592bb0(0x8f);
    case 0x486: return ShowCardMsg_592bb0(0x90);
    case 0x4c4: return ShowCardMsg_592bb0(0x96);
    case 0x4de: return ShowCardMsg_592bb0(0x44);
    case 0x4e0:
        v = CALL(Card_FromKind, 0x15);
        v = CALL(Card_Name, v);
        CALL(Format_ExpandString, (uint32_t)buf2, 0x97, v);
        CALL(Format_ExpandString, (uint32_t)buf1, (uint32_t)buf2, 0x207);
        return CALL(Dialog_SetText, (uint32_t)buf1);
    case 0x4e7:
        CALL(Format_ExpandString, (uint32_t)buf1, 0x98, 0x1fb);
        return CALL(Dialog_SetText, (uint32_t)buf1);
    case 0x524: return ShowCardMsg_592bb0(0x7d);
    case 0x527: return ShowCardMsg_592bb0(0x7e);
    case 0x539: return ShowCardMsg_592bb0(0x9d);
    case 0x589: return ShowCardMsg_592bb0(0x9e);
    case 0x594:
        v = CALL(Card_FromKind, 0x57d);
        v = CALL(Card_Name, v);
        CALL(Format_ExpandString, (uint32_t)buf1, 0x99, v);
        return CALL(Dialog_SetText, (uint32_t)buf1);
    case 0x5ed:
    case 0x5ef: return ShowCardMsg_592bb0(0x57);
    case 0x5f9: return ShowCardMsg_592bb0(0xa3);
    case 0x603: return ShowCardMsg_592bb0(0xa6);
    case 0x609: return ShowCardMsg_592bb0(0xa7);
    case 0x60a: return ShowCardMsg_592bb0(0xa8);
    default:    return ShowCardMsg_592bb0(0x6f);
    }
}
