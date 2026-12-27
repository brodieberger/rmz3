.if AP

.balign 4
.section .rodata

@ Zero 2 forms, pause menu.
.global gApFormNameNormal
gApFormNameNormal:
	.string "NORMAL$"

.global gApFormNameEnergy
gApFormNameEnergy:
	.string "ENERGY FORM$"

.global gApFormNameErase
gApFormNameErase:
	.string "ERASE FORM$"

.global gApFormNameDefense
gApFormNameDefense:
	.string "DEFENSE FORM$"

.global gApFormNameRise
gApFormNameRise:
	.string "RISE FORM$"

.global gApFormNamePower
gApFormNamePower:
	.string "POWER FORM$"

.global gApFormNameActive
gApFormNameActive:
	.string "ACTIVE FORM$"

.global gApFormNameX
gApFormNameX:
	.string "X FORM$"

.global gApFormNameProto
gApFormNameProto:
	.string "PROTO FORM$"

.global gApFormNameUltimate
gApFormNameUltimate:
	.string "ULTIMATE FORM$"

.global gApFormNameLocked
gApFormNameLocked:
	.string "NOT FOUND$"

.global gApFormInfoNormal
gApFormInfoNormal:
	.string "{RED}NORMAL FORM{RED_END}\n"
	.string "Your basic form,\n"
	.string "Standard stats.$"

.global gApFormInfoEnergy
gApFormInfoEnergy:
	.string "{RED}ENERGY FORM{RED_END}\n"
	.string "Drops increased,\n"
	.string "2 shots on screen.$"

.global gApFormInfoErase
gApFormInfoErase:
	.string "{RED}ERASE FORM{RED_END}\n"
	.string "Saber/shield throw\n"
	.string "erases bullets.$"

.global gApFormInfoDefense
gApFormInfoDefense:
	.string "{RED}DEFENSE FORM{RED_END}\n"
	.string "Take less damage\n"
	.string "with no knockback.$"

.global gApFormInfoRise
gApFormInfoRise:
	.string "{RED}RISE FORM{RED_END}\n"
	.string "3rd Saber slash\n"
	.string "dmg+speed up.$"

.global gApFormInfoPower
gApFormInfoPower:
	.string "{RED}POWER FORM{RED_END}\n"
	.string "One slow, damaging\n"
	.string "Saber slash.$"

.global gApFormInfoActive
gApFormInfoActive:
	.string "{RED}ACTIVE FORM{RED_END}\n"
	.string "Jump/dashing Saber\n"
	.string "attacks spin.$"

.global gApFormInfoX
gApFormInfoX:
	.string "{RED}X FORM{RED_END}\n"
	.string "Stronger Buster,\n"
	.string "4 shots on screen.$"

.global gApFormInfoProto
gApFormInfoProto:
	.string "{RED}PROTO FORM{RED_END}\n"
	.string "Only sh. boomerang\n"
	.string "can be charged.$"

.global gApFormInfoUltimate
gApFormInfoUltimate:
	.string "{RED}ULTIMATE FORM{RED_END}\n"
	.string "Do charged attacks\n"
	.string "w/button commands.$"

.global gApFormInfoLocked
gApFormInfoLocked:
	.string "{RED}NOT FOUND{RED_END}$"

.global gApFormStatsNormal
gApFormStatsNormal:
	.string "ALL\nARMOR\nSPEED$"

.global gApFormStatsEnergy
gApFormStatsEnergy:
	.string "BUSTER\nSPEED\nCOMBO$"

.global gApFormStatsErase
gApFormStatsErase:
	.string "ARMOR\nCOMBO$"

.global gApFormStatsDefense
gApFormStatsDefense:
	.string "SABER\nSHIELD\nARMOR$"

.global gApFormStatsRise
gApFormStatsRise:
	.string "SPEED\nCOMBO$"

.global gApFormStatsPower
gApFormStatsPower:
	.string "SABER\nOTHER\nSPEED$"

.global gApFormStatsActive
gApFormStatsActive:
	.string "SPEED\nCOMBO$"

.global gApFormStatsX
gApFormStatsX:
	.string "BUSTER\nSPEED\nCOMBO$"

.global gApFormStatsProto
gApFormStatsProto:
	.string "ALL\nARMOR\nCOMBO$"

.global gApFormStatsUltimate
gApFormStatsUltimate:
	.string "ALL\nARMOR\nSPEED$"

.endif
