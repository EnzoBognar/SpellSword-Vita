.syntax unified
.arm
.text
.global dispatch_probe_entry
.type dispatch_probe_entry,%function
dispatch_probe_entry:
 push {r0-r3,r12,lr}
 mrs r12,cpsr
 ldr r0,=ak6_dispatch_classes
 ldr r1,[r0]
 cmp r1,#0
 beq 1f
 cmp r6,r1
 beq 1f
 ldr r1,[r0,#4]
 cmp r6,r1
 beq 1f
 ldr r1,[r0,#8]
 cmp r6,r1
 beq 1f
 ldr r1,[r0,#12]
 cmp r6,r1
 beq 1f
 ldr r1,[r0,#16]
 cmp r6,r1
 beq 1f
 ldr r1,[r0,#20]
 cmp r6,r1
 beq 1f
 ldr r1,[r0,#24]
 cmp r6,r1
 beq 1f
 msr APSR_nzcvq,r12
 pop {r0-r3,r12,lr}
 ldr r0,[r6,#16]
 ldr ip,=dispatch_probe_resume
 ldr pc,[ip]
1:
 msr APSR_nzcvq,r12
 vpush {d0-d7}
 mov r0,r5
 mov r1,r4
 mov r2,r6
 ldr r3,[sp,#108]
 bl dispatch_probe_log
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 ldr r0,[r6,#16]
 ldr ip,=dispatch_probe_resume
 ldr pc,[ip]
.ltorg

.global az_visit_entry
.type az_visit_entry,%function
az_visit_entry:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 bl az_visit_skip
 cmp r0,#0
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 bxne lr
 push {r4-r11,lr}
 ldr ip,=az_visit_resume
 ldr pc,[ip]
.ltorg

.macro BM_HOOK name,event,resume,regs:vararg
.global \name
.type \name,%function
\name:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 mov r1,#\event
 bl bm_event
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 push {\regs}
 ldr ip,=\resume
 ldr pc,[ip]
.ltorg
.endm
BM_HOOK bm_ready_entry,1,bm_ready_resume,r4-r7,r11,lr
BM_HOOK bm_next_entry,2,bm_next_resume,r4-r11,lr
BM_HOOK bm_resume_entry,3,bm_resume_resume,r4-r7,r11,lr

.global bq_resume_entry
.type bq_resume_entry,%function
bq_resume_entry:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 mov r1,#0
 bl bq_resume_event
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 push {r4-r11,lr}
 ldr ip,=bq_resume_resume
 ldr pc,[ip]
.ltorg

.global ag62_damage_entry
.type ag62_damage_entry,%function
ag62_damage_entry:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 mov r1,r2
 bl ag62_block_damage
 cmp r0,#0
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 movne r0,#0
 bxne lr
 push {r4-r11,lr}
 ldr ip,=ag62_damage_resume
 ldr pc,[ip]
.ltorg

.global ag63_timer_entry
.type ag63_timer_entry,%function
ag63_timer_entry:
 push {r0-r3,r12,lr}
 vpush {d0-d7}
 mov r0,r4
 mov r1,r5
 bl ag63_freeze_timer
 cmp r0,#0
 vpop {d0-d7}
 pop {r0-r3,r12,lr}
 ldrne ip,=ag63_timer_skip
 ldrne pc,[ip]
 mov r0,r5
 ldr ip,=ag63_timer_resume
 ldr pc,[ip]
.ltorg

.macro AK7_ORIG name
.global ak7_orig_\name
.type ak7_orig_\name,%function
ak7_orig_\name:
 push {r4-r11,lr}
 ldr ip,=ak7_resume_\name
 ldr pc,[ip]
.ltorg
.endm
AK7_ORIG death
AK7_ORIG explosion
AK7_ORIG deadfx
AK7_ORIG gem
AK7_ORIG part
AK7_ORIG sync
AK7_ORIG poison

AK7_ORIG spritefile
AK7_ORIG texture
AK7_ORIG runaction
AK7_ORIG addaction
AK7_ORIG actionupdate
AK7_ORIG addchild
AK7_ORIG quadinit
AK7_ORIG particleupdate
AK7_ORIG quaddealloc
AK7_ORIG particlefile
AK7_ORIG spritetexture

/* AK11: replay exact audited ARM push instruction. */
.global ak7_orig_removeaction
.type ak7_orig_removeaction,%function
ak7_orig_removeaction:
 .word 0xe92d49f0
 ldr ip,=ak7_resume_removeaction
 ldr pc,[ip]
.ltorg
.global ak7_orig_removealltarget
.type ak7_orig_removealltarget,%function
ak7_orig_removealltarget:
 .word 0xe92d4ff0
 ldr ip,=ak7_resume_removealltarget
 ldr pc,[ip]
.ltorg
.global ak7_orig_removeindex
.type ak7_orig_removeindex,%function
ak7_orig_removeindex:
 .word 0xe92d4ff0
 ldr ip,=ak7_resume_removeindex
 ldr pc,[ip]
.ltorg
.global ak7_orig_deletehash
.type ak7_orig_deletehash,%function
ak7_orig_deletehash:
 .word 0xe92d4ff0
 ldr ip,=ak7_resume_deletehash
 ldr pc,[ip]
.ltorg
.global ak7_orig_removechild
.type ak7_orig_removechild,%function
ak7_orig_removechild:
 .word 0xe92d4bf0
 ldr ip,=ak7_resume_removechild
 ldr pc,[ip]
.ltorg
.global ak7_orig_detachchild
.type ak7_orig_detachchild,%function
ak7_orig_detachchild:
 .word 0xe92d49f0
 ldr ip,=ak7_resume_detachchild
 ldr pc,[ip]
.ltorg
.global ak7_orig_cleanup
.type ak7_orig_cleanup,%function
ak7_orig_cleanup:
 .word 0xe92d4870
 ldr ip,=ak7_resume_cleanup
 ldr pc,[ip]
.ltorg
.global ak7_orig_nodedealloc
.type ak7_orig_nodedealloc,%function
ak7_orig_nodedealloc:
 .word 0xe92d4ff0
 ldr ip,=ak7_resume_nodedealloc
 ldr pc,[ip]
.ltorg
.global ak7_orig_sequenceupdate
.type ak7_orig_sequenceupdate,%function
ak7_orig_sequenceupdate:
 .word 0xe92d4ff0
 ldr ip,=ak7_resume_sequenceupdate
 ldr pc,[ip]
.ltorg
.global ak7_orig_callfuncexecute
.type ak7_orig_callfuncexecute,%function
ak7_orig_callfuncexecute:
 .word 0xe92d4870
 ldr ip,=ak7_resume_callfuncexecute
 ldr pc,[ip]
.ltorg

/* AK153 menu methods */
AK7_ORIG hatcell
AK7_ORIG amuletcell
AK7_ORIG ringcell
AK7_ORIG achievementrow
AK7_ORIG achievements
AK7_ORIG missions
AK7_ORIG amulettab
AK7_ORIG ringtab
