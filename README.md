# RayClay Template

A starter app for [RayClay](https://github.com/impizulu/rayclay) with a custom titlebar, a
collapsible sidebar, browser-style zoom and a page that calls a web API. The app follows RayClay
best practices and is structured to be scalable.

To make it yours, set `APP_TITLE` in `src/app/app.h`, replace every `app` in `CMakeLists.txt`
with your program's name (it is then `build/<name>`, on Windows `build\Release\<name>.exe`), and
replace the logo (`rayclay-logo-mono.svg`) and the window icon (`app-icon.png`) in
`assets/icons/` with your own under the same names. `LICENSE` covers the template's code: keep
its notice in your app and add your own copyright line above it.

## Prerequisites

CMake 3.21 or newer, git, and a C11 compiler (the app's own code needs only C99):

- Debian, Ubuntu: `sudo apt install build-essential cmake git pkg-config xorg-dev libwayland-dev
  libxkbcommon-dev libgl1-mesa-dev`
- macOS: `xcode-select --install`, and CMake from [cmake.org](https://cmake.org) or Homebrew.
- Windows: Visual Studio with the "Desktop development with C++" workload, and
  [Git](https://git-scm.com). Run the commands in a "Developer PowerShell for VS".

## Build and run

```
cmake -S . -B build
cmake --build build --config Release --parallel 4
./build/app                     # Windows: .\build\Release\app.exe
```

For a Debug build, configure with `-DCMAKE_BUILD_TYPE=Debug` and build with `--config Debug`
(Windows: `.\build\Debug\app.exe`). Every build copies `assets/` beside the program, so the app
finds its icons wherever it starts from.

## The RayClay version

The first configure downloads RayClay into `build/_deps/` at the tag `CMakeLists.txt` names,
`GIT_TAG v1.1`. To move to a later release, set `GIT_TAG` to a later tag from RayClay's
[tags](https://github.com/impizulu/rayclay/tags) and configure again. To build without that
download, clone RayClay once at the tag and point the configure at it (`GIT_TAG` is then not read):

```
git clone --branch v1.1 --depth 1 https://github.com/impizulu/rayclay.git ../rayclay
cmake -S . -B build "-DFETCHCONTENT_SOURCE_DIR_RAYCLAY=../rayclay"
```

## Where things are

```
src/main.c               the window's options; the only file compiled
src/app/app.h            the root layout: titlebar, sidebar and the open page
src/app/pages.h          the app's state, the pages and the table that lists them
src/app/api.h            the app's requests to a server
src/app/titlebar.h       the titlebar
src/app/sidebar.h        the sidebar
src/app/theme.h          sizes and colors
src/platform/platform.h  the one place an operating system may be named (empty)
assets/icons/            the icons, read at run time
```

The headers reach `main.c` through `app.h`, and their functions are `static inline`. To add a
page, write its draw function in `pages.h`, put its icon in `assets/icons/` and give it a row in
`PAGES`: the sidebar and the content area follow the table.

The Network page asks GitHub's public API about RayClay's repository. To call your own server,
change `REPO_URL`, the fields `Repo` keeps and the names `repo_read` reads in `api.h`, and the
page's text in `pages.h`. On Linux RayClay builds its own HTTPS stack with the first build
(x86-64 with GCC or Clang only; elsewhere the page says it was built without RayClay's network
profile), and https needs the system's CA certificates.

RayClay's [guides](https://github.com/impizulu/rayclay/tree/v1.1/docs) go further:
`getting-started.md` explains a frame, its ids and requests (start once, read every frame),
`ui.md` the classes, `api.md` every function, `desktop.md` the titlebar an app draws and how to
ship a Windows app without its console window, `web.md` and `mobile.md` what the web and phones
add, and `examples.md` the example apps.

## Licenses

The app's code is MIT (`LICENSE`). `house.svg`, `globe.svg`, `settings.svg` and `panel-left.svg`
are from [Lucide](https://lucide.dev), under `assets/icons/LICENSE-Lucide.md`. The RayClay logo and
the app icon are RayClay's marks, placeholders for your own. RayClay is MIT: ship its
`third_parties/LICENSES.txt` (in `build/_deps/rayclay-src/`, or your clone) with your app.
