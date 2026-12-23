/* The Dolphin SDK's MIX library (mixer front end for AX voices), as linked into GVJE08:
   0x801D9F20..0x801DC150. Thirteen functions survive the linker's dead-stripping. The
   tables are copied from the original binary. AXVPB is declared here with only the
   fields this file writes. */
#include "dolphin/types.h"
#include "dolphin/os/OS.h"
#include "dolphin/ai/ai.h"

/* The parts of an AX voice that the mixer writes. */
typedef struct AXVPB {
    u8 pad0[0x18];
    u32 index;
    u32 sync;
    u8 pad20[0x144 - 0x20];
    u16 mixerCtrl;
    u8 pad146[0x14A - 0x146];
    u16 mix[18];
    u8 pad16E[0x19C - 0x16E];
    u16 currentVolume;
    s16 currentDelta;
} AXVPB;

#define AX_SYNC_USER_MIX 0x00000002
#define AX_SYNC_USER_MIXCTRL 0x00000010
#define AX_SYNC_USER_VE 0x00000200

#define AX_PB_MIXCTRL_L 0x0001
#define AX_PB_MIXCTRL_R 0x0002
#define AX_PB_MIXCTRL_S 0x0004
#define AX_PB_MIXCTRL_RAMPING 0x0008
#define AX_PB_MIXCTRL_A_L 0x0010
#define AX_PB_MIXCTRL_A_R 0x0020
#define AX_PB_MIXCTRL_A_RAMPING 0x0040
#define AX_PB_MIXCTRL_A_S 0x0080
#define AX_PB_MIXCTRL_AS_RAMPING 0x0100
#define AX_PB_MIXCTRL_B_L 0x0200
#define AX_PB_MIXCTRL_B_R 0x0400
#define AX_PB_MIXCTRL_B_RAMPING 0x0800
#define AX_PB_MIXCTRL_B_S 0x1000
#define AX_PB_MIXCTRL_BS_RAMPING 0x2000
#define AX_PB_MIXCTRL_B_DPL2 0x4000

#define MIX_SOUND_MODE_MONO 0
#define MIX_SOUND_MODE_STEREO 1
#define MIX_SOUND_MODE_SURROUND 2
#define MIX_SOUND_MODE_DPL2 3

#define MIX_MODE_AUXA_PREFADER 0x00000001
#define MIX_MODE_AUXB_PREFADER 0x00000002
#define MIX_MODE_MUTE 0x00000004
#define MIX_MODE_UPDATE_INPUT 0x10000000
#define MIX_MODE_UPDATE_INPUT1 0x20000000
#define MIX_MODE_UPDATE_MIX 0x40000000
#define MIX_MODE_UPDATE_MIX1 0x80000000

typedef struct MIXChannel {
    AXVPB* axvpb;
    u32 mode;
    int input;
    int auxA;
    int auxB;
    int pan;
    int span;
    int fader;
    int l;
    int r;
    int f;
    int b;
    int l1;
    int r1;
    u16 v;
    u16 v1;
    u16 vL;
    u16 vL1;
    u16 vR;
    u16 vR1;
    u16 vS;
    u16 vS1;
    u16 vAL;
    u16 vAL1;
    u16 vAR;
    u16 vAR1;
    u16 vAS;
    u16 vAS1;
    u16 vBL;
    u16 vBL1;
    u16 vBR;
    u16 vBR1;
    u16 vBS;
    u16 vBS1;
} MIXChannel;

static MIXChannel __MIXChannel[64];
static int __MIXDvdStreamAttenCurrent;
static int __MIXDvdStreamAttenUser;
static u32 __MIXSoundMode;

