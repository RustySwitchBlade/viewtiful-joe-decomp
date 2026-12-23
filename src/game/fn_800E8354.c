#include "movie.h"


void fn_800E8354(MovieHandle* handle) {
    handle->flags &= 0xFFFFFFFD;
    fn_800E89A0(handle->decoder);
    handle->state = 2;
}
