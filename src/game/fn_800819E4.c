#include "game.h"

/* The flags at 0x5E4, which the shared GameEntity header does not name. */
typedef struct {
    u8 pad[0x5E4];
    u32 flags5E4;
} Entity5E4;
#define FLAGS5E4(e) (((Entity5E4 *)(e))->flags5E4)

extern u8 lbl_8021B010[];

void fn_800DD9A0(GameEntity *entity, const void *table);
void fn_801A8D30(GameEntity *entity, f32 value);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* Sets the entity's flags, value2E8 and valueFAC, picks angle2EC (0 or pi) from the y rotation and starts the first
   state. */
void fn_800819E4(GameEntity *entity) {
    entity->flags8C &= ~0x700;
    entity->flags8C &= ~0x8000;
    entity->flags8C |= 0x100010;
    FLAGS5E4(entity) |= 0x80;
    entity->value2E8 = 100.0f;
    entity->valueFAC = 5000;
    entity->flags7A8 &= ~1;
    if (entity->transform.rotation.y >= 0.0f) {
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->angle2EC = 3.1415927f;
        } else {
            entity->angle2EC = 0.0f;
        }
    } else {
        if (entity->transform.rotation.y < -1.5707964f) {
            entity->angle2EC = 3.1415927f;
        } else {
            entity->angle2EC = 0.0f;
        }
    }
    fn_800DD9A0(entity, lbl_8021B010);
    fn_801A8D30(entity, 1.0f);
    entity->flags17C &= ~0x70000000;
    fn_800FE8C0(entity, 1, 0);
}