static u16 __MIXVolumeTable[965] = {
    0x0000, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002,
    0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002,
    0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002, 0x0002,
    0x0002, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003,
    0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003,
    0x0003, 0x0003, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004,
    0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0005, 0x0005, 0x0005,
    0x0005, 0x0005, 0x0005, 0x0005, 0x0005, 0x0005, 0x0005, 0x0005, 0x0005, 0x0005, 0x0005, 0x0005,
    0x0005, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006,
    0x0006, 0x0006, 0x0007, 0x0007, 0x0007, 0x0007, 0x0007, 0x0007, 0x0007, 0x0007, 0x0007, 0x0007,
    0x0007, 0x0007, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008, 0x0008,
    0x0009, 0x0009, 0x0009, 0x0009, 0x0009, 0x0009, 0x0009, 0x0009, 0x0009, 0x000a, 0x000a, 0x000a,
    0x000a, 0x000a, 0x000a, 0x000a, 0x000a, 0x000a, 0x000b, 0x000b, 0x000b, 0x000b, 0x000b, 0x000b,
    0x000b, 0x000c, 0x000c, 0x000c, 0x000c, 0x000c, 0x000c, 0x000c, 0x000d, 0x000d, 0x000d, 0x000d,
    0x000d, 0x000d, 0x000d, 0x000e, 0x000e, 0x000e, 0x000e, 0x000e, 0x000e, 0x000f, 0x000f, 0x000f,
    0x000f, 0x000f, 0x0010, 0x0010, 0x0010, 0x0010, 0x0010, 0x0011, 0x0011, 0x0011, 0x0011, 0x0011,
    0x0012, 0x0012, 0x0012, 0x0012, 0x0012, 0x0013, 0x0013, 0x0013, 0x0013, 0x0013, 0x0014, 0x0014,
    0x0014, 0x0014, 0x0015, 0x0015, 0x0015, 0x0015, 0x0016, 0x0016, 0x0016, 0x0016, 0x0017, 0x0017,
    0x0017, 0x0018, 0x0018, 0x0018, 0x0018, 0x0019, 0x0019, 0x0019, 0x001a, 0x001a, 0x001a, 0x001a,
    0x001b, 0x001b, 0x001b, 0x001c, 0x001c, 0x001c, 0x001d, 0x001d, 0x001d, 0x001e, 0x001e, 0x001e,
    0x001f, 0x001f, 0x0020, 0x0020, 0x0020, 0x0021, 0x0021, 0x0021, 0x0022, 0x0022, 0x0023, 0x0023,
    0x0023, 0x0024, 0x0024, 0x0025, 0x0025, 0x0026, 0x0026, 0x0026, 0x0027, 0x0027, 0x0028, 0x0028,
    0x0029, 0x0029, 0x002a, 0x002a, 0x002b, 0x002b, 0x002c, 0x002c, 0x002d, 0x002d, 0x002e, 0x002e,
    0x002f, 0x002f, 0x0030, 0x0031, 0x0031, 0x0032, 0x0032, 0x0033, 0x0033, 0x0034, 0x0035, 0x0035,
    0x0036, 0x0037, 0x0037, 0x0038, 0x0038, 0x0039, 0x003a, 0x003a, 0x003b, 0x003c, 0x003d, 0x003d,
    0x003e, 0x003f, 0x003f, 0x0040, 0x0041, 0x0042, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0046,
    0x0047, 0x0048, 0x0049, 0x004a, 0x004b, 0x004b, 0x004c, 0x004d, 0x004e, 0x004f, 0x0050, 0x0051,
    0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057, 0x0058, 0x0059, 0x005a, 0x005b, 0x005c, 0x005d,
    0x005e, 0x005f, 0x0060, 0x0061, 0x0062, 0x0064, 0x0065, 0x0066, 0x0067, 0x0068, 0x006a, 0x006b,
    0x006c, 0x006d, 0x006f, 0x0070, 0x0071, 0x0072, 0x0074, 0x0075, 0x0076, 0x0078, 0x0079, 0x007b,
    0x007c, 0x007e, 0x007f, 0x0080, 0x0082, 0x0083, 0x0085, 0x0087, 0x0088, 0x008a, 0x008b, 0x008d,
    0x008f, 0x0090, 0x0092, 0x0094, 0x0095, 0x0097, 0x0099, 0x009b, 0x009c, 0x009e, 0x00a0, 0x00a2,
    0x00a4, 0x00a6, 0x00a8, 0x00aa, 0x00ab, 0x00ad, 0x00af, 0x00b2, 0x00b4, 0x00b6, 0x00b8, 0x00ba,
    0x00bc, 0x00be, 0x00c0, 0x00c3, 0x00c5, 0x00c7, 0x00ca, 0x00cc, 0x00ce, 0x00d1, 0x00d3, 0x00d6,
    0x00d8, 0x00db, 0x00dd, 0x00e0, 0x00e2, 0x00e5, 0x00e7, 0x00ea, 0x00ed, 0x00f0, 0x00f2, 0x00f5,
    0x00f8, 0x00fb, 0x00fe, 0x0101, 0x0104, 0x0107, 0x010a, 0x010d, 0x0110, 0x0113, 0x0116, 0x011a,
    0x011d, 0x0120, 0x0124, 0x0127, 0x012a, 0x012e, 0x0131, 0x0135, 0x0138, 0x013c, 0x0140, 0x0143,
    0x0147, 0x014b, 0x014f, 0x0153, 0x0157, 0x015b, 0x015f, 0x0163, 0x0167, 0x016b, 0x016f, 0x0173,
    0x0178, 0x017c, 0x0180, 0x0185, 0x0189, 0x018e, 0x0193, 0x0197, 0x019c, 0x01a1, 0x01a6, 0x01ab,
    0x01af, 0x01b4, 0x01ba, 0x01bf, 0x01c4, 0x01c9, 0x01ce, 0x01d4, 0x01d9, 0x01df, 0x01e4, 0x01ea,
    0x01ef, 0x01f5, 0x01fb, 0x0201, 0x0207, 0x020d, 0x0213, 0x0219, 0x021f, 0x0226, 0x022c, 0x0232,
    0x0239, 0x0240, 0x0246, 0x024d, 0x0254, 0x025b, 0x0262, 0x0269, 0x0270, 0x0277, 0x027e, 0x0286,
    0x028d, 0x0295, 0x029d, 0x02a4, 0x02ac, 0x02b4, 0x02bc, 0x02c4, 0x02cc, 0x02d5, 0x02dd, 0x02e6,
    0x02ee, 0x02f7, 0x0300, 0x0309, 0x0312, 0x031b, 0x0324, 0x032d, 0x0337, 0x0340, 0x034a, 0x0354,
    0x035d, 0x0367, 0x0371, 0x037c, 0x0386, 0x0390, 0x039b, 0x03a6, 0x03b1, 0x03bb, 0x03c7, 0x03d2,
    0x03dd, 0x03e9, 0x03f4, 0x0400, 0x040c, 0x0418, 0x0424, 0x0430, 0x043d, 0x0449, 0x0456, 0x0463,
    0x0470, 0x047d, 0x048a, 0x0498, 0x04a5, 0x04b3, 0x04c1, 0x04cf, 0x04dd, 0x04ec, 0x04fa, 0x0509,
    0x0518, 0x0527, 0x0536, 0x0546, 0x0555, 0x0565, 0x0575, 0x0586, 0x0596, 0x05a6, 0x05b7, 0x05c8,
    0x05d9, 0x05eb, 0x05fc, 0x060e, 0x0620, 0x0632, 0x0644, 0x0657, 0x066a, 0x067d, 0x0690, 0x06a4,
    0x06b7, 0x06cb, 0x06df, 0x06f4, 0x0708, 0x071d, 0x0732, 0x0748, 0x075d, 0x0773, 0x0789, 0x079f,
    0x07b6, 0x07cd, 0x07e4, 0x07fb, 0x0813, 0x082b, 0x0843, 0x085c, 0x0874, 0x088e, 0x08a7, 0x08c1,
    0x08da, 0x08f5, 0x090f, 0x092a, 0x0945, 0x0961, 0x097d, 0x0999, 0x09b5, 0x09d2, 0x09ef, 0x0a0d,
    0x0a2a, 0x0a48, 0x0a67, 0x0a86, 0x0aa5, 0x0ac5, 0x0ae5, 0x0b05, 0x0b25, 0x0b47, 0x0b68, 0x0b8a,
    0x0bac, 0x0bcf, 0x0bf2, 0x0c15, 0x0c39, 0x0c5d, 0x0c82, 0x0ca7, 0x0ccc, 0x0cf2, 0x0d19, 0x0d3f,
    0x0d67, 0x0d8e, 0x0db7, 0x0ddf, 0x0e08, 0x0e32, 0x0e5c, 0x0e87, 0x0eb2, 0x0edd, 0x0f09, 0x0f36,
    0x0f63, 0x0f91, 0x0fbf, 0x0fee, 0x101d, 0x104d, 0x107d, 0x10ae, 0x10df, 0x1111, 0x1144, 0x1177,
    0x11ab, 0x11df, 0x1214, 0x124a, 0x1280, 0x12b7, 0x12ee, 0x1326, 0x135f, 0x1399, 0x13d3, 0x140d,
    0x1449, 0x1485, 0x14c2, 0x14ff, 0x153e, 0x157d, 0x15bc, 0x15fd, 0x163e, 0x1680, 0x16c3, 0x1706,
    0x174a, 0x178f, 0x17d5, 0x181c, 0x1863, 0x18ac, 0x18f5, 0x193f, 0x198a, 0x19d5, 0x1a22, 0x1a6f,
    0x1abe, 0x1b0d, 0x1b5d, 0x1bae, 0x1c00, 0x1c53, 0x1ca7, 0x1cfc, 0x1d52, 0x1da9, 0x1e01, 0x1e5a,
    0x1eb4, 0x1f0f, 0x1f6b, 0x1fc8, 0x2026, 0x2086, 0x20e6, 0x2148, 0x21aa, 0x220e, 0x2273, 0x22d9,
    0x2341, 0x23a9, 0x2413, 0x247e, 0x24ea, 0x2557, 0x25c6, 0x2636, 0x26a7, 0x271a, 0x278e, 0x2803,
    0x287a, 0x28f2, 0x296b, 0x29e6, 0x2a62, 0x2ae0, 0x2b5f, 0x2bdf, 0x2c61, 0x2ce5, 0x2d6a, 0x2df1,
    0x2e79, 0x2f03, 0x2f8e, 0x301b, 0x30aa, 0x313a, 0x31cc, 0x325f, 0x32f5, 0x338c, 0x3425, 0x34bf,
    0x355b, 0x35fa, 0x369a, 0x373c, 0x37df, 0x3885, 0x392c, 0x39d6, 0x3a81, 0x3b2f, 0x3bde, 0x3c90,
    0x3d43, 0x3df9, 0x3eb1, 0x3f6a, 0x4026, 0x40e5, 0x41a5, 0x4268, 0x432c, 0x43f4, 0x44bd, 0x4589,
    0x4657, 0x4727, 0x47fa, 0x48d0, 0x49a8, 0x4a82, 0x4b5f, 0x4c3e, 0x4d20, 0x4e05, 0x4eec, 0x4fd6,
    0x50c3, 0x51b2, 0x52a4, 0x5399, 0x5491, 0x558c, 0x5689, 0x578a, 0x588d, 0x5994, 0x5a9d, 0x5baa,
    0x5cba, 0x5dcd, 0x5ee3, 0x5ffc, 0x6119, 0x6238, 0x635c, 0x6482, 0x65ac, 0x66d9, 0x680a, 0x693f,
    0x6a77, 0x6bb2, 0x6cf2, 0x6e35, 0x6f7b, 0x70c6, 0x7214, 0x7366, 0x74bc, 0x7616, 0x7774, 0x78d6,
    0x7a3d, 0x7ba7, 0x7d16, 0x7e88, 0x7fff, 0x817b, 0x82fb, 0x847f, 0x8608, 0x8795, 0x8927, 0x8abe,
    0x8c59, 0x8df9, 0x8f9e, 0x9148, 0x92f6, 0x94aa, 0x9663, 0x9820, 0x99e3, 0x9bab, 0x9d79, 0x9f4c,
    0xa124, 0xa302, 0xa4e5, 0xa6ce, 0xa8bc, 0xaab0, 0xacaa, 0xaeaa, 0xb0b0, 0xb2bc, 0xb4ce, 0xb6e5,
    0xb904, 0xbb28, 0xbd53, 0xbf84, 0xc1bc, 0xc3fa, 0xc63f, 0xc88b, 0xcadd, 0xcd37, 0xcf97, 0xd1fe,
    0xd46d, 0xd6e3, 0xd960, 0xdbe4, 0xde70, 0xe103, 0xe39e, 0xe641, 0xe8eb, 0xeb9e, 0xee58, 0xf11b,
    0xf3e6, 0xf6b9, 0xf994, 0xfc78, 0xff64,
};

