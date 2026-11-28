#include "ap.h"

#include "constants/motion/dynamic.h"
#include "constants/motion/static.h"
#include "constants/stage_id.h"
#include "entity.h"
#include "global.h"
#include "motion.h"
#include "stagerun.h"
#include "text.h"
#include "widget.h"

#if AP

const u8 gApTally[AP_MAX_LOCATION_ID + 1] = {[0 ... AP_MAX_LOCATION_ID] = AP_TALLY_NONE};

/* Row right of EXIT */
#define TALLY_Y8 14
#define TALLY_FIRST_X8 6
#define TALLY_LAST_X8 28
#define TALLY_ICON_TILES 2

static void ApTallyIcon_Init(struct Widget* w);
static void ApTallyIcon_Update(struct Widget* w);
static void ApTallyIcon_Die(struct Widget* w);

// clang-format off
const WidgetRoutine gApTallyIconRoutine = {
    [ENTITY_INIT] =      (void*)ApTallyIcon_Init,
    [ENTITY_UPDATE] =    (void*)ApTallyIcon_Update,
    [ENTITY_DIE] =       (void*)ApTallyIcon_Die,
    [ENTITY_DISAPPEAR] = (void*)DeleteWidget,
    [ENTITY_EXIT] =      (void*)DeleteEntity,
};
// clang-format on

EWRAM_DATA static char_t sApTallyText[AP_TALLY_KINDS][8] = {0};
EWRAM_DATA static u8 sApTallyX8[AP_TALLY_KINDS] = {0};

static u8 ApTallyStage(void) {
  if (gStageRun.id == STAGE_NONE) {
    return (u8)(AP_TALLY_LEGACY + gApImportSelected);
  }
  return (u8)(gStageRun.id - 1);
}

static motion_t ApTallyMotion(u8 kind) {
  switch (kind) {
    case AP_TALLY_DISK:
      if (gStageRun.id == STAGE_NONE) {
        return MOTION(DM144_CYBERELF_NURSE, 0);
      }
      return MOTION(SM176_RESULT_DISK, 0);
    case AP_TALLY_ITEM:
      return MOTION(SM170_ECRYSTAL, 4);
    case AP_TALLY_LIFE:
      return MOTION(SM173_EXLIFE, 9);
  }
  return MOTION(SM014_CHIPICON, 1);
}

static void ApTallyIcon_Init(struct Widget* w) {
  SET_WIDGET_ROUTINE(w, ENTITY_UPDATE);
  InitNonAffineMotion(&w->s);
  if ((w->s).work[0] == AP_TALLY_DISK && gStageRun.id == STAGE_NONE) {
    ResetDynamicMotion(&w->s);
  }
  (w->s).flags |= DISPLAY;
  (w->s).spr.oam.priority = 0;
  SetMotion(&w->s, ApTallyMotion((w->s).work[0]));
  ApTallyIcon_Update(w);
}

static void ApTallyIcon_Update(struct Widget* w) { UpdateEntityAnim(&w->s); }

static void ApTallyIcon_Die(struct Widget* w) { SET_WIDGET_ROUTINE(w, ENTITY_EXIT); }

/* A stage's checks of each kind, and how many are found */
void ApTallyCount(u8 stage, u8* found, u8* total) {
  u16 loc;
  u8 kind;

  for (kind = 0; kind < AP_TALLY_KINDS; kind++) {
    found[kind] = total[kind] = 0;
  }
  for (loc = 1; loc <= AP_MAX_LOCATION_ID; loc++) {
    if (gApTally[loc] == AP_TALLY_NONE || (gApTally[loc] & AP_TALLY_STAGE_MASK) != stage) {
      continue;
    }
    kind = (u8)(gApTally[loc] >> AP_TALLY_KIND_SHIFT);
    total[kind]++;
    if (ApLocationFound(loc)) {
      found[kind]++;
    }
  }
}

/*
  Counts this stage's checks and lays the row out: an icon and found/total per kind,
  a tile apart when the row has room for it. The stage's own clear lands later on this screen,
  so it counts as found already.
*/
void ApResultTallyInit(void) {
  u8 found[AP_TALLY_KINDS];
  u8 total[AP_TALLY_KINDS];
  u8 len[AP_TALLY_KINDS];
  u8 width = 0;
  u8 gap;
  u8 x8 = TALLY_FIRST_X8;
  u16 clear = ApStageClearLocation(gStageRun.id);
  u8 kind;
  char_t* p;
  struct Widget* w;

  ApTallyCount(ApTallyStage(), found, total);
  if (clear != 0 && gApTally[clear] != AP_TALLY_NONE && !ApLocationFound(clear)) {
    found[gApTally[clear] >> AP_TALLY_KIND_SHIFT]++;
  }

  for (kind = 0; kind < AP_TALLY_KINDS; kind++) {
    p = ApPutNumber(sApTallyText[kind], found[kind]);
    *p++ = AP_CHAR_SLASH;
    p = ApPutNumber(p, total[kind]);
    *p = AP_CHAR_END;
    len[kind] = (u8)(p - sApTallyText[kind]);
    width += TALLY_ICON_TILES + len[kind];
  }
  gap = (width + AP_TALLY_KINDS - 1 <= TALLY_LAST_X8 - TALLY_FIRST_X8) ? 1 : 0;

  LOAD_STATIC_GRAPHIC(SM170_ECRYSTAL);
  LOAD_STATIC_GRAPHIC(SM173_EXLIFE);
  for (kind = 0; kind < AP_TALLY_KINDS; kind++) {
    w = AllocEntityLast(gWidgetHeaderPtr);
    if (w != NULL) {
      INIT_WIDGET_ROUTINE(w, AP_WIDGET_TALLY_ICON);
      // Pickups hang from their bottom centre, the chip icon from its corner, the elf from her middle
      (w->s).coord.x = PIXEL(x8 * 8 + ((kind == AP_TALLY_BOSS) ? 0 : 8));
      (w->s).coord.y = PIXEL(TALLY_Y8 * 8 + 13);
      if (kind == AP_TALLY_BOSS) {
        (w->s).coord.y = PIXEL(TALLY_Y8 * 8);
      } else if (kind == AP_TALLY_DISK && gStageRun.id == STAGE_NONE) {
        (w->s).coord.y = PIXEL(TALLY_Y8 * 8 + 9);
      }
      (w->s).work[0] = kind;
    }
    sApTallyX8[kind] = (u8)(x8 + TALLY_ICON_TILES);
    x8 += TALLY_ICON_TILES + len[kind] + gap;
  }
}

void ApResultTallyPrint(void) {
  u8 kind;

  for (kind = 0; kind < AP_TALLY_KINDS; kind++) {
    PrintString(sApTallyText[kind], sApTallyX8[kind], TALLY_Y8);
  }
}

#endif /* AP */
