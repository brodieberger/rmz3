#ifndef GUARD_RMZ3_AP_H
#define GUARD_RMZ3_AP_H

#include "gba/gba.h"
#include "ap_icon.h"
#include "common.h"
#include "types.h"

/*  
Archipelago stuff. This file and ap.c is growing absolutely huge and could probably be split at some point.
  The build exports gAp's location and field offsets to ap_symbols.json for the AP client.

    game -> client    checkedLocations   locations the player checked
    client -> game    itemInbox          items Archipelago sent
    client -> game    serverChecked      locations the SERVER says are checked
*/
/* Spells 'APZ3'. ApInit writes it once the mailbox is ready. */
#define AP_READY 0x335A5041u
#define AP_VERSION 27

/*
  Highest location ID the AP World defines
  Bit N of checkedLocations means location N has been checked.
*/
#define AP_MAX_LOCATION_ID 944
#define AP_CHECKED_LOCATION_BYTES ((AP_MAX_LOCATION_ID / 8) + 1)

/*
  Results screen tally. Per location, the stage it counts toward and its slot, written by the
  apworld. Stage is stageID - 1, or AP_TALLY_LEGACY + import.
*/
#define AP_TALLY_NONE 0xFF
#define AP_TALLY_KIND_SHIFT 5
#define AP_TALLY_STAGE_MASK 0x1F
#define AP_TALLY_LEGACY 16
#define AP_TALLY_DISK 0  // a legacy stage's elves too
#define AP_TALLY_ITEM 1  // itemsanity and sub tanks
#define AP_TALLY_LIFE 2
#define AP_TALLY_BOSS 3  // minibosses too
#define AP_TALLY_KINDS 4

/*
  Cerveau's shop stuff. Slot n is location AP_SHOP_LOCATION_FIRST + n, so already bought is
  the server's save of that location.
*/
#define AP_SHOP_SLOTS_MAX 90
#define AP_SHOP_LOCATION_FIRST 704

#define AP_ITEM_INBOX_LEN 16
#define AP_ITEM_INBOX_MASK (AP_ITEM_INBOX_LEN - 1)
#define AP_ITEM_DISK_FIRST 1
#define AP_ITEM_DISK_LAST 180
#define AP_DISK_BYTES 45

#define AP_ITEM_SUBTANK_1 221
#define AP_ITEM_SUBTANK_2 222
#define AP_LOC_SUBTANK_1 221
#define AP_LOC_SUBTANK_2 222
/* Legacy stages' sub tanks: Forest of Dysis's, then Forest of Notus's */
#define AP_LOC_IMPORT_SUBTANK_FIRST 696
/* Yggdrasil's refights: snake, bear, Magnion, Panter, Anchus brothers, frog */
#define AP_LOC_IMPORT_REFIGHT_FIRST 698

//197 Ice     198 Thunder   199 Flame         200 Light   201 Absorber
#define AP_ITEM_BODY_CHIP_FIRST 197
#define AP_ITEM_BODY_CHIP_LAST 201

//202 Spike   203 Quick     204 Double Jump   205 Shadow Dash
#define AP_ITEM_FOOT_CHIP_FIRST 202
#define AP_ITEM_FOOT_CHIP_LAST 205

/*
  206..217 EX skills, ordered to match EXSKILL_ID_... so the ID maps straight across.

  206..220 are also the A+ rank clear locations.
*/
#define AP_ITEM_EXSKILL_FIRST 206
#define AP_ITEM_EXSKILL_LAST 217

/*
  Progressive weapon upgrades.
  code = AP_ITEM_WEAPON_LEVEL_FIRST + (weapon * AP_ITEM_CODES_PER_WEAPON) + level
  weapon is WEAPON_BUSTER to WEAPON_CHAIN:

    Buster  1: own  2: semi charge    3: full charge  4: ATK+1          5: ATK+2  6: ATK+3
    Saber   1: own  2: 2nd slash      3: 3rd slash    4: charged slash  5: ATK+1  6: ATK+2  7: ATK+3
    Rod     1: own  2: charged rod    3: ATK+1        4: ATK+2          5: ATK+3
    Shield  1: own  2: charged throw  3: ATK+1        4: ATK+2          5: ATK+3
    Chain   1: own  2: charged rod    3: ATK+1        4: ATK+2          5: ATK+3
*/
#define AP_ITEM_WEAPON_LEVEL_FIRST 400

/* 8 covers the longest chain (7). */
#define AP_ITEM_CODES_PER_WEAPON 8

