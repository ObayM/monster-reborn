/* The screen being shown and the ones to go back to (vtable SceneStack_Vtable) */
#pragma once
#include "std.h"

/* a shared screen and its number */
typedef struct SceneEntry {
    SharedRef scene;            /* 0x00  empty if the screen is to be made again */
    int32_t id;                 /* 0x10 */
} SceneEntry;
_Static_assert(sizeof(SceneEntry) == 0x14, "SceneEntry");

typedef struct DequeCursor {
    SceneEntry *block;          /* 0x00 */
    SceneEntry *block_end;      /* 0x04 */
    SceneEntry *at;             /* 0x08 */
    SceneEntry **map;           /* 0x0c */
} DequeCursor;

/* std::deque<SceneEntry>, blocks of 0xff0 bytes */
typedef struct SceneDeque {
    uint8_t alloc;              /* 0x00 */
    DequeCursor first;          /* 0x04 */
    DequeCursor last;           /* 0x14 */
    SceneEntry **map;           /* 0x24 */
    uint32_t map_size;          /* 0x28 */
    uint32_t count;             /* 0x2c */
} SceneDeque;
_Static_assert(sizeof(SceneDeque) == 0x30, "SceneDeque");

typedef struct SceneStack {
    uint32_t vtbl;              /* 0x00 */
    SharedRef factory;          /* 0x04  makes a screen from its number */
    uint32_t command;           /* 0x14  SCENES_ */
    int32_t argument;           /* 0x18  screen number or result */
    SceneEntry current;         /* 0x1c */
    SceneDeque history;         /* 0x30 */
    uint8_t unknown_60[0x40];   /* 0x60 */
} SceneStack;
_Static_assert(sizeof(SceneStack) == 0xa0, "SceneStack");
_Static_assert(offsetof(SceneStack, current) == 0x1c, "SceneStack.current");
_Static_assert(offsetof(SceneStack, history) == 0x30, "SceneStack.history");

enum { SCENES_STAY, SCENES_GO_TO, SCENES_CALL_UNLOADING, SCENES_CALL, SCENES_RETURN, SCENES_QUIT };

enum {
    SCENESTACK_GO_TO = 0x00,
    SCENESTACK_CALL_UNLOADING = 0x04,
    SCENESTACK_CALL = 0x08,
    SCENESTACK_RETURN = 0x0c,
    SCENESTACK_QUIT = 0x10,
    SCENESTACK_UPDATE = 0x18,
    SCENESTACK_GET_SCENE_ID = 0x2c,
    SCENESTACK_GET_SCENE = 0x30,
    SCENESTACK_LOAD = 0x34,
};