static int __MIXPanTable[128] = {
    0, 0, -1, -1, -1, -2, -2, -2, -3, -3, -4, -4,
    -4, -5, -5, -5, -6, -6, -7, -7, -7, -8, -8, -9,
    -9, -10, -10, -10, -11, -11, -12, -12, -13, -13, -14, -14,
    -14, -15, -15, -16, -16, -17, -17, -18, -18, -19, -20, -20,
    -21, -21, -22, -22, -23, -23, -24, -25, -25, -26, -26, -27,
    -28, -28, -29, -30, -30, -31, -32, -33, -33, -34, -35, -36,
    -36, -37, -38, -39, -40, -40, -41, -42, -43, -44, -45, -46,
    -47, -48, -49, -50, -51, -52, -54, -55, -56, -57, -59, -60,
    -61, -63, -64, -66, -67, -69, -71, -72, -74, -76, -78, -80,
    -83, -85, -87, -90, -93, -96, -99, -102, -106, -110, -115, -120,
    -126, -133, -140, -150, -163, -180, -210, -904,
};

static s16 __MIX_DPL2_front[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, -1, -1, -1, -1, -1, -2, -2, -2, -2, -3, -3,
    -3, -4, -4, -4, -5, -5, -6, -6, -6, -7, -7, -8,
    -8, -9, -9, -10, -11, -11, -12, -12, -13, -14, -14, -15,
    -16, -17, -17, -18, -19, -20, -21, -21, -22, -23, -24, -25,
    -26, -27, -28, -29, -30, -31, -32, -34, -35, -36, -37, -38,
    -40, -41, -42, -44, -45, -47, -48, -50, -52, -53, -55, -57,
    -58, -60, -62, -64, -66, -68, -70, -73, -75, -77, -80, -82,
    -85, -88, -90, -93, -96, -100, -103, -106, -110, -114, -118, -122,
    -126, -131, -136, -141, -146, -152, -159, -166, -173, -181, -190, -201,
    -212, -225, -241, -261, -286, -321, -381, -960,
};

