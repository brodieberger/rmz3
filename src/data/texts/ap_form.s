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
	.string "Your basic form.$"

.global gApFormInfoEnergy
gApFormInfoEnergy:
	.string "Drops increased,\n"
	.string "2 shots on screen,\n"
	.string "slower combo.$"

.global gApFormInfoErase
gApFormInfoErase:
	.string "Saber and thrown\n"
	.string "Shield Boomerang\n"
	.string "erase bullets.$"

.global gApFormInfoDefense
gApFormInfoDefense:
	.string "Take less damage\n"
	.string "with no knockback.$"

.global gApFormInfoRise
gApFormInfoRise:
	.string "3rd Saber slash\n"
	.string "does more damage\n"
	.string "and is faster.$"

.global gApFormInfoPower
gApFormInfoPower:
	.string "Combo replaced\n"
	.string "with one slower,\n"
	.string "powerful slash.$"

.global gApFormInfoActive
gApFormInfoActive:
	.string "Jumping and\n"
	.string "dashing Saber\n"
	.string "attacks spin.$"

.global gApFormInfoX
gApFormInfoX:
	.string "Stronger Buster,\n"
	.string "4 shots on screen.$"

.global gApFormInfoProto
gApFormInfoProto:
	.string "Only the Shield\n"
	.string "Boomerang can be\n"
	.string "charged.$"

.global gApFormInfoUltimate
gApFormInfoUltimate:
	.string "Do charged attacks\n"
	.string "with button\n"
	.string "commands.$"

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
