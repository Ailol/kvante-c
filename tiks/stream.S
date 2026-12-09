.text
.globl KvTikStream
KvTikStream:
    test %rcx,%rcx
    jz .invalid
    mov %rcx,%r8
    xor %eax,%eax
    mov %rax,40(%r8)
    mov %rax,48(%r8)
    mov %rax,56(%r8)
    mov 32(%r8),%r9
    test %r9,%r9
    jz .return
    mov 8(%r8),%rax
    test %rax,%rax
    jz .invalid
    mov 24(%r8),%rdx
    test %rdx,%rdx
    jle .invalid
    mov 16(%r8),%r10
    test %r10,%r10
    js .invalid
    add %r10,%rax
    jc .invalid
    cmp %r8,%rax
    jbe .separate
    lea 64(%r8),%r11
    cmp %r11,8(%r8)
    jb .invalid
.separate:
    push %rdi
    push %rsi
    mov 0(%r8),%rdi
    mov 8(%r8),%rsi
.loop:
    test %r10,%r10
    jz .capacity
    mov 24(%r8),%rdx
    cmp %r10,%rdx
    cmova %r10,%rdx
    xor %eax,%eax
    syscall
    test %rax,%rax
    js .error
    jz .eof
    add %rax,%rsi
    sub %rax,%r10
    add %rax,40(%r8)
    incq 48(%r8)
    dec %r9
    jnz .loop
    xor %eax,%eax
    jmp .done
.eof:
    mov $1,%eax
    jmp .done
.capacity:
    mov $3,%eax
    jmp .done
.error:
    neg %rax
    mov %rax,56(%r8)
    mov $4,%eax
.done:
    pop %rsi
    pop %rdi
.return:
    ret
.invalid:
    mov $2,%eax
    ret
