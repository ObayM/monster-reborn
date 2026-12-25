/* The game's registry keys, each opened once and kept */
#pragma once
#include "std.h"

typedef struct RegKey {
    uint32_t hkey;              /* 0x00 */
    String name;                /* 0x04 */
} RegKey;
_Static_assert(sizeof(RegKey) == 0x14, "RegKey");

typedef struct Registry {
    uint8_t unknown_00[0x10];   /* 0x00 */
    Vector keys;                /* 0x10  of SharedRef to RegKey (vtable SharedRef_RegKeyVtable) */
} Registry;
_Static_assert(sizeof(Registry) == 0x20, "Registry");
