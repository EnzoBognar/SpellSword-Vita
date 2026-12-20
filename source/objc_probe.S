.syntax unified
.arm
.text
.global objc_probe_entry
.type objc_probe_entry,%function
objc_probe_entry:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 mov r1,lr
 bl objc_probe_log
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 push {r4,r5,r6,r7,r11,lr}
 ldr ip,=objc_probe_resume
 ldr pc,[ip]
.size objc_probe_entry,.-objc_probe_entry
.ltorg
