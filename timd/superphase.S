.text
.globl KvSuperphase
KvSuperphase:
    cmpq $6,16(%rcx)
    ja .invalid
    cmpq $3,24(%rcx)
    ja .invalid
    push %rbx
    push %rsi
    push %rdi
    push %r12
    push %r13
    push %r14
    push %r15
    mov 0(%rcx),%r8
    mov 8(%rcx),%r9
    mov 16(%rcx),%rdi
    mov 24(%rcx),%rax
    lea .directions(%rip),%rdx
    imul $24,%rax,%rax
    add %rax,%rdx
    mov 0(%rdx),%rsi
    mov 8(%rdx),%r12
    mov 16(%rdx),%r13
    mov %edi,%ecx
    xor %r10d,%r10d
    mov $36,%r14d
.z:
    mov $36,%r15d
.y:
    mov %rsi,%r11
    mov $36,%ebx
.x:
    movzbl (%r8,%r10),%eax
    mov %eax,%edx
    shr $1,%eax
    imul $129,%eax,%eax
    shr %cl,%eax
    and $127,%eax
    add %eax,%eax
    and $1,%edx
    or %edx,%eax
    mov %al,(%r9,%r11)
    inc %r10
    add %r12,%r11
    dec %ebx
    jnz .x
    add %r13,%rsi
    dec %r15d
    jnz .y
    mov %r13,%rax
    imul $36,%rax,%rax
    sub %rax,%rsi
    add $1296,%rsi
    dec %r14d
    jnz .z
    pop %r15
    pop %r14
    pop %r13
    pop %r12
    pop %rdi
    pop %rsi
    pop %rbx
    xor %eax,%eax
    ret
.invalid:
    mov $1,%eax
    ret
.p2align 3
.directions:
    .quad 0,1,36
    .quad 35,36,-1
    .quad 1295,-1,-36
    .quad 1260,-36,1
