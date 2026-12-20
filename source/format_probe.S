.syntax unified
.arm
.text
.global format_probe_entry
.type format_probe_entry,%function
format_probe_entry:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 mov r1,r3
 mov r3,r0
 mov r0,r2
 mov r2,lr
 bl format_probe_log
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 ldr ip,=format_probe_resume
 ldr pc,[ip]
.global object_string_probe_entry
.type object_string_probe_entry,%function
object_string_probe_entry:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 mov r1,lr
 bl object_string_probe_log
 cmp r0,#0
 beq 1f
 str r0,[sp,#64]
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 bx lr
1:
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 push {r4,r5,r6,r11,lr}
 ldr ip,=object_string_probe_resume
 ldr pc,[ip]
.ltorg
