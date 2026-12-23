/* The Dolphin SDK's MIX library: what its users need. */
#ifndef DOLPHIN_MIX_H
#define DOLPHIN_MIX_H

#include "dolphin/ax.h"

void MIXInit(void);
void MIXSetSoundMode(u32 mode);
u32 MIXGetSoundMode(void);
void MIXInitChannel(AXVPB* axvpb, u32 mode, int input, int auxA, int auxB, int pan, int span, int fader);
void MIXReleaseChannel(AXVPB* axvpb);
void MIXSetInput(AXVPB* axvpb, int dB);
void MIXSetAuxA(AXVPB* axvpb, int dB);
void MIXSetAuxB(AXVPB* axvpb, int dB);
void MIXSetPan(AXVPB* axvpb, int pan);
void MIXSetSPan(AXVPB* axvpb, int span);
void MIXSetFader(AXVPB* axvpb, int dB);
void MIXUpdateSettings(void);

#endif
