.syntax unified
.arm
.text
 .global image_probe_data
.type image_probe_data,%function
image_probe_data:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 sub sp,sp,#8
 str lr,[sp]
 mov r3,r2
 mov r2,r1
 mov r1,r0
 mov r0,#0
 bl image_probe_log
 add sp,sp,#8
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 push {r4-r8,r11,lr}
 ldr ip,=image_resume_data
 ldr pc,[ip]
.size image_probe_data,.-image_probe_data
 .global image_probe_file
.type image_probe_file,%function
image_probe_file:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 sub sp,sp,#8
 str lr,[sp]
 mov r3,r2
 mov r2,r1
 mov r1,r0
 mov r0,#1
 bl image_probe_log
 add sp,sp,#8
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 push {r4-r8,r11,lr}
 ldr ip,=image_resume_file
 ldr pc,[ip]
.size image_probe_file,.-image_probe_file
 .global image_probe_decode
.type image_probe_decode,%function
image_probe_decode:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 sub sp,sp,#8
 str lr,[sp]
 mov r3,r2
 mov r2,r1
 mov r1,r0
 mov r0,#2
 bl image_probe_log
 add sp,sp,#8
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 push {r4-r11,lr}
 ldr ip,=image_resume_decode
 ldr pc,[ip]
.size image_probe_decode,.-image_probe_decode
.ltorg

.global image_end_data
.type image_end_data,%function
image_end_data:
 push {r0-r3,lr}
 vpush {d0-d7}
 mov r1,r0
 mov r0,#0
 bl image_end_log
 vpop {d0-d7}
 pop {r0-r3,lr}
 pop {r4-r8,r11,pc}
.size image_end_data,.-image_end_data

.global image_end_file
.type image_end_file,%function
image_end_file:
 push {r0-r3,lr}
 vpush {d0-d7}
 mov r1,r0
 mov r0,#1
 bl image_end_log
 vpop {d0-d7}
 pop {r0-r3,lr}
 pop {r4-r8,r11,pc}
.size image_end_file,.-image_end_file

.global image_end_decode
.type image_end_decode,%function
image_end_decode:
 push {r0-r3,lr}
 vpush {d0-d7}
 mov r1,r0
 mov r0,#2
 bl image_end_log
 vpop {d0-d7}
 pop {r0-r3,lr}
 pop {r4-r11,pc}
.size image_end_decode,.-image_end_decode
