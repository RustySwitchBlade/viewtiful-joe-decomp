#include "movie.h"

void *memcpy();

/* Copies length bytes from the reader's blocks to destination and returns length; returns 0 without copying if the
   filled blocks hold less. */
int fn_800E8AF4(MovieReader *reader, void *destination, u32 length) {
    MovieReadBlock *block;
    u32 i;
    u32 index;
    u32 size;
    u32 left;
    u8 *source;
    u8 *out;

    index = reader->consumedIndex;
    size = 0;
    for (i = 0; i < reader->blockCount; i++) {
        block = &reader->blocks[index];
        if (!(block->flags & 1)) {
            break;
        }
        if (block->flags & 2) {
            break;
        }
        size += reader->blockSize - block->offset;
        if (size >= length) {
            break;
        }
        index = (index + 1) % reader->blockCount;
    }
    if (size < length) {
        return 0;
    }
    out = destination;
    index = reader->consumedIndex;
    left = length;
    for (i = 0; i < reader->blockCount; i++) {
        block = &reader->blocks[index];
        size = reader->blockSize - block->offset;
        source = (u8 *)block->buffer + block->offset;
        if (size > left) {
            size = left;
        }
        memcpy(out, source, size);
        block->offset += size;
        if (block->offset == reader->blockSize) {
            block->flags |= 2;
            reader->consumedIndex = (index + 1) % reader->blockCount;
        }
        out += size;
        left -= size;
        if (left == 0) {
            break;
        }
        index = (index + 1) % reader->blockCount;
    }
    return length;
}
