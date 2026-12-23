#include "game.h"
#include "game_entity.h"
extern const f32 lbl_801FAB60[];
void fn_800067D0(s8 a, u32 b, GameVec3* c, GameVec3* d, GameVec3* e, int f, int g, int h);
void *fn_800C513C(int a, int b, void* c);
int fn_80129E1C(GameEntity* e, int a, int b);
void fn_8019BF80(int a);

void fn_8005869C(GameEntity* e) {
    GameVec3 out;
    void* o;
    fn_800067D0((s8)*((u8 *)e + 0x794), (e->flags8C & 0x80000), &e->transform.position, &e->transform.rotation, 0, &out, 0, 0);
    o = fn_800C513C(0x120, 1, &out);
    if (o != 0) {
        *(f32 *)((u8 *)o + 0x9C) = lbl_801FAB60[0];
    }
    e->flags8C &= ~0x9000;
    e->flags7A8 |= 0x80000000;
    fn_80129E1C(e, 1, 0);
    fn_8019BF80(0xA);
}
