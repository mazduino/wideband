.syntax unified
#if !defined(__ARM_ARCH_6M__)
.cpu    cortex-m3
#endif
.thumb
.align  2

.type HardFault_Handler, %function
.type UsageFault_Handler, %function
.type MemManage_Handler, %function

#if defined(__ARM_ARCH_6M__)
// ARMv6-M (Cortex-M0) has no IT blocks, no tst with an immediate and a short
// branch range: a Thumb-2 handler would fault again and lock the core up.
.macro FAULT_ENTRY handler
	movs R0, #4
	mov R1, LR
	tst R0, R1
	beq 1f
	mrs R0, PSP
	b 2f
1:
	mrs R0, MSP
2:
	ldr R1, =\handler
	bx R1
.endm
#else
.macro FAULT_ENTRY handler
	tst LR, #4
	ite EQ
	mrseq R0, MSP
	mrsne R0, PSP
	b \handler
.endm
#endif

.global HardFault_Handler
.global BusFault_Handler
.thumb_func
HardFault_Handler:
.thumb_func
BusFault_Handler:
	FAULT_ENTRY HardFault_Handler_C

.global UsageFault_Handler
.thumb_func
UsageFault_Handler:
	FAULT_ENTRY UsageFault_Handler_C

.global MemManage_Handler
.thumb_func
MemManage_Handler:
	FAULT_ENTRY MemManage_Handler_C

.ltorg
