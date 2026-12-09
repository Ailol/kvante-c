.text
.globl KvTimd
KvTimd:
    cmpq $1, 56(%rcx)
    ja .invalid
    push %rbx
    push %rsi
    push %rdi
    push %r12
    push %r13
    mov 0(%rcx), %r8
    mov (%r8), %r8
    mov (%r8), %r8
    mov (%r8), %r8
    mov (%r8), %r8
    mov (%r8), %r8
    mov (%r8), %r8
    mov (%r8), %r8
    mov 8(%rcx), %r9
    mov 16(%rcx), %r10
    mov 24(%rcx), %r11
    mov 32(%rcx), %rbx
    mov 40(%rcx), %rsi
    mov 48(%rcx), %rdi
    mov 56(%rcx), %r12
    neg %r12
    xor %edx, %edx
.loop:
    mov (%r8,%rdx,8), %rax
    mov (%r9,%rdx,8), %r13
    xor %rax, %r13
    and (%r10,%rdx,8), %r13
    and (%r11,%rdx,8), %r13
    and (%rbx,%rdx,8), %r13
    and (%rsi,%rdx,8), %r13
    and %r12, %r13
    mov %r13, (%rdi,%rdx,8)
    xor %r13, %rax
    mov %rax, (%r8,%rdx,8)
    inc %rdx
    cmp $64, %rdx
    jb .loop
    pop %r13
    pop %r12
    pop %rdi
    pop %rsi
    pop %rbx
    xor %eax, %eax
    ret
.invalid:
    mov $1, %eax
    ret
