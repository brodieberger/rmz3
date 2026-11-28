.if AP

.balign 4
.section .rodata

@ The congratulations screen after the ending

.global gApCongratsTitle
gApCongratsTitle:
	.string "{RED}CONGRATULATIONS!{RED_END}$"

.global gApCongratsPlayTime
gApCongratsPlayTime:
	.string "Play time$"

.global gApCongratsChecks
gApCongratsChecks:
	.string "Checks found$"

.global gApCongratsItems
gApCongratsItems:
	.string "Items received$"

.global gApCongratsDisks
gApCongratsDisks:
	.string "Disks$"

.global gApCongratsStages
gApCongratsStages:
	.string "Stages cleared$"

.global gApCongratsDeaths
gApCongratsDeaths:
	.string "Deaths$"

.endif
