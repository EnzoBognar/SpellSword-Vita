.syntax unified
.arm
.text
.global run_trace_0
.type run_trace_0, %function
run_trace_0:
 push {r0-r3,r4,lr}
 vpush {d0-d7}
 mov r0, #0
 mov r1, #0
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 ldmia sp, {r0-r3}
 ldr ip, =run_trace_targets+0
 ldr ip, [ip]
 blx ip
 push {r0-r3}
 vpush {d0-d7}
 mov r0, #0
 mov r1, #1
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 pop {r0-r3}
 add sp, sp, #16
 pop {r4,pc}
.size run_trace_0, .-run_trace_0
.global run_trace_1
.type run_trace_1, %function
run_trace_1:
 push {r0-r3,r4,lr}
 vpush {d0-d7}
 mov r0, #1
 mov r1, #0
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 ldmia sp, {r0-r3}
 ldr ip, =run_trace_targets+4
 ldr ip, [ip]
 blx ip
 push {r0-r3}
 vpush {d0-d7}
 mov r0, #1
 mov r1, #1
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 pop {r0-r3}
 add sp, sp, #16
 pop {r4,pc}
.size run_trace_1, .-run_trace_1
.global run_trace_2
.type run_trace_2, %function
run_trace_2:
 push {r0-r3,r4,lr}
 vpush {d0-d7}
 mov r0, #2
 mov r1, #0
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 ldmia sp, {r0-r3}
 ldr ip, =run_trace_targets+8
 ldr ip, [ip]
 blx ip
 push {r0-r3}
 vpush {d0-d7}
 mov r0, #2
 mov r1, #1
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 pop {r0-r3}
 add sp, sp, #16
 pop {r4,pc}
.size run_trace_2, .-run_trace_2
.global run_trace_3
.type run_trace_3, %function
run_trace_3:
 push {r0-r3,r4,lr}
 vpush {d0-d7}
 mov r0, #3
 mov r1, #0
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 ldmia sp, {r0-r3}
 mov ip, r2
 blx ip
 push {r0-r3}
 vpush {d0-d7}
 mov r0, #3
 mov r1, #1
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 pop {r0-r3}
 add sp, sp, #16
 pop {r4,pc}
.size run_trace_3, .-run_trace_3
.global run_trace_4
.type run_trace_4, %function
run_trace_4:
 push {r0-r3,r4,lr}
 vpush {d0-d7}
 mov r0, #4
 mov r1, #0
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 ldmia sp, {r0-r3}
 ldr ip, =run_trace_targets+16
 ldr ip, [ip]
 blx ip
 push {r0-r3}
 vpush {d0-d7}
 mov r0, #4
 mov r1, #1
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 pop {r0-r3}
 add sp, sp, #16
 pop {r4,pc}
.size run_trace_4, .-run_trace_4
.global run_trace_5
.type run_trace_5, %function
run_trace_5:
 push {r0-r3,r4,lr}
 vpush {d0-d7}
 mov r0, #5
 mov r1, #0
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 ldmia sp, {r0-r3}
 mov ip, r2
 blx ip
 push {r0-r3}
 vpush {d0-d7}
 mov r0, #5
 mov r1, #1
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 pop {r0-r3}
 add sp, sp, #16
 pop {r4,pc}
.size run_trace_5, .-run_trace_5
.global run_trace_6
.type run_trace_6, %function
run_trace_6:
 push {r0-r3,r4,lr}
 vpush {d0-d7}
 mov r0, #6
 mov r1, #0
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 ldmia sp, {r0-r3}
 ldr ip, =run_trace_targets+24
 ldr ip, [ip]
 blx ip
 push {r0-r3}
 vpush {d0-d7}
 mov r0, #6
 mov r1, #1
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 pop {r0-r3}
 add sp, sp, #16
 pop {r4,pc}
.size run_trace_6, .-run_trace_6
.global run_trace_7
.type run_trace_7, %function
run_trace_7:
 push {r0-r3,r4,lr}
 vpush {d0-d7}
 mov r0, #7
 mov r1, #0
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 ldmia sp, {r0-r3}
 ldr ip, =run_trace_targets+28
 ldr ip, [ip]
 blx ip
 push {r0-r3}
 vpush {d0-d7}
 mov r0, #7
 mov r1, #1
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 pop {r0-r3}
 add sp, sp, #16
 pop {r4,pc}
.size run_trace_7, .-run_trace_7
.global run_trace_8
.type run_trace_8, %function
run_trace_8:
 push {r0-r3,r4,lr}
 vpush {d0-d7}
 mov r0, #8
 mov r1, #0
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 ldmia sp, {r0-r3}
 ldr ip, =run_trace_targets+32
 ldr ip, [ip]
 blx ip
 push {r0-r3}
 vpush {d0-d7}
 mov r0, #8
 mov r1, #1
 ldr r2, [sp,#64]
 ldr r3, [sp,#68]
 bl run_trace_log
 vpop {d0-d7}
 pop {r0-r3}
 add sp, sp, #16
 pop {r4,pc}
.size run_trace_8, .-run_trace_8
.ltorg
