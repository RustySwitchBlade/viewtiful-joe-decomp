#include "game.h"
typedef struct { u32 a; GameVec3 v; u8 rest[0x38 - 0x10]; } Entry38;
extern const Entry38 lbl_801FB2C8;
extern const f32 lbl_801FB300[];
extern const f32 lbl_801FB304[];
extern const f32 lbl_801FB308[];
GameEntity *fn_8019D610(u32 a, int b);
void fn_800DD9A0(GameEntity *e, Entry38 *a);
void PSMTXMultVec(void *m, GameVec3 *in, GameVec3 *out);
void fn_80061674(GameEntity *e) {
    Entry38 local = lbl_801FB2C8;
    GameVec3 p;
    GameEntity *o = fn_8019D610(e->value84, 0);
    p.x = o->transform.position.x + lbl_801FB300[0];
    p.y = o->transform.position.y - lbl_801FB304[0];
    p.z = o->transform.position.z + lbl_801FB308[0];
    PSMTXMultVec(o, &p, &local.v);
    fn_800DD9A0(e, &local);
}
