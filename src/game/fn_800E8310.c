#include "movie.h"


void fn_800E8310(MovieHandle* handle) {
    if (fn_800E8A94(handle->decoder)) {
        handle->flags |= 1;
    }
}
