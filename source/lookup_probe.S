.syntax unified
.arm
.text
.global lookup_miss_entry
.type lookup_miss_entry,%function
lookup_miss_entry:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 ldr r3,[sp,#64+24+20]
 bl lookup_miss_log
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 ldr r0,=0x003df490
 ldr ip,=lookup_miss_resume
 ldr pc,[ip]
.size lookup_miss_entry,.-lookup_miss_entry
.ltorg