#define AP_ITEM_WEAPON_LEVEL_LAST \
  (AP_ITEM_WEAPON_LEVEL_FIRST + (WEAPON_CHAIN * AP_ITEM_CODES_PER_WEAPON) + (AP_ITEM_CODES_PER_WEAPON - 1))

#define AP_MOD_BUSTER_SEMI 184
#define AP_MOD_BUSTER_FULL 185
#define AP_MOD_SABER_SLASH2 186
#define AP_MOD_SABER_SLASH3 187
#define AP_MOD_SABER_CHARGE 188
#define AP_MOD_ROD_CHARGE 189
#define AP_MOD_SHIELD_CHARGE 190
#define AP_MOD_NONE 0xFF

/*
  Stage access items. 181 is intro stage, 195 is the final boss level
*/
#define AP_ITEM_STAGE_ACCESS_FIRST 181
#define AP_ITEM_STAGE_ACCESS_LAST 195
/* Legacy stage access, 320 + Zero 2 stage in game order, ported or not */
#define AP_ITEM_IMPORT_ACCESS_FIRST 320
#define AP_Z2_STAGE_COUNT 16

/*
  Story progress items.
*/

#define AP_ITEM_PROGRESSIVE_WEAPON_FIRST 224
#define AP_ITEM_PROGRESSIVE_WEAPON_LAST 227
#define AP_ITEM_STORY_PROGRESS 228
#define AP_ITEM_PROGRESSIVE_CHAIN 231
#define AP_ITEM_CRYSTALS 301   /* the apworld's filler crystals */

#define AP_ITEM_STORY_MID 229   // FLAG_FIRST4_DONE
#define AP_ITEM_STORY_LATE 230  // FLAG_LATER4_DONE

#define AP_LOC_ROD 226
#define AP_LOC_SHIELD 227
#define AP_LOC_EXLIFE_FIRST 231
#define AP_EXLIFE_COUNT 10

/*
  Itemsanity: static items that are location checks. 
*/
#define AP_LOC_ITEMSANITY_FIRST 301
#define AP_ITEMSANITY_COUNT 82
/* Legacy stages' 1-UPs, in Zero 2's game order */
#define AP_LOC_IMPORT_EXLIFE_FIRST 674
#define AP_IMPORT_EXLIFE_COUNT 22
/* Legacy stages' life capsules and E-Crystals */
#define AP_LOC_IMPORT_ITEMSANITY_FIRST 794
#define AP_IMPORT_ITEMSANITY_COUNT 151
#define AP_PICKUP_PLACE_COUNT (AP_EXLIFE_COUNT + AP_ITEMSANITY_COUNT + AP_IMPORT_EXLIFE_COUNT + AP_IMPORT_ITEMSANITY_COUNT)
/* gApPickupPlaces' stageID for a legacy stage, which all share STAGE_NONE */
#define AP_PICKUP_IMPORT 0x80
/*
  Legacy stage locations, 16 ids a stage, in Zero 2's game order, ported or not.
  0: clear
  1: A+ rank
  2..: cyber elves
*/
#define AP_LOC_IMPORT_FIRST 400
/* Legacy stages' minibosses, in Zero 2's game order */
#define AP_LOC_IMPORT_MINIBOSS_FIRST 656
#define AP_IMPORT_MINIBOSS_COUNT 18
/* Zero 2's forms */
#define AP_LOC_FORM_FIRST 383
#define AP_FORM_ENERGY 0
#define AP_FORM_ERASE 1
#define AP_FORM_DEFENSE 2
#define AP_FORM_RISE 3
#define AP_FORM_POWER 4
#define AP_FORM_ACTIVE 5
#define AP_FORM_X 6
#define AP_FORM_COUNT 7
#define AP_FORM_PROTO 7
#define AP_FORM_ULTIMATE 8
#define AP_ITEM_FORM_FIRST 232
#define AP_ITEM_FORM_LAST 240
/* Status screen cursor on figure */
#define AP_MENU_FORM 7
#define AP_FIGURE_GLOW_ALL 8
struct GameState;
u8 ApMenuNext(struct GameState* g, u8 prev, u8 dir);
void ApFigureOutlineOn(struct GameState* g);
void ApFigureOutlineStep(void);
void ApFigureOutlineOff(struct GameState* g);
void ApFormFocusLoop(struct GameState* g);
void ApCreateFigureTint(struct GameState* g);
void ApFigureEdges(void);
u8 ApFormSelected(void);
void ApPrintFormInfo(u8 form);
const char_t* ApFormName(u8 form);
bool32 ApFormOn(u8 form);
u8 ApZeroColor(u8 chip);
s8 ApFormBusterBonus(void);
s8 ApFormSaberBonus(void);
s8 ApFormRodBonus(void);
s8 ApFormShieldBonus(void);
u8 ApFormFirstSlash(void);
s16 ApFormComboLv(void);
u8 ApFormNextSlash(u8 presses);
u8 ApFormHardness(void);
#define AP_IMPORT_ELF_COUNT 28
#define AP_PICKUP_PLACE_NONE 0xFFFF
#define ApPickupIsLocation(kind) ((kind) <= ITEM_EXLIFE)
/*
  Identification for a pickup. Used since some pickups can move after being placed.
*/
#define AP_PICKUP_PLACE(p) (*(u16*)&(p)->_[2])

