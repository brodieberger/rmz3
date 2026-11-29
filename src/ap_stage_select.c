#include "ap.h"

#include "ap_import.h"
#include "ap_mugshot.h"
#include "constants/flag.h"
#include "constants/game.h"
#include "constants/motion/static.h"
#include "constants/song.h"
#include "constants/stage_id.h"
#include "entity.h"
#include "game.h"
#include "gfx.h"
#include "motion.h"
#include "global.h"
#include "input.h"
#include "score.h"
#include "sound.h"
#include "stagerun.h"
#include "story.h"
#include "text.h"
#include "vfx.h"

#if AP

struct VFX* CreateStageBossMugshots(void* selection);
void FUN_080c5f98(struct Entity* p);

#define AP_SELECT_PAGE_SIZE 4
#define AP_SELECT_ART_PAGES 3
#define AP_SELECT_OWN_PAGES (AP_SELECT_ART_PAGES + 1)
#define AP_SELECT_MISSION_COUNT (AP_SELECT_OWN_PAGES * AP_SELECT_PAGE_SIZE)
/*
  Imported stage. Can hold many more pages, but this is a temporary solution.
*/
#define AP_SELECT_PAGE_COUNT (AP_SELECT_OWN_PAGES + ((ApImportCount() + AP_SELECT_PAGE_SIZE - 1) / AP_SELECT_PAGE_SIZE))
#define ApSelectMissionAt(g, slot) (((g)->unk_006 * AP_SELECT_PAGE_SIZE) + (slot))

/*
  CreateStageBossMugshots work[0]
*/
#define AP_MUGSHOT_CHILD 1
#define AP_MUGSHOT_CURSOR 2

/* updateBossMugshot mode[1] after animation plays. */
#define AP_MUGSHOT_SETTLED 3
#define AP_MUGSHOT_STATIC MOTION(SM207_MISSION_DONE_MUGSHOT, 0)

/*
  Backing out ends the conversation
*/
#define AP_SELECT_EXIT_STATE 8

/* Vanilla game uses a lockout before state 7 takes input, so a held A does not fall through. */
#define AP_SELECT_OPEN_DELAY 0x3C
/*
  Frames between destroying a page and creating the next one.
*/
#define AP_SELECT_CREATE_DELAY 2

/*
  Mission index -> stage ID.
  Only the first four have any art.
*/
static const u8 sApMissionStage[AP_SELECT_MISSION_COUNT] = {
    2, 3, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 1, 6, 15, 16,
};

/* The import a mission shows: the legacy page's, or one in a Zero 3 stage's slot. AP_SLOT_OWN if none. */
static u8 ApSelectImportOf(s16 mission) {
  u8 stageID;

  if (mission >= AP_SELECT_MISSION_COUNT) {
    return (u8)(mission - AP_SELECT_MISSION_COUNT);
  }
  stageID = sApMissionStage[mission];
  if (stageID == AP_STAGE_FINAL) {
    return AP_SLOT_OWN;
  }
  return gApSeedConfig.slotImport[stageID - 1];
}

#define ApSelectStageOf(mission) ((ApSelectImportOf(mission) != AP_SLOT_OWN) ? STAGE_NONE : sApMissionStage[mission])
#define ApSelectSelectedStage(g) ApSelectStageOf(ApSelectMissionAt(g, (g)->frames))
#define ApSelectHandle(g) ((struct Entity**)(g)->sceneState.raw)
#define ApSelectPageOf(g) ((g)->unk_006)

/* from charmap-us.txt. Letters are 'A' = 0x0B upwards. */
#define AP_CHAR_SPACE 0x00

#define AP_SELECT_LABEL_X 2
#define AP_SELECT_NAME_X 9
#define AP_SELECT_DISKS_X 9
#define AP_SELECT_RANK_X 16
#define AP_SELECT_CLEARS_X 10

#define AP_SELECT_NAME_Y 13
#define AP_SELECT_DISKS_Y 15
#define AP_SELECT_RANK_Y 17
#define AP_SELECT_TALL_Y 11  // the box two rows taller
#define AP_SELECT_HELD_X 14
#define AP_SELECT_TALLY_LABEL_X 16
#define AP_SELECT_TALLY_X 24

