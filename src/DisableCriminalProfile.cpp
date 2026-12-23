// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Required Notice: Copyright (c) 2026 The Disable Criminal Profile authors
// Disable Criminal Profile: switches the Criminal Profile off for Jason and Lucia in GTA VI story mode, every level of it.
//
// The game calls the Criminal Profile "temperament". For each of the two characters it keeps
//   - a number: 0 is clean, and crimes pull it below 0 towards Psycho;
//   - a stage, 0 to 3, that the game's scripts raise after a long time at the bottom. 3 is permanent: they never
//     clear it, and from then on good deeds no longer count.
// Two layers keep both at 0:
//   1. The game's two functions that judge an act and count it are replaced by ones that do nothing. So nothing is
//      counted, and the notices they send are not sent.
//   2. Every frame both are put back to 0 if they are not, with the functions the game's scripts use for it. That is for
//      a save that is already bad, for a script that sets them itself, and for when layer 1 is not possible.
#include <atomic>
#include <cstdio>
#include "sdk/natives.h"

static const uint32_t kBuild = 1794606036;       // Xbox Series 1.0.2.1, the build all of this was read from
static const uintptr_t kCharacters = 0xA94B7A8;  // that build's pointer to its table of characters, 0 until a game is loaded
static const uint64_t kWitness = 0x69669A8B7D0EE1ED;

// The game's functions of layer 1, and how each one starts: ViceHook replaces them only if these bytes are there.
// judge(character, act, victim) decides what an act is worth and calls count(character, act, factor), which changes the
// number. Scripts reach count without judge. Nothing in the game uses a result of either.
static const uintptr_t kJudge = 0x28493D0, kCount = 0x2848910;
static const unsigned char kJudgeStart[] = {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81, 0xEC, 0x98, 0x01, 0x00, 0x00};
static const unsigned char kCountStart[] = {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81, 0xEC, 0x58, 0x01, 0x00, 0x00};
static std::atomic<unsigned> blocked;
static void judge(void*, const uint32_t*, const void*) { ++blocked; }
static void count(void*, uint32_t, float) { ++blocked; }

struct Character { const char* name; Hash hash; unsigned undone, refused; };
static Character characters[] = {{"Jason", 629037996}, {"Lucia", 803581780}};  // joaat("jason"), joaat("lucia")

static HMODULE self;
static bool noWitnesses = true;
static bool witnessesOff;  // this plugin switched the reports off

template <typename... A>
static void log(const char* format, A... args) {
    char text[256];
    std::snprintf(text, sizeof text, format, args...);
    logLine(text);
}

static float value(Hash who) { return PLAYER::_0xDBC5FD94E329B1B7(who); }
static int stage(Hash who) { return PLAYER::_0x8E7E5529D775CC9F(who); }

// The game's functions use its table of characters without checking that there is one, which is so before a game is loaded.
static bool charactersLoaded() {
    uint64_t table = 0;
    return memRead(static_cast<const char*>(getGameBase()) + kCharacters, &table, sizeof table) && table;
}

static bool block(uintptr_t at, void* with, const unsigned char* start, int size) {
    void* original = nullptr;  // never called
    return hookInstall(self, static_cast<char*>(getGameBase()) + at, with, &original, start, size) > 0;
}

// Puts one character back to 0. False when the game has not taken it for 300 frames in a row.
static bool hold(Character& c) {
    const float was = value(c.hash);
    const int at = stage(c.hash);
    if (was == 0 && at == 0) return true;
    if (was != 0) PLAYER::_0x4FA3A918D3A62600(c.hash, 0.0f);
    if (at != 0) PLAYER::_0xB99BA0E3611EFFBB(c.hash, 0);
    if (value(c.hash) != 0 || stage(c.hash) != 0) return ++c.refused < 300;
    c.refused = 0;
    if (!c.undone++) log("Disable Criminal Profile: %s was at %.1f (stage %d), put back to 0", c.name, was, at);
    return true;
}

// Witnesses report the player or not: a switch on the player's own record of crimes. Some missions use it too, so it is
// set again and again rather than once.
static void setWitnessReports(bool allowed) {
    const Entity me = PLAYER::PLAYER_PED_ID();
    if (ENTITY::DOES_ENTITY_EXIST(me)) vh::invoke<void>(kWitness, me, allowed ? FALSE : TRUE), witnessesOff = !allowed;
}

static void run() {
    if (getGameVersion() != kBuild) {
        log("Disable Criminal Profile: made for game build 1.0.2.1 (%u), this is %u. Doing nothing.", kBuild, getGameVersion());
        for (;;) WAIT(60000);
    }
    const bool judging = block(kJudge, reinterpret_cast<void*>(&judge), kJudgeStart, sizeof kJudgeStart);
    const bool counting = block(kCount, reinterpret_cast<void*>(&count), kCountStart, sizeof kCountStart);
    log("Disable Criminal Profile 1.1: running, the profile is %s, witness reports %s",
        judging && counting ? "switched off" : "put back to 0 every frame (it could not be switched off)",
        noWitnesses ? "off" : "left as they are");
    ULONGLONG witnessAt = 0, reportAt = 0;
    unsigned reported = 0;
    for (;; scriptWait(0)) {
        if (!charactersLoaded()) continue;
        for (Character& c : characters)
            if (!hold(c)) {
                log("Disable Criminal Profile: the game did not keep %s at 0 (%.1f, stage %d). Stopped putting it back.", c.name, value(c.hash), stage(c.hash));
                if (witnessesOff) setWitnessReports(true);
                for (;;) WAIT(60000);
            }
        const ULONGLONG now = GetTickCount64();
        if (noWitnesses && now >= witnessAt) setWitnessReports(false), witnessAt = now + 250;
        const unsigned stopped = blocked, seen = stopped + characters[0].undone + characters[1].undone;
        if (seen != reported && now >= reportAt) {  // at most a line a minute
            log("Disable Criminal Profile: so far %u acts not counted, put back to 0: Jason %u times, Lucia %u times", stopped, characters[0].undone, characters[1].undone);
            reported = seen, reportAt = now + 60000;
        }
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        self = module;
        DisableThreadLibraryCalls(module);
        // DisableCriminalProfile.ini beside the plugin is optional.
        wchar_t ini[MAX_PATH];
        const DWORD n = GetModuleFileNameW(module, ini, MAX_PATH);
        if (n > 4 && n < MAX_PATH) {
            wcscpy_s(ini + n - 4, 5, L".ini");
            noWitnesses = GetPrivateProfileIntW(L"Settings", L"NoWitnessReports", 1, ini) != 0;
        }
        // ViceHook's reload (Insert): give the witnesses back.
        unloadHandlerRegister(module, [] { if (witnessesOff) setWitnessReports(true); });
        scriptRegister(module, run);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(self);
    }
    return TRUE;
}