struct ApPickupPlace {
  u8 stageID;
  u8 my;   // metatile y coord
  u16 mx;  // metatile x coord
  u16 loc;
};
/*
  For alignment
*/
static_assert(sizeof(struct ApPickupPlace) == 8);

extern const struct ApPickupPlace gApPickupPlaces[AP_PICKUP_PLACE_COUNT];
#define AP_LOC_SUBBOSS_FIRST 242
#define AP_SUBBOSS_COUNT 10
#define AP_LOC_VOLCANO_MIDBOSS_ROOM 252
#define AP_VOLCANO_ROOM_CLEARED_CHECKPOINT 5

// E-Reader Modifications
#define AP_ITEM_EREADER_BIT_FIRST 111
#define AP_ITEM_EREADER_BIT_LAST 140
#define AP_ITEM_EREADER_BYTE_FIRST 141
#define AP_ITEM_EREADER_BYTE_LAST 180
#define AP_EREADER_NO_CARD 0xFF

// Filler items.
#define AP_ITEM_CRYSTAL_100 301
#define AP_ITEM_TRAP_EARTHQUAKE 310
#define AP_ITEM_TRAP_PIXELATE 311
#define AP_ITEM_TRAP_SLIPPERY 312
#define AP_CRYSTAL_100_AMOUNT 100
#define AP_EC_MAX 9999

/* ZeroStatus.subtankHP[] entry for a tank the player does not own (Doesnt render in the menu). */
#define AP_SUBTANK_NONE 0xFF
#define AP_STAGE_COUNT 18
#define AP_SLOT_COUNT 15
#define AP_PLAYER_NAME_SIZE 64

// Weil's lab is currently the goal. This probably wont be changed.
#define AP_STAGE_FINAL STAGE_WEILS_LABO

/*
  New NPC in Cerveau's room when he isnt there (he leaves after being given two story progression items)
*/
#define AP_CERVEAU_GUIDE_TILE 628
#define AP_CERVEAU_GUIDE_PAL 6

extern const char_t gApCerveauAwayText[];
extern const char_t gApDiskOpenAllText[];
extern const char_t gApDiskOpenAllShopText[];
extern const char_t gApDiskShopHintText[];
extern const char_t gApShopPromptText[];
extern const char_t gApShopHintPromptText[];
extern const char_t gApShopHintedText[];
extern const char_t gApShopEcText[];
extern const char_t gApShopBuyText[];
extern const char_t gApShopPoorText[];
extern const char_t gApShopSlashText[];
extern const char_t gApShopSoldText[];

/*
  IDLE is normal resistance base behavior.
*/
#define AP_BASE_EVENT_IDLE 0xFF
#define AP_BASE_EVENT_HARPUIA 7

/* gAp.killRequest states. */
#define AP_KILL_IDLE 0
#define AP_KILL_REQUESTED 1
#define AP_KILL_APPLIED 2

/*
  Pickups and other things the player has found, 
  Kept in GameSavedata.unused_240[8] so the game can save it.
*/
#define AP_TAKEN_BYTE 8
#define AP_TAKEN_SUBTANK1 (1 << 0)
#define AP_TAKEN_SUBTANK2 (1 << 1)
#define AP_TAKEN_Z2_SUBTANK1 (1 << 2)
#define AP_TAKEN_Z2_SUBTANK2 (1 << 3)

// Stages Archipelago has opened.
#define AP_UNLOCK_BYTE 12

/*
  Record of Sunken Library data disks collected, since the game erases them.
*/
#define AP_SUNKEN_BYTE 14
#define AP_SUNKEN_COUNT 4