/* RANK_F to RANK_S */
#define AP_SELECT_RANK_COUNT 7

extern const char_t gApSelectStageLabel[];
extern const char_t gApSelectDisksLabel[];
extern const char_t gApSelectElvesLabel[];
extern const char_t gApSelectItemsLabel[];
extern const char_t gApSelectLivesLabel[];
extern const char_t gApSelectBossesLabel[];
extern const char_t gApSelectRankLabel[];
extern const char_t gApSelectUnplayed[];
extern const char_t gApSelectClearsLabel[];
extern const char_t gApSelectHeldLabel[];
extern const char_t* const gApSelectInfoLines[4];
extern const char_t gApSelectRankLetters[];

/*
  PrintString pointer
*/
EWRAM_DATA static char_t sApSelectRankLine[12] = {0};
EWRAM_DATA static char_t sApSelectTallyText[AP_TALLY_KINDS][8] = {0};
EWRAM_DATA static char_t sApSelectHeldLine[8] = {0};

/* SELECT swaps the box for gApSelectInfoLines */
EWRAM_DATA static bool8 sApSelectInfo = FALSE;

/* Counting is too slow for every frame, so only on a new stage */
EWRAM_DATA static u8 sApSelectTallyStage = AP_TALLY_NONE;

/* Set once the current page is up. Cleared by every page increment. */
EWRAM_DATA static bool8 sApSelectBuilt = FALSE;

/*
  The slot the cursor is on.
*/
EWRAM_DATA static s16 sApSelectSlot = 0;

/* Page turns run vanilla's exit and fly-in at double speed */
EWRAM_DATA static bool8 sApSelectTurned = FALSE;

/* The final stage is the one with no entry in the game's own free-run name table. */
static void ApSelectPrintName(u8 stageID, u32 x, u32 y) {
  if (stageID == STAGE_NONE) {
    PrintString(ApImportName(gApImportSelected), x, y);
  } else if (stageID == AP_STAGE_FINAL) {
    PrintString(gApFinalStageName, x, y);
  } else {
    PrintString(STRING(gFreeRunStageNameIdxs[stageID - 1]), x, y);
  }
}

/*
  The final stage's third line: stages cleared at the seed's rank, of those it needs.
*/
static void ApSelectPrintClears(void) {
  char_t* p = sApSelectRankLine;

  p = ApPutNumber(p, ApStagesCleared());
  *p++ = AP_CHAR_SLASH;
  p = ApPutNumber(p, gApSeedConfig.requiredStages);
  *p = AP_CHAR_END;

  PrintString(gApSelectClearsLabel, AP_SELECT_LABEL_X, AP_SELECT_RANK_Y);
  PrintString(sApSelectRankLine, AP_SELECT_CLEARS_X, AP_SELECT_RANK_Y);
}

/*
  Last line: the best rank earned here, with a star for the rank check, or Unplayed.
*/
static void ApSelectPrintRank(u8 stageID) {
  u8 packedRank = ApStageBestRank(stageID);
  u16 rankCheck = ApStageRankLocation(stageID);
  char_t* p = sApSelectRankLine;

  PrintString(gApSelectRankLabel, AP_SELECT_LABEL_X, AP_SELECT_RANK_Y);
  if ((packedRank == AP_RANK_NONE) || (packedRank > AP_SELECT_RANK_COUNT)) {
    PrintString(gApSelectUnplayed, AP_SELECT_RANK_X, AP_SELECT_RANK_Y);
    return;
  }
  *p++ = gApSelectRankLetters[packedRank - 1];
  // Star filled once the rank check is in
  if (rankCheck != 0) {
    *p++ = AP_CHAR_SPACE;
    *p++ = AP_CHAR_SPACE;
    *p++ = ApLocationFound(rankCheck) ? AP_CHAR_STAR_FULL : AP_CHAR_STAR_EMPTY;
  }
  *p = AP_CHAR_END;
  PrintString(sApSelectRankLine, AP_SELECT_RANK_X, AP_SELECT_RANK_Y);
}

