#include "app/app.h"

int main(void) {
    /* Static: on the web rcRunApp never returns, and main's stack is gone while the app runs. */
    static AppState state = { .sidebarOpen = true, .dark = true };
    RC_AppOptions options = {
        .width = 960, .height = 620, .title = APP_TITLE,
        .frame = RC_WINDOW_FRAME_NONE,
        .layoutCallback = app_layout, .userData = &state,
        .titlebar = { .height = BAR_H },
        /* A phone's width, the narrowest the layout is drawn for. Left 0, the floor counts only
           the window controls, and the logo would push one off the titlebar. */
        .minWidth = 320,
        .iconPath = ICON_DIR "app-icon.png",
    };

    return rcRunApp(&options);
}
