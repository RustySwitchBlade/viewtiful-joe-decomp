#include "game.h"

s32 fn_8000B460(const char *path, s32 *size);
s32 fn_8000B4BC(const char *path, void *buffer, s32 value50, s32 value54, u32 value8C, u32 value68, s32 unused);
s32 fn_8000B844(u32 index, u32 *out0, u32 *out1, u32 *out2);
void fn_8000BA48(void);
void fn_800C2610(s16 x, s16 y, s32 c, s8 d, const char *format, ...);
void fn_800E3330(s32 frames);

/* Queues a file with fn_8000B4BC. For modes 0, 0x4000 and 0x8000 it returns that call's result; for every other mode it
   waits until fn_8000B844 returns 1, printing the path every frame, and returns the file's length rounded up to 32. */
s32 fn_8000A99C(const char *path, void *buffer, s32 value50, u32 flags)
{
    s32 size;
    s32 handle;
    u32 value8C = flags & 0xFF;

    switch (flags & 0xC100) {
    case 0x100:
    default:
        handle = fn_8000B4BC(path, buffer, value50, 0, value8C, 0, 0);
        while (fn_8000B844(handle, 0, 0, 0) != 1) {
            fn_800C2610(0, 400, 0, 0, "%08x", lbl_803381B0->unk584);
            fn_800C2610(0, 430, 0, 0, "M:[%s]\n", path);
            fn_8000BA48();
            fn_800E3330(1);
        }
        break;
    case 0x4100:
        handle = fn_8000B4BC(path, buffer, value50, 0, value8C, 1, 0);
        while (fn_8000B844(handle, 0, 0, 0) != 1) {
            fn_800C2610(0, 400, 0, 0, "%08x", lbl_803381B0->unk584);
            fn_800C2610(0, 430, 0, 0, "A:[%s]\n", path);
            fn_8000BA48();
            fn_800E3330(1);
        }
        break;
    case 0x8100:
        handle = fn_8000B4BC(path, buffer, value50, 0, value8C, 0x100, 0);
        while (fn_8000B844(handle, 0, 0, 0) != 1) {
            fn_800C2610(0, 400, 0, 0, "%08x", lbl_803381B0->unk584);
            fn_800C2610(0, 430, 0, 0, "AA:[%s]\n", path);
            fn_8000BA48();
            fn_800E3330(1);
        }
        break;
    case 0:
        return fn_8000B4BC(path, buffer, value50, 0, value8C, 0, 0);
    case 0x8000:
        return fn_8000B4BC(path, buffer, value50, 0, value8C, 0x100, 0);
    case 0x4000:
        return fn_8000B4BC(path, buffer, value50, 0, value8C, 1, 0);
    }
    /* As in the original, size stays unset if the file does not exist. */
    fn_8000B460(path, &size);
    return (size + 31) & ~31;
}
