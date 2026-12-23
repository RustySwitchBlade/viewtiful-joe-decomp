#include "movie.h"
#include "hvqm4_video.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800E7ADC(MovieHandle *handle)
{
    Hvqm4VideoContext *video = (Hvqm4VideoContext *)((u8 *)handle + 0x78);
    u32 size;
    u32 width;
    u32 height;
    u32 frameSize;
    s32 i;
    void *(*alloc)(u32);

    handle->buffer88 = lbl_803381DC(AT(u32, handle, 0x34));
    fn_801F40D8(video, (Hvqm4VideoInfo *)((u8 *)handle + 0x40));
    handle->buffer84 = lbl_803381DC(fn_801F40FC(video));
    fn_801F4164(video, handle->buffer84);
    width = video->width;
    alloc = lbl_803381DC;
    handle->width = width;
    height = video->height;
    handle->height = height;
    size = width * height + (width >> 1) * (height >> 1) * 2;
    AT(u32, handle, 0x90) = size;
    frameSize = ((size + 31) >> 5) << 5;
    handle->buffer98 = alloc(frameSize * 3);
    for (i = 0; i < 3; i++) {
        handle->videoFrames[i].frame = -1;
        handle->videoFrames[i].buffer = (u8 *)handle->buffer98 + i * frameSize;
    }
    AT(u8, handle, 0x94) = 0;
    AT(u8, handle, 0x95) = 1;
    AT(u8, handle, 0x96) = 2;
}
