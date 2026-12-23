#include "movie.h"

void fn_800E886C(s32 result, MovieReader* reader);
int DVDReadAsyncPrio(void* file, void* buffer, s32 length, s32 offset,
    void (*callback)(s32 result, MovieReader* reader), s32 priority);
void OSReport(const char* format, ...);

/* Register bindings reproduce ProDG allocation; original spelling is unknown. */
int fn_800E87B4(MovieReader* reader) {
    register int length __asm__("r10");
    void* buffer;
    register MovieReadBlock* blocks __asm__("r7");
    u32 offset;
    register u32 fileLength __asm__("r8");
    register u32 rounded __asm__("r0");
    if (!(reader->flags & 1)) goto failure;
    if (reader->flags & 2) goto failure;
    blocks = reader->blocks;
    offset = reader->fillIndex * 16;
    if (((MovieReadBlock*)((u32)blocks + offset))->flags & 1) goto failure;
    length = reader->blockSize;
    buffer = *(void**)((u32)blocks + offset);
    fileLength = reader->fileLength;
    if (length + reader->readPosition > fileLength) {
        length = fileLength - reader->readPosition;
        rounded = length + 31;
        length = rounded & ~31;
    }
    reader->readLength = length;
    if (DVDReadAsyncPrio(reader, buffer, length, reader->readPosition, fn_800E886C, 2)) goto success;
    OSReport("MvplSeqReadCrnt() Error !\n");
failure:
    return 0;
success:
    return 1;
}
