#include "game.h"

typedef struct EntityBlockCC {
    u32 words[16];
} EntityBlockCC;

GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);
int fn_800E36CC(void *object);

void fn_800369B4(GameEntity *entity, f32 interval, f32 value, const GameVec3 *offset)
{
  GameEntity *new_var2;
  GameEntity *copy;
  s16 i;
  void *new_var;
  u32 *src;
  u32 *dst;
  if ((entity->timer9D4 += lbl_803381B0->value52484 * entity->value9EC) > interval)
  {
    entity->timer9D4 = 0.0f;
    copy = fn_8009F3C4(-1, 0x6B707, entity->state94, 0xF, 0xFF, 2, entity->transform.rotation.y, entity->transform.position.x, entity->transform.position.y, (new_var2 = entity)->transform.position.z, 0xFF, new_var2->group794);
    new_var = (void *) 0;
    if (copy != new_var)
    {
      for (i = 0; i < 2; i++)
      {
        dst = &copy->flags17C;
        src = &new_var2->flags17C;
        dst[i] = src[i];
      }

      copy->valueA4 = value;
      *((GameVec3 *) (((u8 *) copy) + 0x7AC)) = *offset;
      *((EntityBlockCC *) (((u8 *) copy) + 0xCC)) = *((EntityBlockCC *) (((u8 *) new_var2) + 0xCC));
      fn_800E36CC(copy);
    }
  }
}
