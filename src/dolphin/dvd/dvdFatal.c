#include "dolphin/dvd/dvdFatal.h"
#include "dolphin/gx/GXStruct.h"
#include "dolphin/os/OS.h"

static void (*FatalFunc)();

// The linker strips ShowMessage, but the game keeps its messages.
#pragma push
#pragma force_active on
const char* Japanese =
    "\n\n\nエラーが発生しました。\n\n"
    "本体のパワーボタンを押して電源をOFFにし、\n"
    "本体の取扱説明書の指示に従ってください。";

const char* English = 
    "\n\n\nAn error has occurred.\n"
    "Turn the power off and refer to the\n"
    "Nintendo GameCube Instruction Booklet\n"
    "for further instructions.";


// ShowMessage's colors stay in .sdata2 too. Unused static consts are dropped, so these are global.
const GXColor FatalBg = {0x00, 0x00, 0x00, 0x00};
const GXColor FatalFg = {0xFF, 0xFF, 0xFF, 0x00};
#pragma pop

// This SDK version has no European messages.
static void ShowMessage(void) {
    const char* message;
    GXColor bg = FatalBg;
    GXColor fg = FatalFg;

    if (OSGetFontEncode() == OS_FONT_ENCODE_SJIS) {
        message = Japanese;
    } else {
        message = English;
    }

    OSFatal(fg, bg, message);
}

int DVDSetAutoFatalMessaging(BOOL enable) {
    BOOL enabled;
    int prev;

    enabled = OSDisableInterrupts();

    prev = FatalFunc ? 1 : 0;
    FatalFunc = enable ? ShowMessage : NULL;

    OSRestoreInterrupts(enabled);
    return prev;
}

void __DVDPrintFatalMessage(void) {
    if (FatalFunc) {
        FatalFunc();
    }
}
