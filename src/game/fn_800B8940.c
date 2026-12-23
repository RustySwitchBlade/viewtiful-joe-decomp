#include "game.h"
#include "game_entity.h"

/* The entity's first 0x30 bytes, a 3x4 matrix with the translation in its last column. */
typedef struct EntityMatrixView {
    GameMatrix matrix;
} EntityMatrixView;

void fn_800A1198(GameEntity *);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800EA618(void *, GameEntity *, int);
int fn_80129E1C(GameEntity *, int, int);
void fn_8019BF80(s32);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);

/* State 0 takes the position from the matrix, copies fields from the entity linked at 0x250 and clears the link; state 1
 * moves and turns the entity until the timer valueA8 runs out; state 2 calls fn_800C513C and then fn_800A1198. */
void fn_800B8940(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity *link;
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        e->flags7A8 |= 0x10;
        e->transform.position.x = ((EntityMatrixView *)e)->matrix[0][3];
        e->transform.position.y = ((EntityMatrixView *)e)->matrix[1][3];
        e->transform.position.z = ((EntityMatrixView *)e)->matrix[2][3];
        e->transform.rotation.x = 0.0f;
        e->transform.rotation.z = 0.0f;
        link = (GameEntity *)e->unk250;
        if (link != NULL) {
            e->limit2E0 = link->limit2E0;
            e->referenceY = link->referenceY;
            e->value25C = link->transform.position.x;
            e->value260 = link->transform.position.y;
            e->value264 = link->transform.position.z;
            e->transform.rotation.y = e->transform.rotation.y + link->transform.rotation.y - 1.5707964f;
            link->owner1060 = NULL;
        }
        fn_800EA618(&e->unk250, NULL, -2);
        e->valueA4 = 6.8f;
        if (fn_8019D630() & 1) {
            e->valueA8 = fn_8019D6A4() * 60.0f * 2.0f;
        } else {
            e->valueA8 = 50.0f;
        }
        e->state93 = 0;
        e->state92++;
        /* fall through */
    case 1:
        if (e->state93 != 0) {
            e->flags7A8 &= ~0x40;
        } else {
            e->state93++;
        }
        e->transform.rotation.z += dt * 0.5f;
        e->transform.position.y -= dt * 0.8f;
        e->transform.position.z += e->valueA4 * dt;
        e->valueA4 -= dt * 0.1f;
        e->valueA8 -= dt;
        if (e->valueA8 <= 0.0f) {
            e->state92++;
        }
        break;
    case 2:
        object = fn_800C513C(0x126, 1, &e->vector19C);
        if (object != NULL) {
            object->flagsD0 |= 0x2000;
            object->position90.z = 1.5f;
            object->value9C = 0.1f;
        }
        e->flags8C &= ~0x9000;
        e->flags7A8 |= 0x80000000;
        fn_80129E1C(e, 1, 0);
        fn_8019BF80(10);
        fn_800A1198(e);
        break;
    }
}