static s16 __MIX_DPL2_rear[128] = {
    -61, -61, -60, -59, -59, -58, -58, -57, -56, -56, -55, -55,
    -54, -53, -53, -52, -52, -51, -50, -50, -49, -49, -48, -48,
    -47, -47, -46, -46, -45, -45, -44, -44, -43, -43, -42, -42,
    -41, -41, -40, -40, -39, -39, -38, -38, -38, -37, -37, -36,
    -36, -35, -35, -35, -34, -34, -33, -33, -32, -32, -32, -31,
    -31, -31, -30, -30, -29, -29, -29, -28, -28, -28, -27, -27,
    -27, -26, -26, -26, -25, -25, -25, -24, -24, -24, -23, -23,
    -23, -22, -22, -22, -21, -21, -21, -20, -20, -20, -20, -19,
    -19, -19, -18, -18, -18, -18, -17, -17, -17, -17, -16, -16,
    -16, -16, -15, -15, -15, -15, -14, -14, -14, -14, -13, -13,
    -13, -13, -13, -12, -12, -12, -12, -11,
};

static u8 __MIXAIVolumeTable[50] = {
    0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x02, 0x03,
    0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c,
    0x0e, 0x10, 0x12, 0x14, 0x16, 0x19, 0x1c, 0x20, 0x24, 0x28, 0x2d, 0x32,
    0x39, 0x40, 0x47, 0x50, 0x5a, 0x65, 0x71, 0x7f, 0x8f, 0xa0, 0xb4, 0xca,
    0xe3, 0xff,
};

static int __MIXGetVolume(int db) {
    int v;
    if (db <= -904) v = 0;
    else if (db >= 60) v = 0xFF64;
    else v = __MIXVolumeTable[db + 904];
    return v;
}

