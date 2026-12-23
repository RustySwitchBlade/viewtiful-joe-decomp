#include "game.h"
typedef struct { u32 a; GameVec3 v; u8 rest[0x38 - 0x10]; } Entry38;
extern const Entry38 lbl_801FAC94;
extern const f32 lbl_801FACCC[];
extern const f32 lbl_801FACD0[];
extern const f32 lbl_801FACD4[];
GameEntity *fn_8019D610(u32 a, int b);
void fn_800DD9A0(GameEntity *e, Entry38 *a);
void PSMTXMultVec(void *m, GameVec3 *in, GameVec3 *out);
void fn_80059D04(GameEntity *e) {
    Entry38 local = lbl_801FAC94;
    GameVec3 p;
    GameEntity *o = fn_8019D610(e->value84, 0);
    p.x = o->transform.position.x + lbl_801FACCC[0];
    p.y = o->transform.position.y - lbl_801FACD0[0];
    p.z = o->transform.position.z + lbl_801FACD4[0];
    PSMTXMultVec(o, &p, &local.v);
    fn_800DD9A0(e, &local);
}
