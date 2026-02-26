#include <stdio.h>
#include <string.h>
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
#include <curl/curl.h>

// Structure to hold player data from C++ / DataStore
typedef struct {
    int userId;
    long beli;
    int isVip;
} Player;

// C Function to check Global Ban via Python API
int check_global_ban(int userId) {
    CURL *curl;
    CURLcode res;
    curl = curl_easy_init();
    if(curl) {
        char url[100];
        sprintf(url, "https://api.deathsquadron.com/check?id=%d", userId);
        curl_easy_setopt(curl, CURLOPT_URL, url);
        // In a real build, we would parse the JSON response here
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return 0; // Return 1 if banned
}

int main(void) {
    // 1. Initialize Lua State (The Engine)
    lua_State *L = luaL_newstate();
    luaL_openlibs(L);

    printf("⚔️ DEATH SQUADRON CORE BOOTING...\n");

    // 2. Load the Game Logic (Lua file)
    if (luaL_dofile(L, "game_logic.lua")) {
        fprintf(stderr, "Error: %s\n", lua_tostring(L, -1));
        return 1;
    }

    // 3. System Loop: Check Global Stock & Rewards
    printf("✅ System Online. Monitoring 41 Pups and Global Events.\n");

    lua_close(L);
    return 0;
}
void award_Dollars(lua_State *L, int userId, int baseAmount) {
    int multiplier = 1;
    
    // Check Weekend status (C logic is faster for time)
    // if (is_weekend()) multiplier = 2;

    int total = baseAmount * multiplier;

    // Push function and arguments to Lua stack
    lua_getglobal(L, "OnRewardClaimed");
    lua_pushinteger(L, userId);
    lua_pushinteger(L, total);
    
    // Call Lua function: OnRewardClaimed(userId, total)
    if (lua_pcall(L, 2, 0, 0) != 0) {
        printf("Error running reward function: %s\n", lua_tostring(L, -1));
    }
}