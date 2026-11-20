#ifndef APP_THEME_H
#define APP_THEME_H

#include "rayclay.h"

#define ICON_DIR "assets/icons/"

/* A finger needs a 44 px target (rcPointerIsCoarse), a mouse 36. The titlebar holds a finger's
   button, and BAR_H is also RC_AppOptions.titlebar.height (main.c), the strip the OS drags by. */
enum { TOUCH_H = 44, ROW_H = 36, BAR_H = TOUCH_H };
enum { SIDEBAR_W = 220, SIDEBAR_PAD = 8, ICON_SIZE = 18, LOGO_SIZE = 22,
       RAIL_W = TOUCH_H + 2 * SIDEBAR_PAD };

/* Every class that names a role (bg-chrome, text-muted-foreground) and every RayClay control
   reads this style, so a color changed here restyles the whole app. */
static inline RC_Style app_style(bool dark) {
    RC_Style style = dark ? rcStyleDark() : rcStyleLight();

    style.primary      = RC_TEAL_700;
    style.primaryHover = RC_TEAL_800;
    return style;
}

#endif
