/*
 * The Dolphin SDK's AX library, DSPCode.c: the program AX loads into the DSP. It is the game's, so it is not in this
 * repository: dtk reads its bytes from the original main.dol (config.yml, extract).
 */
#include "dolphin/__ax.h"

u16 axDspSlaveLength = sizeof(axDspSlave);

u8 axDspSlave[AX_DSP_SLAVE_LENGTH * sizeof(u16)] ATTRIBUTE_ALIGN(32) = {
#include "dolphin/ax/axDspSlave.inc"
};
