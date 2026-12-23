#include "movie.h"

u32 fn_800E8A94(MovieReader* reader) {
    return (reader->flags ^ 1) & 1;
}