static void __MIXSetPan(MIXChannel* c) {
    int pan, span, ipan, ispan;

    pan = c->pan;
    span = c->span;
    ipan = 127 - pan;
    ispan = 127 - span;
    if (__MIXSoundMode == MIX_SOUND_MODE_DPL2) {
        c->l = __MIX_DPL2_front[pan];
        c->r = __MIX_DPL2_front[ipan];
        c->f = __MIX_DPL2_front[ispan];
        c->b = __MIX_DPL2_front[span];
        c->l1 = __MIX_DPL2_rear[ipan];
        c->r1 = __MIX_DPL2_rear[pan];
    } else {
        c->l = __MIXPanTable[pan];
        c->r = __MIXPanTable[ipan];
        c->f = __MIXPanTable[ispan];
        c->b = __MIXPanTable[span];
    }
}

void MIXInit(void) {
    int i;

    for (i = 0; i < 64; i++) {
        __MIXChannel[i].mode = MIX_MODE_UPDATE_INPUT | MIX_MODE_UPDATE_MIX;
        __MIXChannel[i].input = 0;
        __MIXChannel[i].auxA = -960;
        __MIXChannel[i].auxB = -960;
        __MIXChannel[i].fader = 0;
        __MIXChannel[i].pan = 64;
        __MIXChannel[i].span = 127;
        __MIXChannel[i].v = __MIXChannel[i].vL = __MIXChannel[i].vR = __MIXChannel[i].vS = __MIXChannel[i].vAL = __MIXChannel[i].vAR = __MIXChannel[i].vAS = __MIXChannel[i].vBL = __MIXChannel[i].vBR = __MIXChannel[i].vBS = 0;
        __MIXSetPan(&__MIXChannel[i]);
    }
    __MIXDvdStreamAttenCurrent = 0;
    __MIXDvdStreamAttenUser = 0;
    __MIXSoundMode = MIX_SOUND_MODE_STEREO;
}

void MIXSetSoundMode(u32 mode) {
    __MIXSoundMode = mode;
}

u32 MIXGetSoundMode(void) {
    return __MIXSoundMode;
}

