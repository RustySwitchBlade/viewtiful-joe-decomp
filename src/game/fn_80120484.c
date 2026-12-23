#include "game.h"

void fn_80120484(void *a, void *b, u8 *out)
{
  u16 flags = *((u16 *) (((u8 *) a) + 0x48));
  u8 v;
  *((u8 *) (((u8 *) a) + 0x2C)) = (flags & 0x200) ? (*((u8 *) (((u8 *) a) + 0x41))) : (*((u8 *) (((u8 *) b) + 0x10)));
  asm volatile("" : : : "memory");
  if (out)
  {
    *out = *((u8 *) (((u8 *) a) + 0x2C));
  }
}
