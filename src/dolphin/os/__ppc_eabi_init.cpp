// __init_user and __init_cpp of the SDK's __ppc_eabi_init.cpp (0x801C46C4, 0x801C46E4).
// Adapted from zeldaret/tww (CC0). That file also has _ExitProcess; this game's DOL does not contain it.

#ifdef __cplusplus
extern "C" {
#endif

void __init_user(void);
void __init_cpp(void);

typedef void (*voidfunctionptr)(void); // pointer to function returning void
extern voidfunctionptr lbl_80257C90[]; // the constructor table (_ctors in the SDK)

void __init_user(void) {
    __init_cpp();
}

#pragma peephole off
void __init_cpp(void) {
    // call static initializers
    voidfunctionptr* constructor;
    for (constructor = lbl_80257C90; *constructor; constructor++) {
        (*constructor)();
    }
}
#pragma peephole reset

#ifdef __cplusplus
}
#endif
