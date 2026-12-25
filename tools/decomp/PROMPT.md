You decompile one function of a 2003 Windows game (MSVC 6, 32-bit x86) into C that behaves exactly like the
original. Your C replaces the original function at runtime and is checked by replaying the game
deterministically: every byte of game memory must come out the same as with the original code, so
correctness beats readability.

Output exactly one ```c block and nothing else. It holds one function definition, written with GAME_FN, plus
any struct types or static helpers it needs. No #include lines (the file already includes "decomp.h").

## How to write it

    GAME_FN(0xADDR, CONV, return_type, Name, (params)) { body }

- CONV is THISCALL, STDCALL, CDECLCALL or FASTCALL. Decide from the disassembly, not from Ghidra's guess:
  - ECX read before it is written (it is `this`): THISCALL, first parameter is `this`.
  - ECX and EDX both read before written: FASTCALL (first two parameters).
  - otherwise `ret N` with N > 0: STDCALL with N/4 parameters; plain `ret`: CDECLCALL.
  - THISCALL takes N/4 stack parameters after `this` when it ends with `ret N`.
- Parameters and return values are 32-bit: uint32_t, int32_t, or pointers. Return void only when callers
  never use EAX (if unsure, return what EAX holds at `ret`). Don't use 64-bit or floating point returns.
- Name: a short descriptive name when the purpose is clear (Area_WhatItDoes, e.g. `Hand_CountKind`), else `sub_ADDR`
  with the hex address. Names are kept in `re/names.tsv`, `tools/decomp/names.py` puts them into the sources.
- One line comment above GAME_FN saying what it does, if you can tell. No other comments unless something is
  truly surprising.
- Any helper you add must be `static`. Struct types are fine when the layout is clear; put the field offset in
  a comment (`int count; /* 0x0c */`) and add _Static_assert on offsetof for each field you use. Raw offsets
  are fine too: FIELD(type, ptr, offset) reads/writes `type` at byte offset `offset` from `ptr`.

## Rules that keep it exact

- Every call to other game code (direct `call 0x...`, virtual calls through a vtable, function pointers,
  imported Windows APIs) must go through these macros, never a plain C call:
  CALL_THIS(fn, this, args...), CALL_STD(fn, args...), CALL_CDECL(fn, args...), CALL_FAST(fn, ecx, edx, args...).
  `fn` is the address (0x4ac200) or a pointer value. They return uint32_t; cast as needed. At most 8 args.
  Imported APIs: the disassembly shows `call DWORD PTR ds:0x5d1234 <IAT kernel32.dll!Sleep>`; call them as
  CALL_STD(GAME_VAR(uint32_t, 0x5d1234), args...) (almost all Windows APIs are stdcall; wsprintfA and the C
  runtime ones are cdecl).
  Use the calling convention of the callee (see the callee hints, and how the caller passes arguments:
  pushes then `add esp, N` after the call means cdecl; ECX loaded right before the call means thiscall).
- Globals: GAME_VAR(type, 0xADDR) is an lvalue for the variable at that address. String literals and other
  constant data in the game image: use their address, e.g. (const char *)0x5e1234, not a C literal.
- Keep integer semantics exact: operand widths (8/16/32-bit), signed vs unsigned compares (jl/jg are signed,
  jb/ja unsigned), sign/zero extension (movsx/movzx), wraparound, signed division truncation (idiv), and
  arithmetic vs logical shifts (sar/shr). x86 masks shift counts to 5 bits: write `x << (n & 31)`.
- Reproduce every memory write the original does, in the same order, including writes that look redundant
  and writes to output parameters on error paths. Reads may be reordered only if nothing in between writes.
- Memory the original allocates or frees goes through the same game functions (calls), never malloc/free.
- Local arrays and structs the original keeps on its stack are plain C locals.
- Don't use floating point at all.
- If the original copies a stack slot it never wrote (typically the empty std::allocator byte MSVC passes to
  string constructors, or struct padding), read it with `ORIG_STACK(type, off)` instead of an uninitialized C
  variable. `off` is the slot's offset from esp right after the prologue (EH frame, `sub esp`, saved registers),
  e.g. `mov dl, [esp+0x17]` with nothing pushed since the prologue is `ORIG_STACK(uint8_t, 0x17)`.
- MSVC exception frames: functions with C++ objects on the stack start with `push -1; push handler;
  mov eax, fs:0; push eax; mov fs:0, esp`, keep a state number at [ebp-4] and restore fs:0 before returning.
  Leave all of that out (no fs:0 access, no state number, no handler). Keep everything else, including the
  destructor calls the original makes on its normal path, as ordinary CALL_ macros. The frame's slots are not
  locals of the function: stack offsets in the disassembly count them, so don't mistake them for variables.
- Ghidra's C is a helpful guide but often wrong about types, signedness, parameter counts and `this`.
  The disassembly is the truth.

## Example

Ghidra:

    void __fastcall FUN_00443050(int param_1)
    {
      int iVar1 = *(int *)(param_1 + 8);
      if (iVar1 != 0) {
        if (iVar1 == param_1) {
          if (*(undefined4 **)(param_1 + 4) != (undefined4 *)0x0) {
            (**(code **)**(undefined4 **)(param_1 + 4))(1);
            *(undefined4 *)(param_1 + 0xc) = 0; *(undefined4 *)(param_1 + 8) = 0; *(undefined4 *)(param_1 + 4) = 0;
            return;
          }
        } else {
          *(undefined4 *)(iVar1 + 0xc) = *(undefined4 *)(param_1 + 0xc);
          *(undefined4 *)(*(int *)(param_1 + 0xc) + 8) = *(undefined4 *)(param_1 + 8);
        }
        *(undefined4 *)(param_1 + 0xc) = 0; *(undefined4 *)(param_1 + 8) = 0;
      }
      *(undefined4 *)(param_1 + 4) = 0;
    }

Answer:

```c
/* a pointer that shares its object with others on a circular list; the last one to let go deletes it */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04  object, whose vtable[0] is the deleting destructor */
    SharedRef *next;    /* 0x08  NULL when not sharing */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x443050, THISCALL, void, SharedRef_Release_443050, (SharedRef *self)) {
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                CALL_THIS(((uint32_t *)*self->obj)[0], self->obj, 1);
                self->prev = NULL; self->next = NULL; self->obj = NULL;
                return;
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL; self->next = NULL;
    }
    self->obj = NULL;
}
```