/*
  The results screen's counts for this stage, two to a line. The final stage has no 1-UPs and one
  boss, so its second line is the disks held of those it needs instead.
*/
static void ApSelectPrintTally(u8 stageID) {
  u8 stage = (u8)((stageID == STAGE_NONE) ? AP_TALLY_LEGACY + gApImportSelected : stageID - 1);
  u8 found[AP_TALLY_KINDS];
  u8 total[AP_TALLY_KINDS];
  u8 kind;
  char_t* p;

  if (stage != sApSelectTallyStage) {
    sApSelectTallyStage = stage;
    ApTallyCount(stage, found, total);
    for (kind = 0; kind < AP_TALLY_KINDS; kind++) {
      p = ApPutNumber(sApSelectTallyText[kind], found[kind]);
      *p++ = AP_CHAR_SLASH;
      p = ApPutNumber(p, total[kind]);
      *p = AP_CHAR_END;
    }
  }

  PrintString((stageID == STAGE_NONE) ? gApSelectElvesLabel : gApSelectDisksLabel, AP_SELECT_LABEL_X, AP_SELECT_NAME_Y);
  PrintString(sApSelectTallyText[AP_TALLY_DISK], AP_SELECT_DISKS_X, AP_SELECT_NAME_Y);
  PrintString(gApSelectItemsLabel, AP_SELECT_TALLY_LABEL_X, AP_SELECT_NAME_Y);
  PrintString(sApSelectTallyText[AP_TALLY_ITEM], AP_SELECT_TALLY_X, AP_SELECT_NAME_Y);
  if (stageID == AP_STAGE_FINAL) {
    p = ApPutNumber(sApSelectHeldLine, (u8)gAp.disksOwned);
    *p++ = AP_CHAR_SLASH;
    p = ApPutNumber(p, (u8)gApSeedConfig.requiredDisks);
    *p = AP_CHAR_END;
    PrintString(gApSelectHeldLabel, AP_SELECT_LABEL_X, AP_SELECT_DISKS_Y);
    PrintString(sApSelectHeldLine, AP_SELECT_HELD_X, AP_SELECT_DISKS_Y);
    return;
  }
  PrintString(gApSelectLivesLabel, AP_SELECT_LABEL_X, AP_SELECT_DISKS_Y);
  PrintString(sApSelectTallyText[AP_TALLY_LIFE], AP_SELECT_DISKS_X, AP_SELECT_DISKS_Y);
  PrintString(gApSelectBossesLabel, AP_SELECT_TALLY_LABEL_X, AP_SELECT_DISKS_Y);
  PrintString(sApSelectTallyText[AP_TALLY_BOSS], AP_SELECT_TALLY_X, AP_SELECT_DISKS_Y);
}

/*
  The text window's frame grown two rows up for a fourth line, or put back for the operator.
  Every frame, since the window resets its own rows on a page turn.
*/
#define AP_BOX_BLANK 0x3C0
#define AP_BOX_CORNER 0x2C1
#define AP_BOX_TOP 0x2C5
#define AP_BOX_SIDE_TOP 0x2C2
#define AP_BOX_SIDE 0x2C7
#define AP_BOX_MIRROR 0x400
#define AP_BOX_RIGHT 29

static void ApSelectTallBox(bool32 tall) {
  u16* map = gTextWindow.buffer;
  u8 top = tall ? AP_SELECT_TALL_Y : AP_SELECT_NAME_Y;
  u8 y;
  u8 x;

  for (y = AP_SELECT_TALL_Y - 1; y <= AP_SELECT_NAME_Y; y++) {
    u16 edge = AP_BOX_BLANK;
    u16 fill = AP_BOX_BLANK;

    if (y == top - 1) {
      edge = AP_BOX_CORNER;
      fill = AP_BOX_TOP;
    } else if (y == top) {
      edge = AP_BOX_SIDE_TOP;
    } else if (y > top) {
      edge = AP_BOX_SIDE;
    }
    map[y * 32] = edge;
    map[y * 32 + AP_BOX_RIGHT] = (edge == AP_BOX_BLANK) ? AP_BOX_BLANK : (u16)(edge | AP_BOX_MIRROR);
    if (y < AP_SELECT_NAME_Y) {
      for (x = 1; x < AP_BOX_RIGHT; x++) {
        map[y * 32 + x] = fill;
      }
    }
  }
  gTextPrinter.startY = top;
  gTextPrinter.endY = (u8)(AP_SELECT_RANK_Y + 2 - top);
  gWindowRegBuffer.winV.half[0] = WIN_RANGE2((top * 8) - 2, ((AP_SELECT_RANK_Y + 2) * 8) + 2);
}