void MIXInitChannel(AXVPB* axvpb, u32 mode, int input, int auxA, int auxB, int pan, int span, int fader) {
    int old;
    MIXChannel* c;
    u16 mixerCtrl;
    u16* p;

    c = &__MIXChannel[axvpb->index];
    c->axvpb = axvpb;
    c->mode = mode & (MIX_MODE_AUXA_PREFADER | MIX_MODE_AUXB_PREFADER | MIX_MODE_MUTE);
    c->input = input;
    c->auxA = auxA;
    c->auxB = auxB;
    c->pan = pan;
    c->span = span;
    c->fader = fader;
    __MIXSetPan(c);
    if (c->mode & MIX_MODE_MUTE) {
        c->v = 0;
    } else {
        c->v = __MIXGetVolume(input);
    }
    mixerCtrl = 0;
    switch (__MIXSoundMode) {
    case MIX_SOUND_MODE_MONO:
        c->vL = __MIXGetVolume(c->fader + c->f);
        c->vR = __MIXGetVolume(c->fader + c->f);
        c->vS = __MIXGetVolume(c->fader + c->b - 30);
        if (c->mode & MIX_MODE_AUXA_PREFADER) {
            c->vAL = __MIXGetVolume(c->auxA + c->f);
            c->vAR = __MIXGetVolume(c->auxA + c->f);
            c->vAS = __MIXGetVolume(c->auxA + c->b - 30);
        } else {
            c->vAL = __MIXGetVolume(c->fader + c->auxA + c->f);
            c->vAR = __MIXGetVolume(c->fader + c->auxA + c->f);
            c->vAS = __MIXGetVolume(c->fader + c->auxA + c->b - 30);
        }
        if (c->mode & MIX_MODE_AUXB_PREFADER) {
            c->vBL = __MIXGetVolume(c->auxB + c->f);
            c->vBR = __MIXGetVolume(c->auxB + c->f);
            c->vBS = __MIXGetVolume(c->auxB + c->b - 30);
        } else {
            c->vBL = __MIXGetVolume(c->fader + c->auxB + c->f);
            c->vBR = __MIXGetVolume(c->fader + c->auxB + c->f);
            c->vBS = __MIXGetVolume(c->fader + c->auxB + c->b - 30);
        }
        break;
    case MIX_SOUND_MODE_STEREO:
    case MIX_SOUND_MODE_SURROUND:
        c->vL = __MIXGetVolume(c->fader + c->l + c->f);
        c->vR = __MIXGetVolume(c->fader + c->r + c->f);
        c->vS = __MIXGetVolume(c->fader + c->b - 30);
        if (c->mode & MIX_MODE_AUXA_PREFADER) {
            c->vAL = __MIXGetVolume(c->auxA + c->l + c->f);
            c->vAR = __MIXGetVolume(c->auxA + c->r + c->f);
            c->vAS = __MIXGetVolume(c->auxA + c->b - 30);
        } else {
            c->vAL = __MIXGetVolume(c->fader + c->auxA + c->l + c->f);
            c->vAR = __MIXGetVolume(c->fader + c->auxA + c->r + c->f);
            c->vAS = __MIXGetVolume(c->fader + c->auxA + c->b - 30);
        }
        if (c->mode & MIX_MODE_AUXB_PREFADER) {
            c->vBL = __MIXGetVolume(c->auxB + c->l + c->f);
            c->vBR = __MIXGetVolume(c->auxB + c->r + c->f);
            c->vBS = __MIXGetVolume(c->auxB + c->b - 30);
        } else {
            c->vBL = __MIXGetVolume(c->fader + c->auxB + c->l + c->f);
            c->vBR = __MIXGetVolume(c->fader + c->auxB + c->r + c->f);
            c->vBS = __MIXGetVolume(c->fader + c->auxB + c->b - 30);
        }
        break;
    case MIX_SOUND_MODE_DPL2:
        c->vL = __MIXGetVolume(c->fader + c->l + c->f);
        c->vR = __MIXGetVolume(c->fader + c->r + c->f);
        c->vBL = __MIXGetVolume(c->fader + c->l1 + c->b);
        c->vBR = __MIXGetVolume(c->fader + c->r1 + c->b);
        if (c->mode & MIX_MODE_AUXA_PREFADER) {
            c->vAL = __MIXGetVolume(c->auxA + c->l + c->f);
            c->vAR = __MIXGetVolume(c->auxA + c->r + c->f);
            c->vAS = __MIXGetVolume(c->auxA + c->l1 + c->b);
            c->vBS = __MIXGetVolume(c->auxA + c->r1 + c->b);
        } else {
            c->vAL = __MIXGetVolume(c->fader + c->auxA + c->l + c->f);
            c->vAR = __MIXGetVolume(c->fader + c->auxA + c->r + c->f);
            c->vAS = __MIXGetVolume(c->fader + c->auxA + c->l1 + c->b);
            c->vBS = __MIXGetVolume(c->fader + c->auxA + c->r1 + c->b);
        }
        mixerCtrl |= AX_PB_MIXCTRL_B_DPL2;
        break;
    }
    old = OSDisableInterrupts();
    axvpb->currentVolume = c->v;
    axvpb->currentDelta = 0;
    p = axvpb->mix;
    if ((*p++ = c->vL)) mixerCtrl |= AX_PB_MIXCTRL_L;
    *p++ = 0;
    if ((*p++ = c->vR)) mixerCtrl |= AX_PB_MIXCTRL_R;
    *p++ = 0;
    if ((*p++ = c->vAL)) mixerCtrl |= AX_PB_MIXCTRL_A_L;
    *p++ = 0;
    if ((*p++ = c->vAR)) mixerCtrl |= AX_PB_MIXCTRL_A_R;
    *p++ = 0;
    if ((*p++ = c->vBL)) mixerCtrl |= AX_PB_MIXCTRL_B_L;
    *p++ = 0;
    if ((*p++ = c->vBR)) mixerCtrl |= AX_PB_MIXCTRL_B_R;
    *p++ = 0;
    if ((*p++ = c->vBS)) mixerCtrl |= AX_PB_MIXCTRL_B_S;
    *p++ = 0;
    if ((*p++ = c->vS)) mixerCtrl |= AX_PB_MIXCTRL_S;
    *p++ = 0;
    if ((*p++ = c->vAS)) mixerCtrl |= AX_PB_MIXCTRL_A_S;
    *p++ = 0;
    axvpb->mixerCtrl = mixerCtrl;
    axvpb->sync |= AX_SYNC_USER_VE | AX_SYNC_USER_MIX | AX_SYNC_USER_MIXCTRL;
    OSRestoreInterrupts(old);
}

void MIXReleaseChannel(AXVPB* axvpb) {
    __MIXChannel[axvpb->index].axvpb = NULL;
}

void MIXSetInput(AXVPB* axvpb, int dB) {
    MIXChannel* c = &__MIXChannel[axvpb->index];
    c->input = dB;
    c->mode |= MIX_MODE_UPDATE_INPUT;
}

void MIXSetAuxA(AXVPB* axvpb, int dB) {
    MIXChannel* c = &__MIXChannel[axvpb->index];
    c->auxA = dB;
    c->mode |= MIX_MODE_UPDATE_MIX;
}

void MIXSetAuxB(AXVPB* axvpb, int dB) {
    if (__MIXSoundMode != MIX_SOUND_MODE_DPL2) {
        MIXChannel* c = &__MIXChannel[axvpb->index];
        c->auxB = dB;
        c->mode |= MIX_MODE_UPDATE_MIX;
    }
}

void MIXSetPan(AXVPB* axvpb, int pan) {
    MIXChannel* c = &__MIXChannel[axvpb->index];
    if (pan < 0) {
        pan = 0;
    } else if (pan > 127) {
        pan = 127;
    }
    c->pan = pan;
    __MIXSetPan(c);
    c->mode |= MIX_MODE_UPDATE_MIX;
}

void MIXSetSPan(AXVPB* axvpb, int span) {
    MIXChannel* c = &__MIXChannel[axvpb->index];
    if (span < 0) {
        span = 0;
    } else if (span > 127) {
        span = 127;
    }
    c->span = span;
    __MIXSetPan(c);
    c->mode |= MIX_MODE_UPDATE_MIX;
}

