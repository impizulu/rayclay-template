#ifndef APP_PAGES_H
#define APP_PAGES_H

#include "rayclay.h"
#include "app/theme.h"
#include "app/api.h"

/* What the app remembers from one frame to the next. Hover, focus, scroll positions and the
   zoom are RayClay's: read them (rcWindowZoom), never keep a copy. */
typedef struct AppState {
    int  page;
    bool sidebarOpen;
    bool dark;
    Repo repo;
} AppState;

/* sm: as in Tailwind: narrower than 640 px (a small window, or a big zoom), the action goes
   under its keys rather than squeezing beside them. */
static inline void shortcut(const char *keys, const char *action) {
    rcColumn(.className = "gap-1 sm:flex-row sm:gap-4") {
        rcBox(.className = "sm:w-36") {
            rcTextC(keys);
        }
        rcTextC(action, .className = "text-muted-foreground");
    }
}

static inline void home_page(RC_App *app, AppState *state) {
    RC_Window *window  = rcAppMainWindow(app);
    int        percent = (int)(rcWindowZoom(window) * 100.0f + 0.5f);

    (void)state;
    rcTextL("Home", .className = "text-2xl");
    rcColumn(.className = "gap-3") {
        shortcut("Ctrl or Cmd + B", "Show or hide the sidebar (wide windows)");
        shortcut("Ctrl or Cmd + =", "Zoom in");
        shortcut("Ctrl or Cmd + -", "Zoom out");
        shortcut("Ctrl or Cmd + 0", "Reset the zoom");
        shortcut("Ctrl or Cmd + wheel", "Zoom with the mouse");
    }
    rcRow(.align = "cl", .w = "grow", .className = "gap-3 flex-wrap") {
        rcText(rcFormat(rcAppArena(app), "Zoom %d%%", percent));
        if (rcButton("zoom_reset", "Reset", .disabled = percent == 100))
            rcWindowSetZoom(window, 1.0f);
    }
}

/* Draws whichever state the request is in. RayClay draws a frame when the answer arrives. */
static inline void network_page(RC_App *app, AppState *state) {
    RC_FetchResult result = repo_read(&state->repo);
    RC_Arena      *arena  = rcAppArena(app);

    rcTextL("Network", .className = "text-2xl");
    if (result.state == RC_FETCH_PENDING)
        rcTextC("Loading...", .className = "text-muted-foreground");
    else if (result.state == RC_FETCH_FAILED)
        rcTextC(result.message);
    else if (!result.ok)
        rcText(rcFormat(arena, "The server answered %d.", result.status));
    else if (!state->repo.name[0])
        rcTextC("The answer held no repository name.");
    else
        rcText(rcFormat(arena, "%s has %d %s on GitHub.", state->repo.name, state->repo.stars,
                        state->repo.stars == 1 ? "star" : "stars"));
    rcRow() {
        if (rcButton("repo_reload", "Reload", .disabled = result.state == RC_FETCH_PENDING))
            repo_reload(&state->repo);
    }
}

static inline void settings_page(RC_App *app, AppState *state) {
    (void)app;
    rcTextL("Settings", .className = "text-2xl");
    rcToggle("dark_theme", "Dark theme", &state->dark);
}

/* To add a page: write its draw function above and give it a row here. */
typedef struct Page {
    const char *key;
    const char *label;
    const char *icon;
    void (*draw)(RC_App *app, AppState *state);
} Page;

static const Page PAGES[] = {
    { "home",     "Home",     ICON_DIR "house.svg",    home_page },
    { "network",  "Network",  ICON_DIR "globe.svg",    network_page },
    { "settings", "Settings", ICON_DIR "settings.svg", settings_page },
};

enum { PAGE_COUNT = sizeof PAGES / sizeof PAGES[0] };

#endif