/*
  Picks which four portraits to spawn from the story tier.
  Should probably be replaced so that you go to the most recent page you were looking at.
*/
static struct Entity* ApSelectCreatePage(struct GameState* g) {
  u8* flags = gCurStory.s.gameflags;
  u8 saved1 = flags[1];
  u8 saved2 = flags[2];
  struct Entity* mugshots;

  CLEAR_FLAG(flags, FLAG_FIRST4_DONE);
  mugshots = (struct Entity*)CreateStageBossMugshots(&g->frames);

  flags[1] = saved1;
  flags[2] = saved2;
  return mugshots;
}

static const u16 sApSelectPageSheet[AP_SELECT_ART_PAGES] = {
    SM205_MISSION_MUGSHOT,
    SM206_MISSION_MUGSHOT,
    SM208_MISSION_MUGSHOT,
};

/*
  Page 3's four portraits (Ones with no mission art)
*/
static void ApSelectLoadNamelessArt(void) {
  u8 i;

  MemCopy32(gApMugshotTiles, (void*)(VRAM + BG_VRAM_SIZE + (AP_MUGSHOT_TILE * 32)),
            sizeof(gApMugshotTiles));
  for (i = 0; i < AP_MUGSHOT_COUNT; i++) {
    MemCopy32(gApMugshotPalette[i], &gPaletteManager.buf[(16 + AP_MUGSHOT_PAL + i) * 16],
              sizeof(gApMugshotPalette[i]));
  }
}

#define AP_PORTRAIT_SIZE 6  // tiles a side

EWRAM_DATA static u32 sApSelectPortrait[AP_PORTRAIT_SIZE * AP_PORTRAIT_SIZE][8] = {0};

/*
  An import's Zero 2 portrait over a slot
*/
static void ApSelectLoadPortrait(u8 slot, u8 import) {
  const struct ApImportedStage* imp = &gApImportedStages[import];
  u32(*cell)[8] = (u32(*)[8])(VRAM + BG_VRAM_SIZE + ((AP_MUGSHOT_TILE + (slot * AP_MUGSHOT_TILES)) * 32));
  u8 x = (u8)((slot & 1) * (AP_MUGSHOT_SHIFT / 8));
  u8 y = (u8)((slot >> 1) * (AP_MUGSHOT_SHIFT / 8));
  u8 tile, row;
  u32 v;

  LZ77UnCompWram(imp->portrait, sApSelectPortrait);
  CpuFill32(0, cell, AP_MUGSHOT_TILES * 32);
  for (tile = 0; tile < AP_PORTRAIT_SIZE * AP_PORTRAIT_SIZE; tile++) {
    for (row = 0; row < 8; row++) {
      v = sApSelectPortrait[tile][row];
      v = ((v >> 4) & 0x0F0F0F0F) | ((v & 0x0F0F0F0F) << 4);
      v = ((v >> 8) & 0x00FF00FF) | ((v & 0x00FF00FF) << 8);
      cell[(((tile / AP_PORTRAIT_SIZE) + y) * 8) + x + (AP_PORTRAIT_SIZE - 1 - (tile % AP_PORTRAIT_SIZE))][row] =
          (v >> 16) | (v << 16);
    }
  }
  MemCopy32(imp->portraitPalette, &gPaletteManager.buf[(16 + AP_MUGSHOT_PAL + slot) * 16], 16 * sizeof(u16));
}

