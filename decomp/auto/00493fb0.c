#include "../decomp.h"

/* Keeps the WinMain arguments and remembers the current folder. */
GAME_FN(0x493fb0, CDECLCALL, uint32_t, WinApp_SaveStartArgs, (uint32_t instance, uint32_t prev_instance, uint32_t command_line, uint32_t show_command)) {
    WinApp_Instance = instance;
    WinApp_PrevInstance = prev_instance;
    WinApp_CommandLine = command_line;
    WinApp_ShowCommand = show_command;
    return CALL(Path_UpdateCurrentDir, instance, prev_instance, command_line, show_command);
}
