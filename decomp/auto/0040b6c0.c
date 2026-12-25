#include "../types/std.h"

/* Shows the tutorial's text in a speech balloon; the next call waits until it has been read */
GAME_FN(0x40b6c0, CDECLCALL, uint32_t, Command_TutorialText, (void)) {
    uint32_t state = Command_State;
    if ((state & 0x7f) != 0) {
        uint8_t *balloon = FIELD(uint8_t *, DuelField_Instance, 0x133c);
        uint32_t read = VCALL(balloon, 0x04);
        if ((uint8_t)read != 0) {
            return read;
        }
        /* the balloon is gone: the command ends here */
        uint32_t cleared = Command_State & ~0x4000u;
        Command_State = cleared;
        return cleared;
    }

    /* count the command's step up, so the next call waits for the balloon instead */
    Command_State = state ^ (((state + 1) ^ state) & 0x7f);

    uint32_t message = Event_Arg1;
    uint32_t line = Event_Arg2 & 0xffff;
    uint32_t arg3 = Event_Arg3;

    /* where the balloon sits for each line of the script: x, y, and the tail it shows (0xffffffff: none) */
    uint32_t spots[27];
    spots[2] = 0xffffffff;
    spots[5] = 0xffffffff;
    spots[6] = 0x10;
    spots[8] = 0xffffffff;
    spots[9] = 0x10;
    spots[11] = 0xffffffff;
    spots[18] = 0x10;
    spots[21] = 0x10;
    spots[1] = 500;
    spots[7] = 500;
    spots[13] = 500;
    spots[14] = 4;
    spots[19] = 500;
    spots[26] = 4;
    spots[0] = 0x104;
    spots[3] = 0x104;
    spots[4] = 100;
    spots[10] = 100;
    spots[12] = 0x104;
    spots[15] = 0x104;
    spots[16] = 100;
    spots[17] = 5;
    spots[20] = 6;
    spots[22] = 100;
    spots[23] = 7;
    spots[24] = 0x104;
    spots[25] = 100;

    uint32_t text = CALL(Dialog_Text, message);
    uint32_t entry = line * 3;
    uint32_t option = (arg3 == 0) ? 1 : 0;
    uint32_t tail = spots[entry + 2];
    uint8_t *balloon = FIELD(uint8_t *, DuelField_Instance, 0x133c);
    uint32_t y = spots[entry + 1];
    uint32_t x = spots[entry];

    return CALL(Balloon_Show, balloon + 0x160, x, y, text, tail, option);
}