static void ApSelectLoadPageArt(struct GameState* g) {
  s16 page = ApSelectPageOf(g);
  u8 import;
  u8 slot;

  if (page < AP_SELECT_ART_PAGES) {
    LOAD_STATIC_GRAPHIC(sApSelectPageSheet[page]);
  } else if (page == AP_SELECT_ART_PAGES) {
    ApSelectLoadNamelessArt();
  }
  for (slot = 0; slot <= g->unk_008[0]; slot++) {
    import = ApSelectImportOf(ApSelectMissionAt(g, slot));
    if (import != AP_SLOT_OWN) {
      ApSelectLoadPortrait(slot, import);
    }
  }
}

/*
  Jitter animation for a stage that is locked.
*/
static void ApSelectShakeStatic(struct Entity* p) {
  u8 xflip, yflip;

  p->work[3] = (u8)gStageRun.frame;
  xflip = (u8)((p->work[3] >> 2) & 1);
  yflip = (u8)((p->work[3] >> 3) & 1);

  p->flags = (u8)((p->flags & ~(X_FLIP | Y_FLIP)) | (xflip ? X_FLIP : 0) | (yflip ? Y_FLIP : 0));
  (p->spr).xflip = xflip;
  (p->spr).yflip = yflip;
  (p->spr).oam.xflip = xflip;
  (p->spr).oam.yflip = yflip;

  (p->unk_coord).x = (p->coord).x - (xflip << 8);
  (p->unk_coord).y = (p->coord).y - (yflip << 8);
  (p->spr).c = &p->unk_coord;
}

static void ApSelectStylePortrait(struct Entity* p, u8 slot, bool32 open) {
  motion_t want = open ? MOTION(SM205_MISSION_MUGSHOT, slot) : AP_MUGSHOT_STATIC;

  if (p->motionID != (motion_id_t)(want >> 8)) {
    p->palID = (u8)((want == AP_MUGSHOT_STATIC) ? 0 : slot);
    SetMotion(p, want);
    UpdateEntityAnim(p);
  }
  (p->d).x = (s32)want;

  if (!open && (p->mode[1] == AP_MUGSHOT_SETTLED)) {
    ApSelectShakeStatic(p);
    return;
  }

  p->work[3] = 0;
  p->flags &= ~(X_FLIP | Y_FLIP);
  (p->spr).xflip = FALSE;
  (p->spr).yflip = FALSE;
  (p->spr).oam.xflip = FALSE;
  (p->spr).oam.yflip = FALSE;
  (p->spr).c = &p->coord;
}

static void ApSelectStyleRow(struct GameState* g) {
  struct EntityHeader* h = gVFXHeaderPtr;
  struct Entity* p = h->head;
  s16 mission;
  u8 import;
  bool32 open;

  while (p != (struct Entity*)&h->tail) {
    // Cursor's fade-in, 0x20..0, kept with the fly-in
    if (sApSelectTurned && (p->id == VFX_MISSION_INFO) && (p->work[0] == AP_MUGSHOT_CURSOR) &&
        (p->mode[0] == ENTITY_UPDATE) && (p->mode[1] == 1) && (p->work[2] != 0)) {
      p->work[2]--;
    }
    if ((p->id == VFX_MISSION_INFO) && (p->work[0] == AP_MUGSHOT_CHILD) &&
        (p->work[1] < AP_SELECT_PAGE_SIZE)) {
      if (p->work[1] > g->unk_008[0]) {  // No stage in this slot
        p->flags &= ~DISPLAY;
      } else if (p->mode[1] != 0) {
        mission = ApSelectMissionAt(g, p->work[1]);
        import = ApSelectImportOf(mission);
        open = (import != AP_SLOT_OWN) ? ApImportOpen(import) : ApStageUnlocked(sApMissionStage[mission]);
        if (sApSelectTurned && (p->mode[1] == 1) && (p->work[2] != 0)) {
          p->work[2]--;
        }
        ApSelectStylePortrait(p, p->work[1], open);
      }
    }
    p = p->next;
  }
}

