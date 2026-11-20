#ifndef APP_APP_H
#define APP_APP_H

#include <math.h>

#include "rayclay.h"
#include "app/theme.h"
#include "app/pages.h"
#include "app/titlebar.h"
#include "app/sidebar.h"
#include "platform/platform.h"

#define APP_TITLE "RayClay Template"

/* Each page scrolls on its own id, built from its key, so a page opens at its top, not at
   the offset the last page was scrolled to. */
static inline void app_content(RC_App *app, AppState *state) {
    const Page *page = &PAGES[state->page];
    const char *id   = rcFormat(rcAppArena(app), "page_%s", page->key).chars;

    rcColumn(.id = id, .scroll = "v", .w = "grow", .h = "grow", .className = "p-4 sm:p-8") {
        rcColumn(.w = "grow", .className = "gap-6 max-w-xl") {
            page->draw(app, state);
        }
    }
    rcScrollbar(id);
}

static inline void app_layout(RC_App *app, void *userData) {
    AppState   *state = (AppState *)userData;
    RC_Style    style = app_style(state->dark);
    RC_Viewport view  = rcViewport();
    /* Branch on space, never on the OS. Narrower than md, 768 px (a small window, or a big
       zoom), the page keeps its room: the sidebar stays a rail and the titlebar shows no toggle. */
    bool        wide  = view.breakpoint >= RC_BP_MD;

    /* Installed every frame, so the Settings toggle restyles the app and its window. */
    rcSetStyle(style);
    rcWindowSetClearColor(rcAppMainWindow(app), style.background);

    /* The safe area (a phone's status bar and home indicator) is spent once, here. */
    rcColumn(.pt = ceilf(view.safe.top), .pb = ceilf(view.safe.bottom),
             .pl = ceilf(view.safe.left), .pr = ceilf(view.safe.right), .w = "grow", .h = "grow") {
        bool toggle = titlebar(APP_TITLE, wide, state->sidebarOpen);

        if (toggle || (wide && rcModDown(RC_MOD_PRIMARY) && rcKeyPressed(RC_KEY_B)))
            state->sidebarOpen = !state->sidebarOpen;
        rcRow(.w = "grow", .h = "grow") {
            sidebar(app, &state->page, wide && state->sidebarOpen);
            app_content(app, state);
        }
    }
}

#endif
