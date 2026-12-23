#include "game.h"
extern const char lbl_801F6ED8[];
void DVDInit(void);
void fn_8000A8D8(void);
void fn_8000C078(void);
void* DVDGetFSTLocation(void);
void OSReport(const char* fmt, ...);
void fn_8000A898(void) {
    DVDInit();
    fn_8000A8D8();
    fn_8000C078();
    OSReport(lbl_801F6ED8, DVDGetFSTLocation());
}