// Best rank ever earned in each stage.
#define AP_RANK_BYTE 0
#define AP_RANK_NONE 0


// Every stage but the final one cleared.
#define AP_MISSION_DONES_ALL 0xFFFEu

//How many items had been granted as of the last save, u16 in unused_240[10..11].
#define AP_APPLIED_BYTE 10

/*
  Saves if a scene was played or not
*/
#define AP_SCENE_BYTE 9
#define AP_SCENE_SPACE_CRAFT (1 << 0)
#define AP_SCENE_MISSILE_FACTORY (1 << 1)
#define AP_SCENE_AREA_X2 (1 << 2)

/*
  Base entry numbers, ResistanceBase_Update scripts.

  7 and 9 are the plain mission and free run arrivals. 
  3 is Ciel's briefing after the intro stage,
  13 runs script 12 and then Weil's broadcast cutscene (CS_RBASE_24), 
  15 is the arrival plus her line about Area X-2.
  19 and 12 are for missile factory  
  19 is for subarcadia
*/
#define AP_BASE_ENTRY_MISSION 7
#define AP_BASE_ENTRY_FREERUN 9
#define AP_BASE_ENTRY_SPACE_CRAFT 3
#define AP_BASE_ENTRY_MISSILE_FACTORY 13
#define AP_BASE_ENTRY_AREA_X2 15
#define AP_BASE_ENTRY_MISSILE_SCENE 10
#define AP_BASE_CHECKPOINT_LAUNCH 12
#define AP_BASE_CHECKPOINT_SUBARCADIA 19

#if AP

struct ApState {
  u32 ready;    // AP_READY once ApInit has run.
  u16 version;  // AP_VERSION. both must match.

  u16 itemInbox[AP_ITEM_INBOX_LEN];  // client -> game.

  /*
    Total items granted. The AP client watches this go backwards to spot a rewind, a
    savestate, or an older save file being loaded, and resends from there.
  */
  u16 itemsApplied;

  u8 inboxWriteIndex;  // slot the client will fill next. Client moves this.
  u8 inboxReadIndex;   // slot the game will grant next. Game moves this.
                       // Equal indices mean the inbox is empty.

  u8 checkedLocations[AP_CHECKED_LOCATION_BYTES];

  /*
    Record of what this game has checked
  */
  u8 serverChecked[AP_CHECKED_LOCATION_BYTES];

  u8 rankElfUsed;  // set by the A-rank fusion elf, cleared each mission

  // Goal reporting
  u16 disksOwned;  // AP disks held in save.savedDisk
  
  u16 deathCount;
  u8 killRequest;

  u8 canAcceptItems;

  u8 shopHinted[(AP_SHOP_SLOTS_MAX + 7) / 8];  // shop slots SELECT has hinted
};

static_assert(sizeof(struct ApState) == 300);

extern struct ApState gAp;

struct ApSeedConfig {
  u16 requiredDisks;   // Disks needed to open the final stage.
  u8 startingWeapons;  // ZeroStatus.unlockedWeapon bitfield Zero starts with
  u8 exSkillRank;      // The required mission rank that sends a stage's EX skill check
  u8 itemsanity;       // life capsules and E-Crystals are locations (301 to 382, legacy 794 to 944)
  u8 exLifeSanity;     // 1-UPs are locations (231 to 240)
  u8 selectButton;     // what the SELECT button does
  u8 damageUpgrades;   // attack increasing effects included in progressive weapons. 1=on 0=off
  u8 cyberElves;       // Passive cyber-elves option
  u8 diskNamePopup;    // name a received secret disk in the inline message box
  u8 infiniteLives;
  u8 finalStageRank;   // Rank a stage clear needs to count toward requiredStages
  u8 enemyDiskMarkers; // enemy marker
  u8 legacyStages;     // AP_LEGACY_*, each legacy stage unlocked by its own access item
  u8 attackMode;       // ZeroStatus.keyMap.attackMode a new game starts with, 0 type A, 1 type B
  u8 randomEnemies;    // the enemy randomizer is enabled
  u8 doubleTapDash;    // tapping left or right twice dashes
  u8 airSpinSlash;     // AP_AIR_SPIN_*, what starts the air spin slash
  u8 zeroColor;        // AP_ZERO_COLOR_*
  u8 zeroFixedColor;   // ZERO_COLOR_*
  u8 hitBlood;         // JP red hit sparks
  u8 slotImport[AP_SLOT_COUNT];  // import in each Zero 3 stage's slot, by stage ID - 1, or AP_SLOT_OWN
  u8 requiredStages;   // Stages cleared at finalStageRank to open the final stage
  u16 totalChecks;     // this seed's locations, for the congratulations screen
  u8 playerName[AP_PLAYER_NAME_SIZE];  // for client connection
};

