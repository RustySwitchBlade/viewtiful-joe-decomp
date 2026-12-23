#include "movie.h"

void *fn_800E8398(MovieHandle *handle)
{
  register MovieHandle *h asm("r10") = handle;
  register u16 current asm("r7");
  u32 cur32;
  register u32 frame asm("r8");
  u32 last;
  u16 *new_var;
  u8 *p;
  int i;
  if (!(h->flags & 2))
  {
    return 0;
  }
  if (h->transitionFrames != 0)
  {
    return 0;
  }
  current = h->currentFrame;
  cur32 = current;
  last = h->frameCount - 1;
  frame = (cur32 < last) ? cur32 + 1 : last;
  p = ((u8 *) h) + 0xA0;
  for (i = 0; i < 3; i++, p += 8)
  {
    if ((*((s16 *) (p - 4))) == ((s32) frame))
    {
      if (cur32 < last)
      {
        new_var = &current;
        h->currentFrame = (*new_var) + 1;
      }
      return *((void **) p);
    }
  }

  return 0;
}
