.syntax unified
.arm
.text
.global category_probe_entry
.type category_probe_entry,%function
category_probe_entry:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 bl category_probe_log
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 push {r4,r5,r6,r7,r8,r11,lr}
 ldr ip,=category_probe_resume
 ldr pc,[ip]
.size category_probe_entry,.-category_probe_entry
.ltorg
