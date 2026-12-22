// The native unlimited flag is also part of the saved profile. Supply its
// value only at local gameplay reads. Never set it in memory or in a save.
// Each reader stands in for one MOVZX. Preserve flags and all other registers,
// including the source when the destination is a different register.
#define COIN_READER(name, address, dest) \
    __asm__(".text\n.globl coins_" #name "\ncoins_" #name ":\n" \
        "pushfq\n" \
        "cmpl $2, pronto(%rip)\n jne 1f\n" \
        "cmpl $0, saldo_normal(%rip)\n jne 1f\n" \
        "cmpl $2, 0x3038bdc\n jae 1f\n" /* online room */ \
        "cmpb $0, 0x466e530\n je 1f\n" /* no active profile */ \
        "movl $1, %" #dest "\n" \
        "popfq\n retq\n" \
        "1: movzbl " address ", %" #dest "\n" \
        "popfq\n retq\n")
#define PROFILE_READER(src, dest) COIN_READER(src##_##dest, "0x79cb(%" #src ")", dest)
PROFILE_READER(rax, edx);
PROFILE_READER(rax, eax);
PROFILE_READER(rdx, r8d);
PROFILE_READER(rdx, ecx);
PROFILE_READER(rcx, r8d);
PROFILE_READER(r10, eax);
PROFILE_READER(r8, r10d);
PROFILE_READER(r8, edx);
PROFILE_READER(r9, r9d);
COIN_READER(direct_r9d, "0x466bc83", r9d);
#undef PROFILE_READER
#undef COIN_READER
