// init_fini.c
#include <stdio.h>

static void pre(int argc, char **argv, char **envp) {   // glibc passes argc/argv/envp
    printf("preinit_array: argc=%d argv[0]=%s\n", argc, argv[0]);
}
__attribute__((section(".preinit_array"), used))
static void (*preinit_ptr)(int, char **, char **) = pre;

__attribute__((constructor(101)))
static void ctor_early(void) {
    puts("init_array: ctor(101)");
}
__attribute__((constructor))
static void ctor(int argc, char **argv, char **envp) {
    printf("init_array: ctor, argc=%d argv[0]=%s\n", argc, argv[0]);
}

static void by_hand(void) {
    puts("init_array: placed by hand");
}
__attribute__((section(".init_array"), used))
static void (*init_ptr)(void) = by_hand;

__attribute__((destructor))
static void dtor(void) {
    puts("fini_array: dtor");
}

int main(void) {
    puts("main");
    return 0;
}