#define AP_LEGACY_OFF 0
#define AP_LEGACY_SHUFFLE 1
#define AP_LEGACY_ALL 2
#define AP_SLOT_OWN 0xFF

/* The secret disks that hold cyber elves. */
#define AP_DISK_ELF_FIRST 0x14
#define AP_DISK_ELF_LAST 0x5D
#define AP_DISK_ANALYSED_BIT 0x10 // upper nibble

/* Passive cyber-elves. Set by player option. */
#define AP_ELVES_VANILLA 0
#define AP_ELVES_NO_PENALTY 1
#define AP_ELVES_AUTO 2 

/* What starts the spin slash in the air. Set by player option. */
#define AP_AIR_SPIN_HOLD_UP 0
#define AP_AIR_SPIN_JUMP_SLASH 1
#define AP_AIR_SPIN_DOUBLE_TAP 2

/* Zero's color. Set by player option. */
#define AP_ZERO_COLOR_BODY_CHIP 0
#define AP_ZERO_COLOR_FORM 1
#define AP_ZERO_COLOR_FIXED 2

/* What SELECT does. Set by player option. */
#define AP_SELECT_CYCLE_SUB_WEAPON 0
#define AP_SELECT_CYCLE_MAIN_WEAPON 1
#define AP_SELECT_CYCLE_HEAD_CHIP 2
#define AP_SELECT_CYCLE_BODY_CHIP 3
#define AP_SELECT_CYCLE_FOOT_CHIP 4
#define AP_SELECT_USE_SUBTANK 5

static_assert(sizeof(struct ApSeedConfig) == 104);

/*
  Cost of each shop item. Inserted into ROM when AP world generates
*/
extern const u16 gApShopPrices[AP_SHOP_SLOTS_MAX];

#define AP_SHOP_TEXT_COLS 12
#define AP_SHOP_NAME_LINES 3
#define AP_SHOP_PLAYER_LINES 2
#define AP_SHOP_TEXT_END 0xFF

/* kind: the low bits colour the slot's icon, the flag says whose world it is. */
#define AP_SHOP_KIND_PLAIN 0        /* useful or filler */
#define AP_SHOP_KIND_PROGRESSION 1
#define AP_SHOP_KIND_TRAP 2
#define AP_SHOP_KIND_MASK 3
#define AP_SHOP_OWN_WORLD 4

struct ApShopItem {
  char_t name[AP_SHOP_NAME_LINES][AP_SHOP_TEXT_COLS + 1];
  char_t player[AP_SHOP_PLAYER_LINES][AP_SHOP_TEXT_COLS + 1];
  u8 kind;
  u16 apItemCode;
};

static_assert(sizeof(struct ApShopItem) == 68);

extern const struct ApShopItem gApShopItems[AP_SHOP_SLOTS_MAX];

/*
  The shop's palettes: the logo, one grey ramp that dims any icon, the pickup palette and
  four for the bosses' faces. Index 1 of each is the panel.
*/
#define AP_SHOP_PAL_FIRST 9
#define AP_SHOP_PAL_COUNT 7
#define AP_SHOP_PAL_LOGO 9
#define AP_SHOP_PAL_DIM 10

extern const u16 gApShopPalettes[AP_SHOP_PAL_COUNT][16];
#define AP_SHOP_CELLS 30

extern const u32 gApShopIcons[AP_ICON_COUNT][AP_ICON_TILES][8];
extern const u8 gApShopIconPal[AP_ICON_COUNT];
extern const u8 gApShopPickupIndex[16];
extern const u16 gApShopCellTiles[AP_SHOP_CELLS][AP_ICON_TILES];

/*
  Shop's BG art. 
*/
#define AP_SHOP_BANNER_W 12
extern const u32 gApShopBanner[AP_SHOP_BANNER_W][8];
extern const u32 gApShopLogo[4][AP_ICON_TILES][8];  // plain, progression, trap, cannot afford
extern const u16 gApShopBannerTile;
extern const u16 gApShopLogoTile;

u8 ApIconOf(u16 apItemID);

extern const struct ApSeedConfig gApSeedConfig;

struct ZeroStatus;

void ApInit(void);
void ApUpdate(void);

