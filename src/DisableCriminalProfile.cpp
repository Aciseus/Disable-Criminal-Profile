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
//
// The game still shows the profile, so that is taken away too (HideProfileUI):
//   - a popup whose text is about the profile is refused where the game queues its popups, as the game refuses one itself;
//   - the Criminal Profile line of the Jason & Lucia page comes from one of the game's scripts. Three places in it get a
//     jump: past the line, and to the level the game has for "none";
//   - the face on the character switch display is a graphic the game makes by its name. It gets an empty one instead.
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <utility>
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

// The game's functions of the popups and the graphics, with how each one starts.
// messageText(type, field, message) gives a text out of a popup a script sends. queueMessage(queue, type, popup) takes a
// finished popup and gives its number; when the game does not want one it deletes the popup and gives 0.
// makeGraphic(movie, name, domain, result, count, values) makes a graphic of the interface from the name of its class.
static const uintptr_t kMessageText = 0x1BCEF20, kQueueMessage = 0x1CA1CD0, kMakeGraphic = 0x14C4EC0;
static const unsigned char kMessageTextStart[] = {0x56, 0x57, 0x48, 0x83, 0xEC, 0x48, 0x31, 0xC0, 0x48, 0x85, 0xC9, 0x0F, 0x84, 0xB5, 0x00, 0x00, 0x00};
static const unsigned char kQueueMessageStart[] = {0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x38, 0x4C, 0x89, 0xC6, 0x45, 0x8B, 0x40, 0x34, 0x89, 0xD3, 0x48, 0x89, 0xCF};
static const unsigned char kMakeGraphicStart[] = {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x60, 0x4C, 0x8B, 0xB9, 0x08, 0x01, 0x00, 0x00, 0x4C, 0x89, 0xCF};
static const uintptr_t kTextTable = 0x6501920;  // what a text of the game starts with (its function table); its label is at +28h
static const uintptr_t kScripts = 0x9DD7BC8;    // the game's list of scripts

// The labels (hashes) of the texts about the profile that a popup can have: the warnings, the levels, what an act did to
// the profile, and the tips about it. Not the Focus tips that only mention it. Sorted.
static const uint32_t kProfileLabels[] = {
    0x0236ab1d, 0x034c7489, 0x04c7a60a, 0x05ebceae, 0x0ae3e954, 0x0afdc8d6, 0x0b257e21, 0x0ed11475, 0x130e4380,
    0x13c8a703, 0x1524db0d, 0x15c91306, 0x18f1b257, 0x1ab9d9bf, 0x20f9f07f, 0x2536196c, 0x259fa52e, 0x28958f75,
    0x2b21d0b0, 0x2ba88075, 0x32198f68, 0x3493a44f, 0x387f7de4, 0x39722dcc, 0x3b54fe09, 0x3de37d27, 0x3eb8eb28,
    0x3f1b2707, 0x3f260b31, 0x416fbbe5, 0x44f2a550, 0x459b69bb, 0x487dc64a, 0x48b28e86, 0x4c548771, 0x4dc0cd68,
    0x4e4770d4, 0x4e6c00af, 0x4ec6fab7, 0x510cd70d, 0x527e66a5, 0x52b87568, 0x53504a70, 0x53507f16, 0x55331bb7,
    0x59cdfe2b, 0x5dbe2526, 0x5e4a7449, 0x5e9035f2, 0x5f2ac14f, 0x607ed588, 0x616afef3, 0x63771e96, 0x642c2768,
    0x66b3f0fb, 0x682a342d, 0x69e37f77, 0x6ae92c7c, 0x6c07da76, 0x6d448fa3, 0x6fd440c6, 0x71c31a94, 0x7528db0d,
    0x7555135b, 0x7855de88, 0x7a6d3ce8, 0x7c5c7dda, 0x7c889544, 0x7cb6c196, 0x7f95e99f, 0x80da2eba, 0x80e43468,
    0x82ab5f69, 0x83e8a573, 0x873b1c4c, 0x8c8d24f7, 0x8d648f44, 0x8f00c09a, 0x90a36d4f, 0x91e458ed, 0x954ac006,
    0x98f4c231, 0x990a6d31, 0x9a936633, 0x9ad95cc8, 0x9b0c6d1c, 0x9cc27427, 0x9fc16787, 0xa73c025b, 0xa9531045,
    0xac26ea9e, 0xae1c3b8a, 0xaeb09881, 0xb0cc9a4f, 0xb1aab156, 0xb2d4cac8, 0xb5c4a9cf, 0xb97f0c8d, 0xb9ba4664,
    0xc1f20546, 0xc83fb5aa, 0xc939a960, 0xc968fae3, 0xcc0366c6, 0xd47bdc2a, 0xd65832fd, 0xd86f3cc9, 0xd9417f72,
    0xdbbcbd8e, 0xdd1c7248, 0xe28f8e6d, 0xe4796c8c, 0xe4b2450c, 0xe4bd127a, 0xe592688f, 0xe5a76bc9, 0xe5bae8fc,
    0xe727c9f5, 0xec0315ad, 0xf54e6b8e, 0xf89186c3, 0xfc93ce19, 0xfceda9fb, 0xfd65835c,
};

