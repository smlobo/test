// start.S: a minimal crt0 for AArch64 Linux, with no libc
//
// The kernel enters _start with:
//   [sp]       argc
//   [sp+8]     argv[0] ... argv[argc-1], NULL
//   then       envp[0] ... NULL, then the auxv
// It has already mapped the segments and zeroed .bss.

    .text
    .globl  _start
    .type   _start, %function
_start:
    mov     x29, #0                 // end of the frame-pointer chain (bt stops here)
    mov     x30, #0                 // no return address
    ldr     x0, [sp]                // x0 = argc
    add     x1, sp, #8              // x1 = argv
    add     x2, x1, x0, lsl #3      // x2 = argv + argc
    add     x2, x2, #8              //      + 1 (skip the NULL) = envp
    bl      main                    // w0 = main's return value

    mov     x8, #93                 // __NR_exit (exit_group is 94)
    svc     #0                      // exit(w0): the kernel keeps only w0 & 0xff
    .size   _start, . - _start