/* Rows of gApImportedStages */
#define AP_IMPORT_COUNT 16
#define AP_IMPORT_TILESETS_MAX 16
#define AP_IMPORT_PRELOADS_MAX 17

// AP save information. TODO individual level data
struct ApSavedata {
  u8 importOpen[AP_Z2_STAGE_COUNT];  // access item received, by game order
  u8 importRank[AP_IMPORT_COUNT];  // best rank + 1, like AP_RANK_BYTE
  u8 chainLevel;                   // Progressive Chain Rod copies
  u8 formCount[AP_FORM_COUNT];     // toward each form's location, stops at its goal
  u16 deaths;                      // for the congratulations screen
  u16 formOwned;                   // AP_FORM_ bits
  u8 form;                         // 0 Normal, else AP_FORM_ + 1
};
extern struct ApSavedata gApSavedata;
void ApClearSavedata(void);
bool32 ApIsGameSector(u8 sector);
u32 ApGameSectorSize(void);
void* ApStageSave(const void* game);
void* ApStageLoad(void* game);
void ApFinishLoad(void);
const struct SpawnTemplate* ApImportTemplates(void);
const struct SpawnPoint* ApImportPoints(void);
extern struct PreloadEntity gApSlot0Preloads[];
void ApImportSelect(u8 n);
u8 ApImportCount(void);
const char_t* ApImportName(u8 n);
u8 ApImportZ2Stage(u8 import);
bool32 ApImportOpen(u8 import);
void ApCreateImportElf(u8 n, u8 type, const Coords32* at);
bool32 ApImportElfOut(u8 n);
u16 ApImportKillElf(const struct Entity* e);
void ApMarkFloorMine(struct Entity* e);
#define AP_ELF_TILE 386     /* legacy elves: nurse, animal, hacker, 4 tiles each */
#define AP_ELF_BOX_TILE 473 /* their capsule, in the secret disk's tiles */
void ApImportResetKills(void);
void ApImportHottalookKilled(const Coords32* at);
void ApImportSignaloidKilled(const Coords32* at);
void ApImportSnowballerKilled(const Coords32* at);
void ApImportWolfKilled(const Coords32* at);
void ApImportFlopperKilled(const Coords32* at);
void ApImportFloorMineKilled(const Coords32* at);
void ApImportShieldGuardKilled(const Coords32* at);
void ApImportEyeKilled(const Coords32* at);
void ApImportGuardianKilled(const Coords32* at);
void ApImportHopperKilled(const Coords32* at);
void ApImportTowerKilled(const Coords32* at);
void ApImportSpikeballKilled(const Coords32* at);
void ApImportVultureKilled(const Coords32* at);
void ApImportShellKilled(const Coords32* at);
struct Zero;
typedef u16 (*ApChainHook)(struct Entity* p, u16 pulling, s32 dx, s32 dy);
void ApChainAttack(struct Zero* z);
void ApChainSwing(struct Zero* z);
void ApChainSwingInput(struct Zero* z);
void ApImportRingCannonKilled(const Coords32* at);
void ApImportBeeKilled(const Coords32* at);
void ApImportHunterKilled(const Coords32* at);
void ApImportBarrierShipKilled(const Coords32* at);
void ApImportFishKilled(const Coords32* at);
void ApImportDozerKilled(const Coords32* at);
void ApImportCrawlerKilled(const Coords32* at);
void ApImportSpikingKilled(const Coords32* at);
void ApImportCrabKilled(const Coords32* at);
void ApImportMineKilled(const Coords32* at);
void ApImportCopterKilled(const Coords32* at);
void ApImportGeneratorKilled(const Coords32* at);
void ApImportCarrierKilled(const Coords32* at);
void ApImportMoleKilled(const Coords32* at);
void ApImportSpiderKilled(const Coords32* at);
void ApImportBlood(s32 x, s32 y, u8 right);
void ApImportLeaperKilled(const Coords32* at);
void ApImportTreeFrogKilled(const Coords32* at);
void ApCountForm(u8 form);
struct Body;
void ApShieldFlyErase(struct Body* b, struct Zero* z);
void ApCountFormKill(const struct Body* killer);
struct StageRun;
s16 ApImportUpdate(struct StageRun* p);
extern u8 gApImportSelected;
#define AP_PRELOAD_SHEET (1 << 2)
struct PreloadEntity;
void ApSetSheetWindow(const struct PreloadEntity* row);
void ApLoadSheet(const struct PreloadEntity* row);
struct Rect;
void ApMarkLocationChecked(u16 locationID);
void ApMarkNpcDialogueChecked(TextID textID);
void ApMarkStageCleared(void);
void ApStrikeOmega(void);
void ApSetRankElf(void);
void ApResetMissionFlags(void);
void ApOnZeroDied(void);
void ApApplyStartingStatus(struct ZeroStatus* status);
void ApFixEquippedWeapons(struct ZeroStatus* status);
void ApRequestMissionRerun(u8 stageID);
bool32 ApTakeMissionRerun(u8 stageID);
bool32 ApInMissionRerun(void);
u8 ApUpdateStageRank(u8 stageID, u8 missionRank);
u8 ApStageBestRank(u8 stageID);
bool32 ApHasWeaponAbility(u8 bit);
bool32 ApHitBlood(void);
u8 ApChargeTier(u8 weapon);         
u8 ApWeaponLevel(u8 weapon);
void ApPrintWeaponStars(u8 weapon);
const char_t* ApWeaponName(u8 weapon);
u8 ApChainBonus(struct Zero* z);
u8 ApChainAngle(struct Zero* z);
void ApLoadChainMenuIcon(u32 tile);
void ApChainIconTile(u32* dst, u8 tile, u8 clear);
void ApLoadChainHudIcon(void);
void ApDrawChainHudIcon(u16* bg0, struct Zero* z);