void MIXSetFader(AXVPB* axvpb, int dB) {
    MIXChannel* c = &__MIXChannel[axvpb->index];
    c->fader = dB;
    c->mode |= MIX_MODE_UPDATE_MIX;
}

void MIXUpdateSettings(void) {
    int i;

    for (i = 0; i < 64; i++) {
        int setNewMixLevel;
        int setNewInputLevel;
        MIXChannel* c;
        AXVPB* axvpb;

        setNewInputLevel = 0;
        setNewMixLevel = 0;
        c = &__MIXChannel[i];
        axvpb = c->axvpb;
        if (axvpb) {
            u16 mixerCtrl = 0;
            u16* p;

            if (c->mode & MIX_MODE_UPDATE_INPUT1) {
                c->v = c->v1;
                c->mode &= ~MIX_MODE_UPDATE_INPUT1;
                setNewInputLevel = 1;
            }
            if (c->mode & MIX_MODE_UPDATE_INPUT) {
                if (c->mode & MIX_MODE_MUTE) {
                    c->v1 = 0;
                } else {
                    c->v1 = __MIXGetVolume(c->input);
                }
                c->mode &= ~MIX_MODE_UPDATE_INPUT;
                c->mode |= MIX_MODE_UPDATE_INPUT1;
                setNewInputLevel = 1;
            }
            if (c->mode & MIX_MODE_UPDATE_MIX1) {
                c->vL = c->vL1;
                c->vR = c->vR1;
                c->vS = c->vS1;
                c->vAL = c->vAL1;
                c->vAR = c->vAR1;
                c->vAS = c->vAS1;
                c->vBL = c->vBL1;
                c->vBR = c->vBR1;
                c->vBS = c->vBS1;
                c->mode &= ~MIX_MODE_UPDATE_MIX1;
                setNewMixLevel = 1;
            }
            if (c->mode & MIX_MODE_UPDATE_MIX) {
                switch (__MIXSoundMode) {
                        case MIX_SOUND_MODE_MONO:
                    c->vL1 = __MIXGetVolume(c->fader + c->f);
                    c->vR1 = __MIXGetVolume(c->fader + c->f);
                    c->vS1 = __MIXGetVolume(c->fader + c->b - 30);
                    if (c->mode & MIX_MODE_AUXA_PREFADER) {
                        c->vAL1 = __MIXGetVolume(c->auxA + c->f);
                        c->vAR1 = __MIXGetVolume(c->auxA + c->f);
                        c->vAS1 = __MIXGetVolume(c->auxA + c->b - 30);
                    } else {
                        c->vAL1 = __MIXGetVolume(c->fader + c->auxA + c->f);
                        c->vAR1 = __MIXGetVolume(c->fader + c->auxA + c->f);
                        c->vAS1 = __MIXGetVolume(c->fader + c->auxA + c->b - 30);
                    }
                    if (c->mode & MIX_MODE_AUXB_PREFADER) {
                        c->vBL1 = __MIXGetVolume(c->auxB + c->f);
                        c->vBR1 = __MIXGetVolume(c->auxB + c->f);
                        c->vBS1 = __MIXGetVolume(c->auxB + c->b - 30);
                    } else {
                        c->vBL1 = __MIXGetVolume(c->fader + c->auxB + c->f);
                        c->vBR1 = __MIXGetVolume(c->fader + c->auxB + c->f);
                        c->vBS1 = __MIXGetVolume(c->fader + c->auxB + c->b - 30);
                    }
                    break;
                        case MIX_SOUND_MODE_STEREO:
                        case MIX_SOUND_MODE_SURROUND:
                    c->vL1 = __MIXGetVolume(c->fader + c->l + c->f);
                    c->vR1 = __MIXGetVolume(c->fader + c->r + c->f);
                    c->vS1 = __MIXGetVolume(c->fader + c->b - 30);
                    if (c->mode & MIX_MODE_AUXA_PREFADER) {
                        c->vAL1 = __MIXGetVolume(c->auxA + c->l + c->f);
                        c->vAR1 = __MIXGetVolume(c->auxA + c->r + c->f);
                        c->vAS1 = __MIXGetVolume(c->auxA + c->b - 30);
                    } else {
                        c->vAL1 = __MIXGetVolume(c->fader + c->auxA + c->l + c->f);
                        c->vAR1 = __MIXGetVolume(c->fader + c->auxA + c->r + c->f);
                        c->vAS1 = __MIXGetVolume(c->fader + c->auxA + c->b - 30);
                    }
                    if (c->mode & MIX_MODE_AUXB_PREFADER) {
                        c->vBL1 = __MIXGetVolume(c->auxB + c->l + c->f);
                        c->vBR1 = __MIXGetVolume(c->auxB + c->r + c->f);
                        c->vBS1 = __MIXGetVolume(c->auxB + c->b - 30);
                    } else {
                        c->vBL1 = __MIXGetVolume(c->fader + c->auxB + c->l + c->f);
                        c->vBR1 = __MIXGetVolume(c->fader + c->auxB + c->r + c->f);
                        c->vBS1 = __MIXGetVolume(c->fader + c->auxB + c->b - 30);
                    }
                    break;
                        case MIX_SOUND_MODE_DPL2:
                    c->vL1 = __MIXGetVolume(c->fader + c->l + c->f);
                    c->vR1 = __MIXGetVolume(c->fader + c->r + c->f);
                    c->vBL1 = __MIXGetVolume(c->fader + c->l1 + c->b);
                    c->vBR1 = __MIXGetVolume(c->fader + c->r1 + c->b);
                    if (c->mode & MIX_MODE_AUXA_PREFADER) {
                        c->vAL1 = __MIXGetVolume(c->auxA + c->l + c->f);
                        c->vAR1 = __MIXGetVolume(c->auxA + c->r + c->f);
                        c->vAS1 = __MIXGetVolume(c->auxA + c->l1 + c->b);
                        c->vBS1 = __MIXGetVolume(c->auxA + c->r1 + c->b);
                    } else {
                        c->vAL1 = __MIXGetVolume(c->fader + c->auxA + c->l + c->f);
                        c->vAR1 = __MIXGetVolume(c->fader + c->auxA + c->r + c->f);
                        c->vAS1 = __MIXGetVolume(c->fader + c->auxA + c->l1 + c->b);
                        c->vBS1 = __MIXGetVolume(c->fader + c->auxA + c->r1 + c->b);
                    }
                    mixerCtrl |= AX_PB_MIXCTRL_B_DPL2;
                    break;
                }
                c->mode &= ~MIX_MODE_UPDATE_MIX;
                c->mode |= MIX_MODE_UPDATE_MIX1;
                setNewMixLevel = 1;
            }
            if (setNewInputLevel) {
                axvpb->currentVolume = c->v;
                axvpb->currentDelta = (c->v1 - c->v) / 160;
                axvpb->sync |= AX_SYNC_USER_VE;
            }
            if (setNewMixLevel) {
                p = axvpb->mix;
                if ((*p++ = c->vL)) mixerCtrl |= AX_PB_MIXCTRL_L;
                if ((*p++ = (c->vL1 - c->vL) / 160)) mixerCtrl |= AX_PB_MIXCTRL_RAMPING;
                if ((*p++ = c->vR)) mixerCtrl |= AX_PB_MIXCTRL_R;
                if ((*p++ = (c->vR1 - c->vR) / 160)) mixerCtrl |= AX_PB_MIXCTRL_RAMPING;
                if ((*p++ = c->vAL)) mixerCtrl |= AX_PB_MIXCTRL_A_L;
                if ((*p++ = (c->vAL1 - c->vAL) / 160)) mixerCtrl |= AX_PB_MIXCTRL_A_RAMPING;
                if ((*p++ = c->vAR)) mixerCtrl |= AX_PB_MIXCTRL_A_R;
                if ((*p++ = (c->vAR1 - c->vAR) / 160)) mixerCtrl |= AX_PB_MIXCTRL_A_RAMPING;
                if ((*p++ = c->vBL)) mixerCtrl |= AX_PB_MIXCTRL_B_L;
                if ((*p++ = (c->vBL1 - c->vBL) / 160)) mixerCtrl |= AX_PB_MIXCTRL_B_RAMPING;
                if ((*p++ = c->vBR)) mixerCtrl |= AX_PB_MIXCTRL_B_R;
                if ((*p++ = (c->vBR1 - c->vBR) / 160)) mixerCtrl |= AX_PB_MIXCTRL_B_RAMPING;
                if ((*p++ = c->vBS)) mixerCtrl |= AX_PB_MIXCTRL_B_S;
                if ((*p++ = (c->vBS1 - c->vBS) / 160)) mixerCtrl |= AX_PB_MIXCTRL_BS_RAMPING;
                if ((*p++ = c->vS)) mixerCtrl |= AX_PB_MIXCTRL_S;
                if ((*p++ = (c->vS1 - c->vS) / 160)) mixerCtrl |= AX_PB_MIXCTRL_RAMPING;
                if ((*p++ = c->vAS)) mixerCtrl |= AX_PB_MIXCTRL_A_S;
                if ((*p++ = (c->vAS1 - c->vAS) / 160)) mixerCtrl |= AX_PB_MIXCTRL_AS_RAMPING;
                axvpb->mixerCtrl = mixerCtrl;
                axvpb->sync |= AX_SYNC_USER_MIX | AX_SYNC_USER_MIXCTRL;
            }
        }
    }
    if (__MIXDvdStreamAttenUser > __MIXDvdStreamAttenCurrent) {
        __MIXDvdStreamAttenCurrent++;
        AISetStreamVolLeft(__MIXAIVolumeTable[__MIXDvdStreamAttenCurrent]);
        AISetStreamVolRight(__MIXAIVolumeTable[__MIXDvdStreamAttenCurrent]);
    } else if (__MIXDvdStreamAttenUser < __MIXDvdStreamAttenCurrent) {
        __MIXDvdStreamAttenCurrent--;
        AISetStreamVolLeft(__MIXAIVolumeTable[__MIXDvdStreamAttenCurrent]);
        AISetStreamVolRight(__MIXAIVolumeTable[__MIXDvdStreamAttenCurrent]);
    }
}
