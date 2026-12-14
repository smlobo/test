// nostdlib.c: main for start.S (no libc: system calls by hand)
//
// Build (Linux, AArch64):
//   clang -g -O1 -nostdlib -static -fno-stack-protector start.S nostdlib.c -o nostdlib
//   ./nostdlib; echo $?        # 42

int initialized = 40;   // .data: the kernel maps it from the file
int zeroed;             // .bss:  the kernel zero-fills it (no crt0 loop needed)

static long sys_write(long fd, const void *buf, unsigned long len) {
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)buf;
    register long x2 __asm__("x2") = len;
    register long x8 __asm__("x8") = 64;            // __NR_write
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
    return x0;
}

static const char msg[] = "hello from main, no libc\n";

int main(int argc, char **argv, char **envp) {
    (void)argv; (void)envp;
    sys_write(1, msg, sizeof msg - 1);
    return initialized + zeroed + argc + 1;          // 40 + 0 + 1 + 1 = 42
}