struct Character { const char* name; Hash hash; unsigned undone, refused; };
static Character characters[] = {{"Jason", 629037996}, {"Lucia", 803581780}};  // joaat("jason"), joaat("lucia")

static HMODULE self;
static bool noWitnesses = true;
static bool hideUi = true;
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

// Returns ViceHook's number for it, 0 when it is not possible.
static int block(uintptr_t at, void* with, const unsigned char* start, int size, void** original) {
    return hookInstall(self, static_cast<char*>(getGameBase()) + at, with, original, start, size);
}

// The game's own function behind a replaced one. The game runs on, so a call can come in before hookInstall has given it.
template <typename F>
static F own(void* const& function) {
    void* f;
    while (!(f = *const_cast<void* const volatile*>(&function))) SwitchToThread();
    return reinterpret_cast<F>(f);
}

// ---- Popups ----

static bool aboutProfile(uint32_t label) { return std::binary_search(std::begin(kProfileLabels), std::end(kProfileLabels), label); }

typedef char* (*MessageText)(const void*, const uint32_t*, const void*);
typedef uint32_t (*QueueMessage)(void*, uint32_t, char*);
static void *messageText, *queueMessage;  // the game's own
static std::atomic<unsigned> popups;      // refused
static thread_local bool profileText;     // the popup being made on this thread has a text about the profile

// A popup keeps only the finished words of a text, so the text's label is looked at while the popup is made.
static char* messageTextSeen(const void* type, const uint32_t* field, const void* message) {
    char* text = own<MessageText>(messageText)(type, field, message);
    const char* entry = text ? *reinterpret_cast<char**>(text + 0x10) : nullptr;
    if (entry && *reinterpret_cast<const char* const*>(entry) == static_cast<char*>(getGameBase()) + kTextTable)
        profileText |= aboutProfile(*reinterpret_cast<const uint32_t*>(entry + 0x28));
    return text;
}

// The other way to give a popup its text is the label itself. Where that is depends on the kind of popup.
static bool profilePopup(uint32_t type, const char* popup) {
    const auto label = [popup](int at) { return aboutProfile(*reinterpret_cast<const uint32_t*>(popup + at)); };
    switch (type) {
    case 0: return label(0xC8);
    case 2: case 3: case 4: case 6: case 11: return label(0x58);
    case 7: return label(0x58) || label(0x68);
    case 8: return label(0x70);
    case 12: return label(0x90) || label(0xA0);
    default: return false;
    }
}

static uint32_t queueMessageSeen(void* queue, uint32_t type, char* popup) {
    const bool profile = std::exchange(profileText, false) || profilePopup(type, popup);
    if (!profile) return own<QueueMessage>(queueMessage)(queue, type, popup);
    ++popups;
    (**reinterpret_cast<void (***)(void*, int)>(popup))(popup, 1);  // deletes it
    return 0;
}

// ---- The face on the character switch display ----

typedef bool (*MakeGraphic)(void*, const char*, void*, void*, void*, void*);
static void* makeGraphic;              // the game's own
static std::atomic<unsigned> faces;  // not made

// The face stays once it is drawn, whatever the profile is, so it is never made. The empty clip in its place is a kind that
// takes any setting, so what the game sets on the face still has somewhere to go.
static bool makeGraphicSeen(void* movie, const char* name, void* domain, void* result, void* count, void* values) {
    if (name && !std::strcmp(name, "general.hud.TemperamentComp")) ++faces, name = "flash.display.MovieClip";
    return own<MakeGraphic>(makeGraphic)(movie, name, domain, result, count, values);
}

