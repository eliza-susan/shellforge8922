git clone https://github.com/mit-pdos/xv6-riscv nanokernel && cd nanokernel
make qemu            # boots the kernel in QEMU; you land at a shell prompt "$"
# In another read: find where the first character is printed.
#   kernel/main.c    -> main() runs on the first CPU, calls consoleinit(), userinit()
#   kernel/console.c -> consputc() ultimately calls uartputc() -> writes a device register
# Edit kernel/main.c: after "printf("\nxv6 kernel is booting\n\n");" add your own banner line.
make clean && make qemu    # confirm your line prints. To quit QEMU: Ctrl-A then X
