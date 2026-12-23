#ifndef HVQM4_VIDEO_H
#define HVQM4_VIDEO_H

#include "types.h"

/* Field names describe the initialization at 0x801F4164. */
typedef struct Hvqm4Plane {
    u16* blocks;
    u16* firstBlock;
    u16 blockWidth;
    u16 blockHeight;
    u16 paddedWidth;
    u16 paddedHeight;
    u16 blockOffsets[4];
    u32 pixelOffsets[4];
    u16 width;
    u16 height;
    u32 pixelCount;
    u8 shiftX;
    u8 shiftY;
    u8 stepX;
    u8 stepY;
    u8 stepArea;
    u8 reserved35[3];
} Hvqm4Plane;

typedef struct Hvqm4VideoWork {
    Hvqm4Plane planes[3];
    u8 opaque[0x81A0 - 0xA8];
} Hvqm4VideoWork;

typedef struct Hvqm4VideoContext {
    Hvqm4VideoWork* work;
    u16 width;
    u16 height;
    u8 samplingX;
    u8 samplingY;
    u8 reservedA[2];
} Hvqm4VideoContext;

typedef struct Hvqm4VideoInfo {
    u16 width;
    u16 height;
    u8 samplingX;
    u8 samplingY;
} Hvqm4VideoInfo;

typedef struct Hvqm4Bitstream {
    const u32* next;
    u32 length;
    u32 bits;
    s32 bitIndex;
    void* table;
} Hvqm4Bitstream;

typedef struct Hvqm4HuffmanTable {
    u32 nextNode;
    s32 root;
    s32 nodes[1024];
} Hvqm4HuffmanTable;

typedef struct Hvqm4IntraPacket {
    u8 scale;
    u8 flags;
    u16 reserved2;
    u16 windowX;
    u16 windowY;
    u32 offsets[16];
} Hvqm4IntraPacket;

typedef struct Hvqm4InterPacket {
    u8 scale;
    u8 flags;
    u8 motionX0;
    u8 motionY0;
    u8 motionX1;
    u8 motionY1;
    u16 reserved6;
    u32 offsets[17];
} Hvqm4InterPacket;

void fn_801F40D8(Hvqm4VideoContext* context, const Hvqm4VideoInfo* info);
u32 fn_801F40FC(Hvqm4VideoContext* context);
void fn_801F4164(Hvqm4VideoContext* context, void* buffer);
void fn_801F4828(Hvqm4VideoContext* context, const Hvqm4IntraPacket* packet, u8* output);
void fn_801F4C7C(Hvqm4VideoContext* context, const Hvqm4InterPacket* packet,
                 u8* output, const u8* reference);
void fn_801F4CA0(Hvqm4VideoContext* context, const Hvqm4InterPacket* packet,
                 u8* output, const u8* reference0, const u8* reference1);

#endif
