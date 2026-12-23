#include "movie.h"

int DVDConvertPathToEntrynum(const char* path);
void* memset(void* ptr, int value, u32 size);

MovieReader* fn_800E858C(const char* path, int blockSize, int blockCount) {
    int entry;
    int bytes;
    u32 i;
    u32 offset;
    MovieReader* reader;
    MovieReadBlock* block;
    entry = DVDConvertPathToEntrynum(path);
    if (entry == -1) return 0;
    reader = lbl_803381DC(0x6C);
    memset(reader, 0, 0x6C);
    if (!blockSize) blockSize = 0x8000;
    if (!blockCount) blockCount = 8;
    bytes = blockCount * 0x10;
    reader->entry = entry;
    reader->blockCount = blockCount;
    reader->blockSize = blockSize;
    reader->blocks = lbl_803381DC(bytes);
    reader->buffer = lbl_803381DC(blockSize * blockCount);
    memset(reader->blocks, 0, bytes);
    block = reader->blocks;
    i = 0;
    if (i < (u32)blockCount) {
        offset = 0;
        do {
            block->buffer = (u8*)reader->buffer + offset;
            offset += blockSize;
            block++;
            i++;
        } while (i < (u32)blockCount);
    }
    return reader;
}
