#include "widget.h"

#include "entity.h"
#include "global.h"

extern const WidgetRoutine gMenuWeaponIconRoutine;
extern const WidgetRoutine gMenuComp1Routine;
extern const WidgetRoutine gSquareCursorRoutine;
extern const WidgetRoutine gSubtankIconRoutine;
extern const WidgetRoutine gMenuHPRoutine;
extern const WidgetRoutine gArmorIconsRoutine;
extern const WidgetRoutine gExIconRoutine;
extern const WidgetRoutine gElfMenuItemRoutine;
extern const WidgetRoutine gMenuCursorRoutine;
extern const WidgetRoutine gWidget9Routine;
extern const WidgetRoutine gDiskIconRoutine;
extern const WidgetRoutine gElfIconRoutine;
extern const WidgetRoutine gDiskModalBorderRoutine;
extern const WidgetRoutine gMenuComp13Routine;
#if AP
extern const WidgetRoutine gApTallyIconRoutine;
extern const WidgetRoutine gApFormTileRoutine;
#endif

// clang-format off
#if AP
const WidgetRoutine *const gWidgetFnTable[16] = {
#else
const WidgetRoutine *const gWidgetFnTable[14] = {
#endif
  [0]  = &gMenuWeaponIconRoutine,
  [1]  = &gMenuComp1Routine,
  [2]  = &gSquareCursorRoutine,
  [3]  = &gSubtankIconRoutine,
  [4]  = &gMenuHPRoutine,
  [5]  = &gArmorIconsRoutine,
  [6]  = &gExIconRoutine,
  [7]  = &gElfMenuItemRoutine,
  [8]  = &gMenuCursorRoutine,
  [9]  = &gWidget9Routine,
  [10] = &gDiskIconRoutine,
  [11] = &gElfIconRoutine,
  [12] = &gDiskModalBorderRoutine,
  [13] = &gMenuComp13Routine,
#if AP
  [AP_WIDGET_TALLY_ICON] = &gApTallyIconRoutine,
  [AP_WIDGET_FORM_TILE] = &gApFormTileRoutine,
#endif
};
// clang-format on

// ------------------------------------------------------------------------------------------------------------------------------------

void InitWidgetHeader(struct EntityHeader* h, struct Widget* w, s16 len) {
  s16 i;

  InitEntityHeader(h, ENTITY_WIDGET, &w->s, sizeof(struct Widget), len);
  for (i = 0; i < len; i++) {
    w[i].s.uniqueID = gEntityIDGenerator + i;
  }
  gEntityIDGenerator += len;
  gWidgetHeaderPtr = h;
}

void DeleteWidget(struct Entity* w) {
  w->flags &= ~DISPLAY;
  SET_WIDGET_ROUTINE(w, ENTITY_EXIT);
}
