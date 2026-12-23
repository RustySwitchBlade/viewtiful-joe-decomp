#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void AXSetMode(u32);
void MIXSetSoundMode(u32);

void fn_8012278C(void *settings)
{
    switch (AT(u32, settings, 4)) {
    case 0:
        AXSetMode(0);
        MIXSetSoundMode(0);
        break;
    case 1:
        AXSetMode(0);
        MIXSetSoundMode(1);
        break;
    case 2:
        AXSetMode(2);
        MIXSetSoundMode(3);
        break;
    }
}
