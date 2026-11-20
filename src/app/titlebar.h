#ifndef APP_TITLEBAR_H
#define APP_TITLEBAR_H

#include "rayclay.h"
#include "app/theme.h"

/* rcButton draws its icon through a function, so an icon button needs one like this. */
static inline void toggle_icon(float size, RC_Color color) {
    rcSvg(ICON_DIR "panel-left.svg", size, color);
}

/* The app draws its own titlebar (RC_WINDOW_FRAME_NONE). The OS moves the window by the
   element tagged RC_ID_WINDOW_DRAG, over a strip .titlebar.height tall that never zooms, so
   the band is BAR_H tall inside rcUnzoomed(). A press on the band moves the window: a widget
   in it keeps its click only inside a .noDrag element. A Debug build warns if the band is
   missing or its height differs. Returns true the frame the sidebar button is clicked. */
static inline bool titlebar(const char *title, bool sidebarButton, bool sidebarOpen) {
    bool clicked = false;

    rcUnzoomed() {
        /* The band does not zoom and the rail does (rcUnzoomedScale() is 1 / zoom here). Above
           100% zoom the button, or the logo in its place, widens with the rail to stay over its
           icons; below 100% the button keeps the room it needs. */
        float zoom  = 1.0f / rcUnzoomedScale();
        float railW = (float)RAIL_W * (zoom > 1.0f ? zoom : 1.0f);
        float left  = sidebarButton ? 0.0f : (railW - (float)LOGO_SIZE) / 2.0f;

        rcRow(.id = RC_ID_WINDOW_DRAG, .pl = left, .align = "cl", .w = "grow",
              .hType = RC_PX(BAR_H),
              .className = "gap-2 bg-chrome border-b border-border select-none") {
            if (sidebarButton) {
                rcBox(.align = "cc", .wType = RC_PX(railW)) {
                    rcBox(.noDrag = true,
                          .tooltip = sidebarOpen ? "Hide sidebar (Ctrl or Cmd + B)"
                                                 : "Show sidebar (Ctrl or Cmd + B)") {
                        clicked = rcButton("sidebar_toggle", "", .variant = RC_BTN_GHOST,
                                           .leadingIcon = toggle_icon);
                    }
                }
            }
            rcSvg(ICON_DIR "rayclay-logo-mono.svg", LOGO_SIZE, RC_UNSET_COLOR);
            /* min-w-0 lets the title shrink, so a narrow window cuts it before the controls. */
            rcBox(.overflow = "hidden", .className = "min-w-0") {
                rcTextC(title, .className = "text-sm", .wrap = "e");
            }
            rcSpacer() {}
            rcWindowControls();
        }
    }
    return clicked;
}

#endif
