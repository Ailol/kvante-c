.intel_syntax noprefix
.text
.global KvJamFuse
KvJamFuse:
 push rbx
 push rsi
 push rdi
 push r12
 push r13
 push r14
 push r15
 mov rbx,rcx
 xor r12d,r12d
.Lgroup:
 mov r8,[rbx]
 mov r9,[rbx+8]
 mov rsi,[rbx+16]
 mov r10,[rbx+40]
 mov r15,r12
 and r15d,31
 shr r15d,1
 xor r13d,r13d
.Lrow:
 mov rdi,[rbx+24]
 vxorpd ymm0,ymm0,ymm0
 vxorpd ymm1,ymm1,ymm1
 mov r14d,128
.Lhorizontal:
 mov edx,[rsi]
 add rdx,r15
 movzx eax,byte ptr [r8+rdx]
 cmp r12d,32
 jb .Lbase
 movzx ecx,byte ptr [r9+rdx]
 xor eax,ecx
.Lbase:
 test r12b,1
 jz .Llow
 shr eax,4
.Llow:
 vmovd xmm2,eax
 vpbroadcastq ymm2,xmm2
 vpand ymm2,ymm2,[rip+.Lbits]
 vpcmpeqq ymm2,ymm2,[rip+.Lzero]
 vpand ymm2,ymm2,[rip+.Lsign]
 vbroadcastsd ymm3,[rdi]
 vxorpd ymm3,ymm3,ymm2
 vaddpd ymm0,ymm0,ymm3
 vbroadcastsd ymm3,[rdi+8]
 vxorpd ymm3,ymm3,ymm2
 vaddpd ymm1,ymm1,ymm3
 add rsi,4
 add rdi,16
 dec r14d
 jnz .Lhorizontal
 vmovupd [r10],ymm0
 vmovupd [r10+32],ymm1
 add r10,64
 inc r13d
 cmp r13d,128
 jb .Lrow
 mov rdi,[rbx+32]
 xor r13d,r13d
.Lverticalrow:
 mov r10,[rbx+40]
 vxorpd ymm0,ymm0,ymm0
 vxorpd ymm1,ymm1,ymm1
 mov r14d,128
.Lvertical:
 vbroadcastsd ymm4,[rdi]
 vbroadcastsd ymm5,[rdi+8]
 vmulpd ymm2,ymm4,[r10]
 vmulpd ymm3,ymm5,[r10+32]
 vsubpd ymm2,ymm2,ymm3
 vaddpd ymm0,ymm0,ymm2
 vmulpd ymm2,ymm4,[r10+32]
 vmulpd ymm3,ymm5,[r10]
 vaddpd ymm2,ymm2,ymm3
 vaddpd ymm1,ymm1,ymm2
 add r10,64
 add rdi,16
 dec r14d
 jnz .Lvertical
 mov edx,r13d
 shl edx,11
 mov eax,r12d
 shl eax,5
 add edx,eax
 mov rax,[rbx+48]
 test rax,rax
 jz .Lnoscore
 vmovupd [rax+rdx],ymm0
 mov rax,[rbx+56]
 vmovupd [rax+rdx],ymm1
.Lnoscore:
 vandpd ymm2,ymm0,[rip+.Labs]
 vbroadcastsd ymm3,[rbx+112]
 vcmppd ymm2,ymm2,ymm3,30
 vmovmskpd r8d,ymm2
 vxorpd ymm3,ymm3,ymm3
 vcmppd ymm0,ymm0,ymm3,30
 vmovmskpd r9d,ymm0
 and r9d,r8d
 mov edx,r13d
 shl edx,5
 mov eax,r12d
 shr eax,1
 add edx,eax
 test r12b,1
 jz .Lpack
 shl r8d,4
 shl r9d,4
.Lpack:
 mov rax,[rbx+104]
 or byte ptr [rax+rdx],r8b
 mov rax,[rbx+120]
 or byte ptr [rax+rdx],r9b
 mov rax,[rbx+64]
 movzx ecx,byte ptr [rax+rdx]
 mov rax,[rbx+72]
 and r8b,byte ptr [rax+rdx]
 mov rax,[rbx+80]
 and r8b,byte ptr [rax+rdx]
 xor r9b,cl
 and r9b,r8b
 mov rax,[rbx+96]
 or byte ptr [rax+rdx],r9b
 mov rax,[rbx+88]
 xor byte ptr [rax+rdx],r9b
 inc r13d
 cmp r13d,36
 jb .Lverticalrow
 inc r12d
 cmp r12d,64
 jb .Lgroup
 vzeroupper
 pop r15
 pop r14
 pop r13
 pop r12
 pop rdi
 pop rsi
 pop rbx
 ret
.p2align 5
.Lbits: .quad 1,2,4,8
.Lzero: .quad 0,0,0,0
.Lsign: .quad 0x8000000000000000,0x8000000000000000,0x8000000000000000,0x8000000000000000
.Labs: .quad 0x7fffffffffffffff,0x7fffffffffffffff,0x7fffffffffffffff,0x7fffffffffffffff
