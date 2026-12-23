#include "movie.h"

int DVDCancelAsync(void* file, void (*callback)(s32 result, MovieReader* reader));

int fn_800E89A0(MovieReader* reader) {
    int result;
    if (!(reader->flags & 1)) return 0;
    if (reader->flags & 2) return 0;
    if (DVDCancelAsync(reader, fn_800E8A10) == 0) {
        result = 0;
    } else {
        reader->flags |= 2;
        result = 1;
    }
    return result;
}