struct GameState;
void ApCmdRoomTalk(struct GameState* g);

/* Ran on level end. Includes custom logic for playing cutscenes. */
void ApEndRun(struct GameState* g);

/* The portrait stage select */
void ApStageSelect(struct GameState* g);

/* ap_stage_select.c */
bool32 ApStageUnlocked(u8 stageID);
u8 ApStagesCleared(void);

bool32 ApServerChecked(u16 locationID);

/* Text, from charmap-us.txt */
#define AP_CHAR_ZERO 0x01
#define AP_CHAR_SLASH 0xD8
#define AP_CHAR_COLON 0xD9
#define AP_CHAR_STAR_FULL 0xE6
#define AP_CHAR_STAR_EMPTY 0xE7
#define AP_CHAR_END 0xFF
#define AP_CHAR_LF 0xFC
#define AP_CHAR_RED 0xF2
#define AP_CHAR_RED_END 0xF1
char_t* ApPutNumber(char_t* p, u8 n);
bool32 ApLocationFound(u16 locationID);
u16 ApStageClearLocation(u8 stageID);
u16 ApStageRankLocation(u8 stageID);

extern const u8 gApTally[AP_MAX_LOCATION_ID + 1];
void ApTallyCount(u8 stage, u8* found, u8* total);
void ApResultTallyInit(void);
void ApCongratsBuildValues(void);
void ApCongratsLoop(struct GameState* g);
#define AP_LOGO32_TILES 16
#define AP_LOGO32_COLOURS 32   // five a circle in lighting order, then the shadow
#define AP_LOGO32_TONES 5
#define AP_LOGO32_CIRCLES 6
extern const u16 gApLogo32Palette[AP_LOGO32_COLOURS];
extern const u32 gApLogo32Tiles[AP_LOGO32_TILES][16];
#define AP_TITLE_TILES 124
#define AP_TITLE_FIRST_TILE 498
#define AP_TITLE_ENTRY 16
extern const u16 gApTitlePalette[16];
extern const u32 gApTitleTiles[AP_TITLE_TILES][16];
extern const u16 gApTitleMap[20][30];
void ApLoadTitle(void);
#define AP_GAME_SCENE_CONGRATS GAME_SCENE_NOP_10
void ApResultTallyPrint(void);

bool32 ApInDemo(void);

u16 ApPickupPlaceIndex(u8 stageID, s32 coordX, s32 coordY);

struct Pickup;
void ApInitPickupLocation(struct Pickup* p);
void ApMarkPickupCollected(struct Pickup* p);
u8 ApSubtankTakenBit(u8 n);
void ApTakeSubtank(u8 n);

/*
  Disk drops by enemy spawn point (ap_enemy_marker.c)
  Also marks enemies with an icon.
*/
#define AP_DROP_MARK_SHIFT 2
#define AP_DROP_MARK_NONE 0
#define AP_SPAWN_HAS_MARKER (1 << 8)
#define AP_SPAWN_PILLAR (1 << 7)     /* a moved Pillar Cannon, which has a new pillar graphic */
#define AP_SPAWN_HAS_PILLAR (1 << 9) 
#define AP_SPAWN_PUFF (1 << 5)       /* randomized Volcaire */
#define AP_SPAWN_PUFFED (1 << 10)    /* timer value's puff, the timer stands still while paused */

