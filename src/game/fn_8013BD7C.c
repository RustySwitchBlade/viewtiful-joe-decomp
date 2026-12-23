/* Moves an object and its child: state 0 sets both speeds, state 1 applies them until the timer runs out. */
#include "game.h"

typedef struct {
    u8 pad0[0x184];
    GameVec3 position;
    u8 pad190[0x194 - 0x190];
    f32 rotation194; /* radians */
} DriftChild;

typedef struct {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x91 - 0x6C];
    u8 state91;
    u8 pad92;
    u8 state93;
    u8 pad94[0x9C - 0x94];
    u16 timer;
    u8 pad9E[0xA8 - 0x9E];
    f32 spin; /* degrees per frame */
    u8 padAC[0x184 - 0xAC];
    GameVec3 position;
    u8 pad190[0x250 - 0x190];
    DriftChild *child;
    u8 pad254[0x7AC - 0x254];
    GameVec3 childStep; /* the child's target until state 0 turns it into a speed */
    GameVec3 step;
} DriftObject;

u32 fn_8019D630(void);

void fn_8013BD7C(DriftObject *e) {
    GameVec3 target = {0.0f, 0.0f, 0.0f};

    switch (e->state93) {
    case 0:
        e->childStep.x -= e->child->position.x;
        e->childStep.y -= e->child->position.y;
        e->childStep.z -= e->child->position.z;
        e->childStep.x /= (u8)(fn_8019D630() % 10) + 120;
        e->childStep.y /= (u8)(fn_8019D630() % 20) + 120;
        e->childStep.z /= (u8)(fn_8019D630() % 10) + 120;
        e->step = target;
        e->timer = 100;
        e->step.x -= e->position.x;
        e->step.y -= e->position.y;
        e->step.z -= e->position.z;
        e->step.x /= 100.0f;
        e->step.y /= 100.0f;
        e->step.z /= 100.0f;
        e->state93++;
        break;
    case 1:
        e->child->position.x += e->childStep.x;
        e->child->position.y += e->childStep.y;
        e->child->position.z += e->childStep.z;
        e->position60.x = e->position.x = e->position.x + e->step.x;
        e->position60.y = e->position.y = e->position.y + e->step.y;
        e->position60.z = e->position.z = e->position.z + e->step.z;
        e->child->rotation194 += e->spin * 3.1415927f / 180.0f;
        e->spin += 0.005f;
        if (--e->timer & 0x8000) {
            e->state91 = 2;
        }
        break;
    case 2: /* does nothing, but the comparison tree of the original has three cases */
        break;
    }
}
