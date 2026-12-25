/* Pickup locations with the metatile coordinates they spawn at. */
#include "ap.h"
#include "constants/stage_id.h"

#if AP

const struct ApPickupPlace gApPickupPlaces[AP_PICKUP_PLACE_COUNT] = {
    {STAGE_OCEAN, 30, 272, 231},  /* Oceanic Highway Ruins: 1-UP */
    {STAGE_OLD_RESIDENTIAL, 27, 141, 232},  /* Old Residential: 1-UP */
    {STAGE_OLD_RESIDENTIAL, 58, 183, 233},  /* Old Residential: 1-UP */
    {STAGE_MISSILE_FACTORY, 104, 379, 234},  /* Missile Factory: 1-UP */
    {STAGE_ANATRE_FOREST, 24, 35, 235},  /* Forest of Anatre: 1-UP */
    {STAGE_E_FACILITY, 14, 625, 236},  /* Energy Facility: 1-UP */
    {STAGE_SNOWY_PLAINS, 107, 573, 237},  /* Snowy Plains: 1-UP */
    {STAGE_GIANT_ELEVATOR, 25, 72, 238},  /* Giant Elevator: 1-UP */
    {STAGE_SUB_ARCADIA, 98, 67, 239},  /* Sub Arcadia: 1-UP */
    {STAGE_BASE, 48, 26, 240},  /* Resistance Base: 1-UP */
    {STAGE_SPACE_CRAFT, 63, 215, 301},  /* Derelict Spacecraft: E-Crystal (large) */
    {STAGE_SPACE_CRAFT, 73, 251, 302},  /* Derelict Spacecraft: Life Capsule (large) */
    {STAGE_VOLCANO, 25, 319, 303},  /* Aegis Volcano Base: E-Crystal (large) */
    {STAGE_VOLCANO, 27, 372, 304},  /* Aegis Volcano Base: Life Capsule (large) */
    {STAGE_VOLCANO, 37, 504, 305},  /* Aegis Volcano Base: E-Crystal (large) */
    {STAGE_VOLCANO, 37, 505, 306},  /* Aegis Volcano Base: E-Crystal (large) */
    {STAGE_VOLCANO, 53, 578, 307},  /* Aegis Volcano Base: E-Crystal (large) */
    {STAGE_VOLCANO, 33, 583, 308},  /* Aegis Volcano Base: E-Crystal (large) */
    {STAGE_VOLCANO, 26, 684, 309},  /* Aegis Volcano Base: E-Crystal (large) */
    {STAGE_OCEAN, 38, 26, 310},  /* Oceanic Highway Ruins: E-Crystal (large) */
    {STAGE_OCEAN, 38, 27, 311},  /* Oceanic Highway Ruins: E-Crystal (large) */
    {STAGE_OCEAN, 57, 144, 312},  /* Oceanic Highway Ruins: E-Crystal (large) */
    {STAGE_OCEAN, 57, 145, 313},  /* Oceanic Highway Ruins: E-Crystal (large) */
    {STAGE_OCEAN, 30, 164, 314},  /* Oceanic Highway Ruins: E-Crystal (large) */
    {STAGE_OCEAN, 30, 171, 315},  /* Oceanic Highway Ruins: E-Crystal (large) */
    {STAGE_OCEAN, 30, 245, 316},  /* Oceanic Highway Ruins: Life Capsule (large) */
    {STAGE_OCEAN, 41, 287, 317},  /* Oceanic Highway Ruins: Life Capsule (large) */
    {STAGE_OCEAN, 30, 345, 318},  /* Oceanic Highway Ruins: Life Capsule (medium) */
    {STAGE_OCEAN, 37, 511, 319},  /* Oceanic Highway Ruins: E-Crystal (large) */
    {STAGE_REPAIR_FACTORY, 53, 63, 320},  /* Weapons Repair Factory: Life Capsule (medium) */
    {STAGE_REPAIR_FACTORY, 43, 117, 321},  /* Weapons Repair Factory: E-Crystal (large) */
    {STAGE_REPAIR_FACTORY, 43, 118, 322},  /* Weapons Repair Factory: E-Crystal (large) */
    {STAGE_REPAIR_FACTORY, 46, 176, 323},  /* Weapons Repair Factory: Life Capsule (medium) */
    {STAGE_REPAIR_FACTORY, 55, 214, 324},  /* Weapons Repair Factory: E-Crystal (large) */
    {STAGE_REPAIR_FACTORY, 55, 215, 325},  /* Weapons Repair Factory: E-Crystal (large) */
    {STAGE_REPAIR_FACTORY, 53, 279, 326},  /* Weapons Repair Factory: Life Capsule (medium) */
    {STAGE_REPAIR_FACTORY, 13, 357, 327},  /* Weapons Repair Factory: E-Crystal (large) */
    {STAGE_REPAIR_FACTORY, 13, 358, 328},  /* Weapons Repair Factory: E-Crystal (large) */
    {STAGE_REPAIR_FACTORY, 70, 396, 329},  /* Weapons Repair Factory: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 78, 67, 330},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 73, 74, 331},  /* Old Residential: Life Capsule (medium) */
    {STAGE_OLD_RESIDENTIAL, 33, 80, 332},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 38, 80, 333},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 73, 146, 334},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 73, 147, 335},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 73, 148, 336},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 73, 216, 337},  /* Old Residential: Life Capsule (large) */
    {STAGE_OLD_RESIDENTIAL, 79, 222, 338},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 79, 223, 339},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 38, 242, 340},  /* Old Residential: Life Capsule (medium) */
    {STAGE_OLD_RESIDENTIAL, 31, 248, 341},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 21, 251, 342},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 54, 252, 343},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 54, 253, 344},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 24, 305, 345},  /* Old Residential: E-Crystal (large) */
    {STAGE_OLD_RESIDENTIAL, 43, 327, 346},  /* Old Residential: Life Capsule (medium) */
    {STAGE_OLD_RESIDENTIAL, 23, 358, 347},  /* Old Residential: Life Capsule (medium) */
    {STAGE_OLD_RESIDENTIAL, 32, 372, 348},  /* Old Residential: Life Capsule (large) */
    {STAGE_MISSILE_FACTORY, 57, 80, 349},  /* Missile Factory: E-Crystal (large) */
    {STAGE_MISSILE_FACTORY, 57, 81, 350},  /* Missile Factory: E-Crystal (large) */
    {STAGE_MISSILE_FACTORY, 103, 364, 351},  /* Missile Factory: E-Crystal (large) */
    {STAGE_MISSILE_FACTORY, 112, 364, 352},  /* Missile Factory: Life Capsule (medium) */
    {STAGE_MISSILE_FACTORY, 102, 393, 353},  /* Missile Factory: Life Capsule (large) */
    {STAGE_TWILIGHT_DESERT, 28, 340, 354},  /* Twilight Desert: Life Capsule (large) */
    {STAGE_ANATRE_FOREST, 22, 78, 355},  /* Forest of Anatre: Life Capsule (medium) */
    {STAGE_ANATRE_FOREST, 23, 328, 356},  /* Forest of Anatre: Life Capsule (medium) */
    {STAGE_ANATRE_FOREST, 27, 443, 357},  /* Forest of Anatre: Life Capsule (medium) */
    {STAGE_ICE_BASE, 38, 161, 358},  /* Frontline Ice Base: Life Capsule (medium) */
    {STAGE_ICE_BASE, 59, 186, 359},  /* Frontline Ice Base: E-Crystal (large) */
    {STAGE_ICE_BASE, 59, 187, 360},  /* Frontline Ice Base: E-Crystal (large) */
    {STAGE_ICE_BASE, 34, 392, 361},  /* Frontline Ice Base: E-Crystal (large) */
    {STAGE_AREA_X2, 153, 97, 362},  /* Area X-2: Life Capsule (medium) */
    {STAGE_AREA_X2, 159, 211, 363},  /* Area X-2: Life Capsule (large) */
    {STAGE_AREA_X2, 98, 241, 364},  /* Area X-2: Life Capsule (medium) */
    {STAGE_AREA_X2, 78, 243, 365},  /* Area X-2: Life Capsule (large) */
    {STAGE_E_FACILITY, 25, 99, 366},  /* Energy Facility: Life Capsule (medium) */
    {STAGE_E_FACILITY, 36, 193, 367},  /* Energy Facility: Life Capsule (medium) */
    {STAGE_E_FACILITY, 32, 301, 368},  /* Energy Facility: Life Capsule (medium) */
    {STAGE_E_FACILITY, 48, 312, 369},  /* Energy Facility: E-Crystal (large) */
    {STAGE_E_FACILITY, 48, 313, 370},  /* Energy Facility: E-Crystal (large) */
    {STAGE_E_FACILITY, 38, 499, 371},  /* Energy Facility: Life Capsule (medium) */
    {STAGE_SUNKEN_LIBRARY, 25, 91, 372},  /* Sunken Library: Life Capsule (medium) */
    {STAGE_SUNKEN_LIBRARY, 38, 102, 373},  /* Sunken Library: Life Capsule (medium) */
    {STAGE_SUNKEN_LIBRARY, 72, 223, 374},  /* Sunken Library: E-Crystal (large) */
    {STAGE_SUNKEN_LIBRARY, 70, 268, 375},  /* Sunken Library: Life Capsule (medium) */
    {STAGE_SUNKEN_LIBRARY, 75, 309, 376},  /* Sunken Library: E-Crystal (large) */
    {STAGE_SUNKEN_LIBRARY, 69, 311, 377},  /* Sunken Library: E-Crystal (large) */
    {STAGE_GIANT_ELEVATOR, 23, 190, 378},  /* Giant Elevator: E-Crystal (large) */
    {STAGE_GIANT_ELEVATOR, 93, 192, 379},  /* Giant Elevator: E-Crystal (large) */
    {STAGE_GIANT_ELEVATOR, 183, 287, 380},  /* Giant Elevator: Life Capsule (medium) */
    {STAGE_SUB_ARCADIA, 18, 51, 381},  /* Sub Arcadia: E-Crystal (large) */
    {STAGE_SUB_ARCADIA, 156, 166, 382},  /* Sub Arcadia: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 0, 28, 388, 674},  /* Sand Wilderness: 1-UP */
    {AP_PICKUP_IMPORT + 1, 76, 147, 675},  /* Computer Zone: 1-UP */
    {AP_PICKUP_IMPORT + 1, 55, 507, 676},  /* Computer Zone: 1-UP */
    {AP_PICKUP_IMPORT + 3, 74, 258, 677},  /* Power Room: 1-UP */
    {AP_PICKUP_IMPORT + 3, 107, 412, 678},  /* Power Room: 1-UP */
    {AP_PICKUP_IMPORT + 4, 43, 162, 679},  /* Forest of Dysis: 1-UP */
    {AP_PICKUP_IMPORT + 4, 87, 234, 680},  /* Forest of Dysis: 1-UP */
    {AP_PICKUP_IMPORT + 6, 113, 207, 681},  /* Bombardment Aircraft: 1-UP */
    {AP_PICKUP_IMPORT + 7, 49, 147, 682},  /* Forest of Notus: 1-UP */
    {AP_PICKUP_IMPORT + 7, 11, 181, 683},  /* Forest of Notus: 1-UP */
    {AP_PICKUP_IMPORT + 8, 114, 507, 684},  /* Computer Zone 2: 1-UP */
    {AP_PICKUP_IMPORT + 9, 47, 146, 685},  /* Crystal Cave: 1-UP */
    {AP_PICKUP_IMPORT + 11, 41, 171, 686},  /* Neo Arcadia Temple: 1-UP */
    {AP_PICKUP_IMPORT + 12, 35, 163, 687},  /* Temple of Flame: 1-UP */
    {AP_PICKUP_IMPORT + 13, 56, 177, 688},  /* Temple of Ice: 1-UP */
    {AP_PICKUP_IMPORT + 13, 22, 297, 689},  /* Temple of Ice: 1-UP */
    {AP_PICKUP_IMPORT + 14, 46, 82, 690},  /* Temple of Wind: 1-UP */
    {AP_PICKUP_IMPORT + 14, 71, 96, 691},  /* Temple of Wind: 1-UP */
    {AP_PICKUP_IMPORT + 14, 111, 107, 692},  /* Temple of Wind: 1-UP */
    {AP_PICKUP_IMPORT + 14, 103, 129, 693},  /* Temple of Wind: 1-UP */
    {AP_PICKUP_IMPORT + 15, 85, 59, 694},  /* Yggdrasil: 1-UP */
    {AP_PICKUP_IMPORT + 10, 141, 283, 695},  /* Shuttle Factory: 1-UP */
    {AP_PICKUP_IMPORT + 0, 25, 344, 794},  /* Sand Wilderness: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 1, 69, 208, 795},  /* Computer Zone: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 1, 65, 388, 796},  /* Computer Zone: Life Capsule (large) */
    {AP_PICKUP_IMPORT + 1, 85, 488, 797},  /* Computer Zone: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 1, 20, 568, 798},  /* Computer Zone: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 2, 27, 225, 799},  /* Train: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 2, 27, 289, 800},  /* Train: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 2, 25, 357, 801},  /* Train: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 2, 27, 581, 802},  /* Train: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 3, 88, 220, 803},  /* Power Room: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 3, 74, 259, 804},  /* Power Room: Life Capsule (large) */
    {AP_PICKUP_IMPORT + 3, 67, 190, 805},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 27, 243, 806},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 37, 329, 807},  /* Power Room: Life Capsule (large) */
    {AP_PICKUP_IMPORT + 3, 37, 335, 808},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 37, 350, 809},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 37, 356, 810},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 37, 371, 811},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 97, 341, 812},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 97, 342, 813},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 97, 343, 814},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 97, 344, 815},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 97, 356, 816},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 97, 357, 817},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 107, 385, 818},  /* Power Room: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 3, 107, 409, 819},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 107, 410, 820},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 107, 414, 821},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 107, 415, 822},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 86, 408, 823},  /* Power Room: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 3, 83, 417, 824},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 25, 472, 825},  /* Power Room: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 3, 26, 477, 826},  /* Power Room: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 4, 45, 87, 827},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 44, 99, 828},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 57, 143, 829},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 43, 180, 830},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 43, 182, 831},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 43, 184, 832},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 44, 200, 833},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 48, 253, 834},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 34, 253, 835},  /* Forest of Dysis: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 4, 48, 312, 836},  /* Forest of Dysis: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 4, 97, 268, 837},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 97, 266, 838},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 94, 246, 839},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 94, 244, 840},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 95, 236, 841},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 95, 234, 842},  /* Forest of Dysis: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 4, 48, 373, 843},  /* Forest of Dysis: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 4, 27, 365, 844},  /* Forest of Dysis: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 5, 33, 190, 845},  /* Residential Area: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 5, 38, 190, 846},  /* Residential Area: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 6, 105, 165, 847},  /* Bombardment Aircraft: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 6, 105, 288, 848},  /* Bombardment Aircraft: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 6, 105, 287, 849},  /* Bombardment Aircraft: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 6, 128, 274, 850},  /* Bombardment Aircraft: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 6, 128, 266, 851},  /* Bombardment Aircraft: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 6, 128, 257, 852},  /* Bombardment Aircraft: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 6, 117, 175, 853},  /* Bombardment Aircraft: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 6, 156, 176, 854},  /* Bombardment Aircraft: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 6, 163, 288, 855},  /* Bombardment Aircraft: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 7, 33, 38, 856},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 35, 77, 857},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 36, 90, 858},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 34, 93, 859},  /* Forest of Notus: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 7, 14, 183, 860},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 14, 182, 861},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 26, 193, 862},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 26, 192, 863},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 35, 239, 864},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 35, 240, 865},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 16, 237, 866},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 16, 236, 867},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 39, 254, 868},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 39, 255, 869},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 43, 285, 870},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 43, 286, 871},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 43, 287, 872},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 37, 289, 873},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 32, 293, 874},  /* Forest of Notus: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 7, 36, 347, 875},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 36, 348, 876},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 20, 332, 877},  /* Forest of Notus: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 7, 15, 378, 878},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 15, 379, 879},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 21, 379, 880},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 21, 380, 881},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 21, 381, 882},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 36, 374, 883},  /* Forest of Notus: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 7, 25, 401, 884},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 25, 400, 885},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 28, 432, 886},  /* Forest of Notus: Life Capsule (large) */
    {AP_PICKUP_IMPORT + 7, 15, 430, 887},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 15, 431, 888},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 15, 443, 889},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 15, 444, 890},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 15, 445, 891},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 7, 15, 446, 892},  /* Forest of Notus: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 8, 79, 268, 893},  /* Computer Zone 2: Life Capsule (large) */
    {AP_PICKUP_IMPORT + 8, 57, 320, 894},  /* Computer Zone 2: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 8, 112, 449, 895},  /* Computer Zone 2: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 8, 112, 450, 896},  /* Computer Zone 2: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 45, 122, 897},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 82, 151, 898},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 85, 144, 899},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 86, 136, 900},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 84, 81, 901},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 105, 45, 902},  /* Crystal Cave: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 9, 136, 80, 903},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 136, 82, 904},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 136, 84, 905},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 133, 211, 906},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 96, 236, 907},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 89, 237, 908},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 75, 241, 909},  /* Crystal Cave: Life Capsule (large) */
    {AP_PICKUP_IMPORT + 9, 97, 435, 910},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 9, 97, 436, 911},  /* Crystal Cave: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 10, 78, 31, 912},  /* Shuttle Factory: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 10, 84, 41, 913},  /* Shuttle Factory: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 10, 125, 152, 914},  /* Shuttle Factory: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 10, 129, 152, 915},  /* Shuttle Factory: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 10, 141, 282, 916},  /* Shuttle Factory: Life Capsule (large) */
    {AP_PICKUP_IMPORT + 10, 133, 372, 917},  /* Shuttle Factory: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 10, 48, 371, 918},  /* Shuttle Factory: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 10, 32, 363, 919},  /* Shuttle Factory: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 11, 39, 85, 920},  /* Neo Arcadia Temple: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 11, 47, 117, 921},  /* Neo Arcadia Temple: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 11, 47, 118, 922},  /* Neo Arcadia Temple: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 11, 47, 119, 923},  /* Neo Arcadia Temple: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 11, 43, 128, 924},  /* Neo Arcadia Temple: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 13, 66, 73, 925},  /* Temple of Ice: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 13, 78, 143, 926},  /* Temple of Ice: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 13, 16, 243, 927},  /* Temple of Ice: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 14, 119, 130, 928},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 119, 142, 929},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 117, 188, 930},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 117, 187, 931},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 78, 129, 932},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 72, 116, 933},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 72, 115, 934},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 85, 91, 935},  /* Temple of Wind: Life Capsule (large) */
    {AP_PICKUP_IMPORT + 14, 85, 88, 936},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 85, 86, 937},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 85, 84, 938},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 63, 137, 939},  /* Temple of Wind: E-Crystal (large) */
    {AP_PICKUP_IMPORT + 14, 51, 103, 940},  /* Temple of Wind: Life Capsule (large) */
    {AP_PICKUP_IMPORT + 15, 180, 53, 941},  /* Yggdrasil: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 15, 154, 29, 942},  /* Yggdrasil: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 15, 56, 56, 943},  /* Yggdrasil: Life Capsule (medium) */
    {AP_PICKUP_IMPORT + 15, 37, 58, 944},  /* Yggdrasil: Life Capsule (medium) */
};

#endif /* AP */