// ---- The line of the Jason & Lucia page ----

// The start of what is there, and the jump that replaces its first 3 bytes. The game's scripts are kept coded in memory.
struct Edit { uint32_t at; unsigned char was[8], jump[3]; };
static const Hash kPageScript = 0x17CA1D94;  // gamemodes
static const Edit pageEdits[] = {
    {0x1E61E7, {0x19, 0xB7, 0xF6, 0xC2, 0x8D, 0x10, 0x53, 0x36}, {0x69, 0x19, 0xA3}},  // to 1E6217, the next line
    {0x297274, {0xF6, 0xC2, 0x59, 0x73, 0x11, 0x2F, 0x1F, 0xCD}, {0x69, 0x19, 0xE3}},  // Jason: to 2972E4, level -1
    {0x297314, {0xF6, 0xC2, 0xA1, 0x9F, 0xFE, 0x3D, 0x1F, 0xCD}, {0x69, 0x19, 0xE3}},  // Lucia: to 297384, level -1
};

template <typename T>
static T at(const char* where, uintptr_t offset) {  // 0 when it cannot be read
    T out{};
    return memRead(where + offset, &out, sizeof out) ? out : T{};
}

// The code of a script, or null while the script is not in memory. As the game's own look-up does it: the name leads to a
// number through a table of chains, the number to an entry, and the entry to the script.
static char* scriptCode(Hash name) {
    const char* list = static_cast<char*>(getGameBase()) + kScripts;
    const auto links = at<const char*>(list, 0x80), chains = at<const char*>(list, 0x90), used = at<const char*>(list, 0x60), entries = at<const char*>(list, 0x38);
    const uint32_t count = at<uint32_t>(list, 0x98);
    if (!links || !chains || !used || !entries || !count) return nullptr;
    uint32_t link = 0;
    if (!memRead(chains + 4 * uintptr_t(name % count), &link, sizeof link)) return nullptr;
    for (int i = 0; i < 1000 && link != ~0u; ++i) {
        uint32_t node[3];  // name, number, next
        if (!memRead(links + 12 * uintptr_t(link), node, sizeof node)) return nullptr;
        if (node[0] != name) { link = node[2]; continue; }
        const uint32_t number = node[1] & 0x3FFFFF;
        if (number == 0x3FFFFF || !(at<unsigned char>(used, number >> 3) >> (number & 7) & 1)) return nullptr;
        const char* script = at<const char*>(entries, uintptr_t(number) * at<uint32_t>(list, 0x40));
        return script && at<Hash>(script, 0x10) == name ? at<char*>(script, 0xE8) : nullptr;
    }
    return nullptr;
}

// Puts the jump there, or what was there back. False when neither of the two is there now.
static bool edit(char* code, const Edit& e, bool jump) {
    unsigned char now[8], want[8];
    if (!memRead(code + e.at, now, sizeof now)) return false;
    memcpy(want, e.was, sizeof want);
    if (jump) memcpy(want, e.jump, sizeof e.jump);
    if (!memcmp(now, want, sizeof now)) return true;
    unsigned char other[8];
    memcpy(other, e.was, sizeof other);
    if (!jump) memcpy(other, e.jump, sizeof e.jump);
    if (memcmp(now, other, sizeof now)) return false;
    // The game runs scripts on several threads, so all of it changes at once. Writing back what is there says if it can.
    if (!memWrite(code + e.at, now, 4)) return false;
    LONG four;
    memcpy(&four, want, sizeof four);
    InterlockedExchange(reinterpret_cast<LONG*>(code + e.at), four);
    return true;
}

static bool leaving;  // the plugin is being unloaded
static void editPage(bool jump) {
    static SRWLOCK lock = SRWLOCK_INIT;
    static int state;  // 1 edited, -1 not possible, 0 the script is not in memory
    AcquireSRWLockExclusive(&lock);
    leaving |= !jump;
    char* code = leaving && jump ? nullptr : scriptCode(kPageScript);
    if (code) {
        // All of the places or none of them.
        bool known = true;
        for (const Edit& e : pageEdits) {
            unsigned char now[8];
            known &= memRead(code + e.at, now, sizeof now) && (!memcmp(now, e.was, 3) || !memcmp(now, e.jump, 3)) && !memcmp(now + 3, e.was + 3, 5);
        }
        bool done = known;
        for (const Edit& e : pageEdits) done = done && edit(code, e, jump);
        if (!done && known) for (const Edit& e : pageEdits) edit(code, e, false);
        if (jump && state != (done ? 1 : -1)) log("Disable Criminal Profile: %s the Jason & Lucia page", done ? "taken off" : "could not be taken off");
        state = done ? 1 : -1;
    } else {
        state = 0;
    }
    ReleaseSRWLockExclusive(&lock);
}