struct Entity;
u8 ApDropMarkOf(const struct Entity* e);
void ApUpdateEnemyMarkers(void);
void ApUpdateNpcMarkers(void);
#define AP_CHUTE_ENEMIES 2
void ApChuteDrop(s32 x, s32 y, u8 kind);
#define AP_NEST_ENEMIES 3
void ApNestSpawn(struct Entity* nest, u8 kind1, u8 kind2, u8 kind3);
struct SpawnedEntity* ApAllocStageEntity(void);
u8 ApDropDisk(const struct Entity* e, u8 mark);

struct Solid;
bool32 ApCerveauAway(void);
bool32 ApCerveauGuideUpdate(struct Solid* p);

/* ap_disk_menu.c. For the analysis screen's SELECT open-all, and Cerveau's shop page. */
void ApDiskMenuUpdate(struct GameState* g);
bool32 ApDiskShopUpdate(struct GameState* g);

/* Sets a story flag in gCurStory and save.story. */
void ApSetStoryFlag(u8 flag);

/* The stage list's disk readout, "found / total". Both are AP block callers too. */

bool32 ApElfAlwaysOn(u8 elfID);

extern const char_t* const gApStageRevisitTexts[];
extern const char_t* const gApStageStartTexts[];
extern const char_t* const gApImportStartTexts[];  // one per imported stage, src/data/texts/ap_import.s
extern const char_t gApFinalStageName[];

extern const char_t gApElfActiveText[];
#define AP_ITEM_NAME_COUNT (AP_ITEM_DISK_LAST + 1)
extern const char_t* const gApItemNames[AP_ITEM_NAME_COUNT];
#define AP_CAPTION_FRAMES 40  /* How long the text stays after completing. To make things faster. */

#define ApElfPenaltyFree() (gApSeedConfig.cyberElves != AP_ELVES_VANILLA)
#define ApDiskShopOpen(g) ((g)->sceneState.disk.unk_0d != 0)

/*
  Point gStageDiskManager.disk at AP's inventory, or back at the game's.
  Used for when you are in game collecting disks and switches when talking to cerveau.

  AP's inventory is save.savedDisk. Which was used for game over backups in the vanilla game.
*/
#define ApUseApDiskInventory(g) (gStageDiskManager.disk = (g)->save.savedDisk)
#define ApUseGameDiskInventory(g) (gStageDiskManager.disk = (g)->save.disk)

/* ap_trap.c */
bool32 ApStartTrap(u16 apItemID);
void ApTrapUpdate(void);
void ApClearTraps(void);
bool32 ApSlipperyFloor(void);
#define ZERO_SLIPS(z) ((z)->slip || ApSlipperyFloor())

/* Process_Game calls this instead of SwitchProcess(): ApUpdate(), then SwitchProcess(). */
void ApFrameHook(bool32 b);

#else /* !AP */

#define ApInit() ((void)0)
#define ApUpdate() ((void)0)
#define ApMarkLocationChecked(locationID) ((void)0)
#define ApCountForm(form) ((void)0)
#define ApMarkNpcDialogueChecked(textID) ((void)0)
#define ApMarkStageCleared() ((void)0)
#define ApSetRankElf() ((void)0)
#define ApResetMissionFlags() ((void)0)
#define ApOnZeroDied() ((void)0)
#define ApApplyStartingStatus(status) ((void)0)
#define ApFixEquippedWeapons(status) ((void)0)
#define ApHasWeaponAbility(bit) (1)
#define ApChargeTier(weapon) (FULL_CHARGE)
#define ApPrintWeaponStars(weapon) ((void)0)
#define ApLoadChainMenuIcon(tile) ((void)0)
#define ApRequestMissionRerun(stageID) ((void)0)
#define ApTakeMissionRerun(stageID) (0)
#define ApInMissionRerun() (0)
#define ApFrameHook(b) SwitchProcess(b)
#define ApDiskMenuUpdate(g) ((void)0)
#define ApDiskShopUpdate(g) (0)
#define ApDiskShopOpen(g) (0)
#define ApElfAlwaysOn(elfID) (0)
#define ApElfPenaltyFree() (0)
#define ApUseApDiskInventory(g) ((void)0)
#define ApUseGameDiskInventory(g) ((void)0)
#define ZERO_SLIPS(z) ((z)->slip)

#endif /* AP */

#endif /* GUARD_RMZ3_AP_H */
