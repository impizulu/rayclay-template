#ifndef APP_SIDEBAR_H
#define APP_SIDEBAR_H

#include "rayclay.h"
#include "app/theme.h"
#include "app/pages.h"

/* A click sets *page, as a radio sets its value. */
static inline void sidebar(RC_App *app, int *page, bool open) {
    RC_Style style  = rcGetStyle();
    float    height = rcPointerIsCoarse() ? (float)TOUCH_H : (float)ROW_H;

    rcColumn(.id = "sidebar", .p = SIDEBAR_PAD, .scroll = "v", .h = "grow",
             .wType = RC_PX(open ? SIDEBAR_W : RAIL_W),
             .className = "gap-1 bg-surface border-r border-border select-none",
             .transition = "width .2s ease-out") {
        for (int i = 0; i < PAGE_COUNT; i++) {
            const char *id = rcFormat(rcAppArena(app), "nav_%s", PAGES[i].key).chars;
            bool        on = i == *page;

            /* This padding centers the icon in the rail, so it holds still as the sidebar opens. */
            rcRow(.id = id, .focusable = true,
                  .px = (RAIL_W - 2 * SIDEBAR_PAD - ICON_SIZE) / 2.0f,
                  .align = "cl", .w = "grow", .hType = RC_PX(height),
                  .tooltip = open ? NULL : PAGES[i].label,
                  .className = on ? "gap-3 rounded-md bg-primary/15"
                             : "gap-3 rounded-md hover:bg-foreground/5 active:bg-foreground/10") {
                rcSvg(PAGES[i].icon, ICON_SIZE, on ? style.primary : style.textMuted);
                if (open)
                    rcTextC(PAGES[i].label,
                            .className = on ? "text-foreground" : "text-muted-foreground",
                            .wrap = "n");
            }
            if (rcClicked(id))
                *page = i;
        }
    }
    rcScrollbar("sidebar");
}

#endif