/*
  The old row's exit, sped up. TRUE until it is gone.
  Portraits squash out over work[2] 0..16, the cursor fades over 16..0.
*/
static bool32 ApSelectRowLeaving(void) {
  struct EntityHeader* h = gVFXHeaderPtr;
  struct Entity* p = h->head;
  bool32 leaving = FALSE;

  while (p != (struct Entity*)&h->tail) {
    if (p->id == VFX_MISSION_INFO) {
      if (p->work[0] == AP_MUGSHOT_CHILD) {
        if ((p->mode[1] == 5) && (p->work[2] < 15)) {
          p->work[2]++;
        }
        leaving = TRUE;
      } else if (p->work[0] == AP_MUGSHOT_CURSOR) {
        if ((p->mode[0] == ENTITY_DIE) && (p->mode[1] == 1) && (p->work[2] > 1)) {
          p->work[2]--;
        }
        leaving = TRUE;
      }
    }
    p = p->next;
  }
  return leaving;
}

static void ApSelectSetPage(struct GameState* g, s16 page) {
  s16 last = AP_SELECT_PAGE_SIZE - 1;
  s16 imports = (s16)(ApImportCount() - (page - AP_SELECT_OWN_PAGES) * AP_SELECT_PAGE_SIZE);

  if ((page >= AP_SELECT_OWN_PAGES) && (imports < AP_SELECT_PAGE_SIZE)) {
    last = (s16)(imports - 1);
  }
  g->unk_006 = page;
  g->unk_008[0] = last;
  g->frames = sApSelectSlot = 0;
}

/*
  Fix for Boss portraits stealing the palette used by the AP item pop up sprites.
*/
static void ApSelectRestorePickupPalette(void) {
  LOAD_STATIC_GRAPHIC(SM167_LIFE_ENERGY + gSystemSavedata.lifeEnergy);
}

static void ApSelectTearDown(struct GameState* g) {
  struct Entity** handle = ApSelectHandle(g);
  struct EntityHeader* h = gVFXHeaderPtr;
  struct Entity* p = h->head;

  if (*handle != NULL) {
    FUN_080c5f98(*handle);
    *handle = NULL;
  }
  while (p != (struct Entity*)&h->tail) {
    if ((p->id == VFX_MISSION_INFO) && (p->work[0] == AP_MUGSHOT_CHILD) && (p->mode[1] < AP_MUGSHOT_SETTLED)) {
      FUN_080c5f98(p);
    }
    p = p->next;
  }
  sApSelectBuilt = FALSE;
}

/*
  Turn to the next or previous page, wrap to the start or end
*/
static void ApSelectTurnPage(struct GameState* g, s16 step) {
  s16 page = (s16)((ApSelectPageOf(g) + step + AP_SELECT_PAGE_COUNT) % AP_SELECT_PAGE_COUNT);

  PlaySound(SE_CURSOR);
  ApSelectTearDown(g);
  sApSelectTurned = TRUE;
  ApSelectSetPage(g, page);
  if (step < 0) {
    g->frames = sApSelectSlot = g->unk_008[0];
  }
  g->unk_008[1] = 0;
}

