/*
    api.h - the app's requests to a server. Each one is a token kept in AppState: started
    once, read every frame, freed to ask again. No callback and no thread: a frame never
    waits for the network. To call your own server, change REPO_URL, the fields Repo keeps,
    the names repo_read reads them by, and network_page's text.
*/
#ifndef APP_API_H
#define APP_API_H

#include "rayclay.h"

#define REPO_URL "https://api.github.com/repos/impizulu/rayclay"

typedef struct Repo {
    RC_Fetch fetch;   /* 0 until the first request */
    bool     parsed;
    char     name[64];
    int      stars;
} Repo;

/* Returns the request's state this frame, starting the request on the first call. The
   first call to read a 2xx answer parses it, once, into the fields a page shows: its text
   is RayClay's until rcFetchFree, and a parsed value until rcJsonFree. */
static inline RC_FetchResult repo_read(Repo *repo) {
    RC_FetchResult result;

    if (!repo->fetch)
        repo->fetch = rcFetch(REPO_URL);
    result = rcFetchResult(repo->fetch);
    if (result.ok && !repo->parsed) {
        RC_Json json  = rcJsonParse(result.text, result.length);
        double  stars = rcJsonNumber(json, "stargazers_count", 0.0);

        rcStrCopy(repo->name, rcJsonString(json, "full_name", ""), sizeof repo->name);
        /* The count is the network's word: 1e999 reads as infinity, which no int holds. */
        repo->stars  = stars >= 0.0 && stars < 1e9 ? (int)stars : 0;
        repo->parsed = true;
        rcJsonFree(json);
    }
    return result;
}

static inline void repo_reload(Repo *repo) {
    rcFetchFree(repo->fetch);
    repo->fetch  = 0;
    repo->parsed = false;
}

#endif