// ---- Both at work ----

static HANDLE early;
static bool popupsOff, facesOff;
static void hideInterface() {
    static SRWLOCK lock = SRWLOCK_INIT;
    static int queueId;
    AcquireSRWLockExclusive(&lock);
    if (hideUi && getGameVersion() == kBuild) {
        if (!facesOff) facesOff = block(kMakeGraphic, reinterpret_cast<void*>(&makeGraphicSeen), kMakeGraphicStart, sizeof kMakeGraphicStart, &makeGraphic) > 0;
        // The first is of no use without the second, and only marks a popup.
        if (queueId <= 0) queueId = block(kQueueMessage, reinterpret_cast<void*>(&queueMessageSeen), kQueueMessageStart, sizeof kQueueMessageStart, &queueMessage);
        if (queueId > 0 && !popupsOff) popupsOff = block(kMessageText, reinterpret_cast<void*>(&messageTextSeen), kMessageTextStart, sizeof kMessageTextStart, &messageText) > 0;
    }
    ReleaseSRWLockExclusive(&lock);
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
    void* original = nullptr;  // never called
    const bool judging = block(kJudge, reinterpret_cast<void*>(&judge), kJudgeStart, sizeof kJudgeStart, &original) > 0;
    const bool counting = block(kCount, reinterpret_cast<void*>(&count), kCountStart, sizeof kCountStart, &original) > 0;
    hideInterface();
    log("Disable Criminal Profile 1.0.1: running, the profile is %s, its popups are %s, witness reports %s",
        judging && counting ? "switched off" : "put back to 0 every frame (it could not be switched off)",
        !hideUi ? "left as they are" : popupsOff ? "off" : "on (they could not be switched off)",
        noWitnesses ? "off" : "left as they are");
    if (hideUi && !facesOff) log("Disable Criminal Profile: could not be taken off the character switch display");
    ULONGLONG witnessAt = 0, reportAt = 0, editAt = 0;
    bool facesTold = false;
    unsigned reported = 0;
    for (;; scriptWait(0)) {
        if (const ULONGLONG now = GetTickCount64(); hideUi && now >= editAt) editPage(true), editAt = now + 500;
        if (faces && !std::exchange(facesTold, true)) log("Disable Criminal Profile: taken off the character switch display");
        if (!charactersLoaded()) continue;
        for (Character& c : characters)
            if (!hold(c)) {
                log("Disable Criminal Profile: the game did not keep %s at 0 (%.1f, stage %d). Stopped putting it back.", c.name, value(c.hash), stage(c.hash));
                if (witnessesOff) setWitnessReports(true);
                for (;;) WAIT(60000);
            }
        const ULONGLONG now = GetTickCount64();
        if (noWitnesses && now >= witnessAt) setWitnessReports(false), witnessAt = now + 250;
        const unsigned stopped = blocked, refused = popups, seen = stopped + refused + characters[0].undone + characters[1].undone;
        if (seen != reported && now >= reportAt) {  // at most a line a minute
            log("Disable Criminal Profile: so far %u acts not counted, %u popups not shown, put back to 0: Jason %u times, Lucia %u times", stopped, refused, characters[0].undone, characters[1].undone);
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
            hideUi = GetPrivateProfileIntW(L"Settings", L"HideProfileUI", 1, ini) != 0;
        }
        // ViceHook's reload (Insert): give the witnesses and the game's script back.
        unloadHandlerRegister(module, [] {
            if (early) WaitForSingleObject(early, 5000), CloseHandle(early), early = nullptr;
            if (witnessesOff) setWitnessReports(true);
            if (hideUi && getGameVersion() == kBuild) editPage(false);
        });
        scriptRegister(module, run);
        // A plugin's script first runs when a script of the game does. By then the face can be there, so this does not wait for it.
        if (hideUi) early = CreateThread(nullptr, 0, [](void*) -> DWORD { hideInterface(); return 0; }, nullptr, 0, nullptr);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(self);
    }
    return TRUE;
}