/*
  The portrait stage select
*/
void ApStageSelect(struct GameState* g) {
  struct Entity** handle = ApSelectHandle(g);
  TextWindowText* w = &gTextWindow.text;
  u8 import;
  u8 stageID;

  switch (g->mode[3]) {
    case 6: {
      /*
        Advances the flag where Cerveau tells you to talk to Ciel in the intro.
      */
      ApSetStoryFlag(FLAG_10);
      ApSetStoryFlag(FLAG_8);

      *handle = NULL;
      sApSelectBuilt = FALSE;
      sApSelectTurned = FALSE;
      sApSelectInfo = FALSE;
      ApSelectSetPage(g, 0);
      g->unk_008[1] = AP_SELECT_CREATE_DELAY;
      g->mode[3]++;
      return;
    }

    /*
      Leave the conversation.
    */
    case AP_SELECT_EXIT_STATE: {
      if (w->mode != 0) {
        w->flag |= TEXT_FLAG_TERMINATE;
      } else {
        SetGameMode(g, GAMEMODE(MAINGAME, OVERWORLD, 0, 0));
      }
      return;
    }

    case 7: {
      bool32 leaving = FALSE;

      if (sApSelectTurned || (sApSelectBuilt && (w->mode == 0 || w->mode == TEXT_MODE_OPTION))) {
        ApSelectTallBox(TRUE);
        stageID = ApSelectSelectedStage(g);
        if (sApSelectInfo) {
          u8 line;

          for (line = 0; line < 4; line++) {
            PrintString(gApSelectInfoLines[line], AP_SELECT_LABEL_X, (u8)(AP_SELECT_TALL_Y + line * 2));
          }
        } else {
          PrintString(gApSelectStageLabel, AP_SELECT_LABEL_X, AP_SELECT_TALL_Y);
          ApSelectPrintName(stageID, AP_SELECT_NAME_X, AP_SELECT_TALL_Y);
          ApSelectPrintTally(stageID);
          if (stageID == AP_STAGE_FINAL) {
            ApSelectPrintClears();
          } else {
            ApSelectPrintRank(stageID);
          }
        }
      }
      if (sApSelectBuilt) {
        ApSelectStyleRow(g);
      } else {
        leaving = ApSelectRowLeaving();
      }

      if ((w->mode != 0) && (w->mode != TEXT_MODE_OPTION)) {
        return;
      }

      if (!sApSelectBuilt) {
        if (g->unk_008[1] != 0) {
          g->unk_008[1]--;
          return;
        }
        if (leaving) {
          return;
        }
        if ((sApSelectSlot < 0) || (sApSelectSlot > g->unk_008[0])) {
          sApSelectSlot = 0;
        }
        g->frames = sApSelectSlot;
        *handle = ApSelectCreatePage(g);
        if (*handle == NULL) {
          g->mode[3] = AP_SELECT_EXIT_STATE;  // out of entities: leave rather than retry forever
          return;
        }
        ApSelectLoadPageArt(g);
        PrintOptionMessage1(0x13);  // Which mission?
        sApSelectBuilt = TRUE;
        g->unk_008[1] = AP_SELECT_OPEN_DELAY;
      }

      if (gJoypad[0].pressed & R_BUTTON) {
        ApSelectTurnPage(g, 1);
        return;
      }
      if (gJoypad[0].pressed & L_BUTTON) {
        ApSelectTurnPage(g, -1);
        return;
      }
      if (gJoypad[0].field3_0x6 & DPAD_RIGHT) {
        if (g->frames >= g->unk_008[0]) {
          ApSelectTurnPage(g, 1);
          return;
        }
        PlaySound(SE_CURSOR);
        g->frames++;
      } else if (gJoypad[0].field3_0x6 & DPAD_LEFT) {
        if (g->frames <= 0) {
          ApSelectTurnPage(g, -1);
          return;
        }
        PlaySound(SE_CURSOR);
        g->frames--;
      }

      if (gJoypad[0].pressed & SELECT_BUTTON) {
        PlaySound(SE_CURSOR);
        sApSelectInfo = !sApSelectInfo;
      }

      sApSelectSlot = g->frames;
      import = ApSelectImportOf(ApSelectMissionAt(g, g->frames));
      if (import != AP_SLOT_OWN) {
        gApImportSelected = import;
      }
      stageID = ApSelectSelectedStage(g);

      if (g->unk_008[1] != 0) {
        g->unk_008[1]--;
        return;
      }

      if (gJoypad[0].pressed & B_BUTTON) {
        PlaySound(SE_NO);
        ApSelectTearDown(g);
        ApSelectRestorePickupPalette();
        ApSelectTallBox(FALSE);
        g->mode[3] = AP_SELECT_EXIT_STATE;
        return;
      }

      if (!(gJoypad[0].pressed & A_BUTTON)) {
        return;
      }
      if (!ApStageUnlocked(stageID)) {
        PlaySound(SE_NOT_ALLOWED);
        return;
      }

      PlaySound(SE_YES);
      ApSelectTearDown(g);
      ApSelectRestorePickupPalette();
      ApSelectTallBox(FALSE);
      if (stageID == STAGE_NONE) {
        ApImportSelect(gApImportSelected);
      }
      g->frames = (s16)(stageID - 1);
      g->mode[3] = 15;
      return;
    }
  }
}

#endif /* AP */
