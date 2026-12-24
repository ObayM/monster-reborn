/* solve.c: finds input that takes a function where it hasn't been yet, for YGO_COLD (see check.c) */
#pragma once
#include <stdint.h>
enum { M_NONE, M_MEM, M_REG, M_RET, M_SKIP, M_POPS, M_OUT };   /* memory at .at, ecx (1) or edx (2), what the nth call of hooked function .at returns, the same without running it, .to more arguments for the last empty function it called, what the nth call leaves where one of its arguments points (OUT_AT) */
#define OUT_ECX 15
#define OUT_AT(idx, arg, off) (0x80000000u | (off) << 19 | (arg) << 15 | (idx))
struct mut { uint8_t kind, size; uint16_t nth; uint32_t at, to, was; };   /* size 8: a double, .to is a float */
#define MAXF 64
#define MAXR 96
#define DUMMIES 33   /* empty functions with 0 to 32 arguments */
#define DUMMY_IDX 0x7000   /* what .at is for calls of those, .nth counts all of them */
#define DUMMY_SIZE 32
struct solved { int n, ended, steps, in, nth; uint32_t at, to; struct mut fix; struct { int block; struct mut m; } l[256]; uint8_t state[4096]; int nf; struct { uint32_t at; uint8_t call, seen, dead; struct mut m; } f[MAXF]; int nr; struct { uint32_t by, at, v; uint8_t size; } r[MAXR]; };   /* .r: what it read, and the instruction that did, .at: how far it got, .in: the hooked function it's in, .fix: what may stop it from crashing there, .state: 1 if no input can take the branch to a block, on this way, 2 if some might, .f: conditions without a branch (setcc, sbb) and calls, with what gives them the result they didn't have: .seen: 1 false or 0, 2 true or not 0, 3 both */
struct solve_job {
    struct solved *out; const uint32_t *b; const uint8_t *hit; int nb;   /* its blocks, sorted, and which have been reached */
    uint32_t addr, orig, esp, ecx, edx, seed, fake;   /* its code and registers, a zeroed object */
    uint32_t (*dummy)(int pops); int (*is_code)(uint32_t a); uint32_t (*addr_of)(int idx);
};
extern int g_called; extern uint32_t g_calln;   /* set by check_enter: the hooked function a call got to, and its how many-th call that was */
uint32_t solve_begin(const struct solve_job *j);   /* in a forked child: where to go on to run it and be watched */
