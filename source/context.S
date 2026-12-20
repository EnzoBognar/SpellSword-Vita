 .syntax unified
 .arm
 .fpu neon
 .text
 .align 2
 .global ss_context_save
 .type ss_context_save,%function
ss_context_save:
 stmia r0, {r4-r11,sp,lr}
 add r2,r0,#40
 vstmia r2, {d8-d15}
 mov r0,#0
 bx lr
 .size ss_context_save,.-ss_context_save
 .global ss_context_restore
 .type ss_context_restore,%function
ss_context_restore:
 add r2,r0,#40
 vldmia r2, {d8-d15}
 ldmia r0, {r4-r11,sp,lr}
 cmp r1,#0
 moveq r1,#1
 mov r0,r1
 bx lr
 .size ss_context_restore,.-ss_context_restore
