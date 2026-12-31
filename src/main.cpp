#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define YEOPJARI_WORLD_BALL_WINDOW 1
#include <windows.h>
#include <windowsx.h>
#include <objidl.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <shlobj.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <wtsapi32.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <limits>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
#include <utility>
#include "app_version.h"
#include "pet_state.hpp"
#include "cat_nutrition.hpp"
#include "cat_appearance_visual.hpp"
#include "cat_fish.hpp"
#include "cat_frame_codec.hpp"
#include "cat_behavior.hpp"
#include "cat_random_zoomies.hpp"
#include "cat_keyboard_play.hpp"
#include "cat_frame_timer.hpp"
#include "cat_auto_quiet.hpp"
#include "cat_gait_transition.hpp"
#include "cat_memory.hpp"
#include "cat_mood.hpp"
#include "cat_memory_motion.hpp"
#include "cat_memory_storage.hpp"
#include "cat_routine.hpp"
#include "cat_animation.hpp"
#include "cat_idle_proxy.hpp"
#include "cat_pose_transition.hpp"
#include "cat_video_ground_bridge.hpp"
#include "cat_care_presentation.hpp"
#include "cat_raster_transition.hpp"
#include "cat_odd_eyes.hpp"
#include "cat_registration.hpp"
#include "cat_locomotion_rig.hpp"
#include "cat_articulated_walk.hpp"
#include "cat_motion_gate.hpp"
#include "cat_physics.hpp"
#include "cat_running_jump.hpp"
#include "cat_running_turn.hpp"
#include "cat_lively_motion.hpp"
#include "cat_environment.hpp"
#include "cat_cursor_attack.hpp"
#include "cat_cursor_reach_hop.hpp"
#include "cat_cursor_animation.hpp"
#include "video_action_contacts.generated.hpp"
#include "cat_toy.hpp"
#include "cat_ball_physics.hpp"
#include "cat_ball_play.hpp"
#include "cat_render_geometry.hpp"
#include "cat_render_placement.hpp"
#include "cat_belly_rig.hpp"
#include "cat_species_belly.hpp"
#include "cat_recline_transition.hpp"
#include "cat_hanging_rig.hpp"
#include "cat_preferences.hpp"
#include "cat_species.hpp"
#include <mmsystem.h> // Millisecond animation timing only; no audio playback.
#include "screen_prank.hpp"
#include "update_client.hpp"
#include "update_swap.hpp"
#include "cat_update_notice.hpp"
#include "cat_interaction_settings.hpp"
#include "cat_life_storage.hpp"
#include "cat_species.hpp"
#include "cat_companion.hpp"
#include "cat_furniture_movie.hpp"
#include "cat_ball_movie.hpp"
#include "care_sprites.generated.hpp"
#include "styled_sprites.generated.hpp"
#if __has_include("cream_mesh_walk.generated.hpp")
#include "cream_mesh_walk.generated.hpp"
#define YEOPJARI_HAS_MESH_WALK_REVIEW 1
#else
#define YEOPJARI_HAS_MESH_WALK_REVIEW 0
#endif

using namespace Gdiplus;
void PausePrimaryCarePresentation(std::uint64_t milliseconds);
void ResetPrimaryCarePresentation();
void ReleaseCarePresentation();
constexpr wchar_t kClass[] = L"YeopjariCat.Native.v1";
constexpr wchar_t kTitle[] = L"옆자리 고양이";
constexpr UINT kTrayMessage = WM_APP + 1;
constexpr UINT kShowExisting = WM_APP + 2;
constexpr UINT_PTR kTickTimer = 1;
constexpr UINT kFrameTick = WM_APP+0x39b;
// GUID_CONSOLE_DISPLAY_STATE: 0 off, 1 on, 2 dimmed.
constexpr GUID kConsoleDisplayState{0x6fe69556,0x704a,0x47a0,{0x8f,0x24,0xc2,0x8d,0x93,0x6f,0xda,0x47}};
constexpr int kFeedHotkey = 1, kSnackHotkey = 2, kHideHotkey = 3;
// Retired motion/toy IDs stay inert, including queued older WM_HOTKEYs.
constexpr int kKeyboardHotkey=0x2601;
constexpr UINT kCharacterCommandBase = 2500, kOutfitCommandBase = 2520;
constexpr UINT kWorkInterferenceCommand = 2300, kSeasonalEventsCommand = 2301,kCursorPlayCommand=2303;
constexpr UINT kFishCommand = 2302;
constexpr UINT kKeyboardPlayCommand=2304;
// Fresh IDs: installed action/toy IDs and the companion's 2600 range stay retired/reserved.
constexpr UINT kManualWalkCommand = 2800, kManualRunCommand = 2801, kManualJumpCommand = 2802;
constexpr UINT kWallClimbCommand=2803;
constexpr UINT kFlyHuntCommand=2804;
constexpr UINT kFurnitureFirst=2820;
bool RequestPrimaryFurniture(cat::furniture::Kind);
bool PrepareFurnitureMovie(bool,cat::furniture::Kind,unsigned);
bool FurnitureMovieFailed(bool);
void ReleaseFurnitureMovie(bool);
// Keep the original IDs: retired action, toy and sound IDs are never reused.
enum Command {
    FeedCommand = 1010, SnackCommand = 1011, StatusCommand = 1012,
    PauseCommand = 1013, HideCommand = 1014, BackupCommand = 1015,
    FolderCommand = 1016, QuitCommand = 1017,
    CreamCommand = 1020, SilverCommand = 1021,
    UpdateCheckCommand = 1024, UpdateViewCommand = 1025, UpdateAutomaticCommand = 1026,
    OutfitNoneCommand = 1032, OutfitBowCommand = 1033,
    OutfitScarfCommand = 1034, OutfitCrownCommand = 1035
};
using Motion = cat::animation::Motion;
bool (*liveAuditPointer)(POINT&,bool)=nullptr; // Opt-in fixture sample; null in ordinary startup.
bool liveAuditFixedWorkArea=false;
struct LiveRenderReceipt {cat::animation::Pose pose;cat::physics::Pose physical;ULONGLONG ticks=0;};
LiveRenderReceipt* liveAuditRenderReceipt=nullptr;
constexpr cat::update::Version kVersion{YEOPJARI_VERSION_MAJOR, YEOPJARI_VERSION_MINOR, YEOPJARI_VERSION_PATCH};

struct UpdateState {
    enum class Operation { None, Checking, Downloading } operation = Operation::None;
    struct Result {
        bool success = false;
        cat::update::Manifest manifest;
        std::wstring stagedExe, error;
    } result;
    std::thread worker;
    std::atomic_bool cancel{false}, finished{false};
    std::wstring executable, feedError;
    std::string feed;
    cat::update::Announcement announcement;
    cat::update::Manifest available;
    bool hasUpdate = false, automatic = true, manual = false, applying = false;
    ULONGLONG nextCheck = 0;
    void Stop() {
        cancel.store(true);
        if (worker.joinable()) worker.join();
        if (!result.stagedExe.empty()) {
            cat::update::CleanupStagedDownload(result.stagedExe);
            result.stagedExe.clear();
        }
    }
    ~UpdateState() { Stop(); }
} updates;

// Sheets are registered as RGBA (PNG colour type 6). Release builds embed
// palette copies (type 3, with per-entry alpha) that decode to the same
// 32-bit frames; see tools/compress_embedded_art.py.
constexpr bool EmbeddedSheetColorType(BYTE type) {return type==6||type==3;}
#ifdef YEOPJARI_EMBEDDED_ART
#include "embedded_art.generated.hpp"
inline const char* EmbeddedSheetSha256(int id,const char* registered) {return cat::embedded_art::EmbeddedSha256(id,registered);}
#else
inline const char* EmbeddedSheetSha256(int,const char* registered) {return registered;}
#endif

struct Surface {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr, old = nullptr;
    BYTE* pixels = nullptr;
    int width = 0, height = 0;
    std::unique_ptr<Bitmap> image;
    void Reset() {
        image.reset();
        if (dc && old) SelectObject(dc, old);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
        dc = nullptr; bitmap = old = nullptr; pixels = nullptr; width = height = 0;
    }
    bool Create(int w, int h) {
        Reset();
        BITMAPINFO info{}; info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w; info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1; info.bmiHeader.biBitCount = 32; info.bmiHeader.biCompression = BI_RGB;
        HDC screen = GetDC(nullptr); dc = CreateCompatibleDC(screen);
        bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, reinterpret_cast<void**>(&pixels), nullptr, 0);
        ReleaseDC(nullptr, screen);
        if (!dc || !bitmap || !pixels) { Reset(); return false; }
        old = static_cast<HBITMAP>(SelectObject(dc, bitmap)); width = w; height = h;
        image = std::make_unique<Bitmap>(w, h, w * 4, PixelFormat32bppPARGB, pixels);
        if (image->GetLastStatus() != Ok) { Reset(); return false; }
        return true;
    }
    ~Surface() { Reset(); }
};

struct SpriteAtlas {
    int resourceId=0,baseResourceId=0;
    IStream* stream = nullptr;
    std::unique_ptr<Bitmap> image;
    std::array<Rect, 32> frames{};
    int standingHeight = 1;
    struct Skin {
        int width = 0, height = 0, groundInset = 0;
        std::vector<std::uint32_t> source, deformed, body, head, expression;
        std::unique_ptr<Bitmap> sourceImage, image, bodyImage, headImage, expressionImage;
        std::array<int, 11> controls{};
        cat::cursor_rig::Source cursorParts;
        std::vector<std::uint32_t> cursorPixels;
        std::unique_ptr<Bitmap> cursorImage;
        bool valid = false, partsValid = false;
        // Joint-animated cells get their four work buffers on first use, so a
        // coat that is loaded but never shown keeps only its source pixels.
        bool deformable = false;
        void Reset() {
            sourceImage.reset();image.reset();bodyImage.reset();headImage.reset();expressionImage.reset();
            cursorImage.reset();cursorPixels.clear();cursorParts={};
            source.clear();deformed.clear();body.clear();head.clear();expression.clear();
            width=height=groundInset=0;controls={};valid=partsValid=deformable=false;
        }
    };
    std::array<Skin, 32> skins;
    std::array<Skin,2> idleProxies;
    std::array<std::uint64_t,2> idleProxyUse{};
    std::uint64_t idleProxyClock=0,idleProxyBuilds=0,idleProxyHits=0;
    void Reset() {
        for (auto& skin : skins) {
            skin.Reset();
        }
        for(auto& skin:idleProxies)skin.Reset();
        idleProxyUse={};idleProxyClock=idleProxyBuilds=idleProxyHits=0;
        image.reset();
        if (stream) { stream->Release(); stream = nullptr; }
        standingHeight = 1;
    }
};
std::uint64_t NextCareAtlasSerial() {static std::uint64_t next=0;return ++next;}
struct CareSpriteAtlas {
    // Three possible coat rasters are allocated at load, then reused by every jump draw.
    mutable std::array<std::vector<std::uint32_t>,3> jumpRaster;
    mutable std::array<std::unique_ptr<Bitmap>,3> jumpRasterImage;
    mutable std::array<cat::jump_animation::Controls,3> jumpRasterControls{};
    mutable std::array<bool,3> jumpRasterValid{};
    struct JumpDisplayProxy {
        int width=0,height=0;
        std::vector<std::uint32_t> source,raster;
        std::unique_ptr<Bitmap> image;
        cat::jump_animation::Controls controls{};bool valid=false;
    };
    mutable std::array<JumpDisplayProxy,3> jumpDisplayProxies;
    const cat::sprite_assets::Descriptor* layout=nullptr;
    const cat::styled_assets::Atlas* tuxedoStyle=nullptr;
    const cat::styled_assets::Atlas* oddEyeStyle=nullptr;
    // Frames stay resident only in packed (lossless) form, one array per coat
    // (0 Cream, 1 Tuxedo, 2 OddEye). CarePixels/CareFrame unpack on use into
    // a small shared cache; the drawn pixels are bit-identical to the source.
    struct PackedFrame {
        std::vector<std::uint8_t> bytes;
        std::uint32_t pixels=0;
        bool empty() const {return pixels==0;}
    };
    std::array<std::array<PackedFrame,cat::sprite_assets::kMaxFrames>,3> packed;
    // Identifies this atlas and each coat's current contents to the unpack cache.
    std::uint64_t serial=NextCareAtlasSerial();
    std::array<std::uint64_t,3> generation{};
    IStream* stream=nullptr;
    std::unique_ptr<Bitmap> image;
    ~CareSpriteAtlas() { image.reset();if(stream)stream->Release(); }
};
struct WalkingSkin {
    cat::walk::Rig rig;
    std::unique_ptr<Bitmap> image;
    double phase = -1, stride = 0, width = 0, height = 0, duty = 0, lift = 0;
    cat::gait::Feet feet{};
    bool feetValid=false;
};
struct JointWalkingSkin {
    cat::articulated::Rig rig;
    std::unique_ptr<Bitmap> image;
    cat::gait::Feet feet{};
    double width=0,height=0;
    bool valid=false;
    cat::walk_dynamics::Frame dynamics{};
};
struct CharacterArt {
    SpriteAtlas base, actions;
    std::unique_ptr<WalkingSkin> walking;
    std::unique_ptr<JointWalkingSkin> jointWalking;
};

struct WindowPerch {
    HWND hwnd = nullptr;
    RECT rect{};
    HWND sourceHwnd = nullptr;
    RECT sourceRect{};
    bool active = false;
    bool transitioning = false;
    bool landingOnWindow = false;
    bool preparing = false;
    bool startled = false;
    bool sawUnreachableLedge = false;
    bool walkAfterLanding = false;
    ULONGLONG nextTry = 0, leaveAfter = 0, nextLookDown = 0, nextBalance = 0, observedAt = 0;
    double targetX = 0.0;
};

using ToyKind = cat::toy::Kind;

struct App {
    cat::frame::Timer frameTimer;
    ULONGLONG frameEpoch=0;
    // Mood of the seated cat (cat_mood.hpp): when it was last stroked, played
    // with and woken, and the blink it is using now.
    bool moodEnabled=false,moodAsleep=false;
    ULONGLONG moodPetAt=0,moodPlayAt=0,moodWokeAt=0,moodCheckedAt=0;
    cat::idle_gestures::Look idleLook;
    cat::furniture::Session furniture;
    cat::furniture::RandomSchedule furnitureRandom;
    std::mt19937 furnitureRandomSource{std::random_device{}()};
    HINSTANCE instance = nullptr;
    HWND window = nullptr;
    HANDLE instanceMutex = nullptr;
    ULONG_PTR gdiplusToken = 0;
    std::array<CharacterArt, 1> characters;
    CharacterArt tuxedoArt,oddEyeArt;
    SpriteAtlas oddEyeJumpTreat,oddEyeGestures,oddEyeRecline,oddEyeHanging,oddEyeSleepStyles;
    SpriteAtlas cursorParts,tuxedoCursorParts,oddEyeCursorParts;
    SpriteAtlas tuxedoJumpTreat,tuxedoGestures,tuxedoRecline,tuxedoHanging,tuxedoSleepStyles;
    Surface styleBlendFrom, styleBlendTo;
    std::vector<std::unique_ptr<CareSpriteAtlas>> careSprites;
    bool meshWalkReview = false; // Explicit authoring-review option; normal startup keeps approved art.
    SpriteAtlas authoredBoxProp;
    SpriteAtlas jumpTreat;
    SpriteAtlas gestures;
    SpriteAtlas recline;
    SpriteAtlas hanging, companionBack, sleepStyles;
    std::array<int, 2> extraStandingHeight{1, 1};
    std::array<int, 2> gestureStandingHeight{1, 1};
    cat::Preferences preferences;
    cat::interaction::Settings interactionSettings;
    bool workInterference = false;
    bool cursorPlay = true;
    bool newlyCreatedPet = false;
    bool preferencesRecovered = false, preferencesInvalid = false;
    ToyKind toy = ToyKind::None;
    double toyX = 0.0;
    bool approachingToy = false, toyContact = false;
    unsigned ballKickSerial=0;
    double lastBallPawDistance=0;
    int pendingCare = -1;
    bool fishMeal = false; // Transient presentation; fish remains a meal in every saved record.
    cat::sprite_sequence::ProgramCueCursor punchCues;
    bool wakingFromSleep = false;
    unsigned sleepVariant = 0, groomVariant = 0;
    bool authoredBoxVisible = false;
    cat::toy::PhysicsBall toyBall;
    cat::toy::BallContactTracker ballContactTracker;
    cat::toy::Lure toyLure;
    cat::toy::Session toySession;
    cat::toy::Automatic automaticToy;
    bool toyEngaged = false, toyDispatching = false, toyRewardPending = false;
    Motion toyMotion = Motion::Watch;
    unsigned toyAppliedRevision = 0;
    bool glance = false; // A short look between two actions: the seated cat, not the opening of the watch film.
    unsigned crowdHolds = 0; // Extra walking steps taken so as not to stop on top of the other cat.
    HWND toyWindow = nullptr;
    Surface toySurface;
    HWND companionBallWindow=nullptr;
    Surface companionBallSurface;
    ULONGLONG nextToyAction = 0;
    ULONGLONG updateAnnounceAfter = 0;
    HICON trayIcon = nullptr;
    NOTIFYICONDATAW tray{};
    UINT taskbarCreated = 0;
    Surface surface;
    Surface blendFrom, blendTo;
    cat::ScreenPrank prank;
    WindowPerch perch;
    cat::PetState pet;
    cat::memory::storage::Store memory;
    cat::life::storage::Store life;
    bool lifeSaveErrorShown = false;
    std::int64_t lifeInteractionUntil = 0;
    ULONGLONG nextLifeEventAttempt = 0;
    std::array<Motion, 3> lifeSequence{};
    unsigned lifeSequenceCount = 0;
    bool smallBoxEvent = false, lifeDispatching = false;
    bool retiredBoxPending = false; // Only a legacy runtime box can request this safe cleanup.
    cat::life::ScreenCrossing lifeCrossing;
    ULONGLONG lifeHangUntil = 0;
    cat::companion::Store companionStore;
    cat::companion::Model companionModel;
    cat::companion::Window companionWindow;
    bool companionSaveErrorShown = false;
    RECT companionWork{};
    double companionDpi = 0;
    bool memorySaveErrorShown = false;
    ULONGLONG nextMemoryRoutineAttempt = 0;
    std::wstring memoryNotice;
    bool approachingUser = false;
    double userTargetX = 0;
    std::array<Motion, 3> memorySequence{};
    unsigned memorySequenceCount = 0;
    cat::nutrition::State nutrition;
    cat::physics::Controller physics;
    cat::animation::Locomotion gait;
    cat::motion::GroundDrive groundDrive;
    cat::animation::PoseTransition poseTransition;
    cat::jump_animation::Driver jumpPresentation;
    cat::running_jump::Plan runningJump;
    cat::video_ground_bridge::GroundBridge groundArtBridge;
    bool physicsReady = false, jumpPending = false, jumpLaunched = false;
    bool waitingForStop = false;
    cat::sprite_sequence::Clip stopClip=cat::sprite_sequence::Clip::None;
    ULONGLONG stopStarted=0,stopUntil=0;
    enum class WallPhase {None,Approach,Climb,Return};
    WallPhase wallPhase=WallPhase::None;
    ULONGLONG wallStarted=0,wallDeadline=0;
    bool wallBounds=false;
    bool preciseTimer = false;
    UINT timerInterval = 0;
    double lastPhysicsTime = 0, landingStrength = 0;
    ULONGLONG landedAt = 0;
    Motion airborneMotion = Motion::Jump;
    Motion walkingMotion = Motion::Walk;
    std::unique_ptr<cat::behavior::Brain> brain;
    std::wstring directory, savePath, backupPath;
    std::wstring nutritionPath, nutritionBackupPath;
    std::wstring nutritionNotice;
    bool nutritionReady = false, nutritionSaveErrorShown = false;
    bool nutritionMainPreserved = false, nutritionBackupPreserved = false;
    bool saveErrorShown = false, restoredBackup = false;
    bool hidden = false, menuOpen = false, dragging = false, moved = false;
    // Only the ordinary desktop run steps aside for full-screen apps; native
    // captures and self-tests keep their deterministic visibility.
    bool autoQuietEnabled = false, sessionLocked = false, displayOff = false;
    cat::auto_quiet::State autoQuiet;
    HPOWERNOTIFY displayNotify = nullptr;
    bool initialized = false, closing = false;
    HMONITOR monitor = nullptr;
    RECT work{};
    double dpiScale = 1.0, centerX = 0.0, dragOffset = 0.0;
    POINT dragStart{};
    Motion motion = Motion::Idle;
    std::uint64_t motionSerial = 0; // Transient ownership; clocks can be rebased during pauses.
    bool autonomousResting = false, autonomousDispatching = false, companionReaction = false;
    bool manualMotionActive = false; // Transient ownership; never changes the saved roaming preference.
    bool manualWakePending=false;
    Motion manualWakeMotion=Motion::Idle;
    bool flyActive=false;
    std::uint64_t flySerial=0;
    int flyFacing=1;
    ULONGLONG nextFlyHunt=0;
    cat::random_zoomies::Scheduler randomZoomies;
    cat::running_turn::Turn runningTurn;
    std::uint64_t randomZoomiesSerial=0;
    std::mt19937 randomZoomiesRandom{std::random_device{}()};
    double randomZoomiesMsRemainder=0;
    ULONGLONG autonomousTick = 0, autonomousClaimedAt = std::numeric_limits<ULONGLONG>::max();
    int direction = 1, facing = 1;
    double speed = 24.0;
    int punchHits = 0;
    ULONGLONG lastTick = 0, nextDecision = 0, nextMaintenance = 0, nextSave = 0, motionStart = 0, bubbleUntil = 0, nextCuriosity = 0;
    ULONGLONG foodRequestAfter = 0, nextCareReply = 0;
    std::wstring bubble;
    std::vector<std::wstring> hotkeyFailures;
    std::mt19937 random{std::random_device{}()};
} g;

struct KeyboardPlayHost {
    cat::keyboard_play::Input input;
    HHOOK hook=nullptr;
    std::array<bool,256> waitForRelease{};
    HWND foreground=nullptr;
    HWND fixtureForeground=nullptr;
    bool requested=false,fixture=false,ownsMotion=false,companion=false;
    std::uint64_t serial=0;
    ULONGLONG requestedAt=0;
    int direction=0;
    bool running=false,jumping=false,returning=false;
    bool queuedJump=false;
    cat::gait_transition::Transition gaitTransition;
} keyboardPlay;
bool KeyboardPlayActive(){return keyboardPlay.requested||keyboardPlay.input.Active();}

bool WorkInterferenceEnabled() { return g.workInterference; }

// A monotonic, high resolution clock drives a fixed-step physics simulation.
// It is independent of the UTC clock that owns the cat's age and care history.
double MotionClock() {
    static const double frequency = [] {
        LARGE_INTEGER value{}; QueryPerformanceFrequency(&value);
        return static_cast<double>(value.QuadPart);
    }();
    LARGE_INTEGER value{}; QueryPerformanceCounter(&value);
    return static_cast<double>(value.QuadPart) / frequency;
}
void ResetMovement();
void RefreshAnimationTimer();
bool CarePresentationActive(std::uint64_t ticks);
bool PrimaryAuthoredCareHolding(ULONGLONG ticks);
LONG CurrentGroundY(ULONGLONG ticks);
void CancelPerch();
bool WorkInterferenceEnabled();
bool EnvironmentBusy();
bool KeyboardPlayActive();
void StopKeyboardPlay(bool announce=false,bool settle=true);
void ToggleKeyboardPlay(bool companion=false);
bool ApplyCursorAttackPose(cat::animation::Pose& pose, ULONGLONG ticks, const cat::physics::Pose& physical);
bool CursorTravellingPounce();
bool CursorChasing();
bool CursorNeedsFineCadence(ULONGLONG ticks);
ULONGLONG CursorTakeoffMs();
bool ApplyBallToyPose(cat::animation::Pose& pose,ULONGLONG ticks,const cat::physics::Pose& physical);
bool ToyInteractionAvailable();
void ObserveLife(ULONGLONG ticks);
bool MaybeLifeEvent(ULONGLONG ticks, bool decisionBoundary = false);
bool ContinueLifeSequence();
void UpdateLifeEvent(ULONGLONG ticks, double elapsed);

std::size_t CharacterIndex(cat::Character character = g.preferences.character) {
    (void)character;return 0U; // Both coats share exactly the same geometry.
}
bool EnsureStyledCoat(cat::Character character);
CharacterArt& CurrentArt(cat::Character character = g.preferences.character) {
    // Styled coats are decoded on demand; a coat that cannot load draws as cream.
    if(character!=cat::Character::Cream&&!EnsureStyledCoat(character))character=cat::Character::Cream;
    return character==cat::Character::OddEye?g.oddEyeArt:
        character==cat::Character::Tuxedo?g.tuxedoArt:g.characters[CharacterIndex(character)];
}
SpriteAtlas& CharacterAtlas(cat::Character character,SpriteAtlas& cream,SpriteAtlas& tuxedo) {
    if(&cream!=&g.cursorParts&&character!=cat::Character::Cream&&!EnsureStyledCoat(character))return cream;
    if(character==cat::Character::OddEye) {
        if(&cream==&g.jumpTreat)return g.oddEyeJumpTreat;
        if(&cream==&g.gestures)return g.oddEyeGestures;
        if(&cream==&g.recline)return g.oddEyeRecline;
        if(&cream==&g.hanging)return g.oddEyeHanging;
        if(&cream==&g.sleepStyles)return g.oddEyeSleepStyles;
        if(&cream==&g.cursorParts)return g.oddEyeCursorParts;
    }
    return character==cat::Character::Tuxedo?tuxedo:cream;
}

std::int64_t UtcNow() {
    FILETIME ft{}; GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER value{}; value.LowPart = ft.dwLowDateTime; value.HighPart = ft.dwHighDateTime;
    return static_cast<std::int64_t>((value.QuadPart - 116444736000000000ULL) / 10000000ULL);
}
std::wstring Integer(std::uint64_t n) { return std::to_wstring(n); }
bool Exists(const std::wstring& file) { return GetFileAttributesW(file.c_str()) != INVALID_FILE_ATTRIBUTES; }
bool ReadBytes(const std::wstring& path, std::string& out) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart < 1 || size.QuadPart > 65536) { CloseHandle(file); return false; }
    out.resize(static_cast<size_t>(size.QuadPart)); DWORD count = 0;
    bool ok = ReadFile(file, out.data(), static_cast<DWORD>(out.size()), &count, nullptr) && count == out.size();
    CloseHandle(file); return ok;
}
bool WriteBytes(const std::wstring& path, const std::string& text) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD count = 0;
    bool ok = WriteFile(file, text.data(), static_cast<DWORD>(text.size()), &count, nullptr) && count == text.size();
    if (ok) ok = FlushFileBuffers(file) != FALSE;
    if (!CloseHandle(file)) ok = false;
    return ok;
}
bool ValidSave(const std::wstring& path, cat::PetState& pet) {
    std::string data, error;
    return ReadBytes(path, data) && cat::Parse(data, pet, error);
}
std::wstring DateText(std::int64_t timestamp) {
    const auto c = cat::FromUnix(timestamp);
    SYSTEMTIME utc{}, local{};
    utc.wYear = static_cast<WORD>(c.year); utc.wMonth = static_cast<WORD>(c.month); utc.wDay = static_cast<WORD>(c.day);
    utc.wHour = static_cast<WORD>(c.hour); utc.wMinute = static_cast<WORD>(c.minute); utc.wSecond = static_cast<WORD>(c.second);
    if (!SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local)) local = utc;
    wchar_t text[40]{}; swprintf(text, 40, L"%04u년 %u월 %u일", local.wYear, local.wMonth, local.wDay); return text;
}
void Balloon(const std::wstring& title, const std::wstring& text, bool warning = false) {
    if (!g.window || !g.tray.hWnd) return;
    NOTIFYICONDATAW note = g.tray;
    note.uFlags = NIF_INFO;
    wcsncpy(note.szInfoTitle, title.c_str(), ARRAYSIZE(note.szInfoTitle) - 1);
    wcsncpy(note.szInfo, text.c_str(), ARRAYSIZE(note.szInfo) - 1);
    note.dwInfoFlags = (warning ? NIIF_WARNING : NIIF_INFO) | NIIF_NOSOUND;
    Shell_NotifyIconW(NIM_MODIFY, &note);
}
void SyncNutrition(std::int64_t now) {
    if (!g.nutritionReady) { cat::Advance(g.pet, now); return; }
    // Both records use one monotonic snapshot time, including after a clock rollback.
    const auto snapshot = std::max({now, g.pet.updatedUtc, g.nutrition.updatedUtc});
    cat::Advance(g.pet, snapshot);
    cat::nutrition::Advance(g.nutrition, snapshot);
    g.pet.hunger = g.nutrition.fullness;
}
bool ValidNutrition(const std::wstring& path, cat::nutrition::State& state) {
    std::string bytes, error;
    cat::nutrition::State candidate;
    if (!ReadBytes(path, bytes) || !cat::nutrition::Parse(bytes, candidate, error) ||
        candidate.bornUtc != g.pet.bornUtc) return false;
    state = candidate;
    return true;
}
bool PreserveNutrition(const std::wstring& path, const wchar_t* name, bool& preserved) {
    if (preserved || !Exists(path)) return true;
    static std::uint64_t sequence = 0;
    const auto destination = g.directory + L"\\" + name + L"-" + std::to_wstring(UtcNow()) +
        L"-" + std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64()) +
        L"-" + std::to_wstring(++sequence) + L".ini";
    preserved = CopyFileW(path.c_str(), destination.c_str(), TRUE) != FALSE;
    return preserved;
}
void LoadNutrition() {
    g.nutritionPath = g.directory + L"\\nutrition.ini";
    g.nutritionBackupPath = g.directory + L"\\nutrition.bak";
    cat::nutrition::State main, backup;
    const bool mainValid = ValidNutrition(g.nutritionPath, main);
    const bool backupValid = ValidNutrition(g.nutritionBackupPath, backup);
    const bool badMain = Exists(g.nutritionPath) && !mainValid;
    const bool badBackup = Exists(g.nutritionBackupPath) && !backupValid;
    bool preserved = true;
    if (badMain) preserved = PreserveNutrition(g.nutritionPath, L"nutrition-damaged", g.nutritionMainPreserved) && preserved;
    if (badBackup) preserved = PreserveNutrition(g.nutritionBackupPath, L"nutrition-backup-damaged", g.nutritionBackupPreserved) && preserved;
    if (mainValid) g.nutrition = main;
    else if (backupValid) {
        g.nutrition = backup;
        g.nutritionNotice = L"몸 상태 기록을 이전 백업에서 복구했어요. 생일과 함께한 기록은 그대로예요.";
    } else {
        // Upgrade only from today's fullness. Old care counts and years away must
        // never be replayed as a diet or create an unexpectedly changed body.
        g.nutrition = cat::nutrition::NewState(g.pet.bornUtc, std::max(UtcNow(), g.pet.updatedUtc), g.pet.hunger);
        if (badMain || badBackup)
            g.nutritionNotice = L"몸 상태 기록을 읽지 못해 보통 체형에서 다시 이어가요. 생일과 밥·츄르 기록은 그대로예요.";
    }
    if (mainValid && badBackup) g.nutritionNotice = L"몸 상태의 보조 백업을 읽지 못했어요. 현재 몸 상태와 성장 기록은 안전하게 불러왔어요.";
    if (!g.nutritionNotice.empty() && (badMain || badBackup))
        g.nutritionNotice += preserved ? L" 원본은 기록 폴더에 따로 보관했어요." : L" 원본을 따로 보관하기 전에는 덮어쓰지 않아요. 기록 폴더의 권한과 공간을 확인해 주세요.";
    g.nutritionReady = true;
    SyncNutrition(UtcNow());
}
bool SaveNutrition(bool reportError) {
    if (!g.nutritionReady) return true;
    const auto temporary = g.nutritionPath + L".tmp";
    const auto backupTemporary = g.nutritionBackupPath + L".tmp";
    auto fail = [&]() {
        DeleteFileW(temporary.c_str()); DeleteFileW(backupTemporary.c_str());
        if (reportError && !g.nutritionSaveErrorShown) {
            Balloon(L"몸 상태를 저장하지 못했어요", L"고양이의 생일과 성장 기록은 따로 보관해요. 기록 폴더의 권한과 공간을 확인해 주세요.", true);
            g.nutritionSaveErrorShown = true;
        }
        return false;
    };
    const auto bytes = cat::nutrition::Serialize(g.nutrition);
    if (bytes.empty() || !WriteBytes(temporary, bytes)) return fail();
    cat::nutrition::State prior, priorBackup;
    if (ValidNutrition(g.nutritionPath, prior)) {
        if (Exists(g.nutritionBackupPath) && !ValidNutrition(g.nutritionBackupPath, priorBackup) &&
            !PreserveNutrition(g.nutritionBackupPath, L"nutrition-backup-damaged", g.nutritionBackupPreserved)) return fail();
        std::string previous;
        if (!ReadBytes(g.nutritionPath, previous) || !WriteBytes(backupTemporary, previous) ||
            !MoveFileExW(backupTemporary.c_str(), g.nutritionBackupPath.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return fail();
        g.nutritionBackupPreserved = false;
    } else if (!PreserveNutrition(g.nutritionPath, L"nutrition-damaged", g.nutritionMainPreserved)) return fail();
    if (!MoveFileExW(temporary.c_str(), g.nutritionPath.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return fail();
    g.nutritionMainPreserved = false;
    g.nutritionSaveErrorShown = false;
    return true;
}
// The new memory sidecar has its own verified, atomic checkpoint. Legacy
// birthday, nutrition, appearance and update formats remain independent.
struct MemoryIO {
    std::wstring Path(const std::string& name) const {
        return g.directory + L"\\" + std::wstring(name.begin(), name.end());
    }
    bool Exists(const std::string& name) const {
        const auto path = Path(name);
        if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) return true;
        const auto error = GetLastError();
        return error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND;
    }
    bool Read(const std::string& name, std::string& bytes) const { return ReadBytes(Path(name), bytes); }
    bool Write(const std::string& name, const std::string& bytes) const {
        const auto path = Path(name);
        HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE) return false;
        DWORD written = 0;
        bool ok = WriteFile(file, bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr) && written == bytes.size();
        if (ok) ok = FlushFileBuffers(file) != FALSE;
        if (!CloseHandle(file)) ok = false;
        if (!ok) DeleteFileW(path.c_str());
        return ok;
    }
    bool Replace(const std::string& from, const std::string& to) const {
        return MoveFileExW(Path(from).c_str(), Path(to).c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE;
    }
    bool Remove(const std::string& name) const { return DeleteFileW(Path(name).c_str()) != FALSE; }
    bool Preserve(const std::string& name) const {
        static unsigned sequence = 0;
        const auto backup = Path(name) + L".preserved-" + std::to_wstring(UtcNow()) + L"-" +
            std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(++sequence);
        return CopyFileW(Path(name).c_str(), backup.c_str(), TRUE) != FALSE;
    }
};
struct MemoryTransaction {
    HANDLE mutex = nullptr;
    bool held = false;
    MemoryTransaction() {
        std::wstring identity = g.directory;
        CharLowerBuffW(identity.data(), static_cast<DWORD>(identity.size()));
        const std::string bytes(reinterpret_cast<const char*>(identity.data()), identity.size() * sizeof(wchar_t));
        const auto name = L"Global\\YeopjariCat.Memory.v1." + std::to_wstring(cat::Checksum(bytes));
        mutex = CreateMutexW(nullptr, FALSE, name.c_str());
        if (mutex) {
            const auto result = WaitForSingleObject(mutex, 3000);
            held = result == WAIT_OBJECT_0 || result == WAIT_ABANDONED;
        }
    }
    ~MemoryTransaction() { if (held) ReleaseMutex(mutex); if (mutex) CloseHandle(mutex); }
};
void SyncExperience() {
    if (!g.brain) return;
    double bond = 0;
    if (!g.memory.enabled()) g.brain->SetExperience({});
    else {
        cat::memory::Advance(g.memory.state, UtcNow());
        const auto p = cat::memory::Summarize(g.memory.state); bond = p.bond;
        g.brain->SetExperience({p.bond, p.petPreference, p.treatPreference,
            p.sociabilityShift, p.energyShift, p.curiosityShift, p.mischiefShift});
    }
    const auto p = g.life.enabled() ? cat::life::Summarize(g.life.state, bond) : cat::life::Profile{};
    const auto species = cat::species::ProfileFor(g.preferences.character);
    g.brain->SetDisposition(p.activityScale * species.movementSpeedMultiplier, p.restScale,
        p.socialScale, p.curiosityScale * species.cursorInterest, p.foodScale * species.foodInterest);
}
void LoadMemory() {
    MemoryIO io;
    MemoryTransaction transaction;
    if (transaction.held) g.memory.Load(io, g.pet, UtcNow());
    else g.memory.error = "Memory record is in use or cannot be locked";
    using Outcome = cat::memory::storage::Outcome;
    if (g.memory.outcome == Outcome::Recovered)
        g.memoryNotice = L"친밀도와 기억을 백업에서 복구했어요. 생일과 기존 성장 기록은 그대로예요.";
    else if (g.memory.outcome == Outcome::Blocked)
        g.memoryNotice = L"친밀도 기록을 읽지 못해 원본을 보존했어요. 기존 고양이는 계속 지내지만 기억 학습은 잠시 멈춰요. 기록 폴더의 memory.ini와 memory.bak를 확인해 주세요.";
}
bool SaveMemory(bool reportError = true) {
    if (!g.memory.enabled()) return true; // Never replace unreadable memories with a new pet.
    cat::memory::Advance(g.memory.state, UtcNow());
    MemoryIO io;
    MemoryTransaction transaction;
    if (transaction.held && g.memory.Save(io)) { g.memorySaveErrorShown = false; return true; }
    if (reportError && !g.memorySaveErrorShown)
        Balloon(L"친밀도를 저장하지 못했어요", L"기존 기록을 덮어쓰지 않았어요. 기록 폴더의 권한과 공간을 확인해 주세요.", true);
    g.memorySaveErrorShown = true;
    return false;
}
void LoadLife() {
    MemoryIO io; MemoryTransaction transaction;
    if (transaction.held) g.life.Load(io, g.pet, UtcNow(), g.newlyCreatedPet,
        (static_cast<std::uint64_t>(g.random()) << 32) | g.random());
    if(g.life.outcome==cat::life::storage::Outcome::Migrated && g.memory.enabled() &&
            g.memory.state.bornUtc==g.life.state.bornUtc && g.memory.state.lastRareUtc)
        cat::life::InheritRareCooldown(g.life.state,g.memory.state.lastRareUtc);
    if (!g.life.enabled()) g.memoryNotice += L" 기분·계절 기록을 읽지 못해 원본을 보존하고 해당 학습을 쉬어요.";
}
bool SaveLife(bool reportError = true) {
    if (!g.life.enabled()) return true;
    MemoryIO io; MemoryTransaction transaction;
    if (transaction.held && g.life.Save(io)) { g.lifeSaveErrorShown = false; return true; }
    if (reportError && !g.lifeSaveErrorShown)
        Balloon(L"생활 기록을 저장하지 못했어요", L"이전 기분·기념일 기록을 보존했어요. 기록 폴더의 권한과 공간을 확인해 주세요.", true);
    g.lifeSaveErrorShown = true; return false;
}
void LoadCompanion() {
    MemoryIO io; MemoryTransaction transaction;
    if (transaction.held) g.companionStore.Load(io, UtcNow());
    if (g.companionStore.available()) g.companionModel.Bind(g.companionStore.state);
    else if (g.companionStore.outcome == cat::companion::Outcome::Blocked)
        g.memoryNotice += L" 두 번째 동물의 기록을 읽지 못해 원본을 보존했어요.";
}
bool SaveCompanion(bool reportError = true) {
    if (!g.companionStore.available()) return true;
    MemoryIO io; MemoryTransaction transaction;
    if (transaction.held && g.companionStore.Save(io)) { g.companionSaveErrorShown = false; return true; }
    if (reportError && !g.companionSaveErrorShown)
        Balloon(L"두 번째 동물의 기록을 저장하지 못했어요", L"기존 기록을 보존했어요. 기록 폴더의 권한과 공간을 확인해 주세요.", true);
    g.companionSaveErrorShown = true; return false;
}
void Remember(cat::memory::Event event) {
    g.lifeInteractionUntil = UtcNow() + 30;
    const auto ticks=g.frameEpoch?g.frameEpoch:GetTickCount64();
    if(event==cat::memory::Event::Pet)g.moodPetAt=ticks;
    if(event==cat::memory::Event::Play)g.moodPlayAt=ticks;
    if (!g.memory.enabled()) return;
    if (cat::memory::Record(g.memory.state, event, UtcNow())) {
        SyncExperience();
        SaveMemory();
    }
}

bool SavePet(bool reportError = true) {
    SyncNutrition(UtcNow());
    if (g.work.right > g.work.left) g.pet.position = std::clamp((g.centerX - g.work.left) / (g.work.right - g.work.left), 0.0, 1.0);
    const std::wstring temp = g.savePath + L".tmp";
    if (!WriteBytes(temp, cat::Serialize(g.pet))) {
        if (reportError && !g.saveErrorShown) Balloon(L"기록을 저장하지 못했어요", L"저장 폴더의 권한이나 디스크 공간을 확인해 주세요. 고양이 메뉴에서 기록을 따로 백업할 수 있어요.", true);
        if (reportError) g.saveErrorShown = true;
        return false;
    }
    // Rotate only a verified healthy record. A corrupt main file must never overwrite recovery data.
    cat::PetState prior;
    if (ValidSave(g.savePath, prior)) {
        const std::wstring backupTemp = g.backupPath + L".tmp";
        std::string bytes;
        if (!ReadBytes(g.savePath, bytes) || !WriteBytes(backupTemp, bytes) || !MoveFileExW(backupTemp.c_str(), g.backupPath.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            DeleteFileW(temp.c_str());
            if (reportError && !g.saveErrorShown) Balloon(L"기록 백업을 확인해 주세요", L"이전 기록을 안전하게 보관하지 못해 이번 저장을 멈췄어요. 기록 폴더의 권한과 디스크 공간을 확인해 주세요.", true);
            if (reportError) g.saveErrorShown = true;
            return false;
        }
    }
    if (!MoveFileExW(temp.c_str(), g.savePath.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        if (reportError && !g.saveErrorShown) Balloon(L"기록을 저장하지 못했어요", L"고양이 메뉴에서 기록을 백업해 주세요. 이전 저장 파일은 그대로 남아 있어요.", true);
        if (reportError) g.saveErrorShown = true;
        return false;
    }
    g.saveErrorShown = false;
    const auto date = cat::FromUnix(UtcNow());
    wchar_t month[40]{}; swprintf(month, 40, L"\\pet-%04d-%02u.ini", date.year, date.month);
    const std::wstring monthly = g.directory + month;
    if (!Exists(monthly)) CopyFileW(g.savePath.c_str(), monthly.c_str(), TRUE);
    // Nutrition has its own atomic checkpoint; its loss must never invalidate
    // the original schema-1 birthday and lifetime-care record.
    const bool nutritionSaved = SaveNutrition(reportError);
    const bool memorySaved = SaveMemory(reportError);
    const bool lifeSaved = SaveLife(reportError);
    const bool companionSaved = SaveCompanion(reportError);
    return nutritionSaved && memorySaved && lifeSaved && companionSaved;
}
std::wstring UpdateText(const std::string& value) {
    if (value.empty()) return {};
    const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.data(), static_cast<int>(value.size()), nullptr, 0);
    if (!count) return L"업데이트 내용을 읽지 못했어요.";
    std::wstring wide(static_cast<std::size_t>(count), L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.data(), static_cast<int>(value.size()), wide.data(), count);
    return wide;
}
int UpdateMessage(const wchar_t* text, const wchar_t* title, UINT flags) {
    const bool wasMenuOpen = g.menuOpen;
    g.menuOpen = true;
    g.prank.Clear();
    const int choice = MessageBoxW(g.window, text, title, flags & ~MB_ICONMASK);
    g.menuOpen = wasMenuOpen;
    return choice;
}
void InitializeUpdates() {
    updates.executable = cat::update::CurrentExePath();
    updates.feed = cat::update::ReadFeed(updates.executable, updates.feedError);
    const std::wstring settings = g.directory + L"\\update-settings.ini";
    if (Exists(settings)) {
        std::string text;
        // A damaged optional setting never opts the user back in to network checks.
        updates.automatic = ReadBytes(settings, text) && text == "schema=1\nautomatic=1\n";
    }
    updates.nextCheck = GetTickCount64() + 30000;
    std::string notice;
    if (ReadBytes(g.directory + L"\\update-notice.ini", notice)) updates.announcement.Restore(notice);
}
void SaveUpdateAnnouncement() {
    const std::wstring path=g.directory+L"\\update-notice.ini",temporary=path+L".tmp";
    if(!WriteBytes(temporary,updates.announcement.Serialize())||
            !MoveFileExW(temporary.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
        DeleteFileW(temporary.c_str());
}
void ToggleAutomaticUpdates() {
    const bool enabled = !updates.automatic;
    const std::wstring path = g.directory + L"\\update-settings.ini", temporary = path + L".tmp";
    if (!WriteBytes(temporary, enabled ? "schema=1\nautomatic=1\n" : "schema=1\nautomatic=0\n") ||
        !MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(temporary.c_str());
        UpdateMessage(L"업데이트 알림 설정을 저장하지 못했어요. 기록 폴더의 접근 권한과 디스크 공간을 확인해 주세요.", kTitle, MB_OK | MB_ICONWARNING);
        return;
    }
    updates.automatic = enabled;
    updates.nextCheck = GetTickCount64() + 30000;
    Balloon(L"업데이트 알림", enabled ? L"새 버전이 있으면 조용히 알려드릴게요. 적용은 직접 선택할 수 있어요." : L"자동 확인을 껐어요. 고양이 메뉴에서 직접 확인할 수 있어요.");
}
void StartUpdateCheck(bool manual) {
    if (updates.operation != UpdateState::Operation::None || g.closing || g.menuOpen || updates.applying) return;
    if (updates.feed.empty()) {
        if (manual) {
            const std::wstring message = updates.feedError.empty()
                ? L"이 배포본에는 업데이트 주소가 아직 연결되지 않았어요.\n\n배포자가 준비한 최신 배포본을 받아 주세요. 고양이는 계속 키울 수 있어요."
                : L"업데이트 주소를 읽지 못했어요.\n\n" + updates.feedError + L"\n\n배포자에게 최신 배포본을 받아 주세요.";
            UpdateMessage(message.c_str(), kTitle, MB_OK | MB_ICONINFORMATION);
        }
        return;
    }
    updates.result = {};
    updates.manual = manual;
    updates.cancel.store(false);
    updates.finished.store(false);
    updates.operation = UpdateState::Operation::Checking;
    updates.nextCheck = GetTickCount64() + 30ULL * 60 * 1000;
    const std::string feed = updates.feed;
    try {
        updates.worker = std::thread([feed] {
            try {
                updates.result.success = cat::update::Check(feed, updates.result.manifest, updates.result.error, updates.cancel);
            } catch (...) { updates.result.error = L"업데이트를 확인하는 중 오류가 생겼어요. 잠시 뒤 다시 시도해 주세요."; }
            updates.finished.store(true, std::memory_order_release);
        });
        if (manual) Balloon(L"새 버전을 확인하고 있어요", L"고양이를 키우는 동안 확인할게요. 잠시만 기다려 주세요.");
    } catch (...) {
        updates.operation = UpdateState::Operation::None;
        if (manual) UpdateMessage(L"업데이트 확인을 시작하지 못했어요. 잠시 뒤 다시 시도해 주세요.", kTitle, MB_OK | MB_ICONWARNING);
    }
}
void StartUpdateDownload() {
    if (!updates.hasUpdate || updates.operation != UpdateState::Operation::None || g.closing || g.menuOpen || updates.applying) return;
    updates.result = {};
    updates.cancel.store(false);
    updates.finished.store(false);
    updates.operation = UpdateState::Operation::Downloading;
    const auto manifest = updates.available;
    const std::wstring directory = g.directory;
    try {
        updates.worker = std::thread([manifest, directory] {
            try {
                updates.result.success = cat::update::Download(manifest, directory, updates.result.stagedExe, updates.result.error, updates.cancel);
            } catch (...) { updates.result.error = L"다운로드 중 오류가 생겼어요. 잠시 뒤 다시 시도해 주세요."; }
            updates.finished.store(true, std::memory_order_release);
        });
        Balloon(L"업데이트를 받고 있어요", L"파일을 확인한 다음 기록을 저장하고 고양이를 다시 실행할게요.");
    } catch (...) {
        updates.operation = UpdateState::Operation::None;
        UpdateMessage(L"다운로드를 시작하지 못했어요. 잠시 뒤 다시 시도해 주세요.", kTitle, MB_OK | MB_ICONWARNING);
    }
}
INT_PTR CALLBACK UpdateDialogProc(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_INITDIALOG) {
        const auto& manifest = *reinterpret_cast<const cat::update::Manifest*>(lParam);
        const auto heading = L"v" + UpdateText(manifest.versionText) + L" 새 버전이 도착했어요";
        const auto versions = std::wstring(L"현재 v") + YEOPJARI_VERSION_WSTRING + L"  →  v" + UpdateText(manifest.versionText);
        auto notes = UpdateText(manifest.notesUtf8);
        std::wstring editText;
        for (std::size_t i = 0; i < notes.size(); ++i) {
            if (notes[i] == L'\n' && (i == 0 || notes[i - 1] != L'\r')) editText += L'\r';
            editText += notes[i];
        }
        if (editText.empty()) editText = L"이 버전의 변경 설명이 등록되지 않았어요.";
        // Keep the native UI explicitly Unicode as well as compiling the RC as
        // UTF-8. Dynamic notes and static dialog labels must follow one path.
        SetWindowTextW(dialog, L"옆자리 고양이 업데이트");
        SetDlgItemTextW(dialog, 2013, L"다운로드를 확인한 뒤 고양이가 잠깐 재시작돼요. 생일과 돌봄 기록은 이어집니다.");
        SetDlgItemTextW(dialog, IDOK, L"업데이트");
        SetDlgItemTextW(dialog, IDCANCEL, L"나중에");
        SetDlgItemTextW(dialog, 2010, heading.c_str());
        SetDlgItemTextW(dialog, 2012, versions.c_str());
        SetDlgItemTextW(dialog, 2011, editText.c_str());
        RECT bounds{}; GetWindowRect(dialog, &bounds);
        MONITORINFO info{}; info.cbSize = sizeof(info);
        if (GetMonitorInfoW(g.monitor, &info)) {
            const auto width = bounds.right - bounds.left, height = bounds.bottom - bounds.top;
            SetWindowPos(dialog, HWND_TOP, info.rcWork.left + std::max<LONG>(0, (info.rcWork.right - info.rcWork.left - width) / 2),
                info.rcWork.top + std::max<LONG>(0, (info.rcWork.bottom - info.rcWork.top - height) / 2), 0, 0, SWP_NOSIZE);
        }
        // Avoid selecting the entire change log when the dialog opens.
        SetFocus(GetDlgItem(dialog, IDCANCEL));
        return FALSE;
    }
    if (message == WM_COMMAND && (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)) {
        EndDialog(dialog, LOWORD(wParam)); return TRUE;
    }
    if (message == WM_CLOSE) { EndDialog(dialog, IDCANCEL); return TRUE; }
    return FALSE;
}
void ShowUpdateDetails() {
    if (!updates.hasUpdate || updates.operation != UpdateState::Operation::None || g.closing || g.menuOpen || updates.applying) return;
    const bool wasMenuOpen = g.menuOpen;
    g.menuOpen = true; g.prank.Clear();
    const auto choice = DialogBoxParamW(g.instance, MAKEINTRESOURCEW(201), g.window, UpdateDialogProc, reinterpret_cast<LPARAM>(&updates.available));
    g.menuOpen = wasMenuOpen;
    if (choice == IDOK) StartUpdateDownload();
    else if (choice == -1) UpdateMessage(L"업데이트 안내를 열지 못했어요. 잠시 뒤 다시 시도해 주세요.", kTitle, MB_OK | MB_ICONWARNING);
}
bool CatUpdateBubbleVisible() {
    return !updates.applying&&updates.operation!=UpdateState::Operation::Downloading&&
        updates.announcement.HasAvailable(kVersion);
}
void PollUpdates() {
    if (g.closing || g.menuOpen || g.dragging || updates.applying) return;
    if (updates.operation != UpdateState::Operation::None && updates.finished.load(std::memory_order_acquire)) {
        if (updates.worker.joinable()) updates.worker.join();
        const auto completed = updates.operation;
        updates.operation = UpdateState::Operation::None;
        auto result = std::move(updates.result);
        updates.result = {};
        if (!result.success) {
            if(completed==UpdateState::Operation::Checking)
                updates.nextCheck=GetTickCount64()+5ULL*60*1000;
            if (!result.stagedExe.empty()) cat::update::CleanupStagedDownload(result.stagedExe);
            if (updates.manual || completed == UpdateState::Operation::Downloading) {
                const auto error = result.error.empty() ? L"인터넷 연결을 확인한 뒤 다시 시도해 주세요." : result.error;
                UpdateMessage(error.c_str(), L"업데이트를 완료하지 못했어요", MB_OK | MB_ICONWARNING);
            }
        } else if (completed == UpdateState::Operation::Checking) {
            updates.hasUpdate = cat::update::Compare(result.manifest.version, kVersion) > 0;
            updates.announcement.SetAvailable(kVersion, result.manifest.versionText);
            SaveUpdateAnnouncement();
            if (updates.hasUpdate) {
                updates.available = result.manifest;
                if (updates.manual) ShowUpdateDetails();
            } else if (updates.manual) {
                const auto message = std::wstring(L"현재 v") + YEOPJARI_VERSION_WSTRING + L"을 사용하고 있어요.\n\n지금 받을 새 업데이트가 없어요.";
                UpdateMessage(message.c_str(), kTitle, MB_OK | MB_ICONINFORMATION);
            }
        } else {
            std::wstring error;
            if (!SavePet()) {
                UpdateMessage(L"성장 기록을 먼저 저장해야 해서 업데이트를 멈췄어요. 기록 폴더의 권한과 디스크 공간을 확인한 뒤 다시 시도해 주세요.", kTitle, MB_OK | MB_ICONWARNING);
                cat::update::CleanupStagedDownload(result.stagedExe);
            } else if (!cat::update::LaunchUpdateHelper(updates.executable, result.stagedExe, updates.available, error)) {
                UpdateMessage(error.c_str(), L"업데이트를 적용하지 못했어요", MB_OK | MB_ICONWARNING);
                cat::update::CleanupStagedDownload(result.stagedExe);
            } else {
                // The verified helper now owns the staged files and waits for our process to exit.
                updates.applying = true;
                SendMessageW(g.window, WM_CLOSE, 0, 0);
                return;
            }
        }
    }
    if (updates.operation == UpdateState::Operation::None && updates.automatic && !updates.feed.empty() && GetTickCount64() >= updates.nextCheck)
        StartUpdateCheck(false);
}

bool LoadPet() {
    wchar_t local[MAX_PATH]{};
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA | CSIDL_FLAG_CREATE, nullptr, SHGFP_TYPE_CURRENT, local))) {
        MessageBoxW(nullptr, L"윈도우 개인 저장 폴더를 찾을 수 없어요. 기록을 잃지 않도록 실행을 멈춥니다.", kTitle, 0); return false;
    }
    g.directory = std::wstring(local) + L"\\YeopjariCat";
    if (!CreateDirectoryW(g.directory.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) {
        MessageBoxW(nullptr, L"고양이 기록 폴더를 만들 수 없어요. 폴더 접근 권한과 디스크 공간을 확인해 주세요.", kTitle, 0); return false;
    }
    g.savePath = g.directory + L"\\pet.ini"; g.backupPath = g.directory + L"\\pet.bak";
    if (ValidSave(g.savePath, g.pet)) { cat::Advance(g.pet, UtcNow()); return true; }
    if (ValidSave(g.backupPath, g.pet)) {
        if (Exists(g.savePath)) CopyFileW(g.savePath.c_str(), (g.directory + L"\\pet-damaged-" + std::to_wstring(UtcNow()) + L".ini").c_str(), TRUE);
        g.restoredBackup = true; cat::Advance(g.pet, UtcNow()); return true;
    }
    // Monthly checkpoints are also part of the pet's identity. Their presence must not lead to a new birthday.
    std::vector<std::wstring> checkpoints;
    WIN32_FIND_DATAW found{};
    HANDLE search = FindFirstFileW((g.directory + L"\\pet-????" L"-??.ini").c_str(), &found);
    if (search != INVALID_HANDLE_VALUE) {
        do { if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) checkpoints.push_back(g.directory + L"\\" + found.cFileName); } while (FindNextFileW(search, &found));
        FindClose(search);
    }
    std::sort(checkpoints.rbegin(), checkpoints.rend());
    for (const auto& checkpoint : checkpoints) if (ValidSave(checkpoint, g.pet)) {
        const auto suffix = std::to_wstring(UtcNow());
        if (Exists(g.savePath)) CopyFileW(g.savePath.c_str(), (g.directory + L"\\pet-damaged-" + suffix + L".ini").c_str(), TRUE);
        if (Exists(g.backupPath)) CopyFileW(g.backupPath.c_str(), (g.directory + L"\\backup-damaged-" + suffix + L".ini").c_str(), TRUE);
        g.restoredBackup = true; cat::Advance(g.pet, UtcNow()); return true;
    }
    if (Exists(g.savePath) || Exists(g.backupPath) || !checkpoints.empty()) {
        const std::wstring suffix = std::to_wstring(UtcNow());
        if (Exists(g.savePath)) CopyFileW(g.savePath.c_str(), (g.directory + L"\\pet-unreadable-" + suffix + L".ini").c_str(), TRUE);
        if (Exists(g.backupPath)) CopyFileW(g.backupPath.c_str(), (g.directory + L"\\backup-unreadable-" + suffix + L".ini").c_str(), TRUE);
        std::wstring message = L"기존 고양이 기록과 백업을 읽을 수 없어요. 생일을 바꾸거나 새 고양이로 덮어쓰지 않고 실행을 멈췄어요.\n\n월별 백업 또는 따로 보관한 기록을 확인해 주세요. 기존 파일은 보존했어요.\n\n기록 폴더:\n" + g.directory;
        MessageBoxW(nullptr, message.c_str(), kTitle, MB_OK | 0); return false;
    }
    const auto now = UtcNow();
    if (now < 946684800LL || now > 32503680000LL) {
        MessageBoxW(nullptr, L"컴퓨터의 날짜를 먼저 확인해 주세요. 정확한 생일을 기록한 다음 함께 살기 시작할게요.", kTitle, 0); return false;
    }
    g.pet = cat::NewPet(now); g.newlyCreatedPet = true; return true;
}

bool ReadPreferences(const std::wstring& path, cat::Preferences& preferences) {
    std::string bytes;
    return ReadBytes(path, bytes) && cat::ParsePreferences(bytes, preferences);
}
void LoadPreferences() {
    const std::wstring path = g.directory + L"\\preferences.ini";
    const std::wstring backup = g.directory + L"\\preferences.bak";
    if (ReadPreferences(path, g.preferences)) return;
    if (ReadPreferences(backup, g.preferences)) { g.preferencesRecovered = true; return; }
    g.preferencesInvalid = Exists(path) || Exists(backup);
    g.preferences = {};
}
bool SavePreferences(const cat::Preferences& preferences) {
    const std::wstring path = g.directory + L"\\preferences.ini";
    const std::wstring backup = g.directory + L"\\preferences.bak";
    const std::wstring temporary = path + L".tmp";
    const auto bytes = cat::SerializePreferences(preferences);
    auto fail = [&]() {
        DeleteFileW(temporary.c_str());
        Balloon(L"꾸미기 설정을 저장하지 못했어요", L"저장 폴더의 권한과 공간을 확인해 주세요. 현재 고양이와 성장 기록은 그대로 유지해요.", true);
        return false;
    };
    if (bytes.empty() || !WriteBytes(temporary, bytes)) return fail();
    cat::Preferences prior;
    if (ReadPreferences(path, prior)) {
        std::string previous;
        const auto backupTemporary = backup + L".tmp";
        if (!ReadBytes(path, previous) || !WriteBytes(backupTemporary, previous) ||
            !MoveFileExW(backupTemporary.c_str(), backup.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return fail();
    } else if (Exists(path)) {
        const auto damaged = g.directory + L"\\preferences-damaged-" + std::to_wstring(UtcNow()) + L".ini";
        if (!CopyFileW(path.c_str(), damaged.c_str(), TRUE)) return fail();
    }
    if (!MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return fail();
    return true;
}

void LoadInteractionSettings() {
    std::string bytes;
    cat::interaction::Settings saved;
    const auto path = g.directory + L"\\interaction-settings.ini";
    if (ReadBytes(path, bytes) && cat::interaction::Parse(bytes, saved)) g.interactionSettings = saved;
    else if (ReadBytes(path + L".bak", bytes) && cat::interaction::Parse(bytes, saved)) g.interactionSettings = saved;
    g.workInterference = g.interactionSettings.workInterference;
    g.cursorPlay = g.interactionSettings.cursorPlay;
}
void ChangeInteractionSettings(bool changeInterference,bool changeCursorPlay=false) {
    const auto path = g.directory + L"\\interaction-settings.ini";
    const auto temp = path + L".tmp", backup = path + L".bak", backupTemp = backup + L".tmp";
    bool ownsTransaction=false;
    auto fail = [&]() {
        if (ownsTransaction) { DeleteFileW(temp.c_str()); DeleteFileW(backupTemp.c_str()); }
        UpdateMessage(L"놀이 설정을 저장하지 못했어요. 기존 설정을 유지할게요.", kTitle, MB_OK | MB_ICONWARNING);
    };
    // The same AppData folder can be open in another Windows session. Merge
    // this menu's explicit change into its latest verified settings under the
    // cross-session lock, preserving the other option changed elsewhere.
    MemoryTransaction transaction;
    if (!transaction.held) { fail(); return; }
    ownsTransaction=true;
    MemoryIO io;
    const bool hadMain=io.Exists("interaction-settings.ini");
    bool hadBackup=io.Exists("interaction-settings.ini.bak");
    std::string previous, previousBackup;
    if ((hadMain && !ReadBytes(path,previous)) || (hadBackup && !ReadBytes(backup,previousBackup))) { fail(); return; }
    auto unchanged=[&]() {
        std::string current;
        return io.Exists("interaction-settings.ini")==hadMain &&
            (!hadMain || (ReadBytes(path,current) && current==previous)) &&
            io.Exists("interaction-settings.ini.bak")==hadBackup &&
            (!hadBackup || (ReadBytes(backup,current) && current==previousBackup));
    };
    auto candidate=g.interactionSettings;
    cat::interaction::Settings parsed;
    const bool mainValid=hadMain && cat::interaction::Parse(previous,parsed);
    if (mainValid) candidate=parsed;
    else if (hadBackup && cat::interaction::Parse(previousBackup,parsed)) candidate=parsed;
    if(changeCursorPlay)candidate.cursorPlay=!g.interactionSettings.cursorPlay;
    else if (changeInterference) candidate.workInterference=!g.interactionSettings.workInterference;
    else candidate.seasonalEvents=!g.interactionSettings.seasonalEvents;
    const auto verifiedWrite = [&](const std::wstring& destination, const std::string& bytes) {
        std::string readback; cat::interaction::Settings checked;
        return WriteBytes(destination,bytes) && ReadBytes(destination,readback) &&
            readback==bytes && cat::interaction::Parse(readback,checked);
    };
    if (hadMain) {
        if (mainValid) {
            if (hadBackup && !cat::interaction::Parse(previousBackup,parsed) &&
                !io.Preserve("interaction-settings.ini.bak")) { fail(); return; }
            if (!verifiedWrite(backupTemp, previous) || !unchanged() ||
                !MoveFileExW(backupTemp.c_str(), backup.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) { fail(); return; }
            hadBackup=true; previousBackup=previous;
        } else if (!io.Preserve("interaction-settings.ini")) { fail(); return; }
    }
    if (!verifiedWrite(temp, cat::interaction::Serialize(candidate)) || !unchanged() ||
        !MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) { fail(); return; }
    g.interactionSettings = candidate;
    g.workInterference = candidate.workInterference;
    g.cursorPlay = candidate.cursorPlay;
}

bool LoadAtlasResource(int resourceId, SpriteAtlas& sheet, int columns = 4, int frameCount = 8, int sheetRow = -1,
                       int baseResourceId = 0, const SpriteAtlas* registration = nullptr) {
    const int kind=baseResourceId?baseResourceId:resourceId;
    sheet.resourceId=resourceId;sheet.baseResourceId=kind;
    auto& stream = sheet.stream; auto& atlas = sheet.image;
    auto& frames = sheet.frames; auto& standingHeight = sheet.standingHeight;
    HRSRC resource = FindResourceW(g.instance, MAKEINTRESOURCEW(resourceId), RT_RCDATA);
    if (!resource) return false;
    HGLOBAL loaded = LoadResource(g.instance, resource);
    const DWORD size = SizeofResource(g.instance, resource);
    const void* bytes = LockResource(loaded);
    if (!bytes || !size) return false;
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, size); if (!memory) return false;
    void* target = GlobalLock(memory); if (!target) { GlobalFree(memory); return false; }
    std::memcpy(target, bytes, size); GlobalUnlock(memory);
    if (FAILED(CreateStreamOnHGlobal(memory, TRUE, &stream))) { GlobalFree(memory); return false; }
    atlas.reset(Bitmap::FromStream(stream, FALSE));
    if (!atlas || atlas->GetLastStatus() != Ok || atlas->GetWidth() < 8 || atlas->GetHeight() < 4) return false;
    const int width = static_cast<int>(atlas->GetWidth()), height = static_cast<int>(atlas->GetHeight());
    Rect whole(0, 0, width, height); BitmapData data{};
    if (atlas->LockBits(&whole, ImageLockModeRead | ImageLockModeWrite, PixelFormat32bppARGB, &data) != Ok) return false;
    // Ignore almost-transparent generative-background speckles at runtime; the original PNG stays untouched.
    for (int y = 0; y < height; ++y) {
        BYTE* row = static_cast<BYTE*>(data.Scan0) + static_cast<ptrdiff_t>(y) * data.Stride;
        for (int x = 0; x < width; ++x) if (row[x * 4 + 3] <= 16) std::memset(row + x * 4, 0, 4);
    }
    const int rows = frameCount / columns;
    std::vector<int> rowCuts(rows + 1);
    for (int row = 0; row <= rows; ++row) rowCuts[row] = sheetRow < 0 ? row * height / rows : (sheetRow + row) * height / 8;
    if (sheetRow >= 0) {
        // Generated contact sheets have uneven transparent row gutters. Find
        // the nearest empty scanline so no paws/ears leak into another pet.
        for (int edge=0; edge<=1; ++edge) {
            const int split=sheetRow+edge;
            if(split==0){rowCuts[edge]=0;continue;}
            if(split==8){rowCuts[edge]=height;continue;}
            const int target=split*height/8,radius=height/32;
            int best=target,fewest=width+1;
            for(int y=std::max(0,target-radius);y<std::min(height,target+radius+1);++y){
                const auto* row=static_cast<const BYTE*>(data.Scan0)+static_cast<ptrdiff_t>(y)*data.Stride;
                int occupied=0;for(int x=0;x<width;++x)if(row[x*4+3]>16)++occupied;
                if(occupied<fewest||(occupied==fewest&&std::abs(y-target)<std::abs(best-target))){best=y;fewest=occupied;}
            }
            rowCuts[edge]=best;
        }
    }
    std::vector<int> columnCuts(columns+1);
    for(int col=0;col<=columns;++col)columnCuts[col]=col*width/columns;
    if(sheetRow>=0) for(int split=1;split<columns;++split){
        const int target=split*width/columns,radius=width/columns/5;
        int best=target,fewest=height+1;
        for(int x=std::max(columnCuts[split-1]+1,target-radius);x<std::min(width,target+radius+1);++x){
            int occupied=0;for(int y=rowCuts[0];y<rowCuts[1];++y){const auto* row=static_cast<const BYTE*>(data.Scan0)+static_cast<ptrdiff_t>(y)*data.Stride;if(row[x*4+3]>16)++occupied;}
            if(occupied<fewest||(occupied==fewest&&std::abs(x-target)<std::abs(best-target))){best=x;fewest=occupied;}
        }
        columnCuts[split]=best;
    }
    // Portrait sheets have deliberately generous, sometimes uneven gutters.
    // Locate the nearest transparent scanline so a tall ear cannot leak into
    // the sprite above it. Original artwork bytes remain unchanged.
    if (columns == 2 || kind == 112) for (int split = 1; split < rows; ++split) {
        const int target = split * height / rows, radius = height / rows / 4;
        int best = target, fewest = width + 1;
        for (int y = std::max(rowCuts[split - 1] + 1, target - radius);
             y <= std::min(height - (rows - split), target + radius); ++y) {
            const BYTE* pixels = static_cast<const BYTE*>(data.Scan0) + static_cast<ptrdiff_t>(y) * data.Stride;
            int occupied = 0;
            for (int x = 0; x < width; ++x) if (pixels[x * 4 + 3] > 16) ++occupied;
            if (occupied < fewest || (occupied == fewest && std::abs(y - target) < std::abs(best - target))) {
                fewest = occupied; best = y;
            }
        }
        rowCuts[split] = best;
    }
    for (int index = 0; index < frameCount; ++index) {
        const int col = index % columns, rowIndex = index / columns;
        const int x0 = columnCuts[col], x1 = columnCuts[col+1];
        const int y0 = rowCuts[rowIndex], y1 = rowCuts[rowIndex + 1];
        int left = x1, top = y1, right = x0 - 1, bottom = y0 - 1;
        for (int y = y0; y < y1; ++y) {
            const BYTE* row = static_cast<const BYTE*>(data.Scan0) + static_cast<ptrdiff_t>(y) * data.Stride;
            for (int x = x0; x < x1; ++x) if (row[x * 4 + 3] > 16) {
                left = std::min(left, x); right = std::max(right, x); top = std::min(top, y); bottom = std::max(bottom, y);
            }
        }
        if (right < left || bottom < top) { atlas->UnlockBits(&data); return false; }
        left = std::max(x0, left - 2); top = std::max(y0, top - 2); right = std::min(x1 - 1, right + 2); bottom = std::min(y1 - 1, bottom + 2);
        frames[index] = kind==130 ? Rect(x0,y0,x1-x0,y1-y0) : Rect(left, top, right - left + 1, bottom - top + 1);
        if (index < 6) standingHeight = std::max(standingHeight, bottom - top + 1);
    }
    if(registration) {
        if(!registration->image||registration->image->GetWidth()!=atlas->GetWidth()||
                registration->image->GetHeight()!=atlas->GetHeight()) {atlas->UnlockBits(&data);return false;}
        frames=registration->frames;standingHeight=registration->standingHeight;
    }
    // Prepare reusable premultiplied crops once. Joint animation deforms a
    // cropped texture, never allocates a full atlas on every animation frame.
    for (int index = 0; index < frameCount; ++index) {
        const bool needsSkin = kind == 130 || kind == 112 || kind == 111 || kind == 110 || kind == 109 || kind == 107 ||
            (kind == 105 && (index == 0 || index == 2 || index == 4 || index == 6)) ||
            ((kind == 101 || kind == 103) && (index == 1 || index >= 4)) ||
            ((kind == 102 || kind == 104) && (index == 0 || index == 1 || index == 2 || index == 7));
        const bool originalWalk = (kind == 101 || kind == 103) && index < 4;
        if (!needsSkin && !originalWalk) continue;
        const auto& source = frames[index];
        auto& skin = sheet.skins[index];
        skin.width = source.Width; skin.height = source.Height;
        skin.source.resize(static_cast<std::size_t>(skin.width) * skin.height);
        for (int y = 0; y < skin.height; ++y) {
            const auto* row = static_cast<const BYTE*>(data.Scan0) +
                static_cast<ptrdiff_t>(y + source.Y) * data.Stride + source.X * 4;
            for (int x = 0; x < skin.width; ++x) {
                const auto* pixel = row + x * 4;
                const unsigned a = pixel[3];
                skin.source[static_cast<std::size_t>(y) * skin.width + x] =
                    (a << 24) | ((pixel[2] * a + 127) / 255 << 16) |
                    ((pixel[1] * a + 127) / 255 << 8) | ((pixel[0] * a + 127) / 255);
            }
        }
        if (originalWalk) {
            // The two-pixel crop padding and faint fur fringe are not feet.
            // Register the last solid sole row, without rescaling each pose.
            int sole = skin.height - 1;
            for (; sole > 0; --sole) {
                const auto begin = skin.source.begin() + static_cast<std::size_t>(sole) * skin.width;
                if (std::any_of(begin, begin + skin.width, [](std::uint32_t pixel) {
                    return (pixel >> 24) > 153;
                })) break;
            }
            skin.groundInset = skin.height - 1 - sole;
            skin.sourceImage = std::make_unique<Bitmap>(skin.width, skin.height, skin.width * 4,
                PixelFormat32bppPARGB, reinterpret_cast<BYTE*>(skin.source.data()));
            if (skin.sourceImage->GetLastStatus() != Ok) { atlas->UnlockBits(&data); return false; }
        }
        if (!needsSkin || kind==130) continue; // Parts retain only the reusable source pixels.
        skin.deformable = true; // Work buffers are allocated by PrepareSkin on first use.
    }
    atlas->UnlockBits(&data);
    if(kind==130) {atlas.reset();if(stream){stream->Release();stream=nullptr;}}
    return true;
}
bool LoadStyledAtlasResource(int baseResourceId,SpriteAtlas& styled,const SpriteAtlas& registration,
                             int columns=4,int frameCount=8,cat::Character character=cat::Character::Tuxedo) {
    const auto* appearance=cat::styled_assets::Find(static_cast<unsigned>(character),
        baseResourceId,cat::styled_assets::kStyledAtlases);
    if(!appearance||!registration.image||appearance->imageWidth!=registration.image->GetWidth()||
            appearance->imageHeight!=registration.image->GetHeight())return false;
    return LoadAtlasResource(appearance->resourceId,styled,columns,frameCount,-1,baseResourceId,&registration);
}
struct CareSpriteMemoryStats {
    std::size_t decodedAtlases=0,styledDecodedAtlases=0,residentPixels=0,residentFrames=0,tuxedoPixels=0;
};
CareSpriteMemoryStats careSpriteMemory;

unsigned CareCoatIndex(cat::Character character) {
    return character==cat::Character::OddEye?2:character==cat::Character::Tuxedo?1:0;
}
const cat::styled_assets::Atlas* CareStyle(const CareSpriteAtlas& sprite,cat::Character character) {
    return character==cat::Character::OddEye?sprite.oddEyeStyle:
        character==cat::Character::Tuxedo?sprite.tuxedoStyle:nullptr;
}
// Unpacked frames live only in this small most-recently-used cache. A draw
// touches at most a handful of frames (two during a crossfade), so a frame
// stays unpacked while it is shown and only the packed bytes stay resident.
struct CareFrameCacheSlot {
    std::uint64_t serial=0,generation=0,use=0;
    unsigned coat=0,index=0;
    std::vector<std::uint32_t> pixels;
    std::unique_ptr<Bitmap> image;
};
struct CareFrameCacheStats {std::uint64_t hits=0,unpacks=0,failures=0;};
constexpr std::size_t kCareFrameCacheSlots=24;
std::array<CareFrameCacheSlot,kCareFrameCacheSlots> careFrameCache;
std::uint64_t careFrameCacheClock=0;
CareFrameCacheStats careFrameCacheStats;
void ClearCareFrameCache() {for(auto& slot:careFrameCache){slot.image.reset();std::vector<std::uint32_t>().swap(slot.pixels);slot.serial=0;}}
const CareSpriteAtlas::PackedFrame* PackedCareFrame(const CareSpriteAtlas& sprite,unsigned coat,unsigned index) {
    if(coat>2||index>=cat::sprite_assets::kMaxFrames)return nullptr;
    const auto& frame=sprite.packed[coat][index];
    return frame.empty()?nullptr:&frame;
}
bool CareFrameResident(const CareSpriteAtlas& sprite,cat::Character character,unsigned index) {
    return PackedCareFrame(sprite,CareCoatIndex(character),index)!=nullptr;
}
// Fresh, cache-independent copy of a frame's exact pixels (tests and tools).
std::vector<std::uint32_t> UnpackCareFrame(const CareSpriteAtlas& sprite,unsigned coat,unsigned index) {
    const auto* frame=PackedCareFrame(sprite,coat,index);
    if(!frame)return {};
    std::vector<std::uint32_t> pixels(frame->pixels);
    if(!cat::frame_codec::Decode(frame->bytes,pixels.data(),pixels.size()))return {};
    return pixels;
}
CareFrameCacheSlot* UnpackedCareFrame(const CareSpriteAtlas& sprite,unsigned coat,unsigned index) {
    const auto* frame=PackedCareFrame(sprite,coat,index);
    if(!frame||!sprite.layout||index>=sprite.layout->frameCount)return nullptr;
    const auto generation=sprite.generation[coat];
    for(auto& slot:careFrameCache)if(slot.serial==sprite.serial&&slot.generation==generation&&
            slot.coat==coat&&slot.index==index&&slot.image) {
        slot.use=++careFrameCacheClock;++careFrameCacheStats.hits;return &slot;
    }
    auto* victim=&careFrameCache[0];
    for(auto& slot:careFrameCache)if(slot.use<victim->use)victim=&slot;
    const auto& rect=sprite.layout->frames[index].rect;
    if(static_cast<std::size_t>(rect.width)*rect.height!=frame->pixels){++careFrameCacheStats.failures;return nullptr;}
    victim->image.reset();victim->serial=0;
    try {victim->pixels.resize(frame->pixels);}
    catch(const std::bad_alloc&){++careFrameCacheStats.failures;return nullptr;}
    if(!cat::frame_codec::Decode(frame->bytes,victim->pixels.data(),victim->pixels.size())) {
        ++careFrameCacheStats.failures;return nullptr;
    }
    victim->image=std::make_unique<Bitmap>(rect.width,rect.height,rect.width*4,PixelFormat32bppPARGB,
        reinterpret_cast<BYTE*>(victim->pixels.data()));
    if(victim->image->GetLastStatus()!=Ok){victim->image.reset();++careFrameCacheStats.failures;return nullptr;}
    victim->serial=sprite.serial;victim->generation=generation;victim->coat=coat;victim->index=index;
    victim->use=++careFrameCacheClock;++careFrameCacheStats.unpacks;
    return victim;
}
const std::vector<std::uint32_t>& CarePixels(const CareSpriteAtlas& sprite,cat::Character character,unsigned index) {
    static const std::vector<std::uint32_t> none;
    const auto* slot=UnpackedCareFrame(sprite,CareCoatIndex(character),index);
    return slot?slot->pixels:none;
}
Bitmap* CareFrame(const CareSpriteAtlas& sprite,cat::Character character,unsigned index) {
    auto* slot=UnpackedCareFrame(sprite,CareCoatIndex(character),index);
    return slot?slot->image.get():nullptr;
}
bool PrepareConnectedJumpRaster(CareSpriteAtlas& sprite,unsigned coat) {
    if(!sprite.layout||!cat::video_ground_bridge::JumpTurns(*sprite.layout).valid)return true;
    const unsigned index=cat::jump_animation::kSourceFrame;
    const auto character=coat==2?cat::Character::OddEye:coat==1?cat::Character::Tuxedo:cat::Character::Cream;
    const auto& source=CarePixels(sprite,character,index);
    const auto& rect=sprite.layout->frames[index].rect;
    if(source.size()!=static_cast<std::size_t>(rect.width)*rect.height)return false;
    try {
        auto& pixels=sprite.jumpRaster[coat];pixels.resize(source.size());
        sprite.jumpRasterImage[coat]=std::make_unique<Bitmap>(rect.width,rect.height,rect.width*4,
            PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(pixels.data()));
        sprite.jumpRasterValid[coat]=false;
        if(sprite.jumpRasterImage[coat]->GetLastStatus()!=Ok)return false;
        auto& proxy=sprite.jumpDisplayProxies[coat];
        proxy.width=std::min(192,rect.width);
        proxy.height=std::max(1,static_cast<int>(std::lround(rect.height*static_cast<double>(proxy.width)/rect.width)));
        const auto count=static_cast<std::size_t>(proxy.width)*proxy.height;
        proxy.source.resize(count);proxy.raster.resize(count);
        {
            Bitmap reduced(proxy.width,proxy.height,proxy.width*4,PixelFormat32bppPARGB,
                reinterpret_cast<BYTE*>(proxy.source.data()));
            Graphics graphics(&reduced);graphics.SetCompositingMode(CompositingModeSourceCopy);
            graphics.Clear(Color(0,0,0,0));graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            graphics.SetPixelOffsetMode(PixelOffsetModeHighQuality);
            ImageAttributes clamp;clamp.SetWrapMode(WrapModeClamp,Color(0,0,0,0));
            const auto status=graphics.DrawImage(CareFrame(sprite,character,index),Rect(0,0,proxy.width,proxy.height),
                0,0,rect.width,rect.height,UnitPixel,&clamp);
            graphics.Flush(FlushIntentionSync);if(status!=Ok)return false;
        }
        proxy.image=std::make_unique<Bitmap>(proxy.width,proxy.height,proxy.width*4,PixelFormat32bppPARGB,
            reinterpret_cast<BYTE*>(proxy.raster.data()));
        proxy.valid=false;
        return proxy.image->GetLastStatus()==Ok;
    } catch(const std::bad_alloc&) {return false;}
}

// Cream motion sheets were matted from green-screen video and keep a faint
// green spill on their soft edges (no Cream drawing contains real green).
// Neutralise it while copying frames; the registered source PNGs stay intact.
bool CreamVideoSheet(const cat::sprite_assets::Descriptor& layout) {
    return std::string_view(layout.sourcePath).find("assets/video-actions/cream-")==0;
}
bool PrepareCareSpriteFrames(CareSpriteAtlas& sprite,Bitmap& atlas,std::size_t& residentPixels,bool despill=false) {
    if(!sprite.layout || !cat::sprite_assets::Valid(*sprite.layout))return false;
    const auto& layout=*sprite.layout;
    if(atlas.GetWidth()!=layout.imageWidth || atlas.GetHeight()!=layout.imageHeight)return false;
    constexpr std::size_t budget=cat::sprite_assets::kMaxResidentPixels;
    std::size_t needed=0;
    for(unsigned index=0;index<layout.frameCount;++index) {
        const auto& r=layout.frames[index].rect;
        const auto pixels=static_cast<std::size_t>(r.width)*r.height;
        if(pixels>budget-needed)return false;
        needed+=pixels;
    }
    if(residentPixels>budget || needed>budget-residentPixels)return false;
    Rect whole(0,0,layout.imageWidth,layout.imageHeight);BitmapData data{};
    if(atlas.LockBits(&whole,ImageLockModeRead,PixelFormat32bppPARGB,&data)!=Ok)return false;
    struct Unlock {Bitmap& image;BitmapData& data;~Unlock(){image.UnlockBits(&data);}} unlock{atlas,data};
    CareSpriteAtlas prepared;prepared.layout=&layout;
    try {
        std::vector<std::uint32_t> pixels;
        for(unsigned frame=0;frame<layout.frameCount;++frame) {
            const auto& r=layout.frames[frame].rect;
            pixels.resize(static_cast<std::size_t>(r.width)*r.height);
            for(int y=0;y<r.height;++y) {
                const auto* row=static_cast<const BYTE*>(data.Scan0)+static_cast<ptrdiff_t>(r.y+y)*data.Stride+r.x*4;
                auto* target=reinterpret_cast<BYTE*>(pixels.data()+static_cast<std::size_t>(y)*r.width);
                std::memcpy(target,row,r.width*4);
                // Ignore only transparent background noise, never guess a color key.
                for(int x=0;x<r.width;++x)if(target[x*4+3]<=16)std::memset(target+x*4,0,4);
                // Premultiplied BGRA: clamping green to max(red, blue) keeps it <= alpha.
                if(despill)for(int x=0;x<r.width;++x) {
                    auto* px=target+x*4;const BYTE limit=std::max(px[0],px[2]);
                    if(px[1]>limit)px[1]=limit;
                }
            }
            auto& packed=prepared.packed[0][frame];
            if(!cat::frame_codec::Encode(pixels.data(),pixels.size(),packed.bytes))return false;
            packed.pixels=static_cast<std::uint32_t>(pixels.size());
        }
    } catch(const std::bad_alloc&) {return false;}
    // Commit only complete frames, packed; they are unpacked again when drawn.
    sprite.packed[0]=std::move(prepared.packed[0]);
    sprite.generation[0]=NextCareAtlasSerial();
    residentPixels+=needed;
    return PrepareConnectedJumpRaster(sprite,false);
}

bool DecodeCareBitmap(int resourceId,unsigned imageWidth,unsigned imageHeight,CareSpriteAtlas& decoded) {
    const auto resource=FindResourceW(g.instance,MAKEINTRESOURCEW(resourceId),RT_RCDATA);
    if(!resource)return false;
    const auto loaded=LoadResource(g.instance,resource);const auto count=SizeofResource(g.instance,resource);
    const auto* bytes=static_cast<const BYTE*>(LockResource(loaded));
    if(!bytes||count<33||count>cat::sprite_assets::kMaxImageBytes||
            std::memcmp(bytes,"\x89PNG\r\n\x1a\n",8)!=0||std::memcmp(bytes+12,"IHDR",4)!=0)return false;
    const auto big=[](const BYTE* p){return static_cast<std::uint32_t>(p[0])<<24|
        static_cast<std::uint32_t>(p[1])<<16|static_cast<std::uint32_t>(p[2])<<8|p[3];};
    if(big(bytes+16)!=imageWidth||big(bytes+20)!=imageHeight||bytes[24]!=8||!EmbeddedSheetColorType(bytes[25]))return false;
    const auto memory=GlobalAlloc(GMEM_MOVEABLE,count);if(!memory)return false;
    const auto target=GlobalLock(memory);if(!target){GlobalFree(memory);return false;}
    std::memcpy(target,bytes,count);GlobalUnlock(memory);
    if(FAILED(CreateStreamOnHGlobal(memory,TRUE,&decoded.stream))){GlobalFree(memory);return false;}
    decoded.image.reset(Bitmap::FromStream(decoded.stream,FALSE));
    return decoded.image&&decoded.image->GetLastStatus()==Ok;
}

bool DecodeStyledCareAtlas(const cat::styled_assets::Atlas& appearance,CareSpriteAtlas& decoded) {
    return cat::styled_assets::Valid(appearance)&&DecodeCareBitmap(appearance.resourceId,
        appearance.imageWidth,appearance.imageHeight,decoded);
}

bool PrepareStyledCareFrames(CareSpriteAtlas& sprite,Bitmap& authored,
                             const cat::styled_assets::Atlas& appearance,std::size_t residentPrefix,
                             std::size_t& styledPixels) {
    if(!sprite.layout||!cat::styled_assets::Fits(appearance,*sprite.layout))return false;
    std::size_t needed=0;
    for(unsigned frame=0;frame<sprite.layout->frameCount;++frame) {
        const auto& r=sprite.layout->frames[frame].rect;
        needed+=static_cast<std::size_t>(r.width)*r.height;
    }
    const auto budget=cat::sprite_assets::kMaxResidentPixels;
    if(residentPrefix>budget||styledPixels>budget-residentPrefix||
            needed>budget-residentPrefix-styledPixels)return false;
    CareSpriteAtlas prepared;prepared.layout=sprite.layout;
    if(!PrepareCareSpriteFrames(prepared,authored,styledPixels))return false;
    const unsigned coat=appearance.character==10?2:1;
    sprite.packed[coat]=std::move(prepared.packed[0]);sprite.generation[coat]=NextCareAtlasSerial();
    if(coat==2)sprite.oddEyeStyle=&appearance;else sprite.tuxedoStyle=&appearance;
    return PrepareConnectedJumpRaster(sprite,appearance.character==10?2:1);
}

// The authored review uses exactly the ordinary isolated-frame/cache/coat path.
// Only its startup resource selection differs; PNG decoding is never in Tick.
std::unique_ptr<CareSpriteAtlas> LoadReviewCareSprite(const cat::sprite_assets::Descriptor& layout,
                                                    int resourceId,std::size_t residentPrefix,
                                                    std::size_t coatPrefix) {
    if(!cat::sprite_assets::Valid(layout))return {};
    const auto resource=FindResourceW(g.instance,MAKEINTRESOURCEW(resourceId),RT_RCDATA);
    if(!resource)return {};
    const auto loaded=LoadResource(g.instance,resource);const auto count=SizeofResource(g.instance,resource);
    const auto* bytes=static_cast<const BYTE*>(LockResource(loaded));
    if(!bytes||count<33||count>cat::sprite_assets::kMaxImageBytes||
            std::memcmp(bytes,"\x89PNG\r\n\x1a\n",8)!=0||std::memcmp(bytes+12,"IHDR",4)!=0)return {};
    const auto big=[](const BYTE* p){return static_cast<std::uint32_t>(p[0])<<24|
        static_cast<std::uint32_t>(p[1])<<16|static_cast<std::uint32_t>(p[2])<<8|p[3];};
    if(big(bytes+16)!=layout.imageWidth||big(bytes+20)!=layout.imageHeight||bytes[24]!=8||!EmbeddedSheetColorType(bytes[25]))return {};
    const auto memory=GlobalAlloc(GMEM_MOVEABLE,count);if(!memory)return {};
    const auto target=GlobalLock(memory);if(!target){GlobalFree(memory);return {};}
    std::memcpy(target,bytes,count);GlobalUnlock(memory);
    CareSpriteAtlas source;
    if(FAILED(CreateStreamOnHGlobal(memory,TRUE,&source.stream))){GlobalFree(memory);return {};}
    source.image.reset(Bitmap::FromStream(source.stream,FALSE));
    if(!source.image||source.image->GetLastStatus()!=Ok)return {};
    auto sprite=std::make_unique<CareSpriteAtlas>();sprite->layout=&layout;
    if(!PrepareCareSpriteFrames(*sprite,*source.image,residentPrefix,CreamVideoSheet(layout)))return {};
    const auto* appearance=cat::styled_assets::Find(static_cast<unsigned>(cat::Character::Tuxedo),
        layout.resourceId,cat::styled_assets::kStyledAtlases);
    CareSpriteAtlas authored;
    if(!appearance||!cat::styled_assets::Fits(*appearance,layout)||!DecodeStyledCareAtlas(*appearance,authored)||
            !PrepareStyledCareFrames(*sprite,*authored.image,*appearance,residentPrefix,coatPrefix))return {};
    return sprite;
}

bool SelectMeshWalkReview() {
#if YEOPJARI_HAS_MESH_WALK_REVIEW
    for(auto& sprite:g.careSprites)if(sprite->layout->clip==cat::sprite_sequence::Clip::Walk) {
        std::size_t oldPixels=0;for(unsigned i=0;i<sprite->layout->frameCount;++i)oldPixels+=sprite->packed[0][i].pixels;
        const auto resident=careSpriteMemory.residentPixels-oldPixels,coats=careSpriteMemory.tuxedoPixels-oldPixels;
        auto review=LoadReviewCareSprite(cat::mesh_walk::kDescriptor,cat::mesh_walk::kResource,resident,coats);
        if(!review)return false;
        std::size_t pixels=0;for(unsigned i=0;i<review->layout->frameCount;++i)pixels+=review->packed[0][i].pixels;
        careSpriteMemory.residentFrames=careSpriteMemory.residentFrames-sprite->layout->frameCount+review->layout->frameCount;
        careSpriteMemory.residentPixels=resident+pixels;careSpriteMemory.tuxedoPixels=coats+pixels;
        ++careSpriteMemory.decodedAtlases;sprite=std::move(review);
        g.companionModel.SetWalkRegistration(&cat::mesh_walk::kDescriptor);
        return true;
    }
#endif
    return false;
}

bool LoadCareSprites() {
    g.careSprites.clear();careSpriteMemory={};
    g.companionModel.SetWalkRegistration(nullptr);
    std::vector<int> decoded;
    for(const auto& layout:cat::sprite_assets::kCareSprites) {
        if(!cat::sprite_assets::Valid(layout))return false;
        if(std::find(decoded.begin(),decoded.end(),layout.resourceId)!=decoded.end())continue;
        const auto resource=FindResourceW(g.instance,MAKEINTRESOURCEW(layout.resourceId),RT_RCDATA);
        if(!resource)return false;
        const auto loaded=LoadResource(g.instance,resource);
        const auto count=SizeofResource(g.instance,resource);
        const auto* bytes=static_cast<const BYTE*>(LockResource(loaded));
        if(!bytes || count<33 || count>cat::sprite_assets::kMaxImageBytes ||
                std::memcmp(bytes,"\x89PNG\r\n\x1a\n",8)!=0 || std::memcmp(bytes+12,"IHDR",4)!=0)return false;
        const auto big=[](const BYTE* p){return static_cast<std::uint32_t>(p[0])<<24 |
            static_cast<std::uint32_t>(p[1])<<16 | static_cast<std::uint32_t>(p[2])<<8 | p[3];};
        const auto width=big(bytes+16),height=big(bytes+20);
        if(width!=layout.imageWidth || height!=layout.imageHeight || width>cat::sprite_assets::kMaxSide || height>cat::sprite_assets::kMaxSide ||
                static_cast<std::uint64_t>(width)*height>cat::sprite_assets::kMaxImagePixels || bytes[24]!=8 || !EmbeddedSheetColorType(bytes[25]))return false;
        const auto memory=GlobalAlloc(GMEM_MOVEABLE,count);
        if(!memory)return false;
        const auto target=GlobalLock(memory);
        if(!target){GlobalFree(memory);return false;}
        std::memcpy(target,bytes,count);GlobalUnlock(memory);
        CareSpriteAtlas decodedAtlas;
        if(FAILED(CreateStreamOnHGlobal(memory,TRUE,&decodedAtlas.stream))){GlobalFree(memory);return false;}
        decodedAtlas.image.reset(Bitmap::FromStream(decodedAtlas.stream,FALSE));
        if(!decodedAtlas.image || decodedAtlas.image->GetLastStatus()!=Ok)return false;
        const auto* appearance=cat::styled_assets::Find(static_cast<unsigned>(cat::Character::Tuxedo),
            layout.resourceId,cat::styled_assets::kStyledAtlases);
        CareSpriteAtlas authoredAtlas;
        if(layout.clip!=cat::sprite_sequence::Clip::Box) {
            if(!appearance||!cat::styled_assets::Fits(*appearance,layout)||
                    !DecodeStyledCareAtlas(*appearance,authoredAtlas))return false;
            ++careSpriteMemory.styledDecodedAtlases;
        }
        for(const auto& member:cat::sprite_assets::kCareSprites)if(member.resourceId==layout.resourceId) {
            auto sprite=std::make_unique<CareSpriteAtlas>();sprite->layout=&member;
            if(!PrepareCareSpriteFrames(*sprite,*decodedAtlas.image,careSpriteMemory.residentPixels,CreamVideoSheet(*sprite->layout)))return false;
            careSpriteMemory.residentFrames+=member.frameCount;
            // These pixels are independently authored RGBA. Decode once per
            // source, retain the shared program/registration, then discard PNG.
            if(member.clip!=cat::sprite_sequence::Clip::Box&&
                    !PrepareStyledCareFrames(*sprite,*authoredAtlas.image,*appearance,
                        careSpriteMemory.residentPixels,careSpriteMemory.tuxedoPixels))return false;
            g.careSprites.push_back(std::move(sprite));
        }
        decoded.push_back(layout.resourceId);++careSpriteMemory.decodedAtlases;
        // Decoded PNG and stream die here. Only isolated, prewarmed frames remain.
    }
    return !g.meshWalkReview || SelectMeshWalkReview();
}


// Two pets can be visible. Keep only their two material sets resident, with a
// complete action prewarm at explicit appearance/ownership changes. Rendering
// never decodes PNGs or chooses a substitute coat. Descriptor geometry persists.
// Tuxedo and odd-eye sprite sheets (body, actions, jumps, gestures, recline,
// hanging, sleep) cost tens of MB each once decoded. Only coats on screen keep
// them; EnsureStyledCoat reloads a coat the first time it is drawn again.
std::array<int,3> styledCoatState{}; // 0 not loaded, 1 loaded, -1 failed
SpriteAtlas::Skin* IdleProxySkin(SpriteAtlas& atlas,double displayedHeight);
void ReleaseStyledCoat(cat::Character character) {
    const bool odd=character==cat::Character::OddEye;
    if(character==cat::Character::Cream)return;
    auto& art=odd?g.oddEyeArt:g.tuxedoArt;
    art.jointWalking.reset();art.walking.reset();art.base.Reset();art.actions.Reset();
    for(auto* atlas:odd?std::array<SpriteAtlas*,5>{&g.oddEyeJumpTreat,&g.oddEyeGestures,&g.oddEyeRecline,&g.oddEyeHanging,&g.oddEyeSleepStyles}:
            std::array<SpriteAtlas*,5>{&g.tuxedoJumpTreat,&g.tuxedoGestures,&g.tuxedoRecline,&g.tuxedoHanging,&g.tuxedoSleepStyles})
        atlas->Reset();
    styledCoatState[CareCoatIndex(character)]=0;
}
bool EnsureStyledCoat(cat::Character character) {
    if(character==cat::Character::Cream)return true;
    auto& state=styledCoatState[CareCoatIndex(character)];
    if(state)return state>0;
    const bool odd=character==cat::Character::OddEye;
    auto& art=odd?g.oddEyeArt:g.tuxedoArt;
    auto& cream=g.characters[0];
    const bool loaded=cream.base.image&&g.jumpTreat.image&&
        cat::styled_assets::ValidSet(cat::styled_assets::kStyledAtlases)&&
        LoadStyledAtlasResource(101,art.base,cream.base,4,8,character)&&
        LoadStyledAtlasResource(102,art.actions,cream.actions,4,8,character)&&
        LoadStyledAtlasResource(105,odd?g.oddEyeJumpTreat:g.tuxedoJumpTreat,g.jumpTreat,2,4,character)&&
        LoadStyledAtlasResource(106,odd?g.oddEyeGestures:g.tuxedoGestures,g.gestures,2,4,character)&&
        LoadStyledAtlasResource(107,odd?g.oddEyeRecline:g.tuxedoRecline,g.recline,2,2,character)&&
        LoadStyledAtlasResource(110,odd?g.oddEyeHanging:g.tuxedoHanging,g.hanging,1,1,character)&&
        LoadStyledAtlasResource(112,odd?g.oddEyeSleepStyles:g.tuxedoSleepStyles,g.sleepStyles,2,2,character);
    if(!loaded){ReleaseStyledCoat(character);state=-1;return false;}
    art.actions.standingHeight=cream.actions.standingHeight;
    state=1;
    // Prewarm the ordinary 110px idle display, as LoadAtlas does for cream.
    if(!IdleProxySkin(art.base,110)){ReleaseStyledCoat(character);state=-1;return false;}
    return true;
}
bool EnsureCareCoats(cat::Character primary,cat::Character secondary=cat::Character::Cream) {
    std::array<bool,3> keep{};keep[CareCoatIndex(primary)]=true;keep[CareCoatIndex(secondary)]=true;
    for(const auto character:{cat::Character::Tuxedo,cat::Character::OddEye}) {
        if(!keep[CareCoatIndex(character)])ReleaseStyledCoat(character);
        else if(styledCoatState[CareCoatIndex(character)]<0)styledCoatState[CareCoatIndex(character)]=0; // Retry after failure.
        if(keep[CareCoatIndex(character)]&&!EnsureStyledCoat(character))return false;
    }
    const auto characterFor=[](unsigned coat){return coat==2?cat::Character::OddEye:
        coat==1?cat::Character::Tuxedo:cat::Character::Cream;};
    for(unsigned coat=0;coat<3;++coat)if(!keep[coat])for(auto& item:g.careSprites) {
        auto& sprite=*item;if(sprite.layout->clip==cat::sprite_sequence::Clip::Box)continue;
        std::size_t released=0;
        for(unsigned i=0;i<sprite.layout->frameCount;++i) {
            auto& frame=sprite.packed[coat][i];released+=frame.pixels;
            std::vector<std::uint8_t>().swap(frame.bytes);frame.pixels=0;
        }
        sprite.generation[coat]=NextCareAtlasSerial();
        if(coat==0)careSpriteMemory.residentPixels-=released;
        else careSpriteMemory.tuxedoPixels-=released; // Historical counter: all styled pixels.
        if(coat==1)sprite.tuxedoStyle=nullptr;else if(coat==2)sprite.oddEyeStyle=nullptr;
        sprite.jumpRasterImage[coat].reset();std::vector<std::uint32_t>().swap(sprite.jumpRaster[coat]);
        sprite.jumpRasterValid[coat]=false;
        sprite.jumpDisplayProxies[coat]={};
    }
    for(unsigned coat=0;coat<3;++coat)if(keep[coat]) {
        const auto character=characterFor(coat);std::vector<int> decoded;
        for(const auto& item:g.careSprites) {
            const auto& layout=*item->layout;
            if(layout.clip==cat::sprite_sequence::Clip::Box||CareFrameResident(*item,character,0)||
                    std::find(decoded.begin(),decoded.end(),layout.resourceId)!=decoded.end())continue;
            CareSpriteAtlas source;
            const auto* style=coat?cat::styled_assets::Find(static_cast<unsigned>(character),
                layout.resourceId,cat::styled_assets::kStyledAtlases):nullptr;
            if(coat?(!style||!cat::styled_assets::Fits(*style,layout)||!DecodeStyledCareAtlas(*style,source)):
                    !DecodeCareBitmap(layout.resourceId,layout.imageWidth,layout.imageHeight,source))return false;
            for(auto& member:g.careSprites)if(member->layout->resourceId==layout.resourceId) {
                if(coat) {
                    if(!PrepareStyledCareFrames(*member,*source.image,*style,
                        careSpriteMemory.residentPixels,careSpriteMemory.tuxedoPixels))return false;
                } else {
                    std::size_t needed=0;for(unsigned f=0;f<member->layout->frameCount;++f) {
                        const auto& rect=member->layout->frames[f].rect;
                        needed+=static_cast<std::size_t>(rect.width)*rect.height;
                    }
                    if(needed>cat::sprite_assets::kMaxResidentPixels-careSpriteMemory.residentPixels-
                            careSpriteMemory.tuxedoPixels||
                            !PrepareCareSpriteFrames(*member,*source.image,careSpriteMemory.residentPixels,CreamVideoSheet(*member->layout)))return false;
                }
            }
            decoded.push_back(layout.resourceId);++careSpriteMemory.styledDecodedAtlases;
        }
    }
    return careSpriteMemory.residentPixels+careSpriteMemory.tuxedoPixels<=cat::sprite_assets::kMaxResidentPixels;
}

SpriteAtlas::Skin* IdleProxySkin(SpriteAtlas& atlas,double displayedHeight) {
    const auto& original=atlas.skins[4];
    const auto planned=cat::idle_proxy::Plan(original.width,original.height,displayedHeight);
    if(!planned.width||!planned.height||original.source.empty())return nullptr;
    if(planned.height>=original.height)return &atlas.skins[4];
    const auto age=++atlas.idleProxyClock;
    for(unsigned i=0;i<atlas.idleProxies.size();++i) {
        auto& skin=atlas.idleProxies[i];
        if(skin.width==planned.width&&skin.height==planned.height&&skin.sourceImage&&skin.image&&skin.expressionImage) {
            atlas.idleProxyUse[i]=age;++atlas.idleProxyHits;return &skin;
        }
    }
    const unsigned selected=atlas.idleProxyUse[0]<=atlas.idleProxyUse[1]?0:1;
    auto& skin=atlas.idleProxies[selected];skin.Reset();
    skin.width=planned.width;skin.height=planned.height;
    const auto pixels=static_cast<std::size_t>(skin.width)*skin.height;
    skin.source.resize(pixels);skin.deformed.resize(pixels);skin.expression.resize(pixels);
    skin.sourceImage=std::make_unique<Bitmap>(skin.width,skin.height,skin.width*4,
        PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(skin.source.data()));
    skin.image=std::make_unique<Bitmap>(skin.width,skin.height,skin.width*4,
        PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(skin.deformed.data()));
    skin.expressionImage=std::make_unique<Bitmap>(skin.width,skin.height,skin.width*4,
        PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(skin.expression.data()));
    if(skin.sourceImage->GetLastStatus()!=Ok||skin.image->GetLastStatus()!=Ok||skin.expressionImage->GetLastStatus()!=Ok) {
        skin.Reset();return nullptr;
    }
    Bitmap source(original.width,original.height,original.width*4,PixelFormat32bppPARGB,
        reinterpret_cast<BYTE*>(const_cast<std::uint32_t*>(original.source.data())));
    {
        Graphics graphics(skin.sourceImage.get());graphics.SetCompositingMode(CompositingModeSourceCopy);
        graphics.Clear(Color(0,0,0,0));graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        graphics.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        ImageAttributes attributes;attributes.SetWrapMode(WrapModeTileFlipXY);
        const auto status=graphics.DrawImage(&source,Rect(0,0,skin.width,skin.height),0,0,
            original.width,original.height,UnitPixel,&attributes);
        graphics.Flush(FlushIntentionSync);
        if(status!=Ok||graphics.GetLastStatus()!=Ok){skin.Reset();return nullptr;}
    }
    atlas.idleProxyUse[selected]=age;++atlas.idleProxyBuilds;
    return &skin;
}

// Diagnostic only: when YEOPJARI_MEMORY_TRACE names a file, each startup stage
// appends its private and working-set bytes there. Off (no file I/O) otherwise.
void MemoryCheckpoint(const char* stage) {
    static const std::wstring path=[]{wchar_t buffer[MAX_PATH]{};
        const auto n=GetEnvironmentVariableW(L"YEOPJARI_MEMORY_TRACE",buffer,MAX_PATH);
        return n&&n<MAX_PATH?std::wstring(buffer):std::wstring();}();
    if(path.empty())return;
    struct Counters {DWORD cb,faults;SIZE_T peakWorking,working,peakPaged,paged,peakNonPaged,nonPaged,pagefile,peakPagefile,privateUsage;} c{};
    using Read=BOOL(WINAPI*)(HANDLE,Counters*,DWORD);
    static auto read=reinterpret_cast<Read>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"K32GetProcessMemoryInfo"));
    c.cb=sizeof(c);if(!read||!read(GetCurrentProcess(),&c,sizeof(c)))return;
    if(FILE* f=_wfopen(path.c_str(),L"a")){
        std::fprintf(f,"%s private_mb=%.1f working_mb=%.1f peak_working_mb=%.1f\n",stage,
            c.privateUsage/1048576.0,c.working/1048576.0,c.peakWorking/1048576.0);
        std::fclose(f);
    }
}
bool LoadAtlas() {
    MemoryCheckpoint("load_start");
    if(!LoadCareSprites())return false;
    MemoryCheckpoint("care_sprites");
    // Prepare the empty prop once from the supplied box drawing. Its outline
    // overlaps the seated cat, so a rectangular crop alone would retain fur.
    // Source PNG bytes remain unchanged; this is a cached rendering layer.
    bool finalBox=false;
    for(const auto& sprite:g.careSprites)if(sprite->layout->clip==cat::sprite_sequence::Clip::Box &&
            sprite->layout->character==static_cast<unsigned>(cat::Character::Cream) && CareFrameResident(*sprite,cat::Character::Cream,0)) {
        auto image=std::make_unique<Bitmap>(228,136,PixelFormat32bppPARGB);
        if(image->GetLastStatus()!=Ok)return false;
        {
            Graphics graphics(image.get());graphics.Clear(Color(0,0,0,0));
            graphics.SetSmoothingMode(SmoothingModeAntiAlias);
            const PointF outline[]{{25,19},{97,0},{197,8},{226,34},{201,46},{201,103},
                {131,135},{25,118},{23,77},{0,87},{20,50},{21,29}};
            GraphicsPath mask;mask.AddPolygon(outline,static_cast<int>(std::size(outline)));
            graphics.SetClip(&mask);
            graphics.DrawImage(CareFrame(*sprite,cat::Character::Cream,0),Rect(0,0,228,136),204,268,228,136,UnitPixel);
            graphics.Flush(FlushIntentionSync);
        }
        g.authoredBoxProp.Reset();g.authoredBoxProp.image=std::move(image);
        g.authoredBoxProp.frames[0]=Rect(0,0,228,136);finalBox=true;break;
    }
    // Retired box-prop fallback193 is no longer embedded. The legacy box
    // atlas above still supplies archived geometry when it is available.
    if(!finalBox)g.authoredBoxProp.Reset();
    for (int i = 0; i < 1; ++i) {
        auto& art = g.characters[i];
        if (!LoadAtlasResource(101 + i * 2, art.base) || !LoadAtlasResource(102 + i * 2, art.actions)) return false;
        // The relaxed sitting pose is the size reference across a character's sheets.
        art.actions.standingHeight = std::max(1, art.actions.frames[6].Height);
    }
    MemoryCheckpoint("cream_atlases");
    if (!LoadAtlasResource(105, g.jumpTreat, 2, 4) || !LoadAtlasResource(106, g.gestures, 2, 4) ||
        !LoadAtlasResource(107, g.recline, 2, 2) ||
        !LoadAtlasResource(110, g.hanging, 1, 1) ||
        !LoadAtlasResource(112, g.sleepStyles, 2, 2)) return false;
    for (int i = 0; i < 1; ++i) {
        g.extraStandingHeight[i] = std::max(g.jumpTreat.frames[i * 4 + 2].Height, g.jumpTreat.frames[i * 4 + 3].Height);
        g.gestureStandingHeight[i] = std::max(g.gestures.frames[i * 4].Height, g.gestures.frames[i * 4 + 1].Height);
    }
    // Tuxedo and odd-eye sheets load on demand (EnsureStyledCoat), so a coat
    // that is not on screen never holds its decoded pixels.
    styledCoatState={};
    if(!cat::styled_assets::ValidSet(cat::styled_assets::kStyledAtlases))return false;
    MemoryCheckpoint("shared_atlases");
    if(!LoadAtlasResource(130,g.cursorParts,3,3,-1,130)||
            !LoadAtlasResource(131,g.tuxedoCursorParts,3,3,-1,130)||
            !LoadAtlasResource(132,g.oddEyeCursorParts,3,3,-1,130))return false;
    // Prewarm the ordinary110px idle display. Other DPI/growth buckets replace
    // at most one of two reusable entries; PNG decoding never happens here.
    if(!IdleProxySkin(g.characters[0].base,110))return false;
    MemoryCheckpoint("atlases_done");
    return true;
}
void ReleaseAtlases() {
    ReleaseCarePresentation();
    g.companionModel.SetWalkRegistration(nullptr);
    g.careSprites.clear();ClearCareFrameCache();careSpriteMemory={};g.authoredBoxProp.Reset();
    g.styleBlendFrom.Reset(); g.styleBlendTo.Reset();
    for (auto& art : g.characters) { art.jointWalking.reset(); art.walking.reset(); art.base.Reset(); art.actions.Reset(); }
    g.jumpTreat.Reset(); g.gestures.Reset(); g.recline.Reset(); g.hanging.Reset(); g.companionBack.Reset(); g.sleepStyles.Reset();
    g.tuxedoArt.jointWalking.reset();g.tuxedoArt.walking.reset();
    g.tuxedoArt.base.Reset();g.tuxedoArt.actions.Reset();
    g.tuxedoJumpTreat.Reset();g.tuxedoGestures.Reset();g.tuxedoRecline.Reset();
    g.tuxedoHanging.Reset();g.tuxedoSleepStyles.Reset();
    g.oddEyeArt.jointWalking.reset();g.oddEyeArt.walking.reset();
    g.oddEyeArt.base.Reset();g.oddEyeArt.actions.Reset();
    g.oddEyeJumpTreat.Reset();g.oddEyeGestures.Reset();g.oddEyeRecline.Reset();
    g.oddEyeHanging.Reset();g.oddEyeSleepStyles.Reset();
    g.cursorParts.Reset();g.tuxedoCursorParts.Reset();g.oddEyeCursorParts.Reset();
    styledCoatState={};
}

UINT MonitorDpi(HMONITOR monitor) {
    using DpiProc = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static HMODULE shcore = LoadLibraryW(L"Shcore.dll");
    static DpiProc proc = shcore ? reinterpret_cast<DpiProc>(GetProcAddress(shcore, "GetDpiForMonitor")) : nullptr;
    UINT x = 96, y = 96;
    if (proc && SUCCEEDED(proc(monitor, 0, &x, &y))) return std::clamp(x, 96U, 480U);
    return 96;
}
std::pair<double, double> MovementBoundsLogical() {
    const double width = (g.work.right - g.work.left) / g.dpiScale;
    if (g.perch.active && !g.perch.transitioning && IsWindow(g.perch.hwnd)) {
        const double left = (std::max(g.perch.rect.left, g.work.left) - g.work.left) / g.dpiScale;
        const double right = (std::min(g.perch.rect.right, g.work.right) - g.work.left) / g.dpiScale;
        const double platformWidth = std::max(1.0, right - left);
        const double margin = std::min(70.0, platformWidth / 2.0);
        return {left + margin, right - margin};
    }
    const double margin = std::min(96.0, width / 2.0);
    return {margin, width - margin};
}
void ResetMovement() {
    if (g.work.right <= g.work.left || g.dpiScale <= 0) return;
    const double width = (g.work.right - g.work.left) / g.dpiScale;
    const double margin = std::min(96.0, width / 2.0);
    const double low = margin, high = width - margin;
    const double current = std::clamp((g.centerX - g.work.left) / g.dpiScale, low, high);
    g.centerX = g.work.left + current * g.dpiScale;
    g.physics.Reset(current, low, high);
    g.wallPhase=App::WallPhase::None;g.wallBounds=false;
    g.stopClip=cat::sprite_sequence::Clip::None;g.stopStarted=g.stopUntil=0;
    // Reserve space for the tallest pose/head. A rapidly raised window can
    // impart a real upward velocity; the work-area roof keeps it visible.
    g.physics.SetCeiling(std::max(1.0, (g.work.bottom - g.work.top) / g.dpiScale - 160.0));
    // Only an explicit drag/monitor reset rebuilds the world. Transfers and
    // moving windows retain the same dynamic body and its momentum.
    g.perch.hwnd = nullptr;
    g.perch.active = g.perch.transitioning = g.perch.preparing = false;
    g.perch.landingOnWindow = false;
    g.perch.rect = {};
    g.physicsReady = true;
    g.gait.Reset();
    g.groundDrive.Reset(g.direction);
    g.poseTransition.Reset();
    g.jumpPresentation.Reset();
    g.runningJump={};
    g.groundArtBridge.Reset();
    ResetPrimaryCarePresentation();
    g.jumpPending = g.jumpLaunched = false;
    g.manualMotionActive = false;
    g.runningTurn.Reset();
    g.flyActive=false;g.nextFlyHunt=MotionClock()+90000;
    g.waitingForStop = false;
    g.landedAt = 0;
    g.facing = g.direction;
    g.lastPhysicsTime = MotionClock();
}
double WalkingVelocity(const cat::physics::Pose& pose) {
    return pose.velocityX - pose.supportVelocityX;
}

const CareSpriteAtlas* LoadedCareSprite(cat::sprite_sequence::Clip clip,cat::Character character) {
    for(const auto& sprite:g.careSprites)
        if(sprite->layout->clip==clip && sprite->layout->character==cat::sprite_assets::AuthoredCharacter(static_cast<unsigned>(character)))return sprite.get();
    return nullptr;
}
double RegisteredWalkSpeed(double fallback=22) {
    const auto* walk=LoadedCareSprite(cat::sprite_sequence::Clip::Walk,g.preferences.character);
    const double native=walk?cat::sprite_assets::NominalLocomotionSpeed(*walk->layout):0;
    return native>0?native:fallback;
}
double RegisteredRunSpeed(double fallback=90) {
    const auto* run=LoadedCareSprite(cat::sprite_sequence::Clip::Run,g.preferences.character);
    const double runNative=run?cat::sprite_assets::NominalLocomotionSpeed(*run->layout):0;
    if(runNative>0)return runNative;
    const auto* walk=LoadedCareSprite(cat::sprite_sequence::Clip::Walk,g.preferences.character);
    const double native=walk?cat::sprite_assets::NominalLocomotionSpeed(*walk->layout):0;
    return native>0?std::max(fallback,native*1.65):fallback;
}
const cat::sprite_assets::Descriptor* PrimaryVideoGroundArt() {
    const auto* walk=LoadedCareSprite(cat::sprite_sequence::Clip::Walk,g.preferences.character);
    return walk && walk->layout->nominalFramesPerSecond>0 && walk->layout->program.intro.count &&
        walk->layout->program.outro.count ? walk->layout : nullptr;
}
bool PrimaryVideoSideMeal() {
    const auto* eat=LoadedCareSprite(g.fishMeal?cat::sprite_sequence::Clip::Fish:cat::sprite_sequence::Clip::Eat,g.preferences.character);
    // Canonical meal footage includes its own front/feed/front transitions.
    return g.motion==Motion::Eat && !g.fishMeal && eat && eat->layout->nominalFramesPerSecond>0 &&
        std::string_view(eat->layout->sourcePath).find("assets/video-actions/")!=0;
}
void UpdatePrimaryGroundArt(ULONGLONG ticks) {
    if(g.runningJump.active||CursorTravellingPounce())return;
    const auto* walk=PrimaryVideoGroundArt();
    const bool meal=PrimaryVideoSideMeal();
    const bool ballSide=g.toy==ToyKind::Ball&&g.toyEngaged&&g.toySession.BallSidePose();
    const auto jumpTurn=walk?cat::video_ground_bridge::JumpTurns(*walk):cat::video_ground_bridge::JumpTurnProfile{};
    const bool jumpPreparation=jumpTurn.valid && g.jumpPending && (g.motion==Motion::Jump || g.motion==Motion::Pounce);
    const bool walking=cat::animation::Walking(g.motion);
    if(!walk || (EnvironmentBusy()&&!CursorChasing()) || g.perch.transitioning || g.physics.Hanging()) {
        g.groundArtBridge.Reset(ticks);return;
    }
    g.groundArtBridge.Configure(cat::sprite_sequence::Duration(walk->program,walk->program.intro),
        cat::sprite_sequence::Duration(walk->program,walk->program.outro),
        jumpPreparation?jumpTurn.entryMs:walk->movementDelayMs,jumpTurn.sideEntryMs);
    const auto physical=g.physics.RenderPose();
    const bool travel=walking && (!g.pet.roamingPaused || g.manualMotionActive || g.furniture.Owned());
    if(g.stopClip!=cat::sprite_sequence::Clip::None&&ticks<g.stopUntil) {
        g.groundArtBridge.ContinueLocomotion(ticks);g.waitingForStop=true;return;
    }
    const bool turnOwner=walking&&(g.furniture.Owned()||g.motion==Motion::Zoomies||KeyboardPlayActive()||
        g.wallPhase==App::WallPhase::Return||(g.toy==ToyKind::Ball&&g.toyEngaged));
    if(!turnOwner)g.runningTurn.Reset();
    if(turnOwner&&physical.grounded&&LoadedCareSprite(cat::sprite_sequence::Clip::RunningTurn,g.preferences.character)) {
        if(travel&&g.direction!=g.facing&&!keyboardPlay.gaitTransition.Active()&&
                (g.groundArtBridge.Side()||g.groundArtBridge.Braking()||std::abs(WalkingVelocity(physical))>2))
            g.runningTurn.Begin(g.facing,g.direction,cat::video_actions::TurnTiming(static_cast<unsigned>(g.preferences.character)));
        if(g.runningTurn.Active()) {
            g.groundArtBridge.ContinueLocomotion(ticks);g.waitingForStop=false;return;
        }
    }
    // Finish the real side-to-front stop before mirroring. The shared front
    // drawing is the safe point at which the next turn can face the other way.
    if(travel && g.groundArtBridge.Neutral() && std::abs(WalkingVelocity(physical))<=.5 && g.direction!=g.facing) {
        g.facing=g.direction;g.groundDrive.Reset(g.direction);
    }
    const bool reversing=travel && g.direction!=g.facing;
    g.groundArtBridge.Update(ticks,travel && (!reversing||(KeyboardPlayActive()&&g.groundArtBridge.Starting())),
        physical.grounded,WalkingVelocity(physical),!EnvironmentBusy()||CursorChasing(),meal||ballSide||jumpPreparation||g.furniture.Owned(),jumpPreparation,KeyboardPlayActive());
    if(!travel && (g.groundArtBridge.Stopping() || g.groundArtBridge.StartingForSideAction()))g.waitingForStop=true;
}
void ConfigurePrimaryAuthoredStride() {
    using Clip=cat::sprite_sequence::Clip;
    const auto* walk=LoadedCareSprite(Clip::Walk,g.preferences.character);
    const auto* run=LoadedCareSprite(Clip::Run,g.preferences.character);
    if(walk && run) {
        const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
        const double growth=std::max(.1,cat::GrowthScale(g.pet.bornUtc,UtcNow()));
        const double walkHint=cat::sprite_assets::NominalLocomotionSpeed(*walk->layout)*body.speed*
            cat::species::ProfileFor(g.preferences.character).movementSpeedMultiplier/growth;
        g.gait.ConfigureAuthoredStrides(walk->layout->stridePixels*body.bodyWidth,
            run->layout->stridePixels*body.bodyWidth,walk->layout->standingFrame,walkHint);
        // Keyboard play times the same films itself, against its own motor.
        const bool filmed=!(KeyboardPlayActive()&&!keyboardPlay.companion)&&run->layout->program.stepCount;
        const auto character=static_cast<unsigned>(g.preferences.character);
        g.gait.ConfigureAuthoredShift(
            filmed?cat::sprite_sequence::Duration(run->layout->program,run->layout->program.intro):0,
            filmed?cat::sprite_sequence::Duration(run->layout->program,run->layout->program.outro):0,
            cat::registration::RunArrivalPhase(character),cat::video_actions::GaitArrivalPhase(character,false));
    }
}
ULONGLONG PrimaryTakeoffMs(bool pounce=false) {
    if(const auto* jump=LoadedCareSprite(cat::sprite_sequence::Clip::Jump,g.preferences.character);
            jump && jump->layout->program.stepCount)
        return cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.intro);
    return pounce?240:220;
}

// The mood the seated cats blink in (cat_mood.hpp). Only the ordinary desktop
// run has moods: captures and self-tests keep the one deterministic blink.
cat::idle_gestures::Look IdleLook(ULONGLONG ticks) {
    if(!g.moodEnabled)return {};
    if(g.motion==Motion::Sleep)g.moodAsleep=true;
    else if(g.moodAsleep){g.moodAsleep=false;g.moodWokeAt=ticks;}
    if(g.moodCheckedAt&&ticks>=g.moodCheckedAt&&ticks-g.moodCheckedAt<1000)return g.idleLook;
    g.moodCheckedAt=ticks;
    SYSTEMTIME local{};GetLocalTime(&local);
    const auto since=[&](ULONGLONG at){return at&&ticks>=at?static_cast<std::int64_t>(ticks-at):std::int64_t{-1};};
    const int hour=local.wHour;
    const auto wanted=cat::mood::LookOf(cat::mood::Of({hour,since(g.moodPetAt),since(g.moodPlayAt),since(g.moodWokeAt)}));
    // A new look is taken up only when it draws the same face as the old one,
    // so a change of mood never cuts a blink short.
    const bool seated=g.motion==Motion::Idle||g.motion==Motion::Watch;
    if(!seated||cat::idle_gestures::Agree(ticks>=g.motionStart?ticks-g.motionStart:0,g.idleLook,wanted))g.idleLook=wanted;
    // The second cat keeps the hours of the day; strokes and play are the first cat's.
    if(g.companionStore.enabled()&&g.companionModel.Bound())
        g.companionModel.SetIdleLook(cat::mood::LookOf(cat::mood::Of({hour})),ticks);
    return g.idleLook;
}

void RefreshAnimationTimer() {
    if (!g.window) return;
    const auto ticks=g.frameEpoch?g.frameEpoch:GetTickCount64();
    bool companionResting = true, companionAsleep = true;
    if (g.companionStore.enabled() && g.companionModel.Bound()) {
        const auto second = g.companionModel.View(ticks);
        companionAsleep = second.motion == Motion::Sleep;
        companionResting = (second.motion == Motion::Sleep || second.motion == Motion::Idle || second.motion == Motion::Watch ||
            g.companionModel.HoldingFinalCarePose(ticks)) && second.physical.grounded &&
            std::abs(second.physical.velocityX) < .5 &&
            !(second.animation.spriteClip==cat::sprite_sequence::Clip::None && second.animation.frame==4 &&
                (second.animation.face.blink>0 || second.animation.joints.leftEar>0 || second.animation.joints.rightEar>0 ||
                 second.animation.joints.frontLeft>0 || second.animation.joints.frontRight>0));
        if(second.animation.spriteClip!=cat::sprite_sequence::Clip::None) {
            const auto* source=cat::sprite_assets::Find(second.animation.spriteClip,
                static_cast<unsigned>(second.preferences.character),cat::sprite_assets::kCareSprites);
            if(source&&source->program.stepCount) {
                auto options=second.animation.spriteOptions;options.sheetFrames=source->frameCount;
                if(!second.animation.spriteTimed||!cat::sprite_sequence::SampleProgram(source->clip,source->program,
                    second.animation.spriteElapsedMs,options).holding)companionResting=false;
            }
        }
    }
    const bool toysResting = (g.toy != ToyKind::Ball ||
        (std::abs(g.toyBall.velocity) < .5 && std::abs(g.toyBall.verticalVelocity) < .5 && g.toyBall.lift < .2)) &&
        !(g.toy == ToyKind::FishingRod && g.toyEngaged);
    const bool resting = (g.motion == Motion::Sleep || g.motion == Motion::Loaf || g.motion == Motion::BoxSit ||
        g.motion == Motion::Idle || g.motion == Motion::Watch || PrimaryAuthoredCareHolding(ticks)) &&
        companionResting && toysResting && !g.groundArtBridge.Starting() && !g.groundArtBridge.Stopping() &&
        (!g.physicsReady || (g.physics.CurrentPose().grounded && std::abs(WalkingVelocity(g.physics.CurrentPose())) < .5));
    const bool idleActing=(g.motion==Motion::Idle||g.motion==Motion::Watch) && !g.waitingForStop && !g.jumpPending &&
        g.groundArtBridge.Neutral() && ticks>=g.motionStart &&
        cat::idle_gestures::NeedsFineCadence(ticks-g.motionStart,IdleLook(ticks));
    const auto age=ticks>=g.motionStart?ticks-g.motionStart:0;
    const auto* sleep=LoadedCareSprite(cat::sprite_sequence::Clip::Sleep,g.preferences.character);
    const bool sourceActing=(g.toy==ToyKind::Ball&&g.toyEngaged)||g.companionModel.View(ticks).ballVisible||
        g.furniture.Owned()||g.companionModel.furniture.Owned()||
        (g.flyActive&&g.flySerial==g.motionSerial)||ticks<g.stopUntil||age<240||
        (g.motion==Motion::Sleep&&sleep&&age<cat::animation::ReferenceSleepIntroMs(&sleep->layout->program,
            sleep->layout->frameCount)+cat::care_presentation::Transition::DurationMs)||CarePresentationActive(ticks);
    const bool quiet = resting&&!idleActing&&!sourceActing&&!CursorNeedsFineCadence(ticks);
    // A settled sleeper is one held drawing plus a slowly rising "z" (about
    // one pixel per 200 ms), so 10 FPS is visually identical and far cooler.
    const bool deepSleep = quiet && g.motion == Motion::Sleep && companionAsleep && !g.menuOpen && !g.dragging &&
        ticks >= g.bubbleUntil && !CatUpdateBubbleVisible();
    const UINT interval = g.hidden ? 250 : deepSleep ? 100 : (g.menuOpen || g.dragging || quiet ? 40 : 16);
    const bool precise = interval == 16;
    if(precise&&g.frameTimer.Enable(g.window,kFrameTick,interval)) {
        // The high-resolution waitable timer needs no global timer period.
        if (g.preciseTimer) { timeEndPeriod(1); g.preciseTimer = false; }
        KillTimer(g.window,kTickTimer);g.timerInterval=interval;return;
    }
    g.frameTimer.Disable();
    // Only the ordinary Win32 timer fallback needs a 1 ms system period.
    if (precise && !g.preciseTimer) g.preciseTimer = timeBeginPeriod(1) == TIMERR_NOERROR;
    else if (!precise && g.preciseTimer) { timeEndPeriod(1); g.preciseTimer = false; }
    if (interval != g.timerInterval) {
        SetTimer(g.window, kTickTimer, interval, nullptr);
        g.timerInterval = interval;
    }
}
void KeepOnWorkArea(bool reposition = false) {
    if(liveAuditFixedWorkArea)return;
    MONITORINFO info{}; info.cbSize = sizeof(info);
    if (!g.monitor || !GetMonitorInfoW(g.monitor, &info)) {
        POINT cursor{}; GetCursorPos(&cursor); g.monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY);
        GetMonitorInfoW(g.monitor, &info); reposition = true;
    }
    const double oldWidth = std::max(1L, g.work.right - g.work.left);
    const double fraction = g.initialized ? std::clamp((g.centerX - g.work.left) / oldWidth, 0.0, 1.0) : g.pet.position;
    const bool changed = !EqualRect(&g.work, &info.rcWork);
    if (changed || reposition) { g.prank.Clear(); g.toy = ToyKind::None; if (g.perch.active || g.perch.transitioning) CancelPerch(); }
    g.work = info.rcWork;
    const double dpi = MonitorDpi(g.monitor) / 96.0;
    const bool dpiChanged = !g.surface.image || std::abs(dpi - g.dpiScale) > 0.01;
    if (dpiChanged) {
        g.dpiScale = dpi;
        g.prank.Clear();
        if (!g.surface.Create(static_cast<int>(std::round(320 * dpi)), static_cast<int>(std::round(300 * dpi)))) {
            PostMessageW(g.window, WM_CLOSE, 0, 0); return;
        }
        g.blendFrom.Create(g.surface.width, g.surface.height);
        g.blendTo.Create(g.surface.width, g.surface.height);
    }
    if (changed || reposition || !g.initialized) g.centerX = g.work.left + fraction * (g.work.right - g.work.left);
    const double margin = 96 * g.dpiScale;
    if (g.work.right - g.work.left > margin * 2) {
        if(!g.wallBounds)g.centerX=std::clamp(g.centerX,g.work.left+margin,g.work.right-margin);
    } else g.centerX = (g.work.left + g.work.right) / 2.0;
    if (changed || dpiChanged || reposition || !g.physicsReady) ResetMovement();
}
double Random(double low, double high) { return std::uniform_real_distribution<double>(low, high)(g.random); }
void SetMotion(Motion motion, ULONGLONG duration,ULONGLONG actionTicks=0,bool continueManualMotion=false) {
    g.manualWakePending=false;
    g.runningTurn.Reset();
    g.flyActive=false;
    if(motion==Motion::BoxSit)motion=Motion::Idle; // Retired box/bag events cannot re-enter through legacy queues.
    const auto ticks=actionTicks?actionTicks:g.autonomousDispatching?g.autonomousTick:GetTickCount64();
    g.stopClip=cat::sprite_sequence::Clip::None;g.stopUntil=0;g.physics.SetBrakeGrip(1);
    if(g.wallPhase!=App::WallPhase::None && motion!=Motion::Hang) {
        g.physics.EndWallClimb();g.wallPhase=App::WallPhase::None;
    }
    const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
    const double scale=body.speed*cat::species::ProfileFor(g.preferences.character).movementSpeedMultiplier;
    const auto carried=motion==Motion::Jump && g.physicsReady && !g.perch.active && !g.perch.transitioning?
        cat::running_jump::Begin(g.motion,g.physics.CurrentPose(),scale,
            g.nextDecision>ticks?g.nextDecision-ticks:2400):cat::running_jump::Plan{};
    const auto* returnWalk=PrimaryVideoGroundArt();
    const auto returnTurn=returnWalk?cat::video_ground_bridge::JumpTurns(*returnWalk):cat::video_ground_bridge::JumpTurnProfile{};
    const auto* returnJump=LoadedCareSprite(cat::sprite_sequence::Clip::Jump,g.preferences.character);
    const bool jumpReturn=returnTurn.valid && returnJump && g.physicsReady &&
        (g.motion==Motion::Jump || g.motion==Motion::Pounce) && g.jumpLaunched &&
        g.physics.RenderPose().grounded && std::abs(WalkingVelocity(g.physics.RenderPose()))<=.5 &&
        g.landedAt && ticks>=g.landedAt &&
        ticks-g.landedAt>=cat::sprite_sequence::Duration(returnJump->layout->program,returnJump->layout->program.outro) &&
        (motion==Motion::Idle || motion==Motion::Watch);
    ++g.motionSerial;
    g.retiredBoxPending = false; // A newer action owns its full presentation.
    // A real travelling landing keeps its existing input owner while the
    // ground bridge chooses its next pose. A transient false here would make
    // a paused-roaming keyboard cat latch a stop before ownership is restored.
    g.manualMotionActive = continueManualMotion && g.manualMotionActive;
    using Clip=cat::sprite_sequence::Clip;
    const auto clip=motion==Motion::Groom||motion==Motion::Scratch?Clip::Groom:motion==Motion::Eat?Clip::Eat:
        motion==Motion::Treat?Clip::Treat:motion==Motion::Punch||
        (motion==Motion::ToyPaw&&!g.toyDispatching&&!EnvironmentBusy()&&!g.companionReaction)?Clip::Punch:
        motion==Motion::Knead?Clip::Knead:motion==Motion::Stretch?Clip::Settle:
        motion==Motion::TailChase?Clip::TailChase:motion==Motion::BellyRoll?Clip::Roll:
        cat::animation::IdleGestureClip(motion);
    // A startle is a story beat: its film opens with the jolt, and the escape
    // that follows must not wait for the calm-down at the end of the clip.
    // The watch film opens with a slow blink and a turn of the head. A toy or
    // a pointer asks for a look of a few hundred milliseconds, which would
    // show only those half-closed eyes before the next action cuts in.
    const bool glance=motion==Motion::Watch&&(g.toyDispatching||duration<700);
    if(const auto* asset=LoadedCareSprite(clip,g.preferences.character);asset && asset->layout->program.stepCount &&
            clip!=Clip::Startled && !glance)
        duration=std::max<ULONGLONG>(duration,cat::sprite_sequence::ProgramDuration(asset->layout->program));
    if(motion==Motion::Jump || motion==Motion::Pounce) {
        if(const auto* jump=LoadedCareSprite(Clip::Jump,g.preferences.character);jump && jump->layout->program.stepCount)
            duration=std::max<ULONGLONG>(duration,
                cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.intro)+
                cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.outro)+1500);
    }
    g.wakingFromSleep=g.motion==Motion::Sleep && motion==Motion::Stretch;
    if(g.wakingFromSleep) {
        if(const auto* sleep=LoadedCareSprite(Clip::Sleep,g.preferences.character)) {
            const auto wake=sleep->layout->program.stepCount?
                cat::sprite_sequence::Duration(sleep->layout->program,sleep->layout->program.outro):
                cat::sprite_sequence::kSleepWakeMs;
            duration=std::max<ULONGLONG>(duration,wake+500);
        }
    }
    g.autonomousResting=false;g.companionReaction=false;
    if(g.autonomousDispatching)g.autonomousClaimedAt=g.autonomousTick;
    if(motion==Motion::Sleep)g.sleepVariant=LoadedCareSprite(Clip::Sleep,g.preferences.character)?0:
        cat::sprite_sequence::SelectSleepVariant(Random(0,1),false);
    if(motion==Motion::Sleep)if(const auto* sleep=LoadedCareSprite(Clip::Sleep,g.preferences.character))
        duration=std::max<ULONGLONG>(duration,
            cat::animation::ReferenceSleepIntroMs(&sleep->layout->program,sleep->layout->frameCount)+1500);
    if(motion==Motion::Groom)g.groomVariant=static_cast<unsigned>(g.random()%3);
    g.fishMeal = false;
    if (!g.lifeDispatching) {
        g.lifeSequenceCount = 0; g.smallBoxEvent = false; g.lifeCrossing = {};
    }
    if (motion != Motion::Hang && g.physics.Hanging()) {
        g.physics.EndHang(false); g.lifeHangUntil = 0;
    }
    if (motion == Motion::Peek) duration = cat::animation::kPeekDurationMs;
    if (motion == Motion::BellyRoll) duration = cat::animation::kBellyRollDurationMs;
    if (g.motion == Motion::Walk || g.motion == Motion::Stalk || g.motion == Motion::Zoomies)
        g.walkingMotion = g.motion;
    g.waitingForStop = g.physicsReady && cat::motion::BeginGroundStop(motion,
        g.physics.CurrentPose().grounded, WalkingVelocity(g.physics.CurrentPose()),
        WalkingVelocity(g.physics.RenderPose()),g.groundDrive,g.perch.transitioning);
    g.runningJump=carried;
    if(carried.active){
        g.waitingForStop=false;g.direction=g.facing=carried.velocityX<0?-1:1;
        g.groundArtBridge.ContinueLocomotion(ticks);
    }
    g.motion = motion; g.motionStart = ticks; g.nextDecision = ticks + duration; g.crowdHolds = 0; g.glance = glance;
    if (!g.toyDispatching && g.toyEngaged) {
        g.toyEngaged = false;
        g.toySession.Start(g.toy);
        // Resume discovering after the explicit action has had its full time.
        g.nextToyAction = ticks + duration + 1500;
    }
    g.punchHits = 0;
    g.punchCues.Reset();
    g.jumpPending = motion == Motion::Jump || motion == Motion::Pounce;
    g.jumpLaunched = false;
    g.approachingToy = false; g.toyContact = false;
    g.approachingUser = false; g.memorySequenceCount = 0;
    if(motion!=Motion::Eat)UpdatePrimaryGroundArt(ticks);
    if(jumpReturn) {
        g.groundArtBridge.BeginConnectedJumpExit(ticks,*returnWalk);
        g.waitingForStop=true;
    }
    RefreshAnimationTimer();
}

bool PrimaryAuthoredCareHolding(ULONGLONG ticks) {
    using Clip=cat::sprite_sequence::Clip;
    const auto clip=g.motion==Motion::Groom?Clip::Groom:g.motion==Motion::Eat?(g.fishMeal?Clip::Fish:Clip::Eat):
        g.motion==Motion::Treat?Clip::Treat:g.motion==Motion::Punch?Clip::Punch:Clip::None;
    const auto* asset=LoadedCareSprite(clip,g.preferences.character);
    if(!asset || !asset->layout->program.stepCount || ticks<g.motionStart)return false;
    cat::sprite_sequence::Options options;options.sheetFrames=asset->layout->frameCount;
    options.durationMs=g.nextDecision>=g.motionStart?g.nextDecision-g.motionStart:0;
    options.grounded=g.physicsReady&&g.physics.CurrentPose().grounded;
    return cat::sprite_sequence::HoldsFinalCarePose(clip,asset->layout->program,ticks-g.motionStart,options);
}
// Only a completed quiet interval opens a new unrelated autonomous story.
// Explicit care, an existing story's next phase and physical safety use their
// own paths; no random owner may replace a half-played authored action.
bool PrimaryAutonomousBoundary(ULONGLONG ticks) {
    return !g.furniture.Owned() && (!g.furniture.Requested()||g.physics.CurrentPose().onPlatform) && !g.manualMotionActive && g.autonomousResting && ticks>=g.nextDecision && g.autonomousClaimedAt!=ticks &&
        g.physicsReady && g.physics.CurrentPose().grounded && !g.waitingForStop &&
        !g.perch.transitioning && !g.jumpPending && !g.lifeSequenceCount && !g.memorySequenceCount &&
        !g.lifeCrossing.Active() && !g.physics.Hanging() && !EnvironmentBusy() &&
        !g.toyEngaged && !g.approachingToy && !g.approachingUser && g.pendingCare<0;
}
bool CanStartAutonomousStory(ULONGLONG ticks) {
    return PrimaryAutonomousBoundary(ticks) && !g.companionModel.Busy();
}
bool PrimarySocialBoundary(ULONGLONG ticks,bool continuing=false) {
    // Two independent random clocks need an overlap, not one matching frame.
    // A social proposal may use the latter part of an already quiet interval.
    // A manually accepted social command owns its approach as well as contact.
    // Reapplying the random proposal's minimum rest on the next Tick cancelled
    // a command accepted while the primary was still in a fresh quiet pose.
    const bool acceptedQuiet=continuing&&(g.motion==Motion::Idle||g.motion==Motion::Watch||g.motion==Motion::Walk);
    return !g.furniture.Owned() && (!g.furniture.Requested()||g.physics.CurrentPose().onPlatform) && !g.manualMotionActive && !KeyboardPlayActive() &&
        (acceptedQuiet||(g.autonomousResting&&ticks>=g.motionStart&&
            ticks-g.motionStart>=cat::behavior::Brain::NeutralRestMinMs)) && !g.waitingForStop &&
        !g.lifeSequenceCount && !g.memorySequenceCount && !g.toyEngaged &&
        !g.approachingToy && !g.approachingUser && g.pendingCare<0;
}
void BeginAutonomousRest(ULONGLONG ticks=0) {
    const auto now=ticks?ticks:GetTickCount64();
    const bool stopping=g.motion==Motion::Zoomies&&g.physicsReady&&g.physics.CurrentPose().grounded&&!g.physics.CurrentPose().onPlatform&&
        std::abs(WalkingVelocity(g.physics.CurrentPose()))>40&&!g.toyEngaged&&!KeyboardPlayActive()&&
        g.wallPhase==App::WallPhase::None;
    SetMotion(Motion::Idle,cat::behavior::Brain::NeutralRestDuration(g.random()),ticks);
    g.autonomousResting=true;g.speed=0;
    if(stopping) {
        const auto clip=cat::lively::StopClip(static_cast<unsigned>(g.random()));
        if(const auto* asset=LoadedCareSprite(clip,g.preferences.character)) {
            g.stopClip=clip;g.stopStarted=now;
            g.stopUntil=now+cat::sprite_sequence::ProgramDuration(asset->layout->program);
            g.physics.SetBrakeGrip(cat::lively::Grip(clip));
            g.nextDecision=std::max(g.nextDecision,g.stopUntil+1500);
        }
    }
}
struct PerchCandidate { HWND hwnd = nullptr; RECT rect{}; };

double PerchJumpScale() {
    return cat::species::ProfileFor(g.preferences.character).jumpHeightMultiplier *
        cat::appearance::VisualModifiers(g.nutrition,g.preferences.character).jump;
}
double PerchClearance() { return 45 * PerchJumpScale(); }
double PerchRiseLimit() {
    return cat::environment::WindowJumpRiseLimit((g.work.bottom - g.work.top) / g.dpiScale, PerchJumpScale());
}

bool PlanPerchLanding(const RECT& rect, double& target) {
    const double left = (std::max(rect.left, g.work.left) - g.work.left) / g.dpiScale;
    const double right = (std::min(rect.right, g.work.right) - g.work.left) / g.dpiScale;
    const double height = (g.work.bottom - rect.top) / g.dpiScale;
    if (height - g.physics.CurrentPose().lift > PerchRiseLimit())
        return false;
    return cat::environment::ChooseLanding(g.physics.CurrentPose().x, left, right,
        [&](double x) { return g.physics.CanLaunchToPlatform(left, right, height, x, PerchClearance()); }, target);
}

bool QueryPerchRect(HWND hwnd, RECT& rect) {
    if (!hwnd || hwnd == g.window || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd) || IsZoomed(hwnd)) return false;
    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    const LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (!(style & WS_VISIBLE) || (style & WS_CHILD) || (exStyle & WS_EX_TOOLWINDOW) || GetWindow(hwnd, GW_OWNER)) return false;
    wchar_t cls[80]{}; GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    if (wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
        wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0) return false;
    if (GetWindowTextLengthW(hwnd) <= 0) return false;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) return false;
    RECT frame{};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &frame, sizeof(frame)))) {
        if (!GetWindowRect(hwnd, &frame)) return false;
    }
    if (MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) != g.monitor) return false;
    const LONG width = frame.right - frame.left, height = frame.bottom - frame.top;
    const LONG minWidth = static_cast<LONG>(std::round(300 * g.dpiScale));
    const LONG minHeight = static_cast<LONG>(std::round(160 * g.dpiScale));
    const LONG edge = static_cast<LONG>(std::round(70 * g.dpiScale));
    if (width < minWidth || height < minHeight || width <= edge * 2) return false;
    if (frame.top <= g.work.top + static_cast<LONG>(200 * g.dpiScale) ||
        frame.top >= g.work.bottom - static_cast<LONG>(115 * g.dpiScale)) return false;
    if (frame.right <= g.work.left + edge || frame.left >= g.work.right - edge) return false;
    if (std::min(frame.right, g.work.right) - std::max(frame.left, g.work.left) < minWidth) return false;
    rect = frame;
    return true;
}

BOOL CALLBACK FindFrontApplicationWindow(HWND hwnd,LPARAM parameter) {
    if(hwnd==g.window || !IsWindowVisible(hwnd) || IsIconic(hwnd) ||
            MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST)!=g.monitor)return TRUE;
    const auto style=GetWindowLongPtrW(hwnd,GWL_STYLE),extended=GetWindowLongPtrW(hwnd,GWL_EXSTYLE);
    if((style&WS_CHILD)||(extended&(WS_EX_TOOLWINDOW|WS_EX_TRANSPARENT))||GetWindowTextLengthW(hwnd)<=0)return TRUE;
    wchar_t name[80]{};GetClassNameW(hwnd,name,ARRAYSIZE(name));
    if(wcscmp(name,L"Shell_TrayWnd")==0||wcscmp(name,L"Shell_SecondaryTrayWnd")==0||
            wcscmp(name,L"Progman")==0||wcscmp(name,L"WorkerW")==0)return TRUE;
    DWORD cloaked=0;
    if(SUCCEEDED(DwmGetWindowAttribute(hwnd,DWMWA_CLOAKED,&cloaked,sizeof(cloaked)))&&cloaked)return TRUE;
    if(extended&WS_EX_LAYERED) {
        COLORREF key=0;BYTE alpha=255;DWORD flags=0;
        if(GetLayeredWindowAttributes(hwnd,&key,&alpha,&flags)&&(flags&LWA_ALPHA)&&alpha==0)return TRUE;
    }
    RECT bounds{},intersection{};
    if(!GetWindowRect(hwnd,&bounds)||!IntersectRect(&intersection,&bounds,&g.work)||
            intersection.right<=intersection.left||intersection.bottom<=intersection.top)return TRUE;
    // EnumWindows visits top to bottom. Pick the visible front application
    // BEFORE testing jump geometry: an unreachable/maximized front window
    // must never cause a fallback to a hidden window behind it.
    *reinterpret_cast<HWND*>(parameter)=hwnd;
    return FALSE;
}
HWND FrontApplicationWindow() {
    HWND front=nullptr;EnumWindows(FindFrontApplicationWindow,reinterpret_cast<LPARAM>(&front));return front;
}
bool QueryFrontPerchRect(HWND hwnd,RECT& rect) {
    return hwnd && hwnd==FrontApplicationWindow() && QueryPerchRect(hwnd,rect);
}
bool FindPerch(PerchCandidate& choice) {
    g.perch.sawUnreachableLedge=false;
    const HWND front=FrontApplicationWindow();
    RECT rect{};
    if(!front||front==g.perch.hwnd||!QueryPerchRect(front,rect))return false;
    double target=0;
    if(!PlanPerchLanding(rect,target)) {
        g.perch.sawUnreachableLedge=(g.work.bottom-rect.top)/g.dpiScale-g.physics.CurrentPose().lift>PerchRiseLimit();
        return false;
    }
    choice={front,rect};return true;
}

LONG CurrentGroundY(ULONGLONG) {
    // One coordinate system for the taskbar, ledges and airborne motion.
    // Move the layered window with the body so high jumps cannot clip the art
    // against the small offscreen drawing surface.
    return cat::render::BuildPlacement(g.work.bottom, g.surface.height, g.dpiScale,
        g.physics.RenderPose().lift, 0, g.dpiScale).screenFeetY;
}

void CancelPerch() {
    g.perch.hwnd = nullptr;
    g.perch.sourceHwnd = nullptr; g.perch.sourceRect = {};
    g.perch.active = g.perch.transitioning = g.perch.preparing = false;
    g.perch.landingOnWindow = false;
    g.perch.startled = false;
    g.perch.walkAfterLanding = false;
    g.perch.rect = {};
    if (g.physicsReady) g.physics.RemovePlatform();
}

void SetPerchCollider(const RECT& rect) {
    g.physics.SetPlatform((std::max(rect.left, g.work.left) - g.work.left) / g.dpiScale,
        (std::min(rect.right, g.work.right) - g.work.left) / g.dpiScale,
        (g.work.bottom - rect.top) / g.dpiScale);
}

void BeginPerchTransition(HWND hwnd, const RECT& rect, bool landingOnWindow) {
    const auto ticks = GetTickCount64();
    if (landingOnWindow) {
        double target = 0;
        if (!PlanPerchLanding(rect, target)) {
            g.perch.nextTry = ticks + 60000;
            return;
        }
        // Retain the real source ledge while the cat brakes and crouches.
        // The destination collider is installed atomically at takeoff.
        g.perch.sourceHwnd = g.perch.active ? g.perch.hwnd : nullptr;
        g.perch.sourceRect = g.perch.active ? g.perch.rect : RECT{};
        g.perch.targetX = target;
        g.perch.hwnd = hwnd;
        g.perch.rect = rect;
        g.perch.startled = false;
        g.direction = target < g.physics.CurrentPose().x ? -1 : 1;
    } else {
        // Closing/removing a support never restarts the trajectory or invents
        // an upward hop. Gravity acts on the current body and velocity.
        g.physics.RemovePlatform();
        g.perch.hwnd = nullptr;
        g.perch.sourceHwnd = nullptr; g.perch.sourceRect = {};
        g.perch.rect = {};
    }
    if (g.brain) g.brain->Interrupt(ticks);
    g.perch.active = false;
    g.perch.walkAfterLanding = false;
    g.perch.transitioning = true;
    g.perch.landingOnWindow = landingOnWindow;
    g.perch.preparing = landingOnWindow;
    g.facing = g.direction;
    SetMotion(Motion::Jump, 6000);
    g.physics.SetTargetVelocity(0);
    g.jumpPending = g.jumpLaunched = false;
    g.airborneMotion = Motion::Jump;
}

void FinishPerchTransition(ULONGLONG ticks) {
    const auto physical = g.physics.CurrentPose();
    const bool landedOnWindow = physical.onPlatform && g.perch.landingOnWindow;
    g.perch.transitioning = g.perch.preparing = false;
    g.perch.sourceHwnd = nullptr; g.perch.sourceRect = {};
    g.perch.active = landedOnWindow;
    g.perch.landingOnWindow = landedOnWindow;
    g.perch.walkAfterLanding = landedOnWindow;
    if (landedOnWindow) {
        g.perch.leaveAfter = ticks + static_cast<ULONGLONG>(Random(22000, 52000));
        g.perch.nextTry = ticks + static_cast<ULONGLONG>(Random(18000, 35000));
        g.perch.nextLookDown = ticks + 7000; g.perch.observedAt = ticks;
    } else {
        g.physics.RemovePlatform();
        g.perch.hwnd = nullptr; g.perch.rect = {};
        g.perch.nextTry = ticks + static_cast<ULONGLONG>(Random(150000, 360000));
    }
    if (physical.landed) {
        g.landedAt = ticks;
        g.landingStrength = std::clamp(physical.landingSpeed / 230.0, .35, 1.0);
    }
    g.physics.SetTargetVelocity(0);
    SetMotion(g.perch.startled ? Motion::Startled : Motion::Watch,
        static_cast<ULONGLONG>(landedOnWindow ? 1000 : Random(1700, 3000)));
    g.perch.startled = false;
}

void AbortPlannedPerchTransfer(ULONGLONG ticks) {
    RECT source{};
    const bool supported = g.perch.sourceHwnd && QueryFrontPerchRect(g.perch.sourceHwnd, source);
    g.perch.hwnd = supported ? g.perch.sourceHwnd : nullptr;
    g.perch.rect = supported ? source : RECT{};
    g.perch.active = supported;
    g.perch.sourceHwnd = nullptr; g.perch.sourceRect = {};
    if (supported) SetPerchCollider(source);
    else g.physics.RemovePlatform();
    g.perch.landingOnWindow = supported;
    g.perch.preparing = false;
    g.perch.transitioning = !supported && !g.physics.CurrentPose().grounded;
    g.perch.nextTry = ticks + 30000;
    g.waitingForStop = g.jumpPending = g.jumpLaunched = false;
    g.physics.SetTargetVelocity(0);
    if (!g.perch.transitioning && g.motion == Motion::Jump) SetMotion(Motion::Watch, 1800);
}

void UpdatePerchTransition(ULONGLONG ticks, double elapsed) {
    if (!g.perch.transitioning) return;
    if (g.perch.preparing && (g.pet.roamingPaused || g.motion != Motion::Jump)) {
        // A canceled preparation leaves its original ledge intact. Only a
        // closed source removes support; an airborne transfer keeps momentum.
        AbortPlannedPerchTransfer(ticks);
        return;
    }
    if (g.perch.preparing && g.perch.sourceHwnd) {
        RECT source{};
        if (!QueryFrontPerchRect(g.perch.sourceHwnd, source)) {
            g.perch.startled = true;
            AbortPlannedPerchTransfer(ticks);
            return;
        }
        SetPerchCollider(source);
        g.perch.sourceRect = source;
    }
    if (g.perch.landingOnWindow) {
        RECT current{};
        if (!QueryFrontPerchRect(g.perch.hwnd, current)) {
            if (g.perch.preparing) { AbortPlannedPerchTransfer(ticks); return; }
            g.physics.RemovePlatform();
            g.perch.landingOnWindow = g.perch.preparing = false;
            g.perch.startled = true;
            g.perch.hwnd = nullptr; g.perch.rect = {};
        } else {
            // Before takeoff a moved target can change the planned impulse.
            // Once airborne only the ledge moves; the cat keeps its momentum.
            if (g.perch.preparing) {
                if (!PlanPerchLanding(current, g.perch.targetX)) { AbortPlannedPerchTransfer(ticks); return; }
            } else SetPerchCollider(current);
            g.perch.rect = current;
        }
    }
    if (g.perch.preparing) {
        g.physics.SetTargetVelocity(0);
        const auto physical = g.physics.CurrentPose();
        g.waitingForStop = !physical.grounded || std::abs(WalkingVelocity(physical)) > 2;
        if (g.waitingForStop) g.motionStart = ticks;
        else if (ticks >= g.motionStart + PrimaryTakeoffMs()) {
            if (g.physics.LaunchToPlatform(
                    (std::max(g.perch.rect.left, g.work.left) - g.work.left) / g.dpiScale,
                    (std::min(g.perch.rect.right, g.work.right) - g.work.left) / g.dpiScale,
                    (g.work.bottom - g.perch.rect.top) / g.dpiScale, g.perch.targetX, PerchClearance())) {
                g.jumpLaunched = true;
                g.perch.sourceHwnd = nullptr; g.perch.sourceRect = {};
            } else {
                AbortPlannedPerchTransfer(ticks);
                return;
            }
            g.perch.preparing = false;
        }
    }
    const auto previousRendered = g.physics.RenderPose();
    g.physics.Update(elapsed);
    const auto physical = g.physics.CurrentPose();
    const auto rendered = g.physics.RenderPose();
    g.centerX = g.work.left + rendered.x * g.dpiScale;
    if (std::abs(WalkingVelocity(physical)) > 2) g.facing = WalkingVelocity(physical) < 0 ? -1 : 1;
    if (g.waitingForStop) {
        ConfigurePrimaryAuthoredStride();
        g.gait.Advance(g.walkingMotion, (rendered.relativeTravelX-previousRendered.relativeTravelX) / cat::GrowthScale(g.pet.bornUtc, UtcNow()), elapsed, rendered.grounded);
    }
    if (!g.perch.preparing && physical.grounded) FinishPerchTransition(ticks);
}

void MaintainPerch(ULONGLONG ticks) {
    if (!g.perch.active || g.perch.transitioning) return;
    RECT current{};
    if (!QueryFrontPerchRect(g.perch.hwnd, current)) {
        g.perch.startled = true;
        BeginPerchTransition(nullptr, {}, false);
        return;
    }
    const double seconds = g.perch.observedAt && ticks > g.perch.observedAt ? (ticks - g.perch.observedAt) / 1000.0 : 0;
    const double strength = seconds > 0 && seconds <= .25 ? cat::environment::BalanceStrength(
        (current.left - g.perch.rect.left) / g.dpiScale / seconds,
        (current.top - g.perch.rect.top) / g.dpiScale / seconds) : 0;
    SetPerchCollider(current);
    g.perch.rect = current;
    g.perch.observedAt = ticks;
    if (g.physics.Hanging()) return; // Keep its real support tracked; do not start another action.
    if (g.perch.walkAfterLanding && (g.motion != Motion::Watch || g.pet.roamingPaused))
        g.perch.walkAfterLanding = false;
    if (g.perch.walkAfterLanding && !g.waitingForStop && !EnvironmentBusy() &&
            !g.lifeSequenceCount && !g.lifeCrossing.Active() && !g.toyEngaged &&
            g.physics.OnPlatform() && ticks >= g.nextDecision) {
        g.perch.walkAfterLanding = false;
        const auto bounds = MovementBoundsLogical();
        g.direction = g.physics.CurrentPose().x < (bounds.first + bounds.second)*.5 ? 1 : -1;
        const bool run = bounds.second - bounds.first >= 250 && Random(0, 1) < .35;
        g.speed = (run ? RegisteredRunSpeed() : RegisteredWalkSpeed(42)) * g.dpiScale;
        SetMotion(run ? Motion::Zoomies : Motion::Walk, run ? 2100 : 4200);
    }
    const bool available = !EnvironmentBusy() && !g.lifeSequenceCount && !g.lifeCrossing.Active() &&
        !g.toyEngaged && !g.waitingForStop && g.physics.OnPlatform() &&
        (g.motion == Motion::Idle || g.motion == Motion::Watch || g.motion == Motion::Walk || g.motion == Motion::Balance);
    if (available && strength > .08 && ticks >= g.perch.nextBalance) {
        // The filmed balance runs its whole sway; restarting it every 1.5 s
        // while the window keeps moving would snap it back to the first drawing.
        if (g.motion != Motion::Balance || !LoadedCareSprite(cat::sprite_sequence::Clip::Balance, g.preferences.character))
            SetMotion(Motion::Balance, 1100);
        g.perch.nextBalance = ticks + 1500;
    } else if (available && CanStartAutonomousStory(ticks) && ticks >= g.perch.nextLookDown && strength < .02 &&
            std::abs(WalkingVelocity(g.physics.CurrentPose())) < 2) {
        SetMotion(Motion::LookDown, 1900);
        g.perch.nextLookDown = ticks + static_cast<ULONGLONG>(Random(18000, 35000));
    }
    if (CanStartAutonomousStory(ticks) && !g.pet.roamingPaused && !g.waitingForStop && ticks >= g.perch.leaveAfter && g.physics.CurrentPose().grounded &&
        !EnvironmentBusy() && !g.lifeSequenceCount && !g.lifeCrossing.Active() && !g.toyEngaged &&
        (g.motion == Motion::Idle || g.motion == Motion::Walk || g.motion == Motion::Watch || g.motion == Motion::Groom)) {
        PerchCandidate next;
        if (FindPerch(next)) BeginPerchTransition(next.hwnd, next.rect, true);
        else BeginPerchTransition(nullptr, {}, false);
    }
}

void MaybeVisitWindow(ULONGLONG ticks) {
    if(!CanStartAutonomousStory(ticks))return;
    if (EnvironmentBusy() || g.lifeSequenceCount || g.lifeCrossing.Active() || g.physics.Hanging() ||
        g.perch.transitioning || g.toyEngaged || g.approachingToy || g.approachingUser || g.memorySequenceCount || g.pet.roamingPaused || ticks < g.perch.nextTry ||
        ticks < g.bubbleUntil || g.menuOpen || g.dragging || !g.physics.CurrentPose().grounded) return;
    if (g.motion != Motion::Idle && g.motion != Motion::Walk && g.motion != Motion::Watch && g.motion != Motion::Groom) return;
    PerchCandidate candidate;
    if (!FindPerch(candidate)) {
        g.perch.nextTry = ticks + static_cast<ULONGLONG>(Random(30000, 70000));
        if (g.preferences.character == cat::Character::Munchkin && g.perch.sawUnreachableLedge && Random(0, 1) < .3)
            SetMotion(Motion::LookDown, 1700); // Assess an unreachable ledge without a fake hop.
        return;
    }
    // It should feel like a rare bit of cat logic, not a constant window tour.
    if (Random(0, 1) > .58) {
        g.perch.nextTry = ticks + static_cast<ULONGLONG>(Random(30000, 70000));
        return;
    }
    BeginPerchTransition(candidate.hwnd, candidate.rect, true);
}

void RoundedRect(GraphicsPath& path, REAL x, REAL y, REAL w, REAL h, REAL radius) {
    const REAL d = radius * 2;
    path.AddArc(x, y, d, d, 180, 90); path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90); path.AddArc(x, y + h - d, d, d, 90, 90); path.CloseFigure();
}
bool PrepareSkin(SpriteAtlas::Skin& skin, int frame, cat::deform::Joints& joints, cat::deform::Shape shape, bool parts = false,
                 cat::Character character = g.preferences.character) {
    std::array<double*, 11> values{{&joints.leftEar, &joints.rightEar, &joints.headNod,
        &joints.frontLeft, &joints.frontRight, &joints.tailRaise, &joints.breath, &joints.crouch,
        &joints.pawReachX, &joints.pawReachY, &joints.pawAnchorX}};
    if (skin.deformable && skin.deformed.size() != skin.source.size()) {
        try {
            const auto count = skin.source.size();
            skin.deformed.assign(count, 0); skin.body.assign(count, 0); skin.head.assign(count, 0); skin.expression.assign(count, 0);
        } catch (const std::bad_alloc&) {
            skin.deformed.clear(); skin.body.clear(); skin.head.clear(); skin.expression.clear(); return false;
        }
        const auto wrap = [&](std::vector<std::uint32_t>& pixels) {
            return std::make_unique<Bitmap>(skin.width, skin.height, skin.width * 4,
                PixelFormat32bppPARGB, reinterpret_cast<BYTE*>(pixels.data()));
        };
        skin.image = wrap(skin.deformed); skin.bodyImage = wrap(skin.body);
        skin.headImage = wrap(skin.head); skin.expressionImage = wrap(skin.expression);
        skin.valid = skin.partsValid = false;
        if (skin.image->GetLastStatus() != Ok || skin.bodyImage->GetLastStatus() != Ok ||
                skin.headImage->GetLastStatus() != Ok || skin.expressionImage->GetLastStatus() != Ok) return false;
    }
    if (skin.deformed.size() != skin.source.size() || skin.source.empty()) return false;
    std::array<int, 11> controls{};
    for (std::size_t i = 0; i < values.size(); ++i) {
        controls[i] = static_cast<int>(std::lround(*values[i] * 32));
        *values[i] = controls[i] / 32.0;
    }
    if (!skin.valid || skin.controls != controls) {
        skin.valid = cat::deform::Warp(skin.source.data(), skin.width, skin.height, skin.width * 4,
            skin.deformed.data(), skin.width * 4, joints, shape);
        skin.controls = controls;
        skin.partsValid = false;
    }
    if (skin.valid && parts && !skin.partsValid) {
        for (int y = 0; y < skin.height; ++y) for (int x = 0; x < skin.width; ++x) {
            const auto i = static_cast<std::size_t>(y) * skin.width + x;
            const double coverage = cat::belly::HeadCoverage(character,frame,
                {(x + .5) / skin.width, (y + .5) / skin.height});
            skin.body[i] = cat::belly::MaskPixel(skin.deformed[i], coverage, false);
            skin.head[i] = cat::belly::MaskPixel(skin.deformed[i], coverage, true);
        }
        skin.partsValid = true;
    }
    return skin.valid;
}

void DrawPet(Graphics& graphics, int frame, REAL center, REAL bottom, REAL scale, bool flip,
             REAL scaleX = 1, REAL scaleY = 1, REAL angle = 0, bool centerPivot = false,
             cat::deform::Joints joints = {}, bool groundContact = true, bool bodyOnly = false,
             cat::Character character = g.preferences.character, cat::Outfit /*outfit*/ = g.preferences.outfit,
             cat::expression::Face face = {},bool idleActing=false,cat::cursor_rig::Controls cursorReach={}) {
    if (frame < 0 || frame >= cat::animation::kSpriteCount) return;
    auto& art = CurrentArt(character);
    SpriteAtlas* atlas = &art.base;
    int cell = frame;
    const bool newArt = cat::species::UsesNewArt(character);
    if (frame >= 27) {
        atlas=&CharacterAtlas(character,g.sleepStyles,g.tuxedoSleepStyles);cell=static_cast<int>(CharacterIndex(character))*2+frame-27;
        scale *= static_cast<REAL>(art.base.standingHeight)/300.0f;
    } else if (frame == 26) {
        atlas=&CharacterAtlas(character,g.hanging,g.tuxedoHanging); cell=static_cast<int>(CharacterIndex(character));
        scale *= static_cast<REAL>(art.base.standingHeight) / atlas->frames[cell].Height;
        scaleX *= static_cast<REAL>(cat::hanging::BodyWidthScale(character));
    } else if (newArt && frame == 25) {
        atlas=&g.companionBack; cell=cat::species::ArtCell(character);
        scale *= static_cast<REAL>(art.base.standingHeight) / 250.0f;
    } else if (newArt) {
        const int originalFrame = frame;
        cell = frame < 4 ? 1 + frame % 2 : frame == 6 ? 3 : frame == 7 || frame == 18 || frame == 19 ? 4 :
            frame == 9 || frame == 10 ? 5 : frame == 16 || frame == 17 ? 6 : frame >= 24 || frame == 8 ? 7 : 0;
        frame = cell == 0 ? 4 : cell == 3 ? 6 : cell == 4 ? 7 : cell == 5 ? 9 : cell == 6 ? 16 : cell == 7 ? 24 : 0;
        if (originalFrame == 13) joints.frontRight = 1;
    } else if (frame >= 24) {
        atlas = &CharacterAtlas(character,g.recline,g.tuxedoRecline);
        cell = static_cast<int>(CharacterIndex(character)) * 2 + frame - 24;
        // A common head-size reference for all four reclining poses. Scaling
        // each pose to standing height would make the lying cat much larger.
        scale *= static_cast<REAL>(art.base.standingHeight) / 440.0f;
    } else if (frame >= 20) {
        atlas = &CharacterAtlas(character,g.gestures,g.tuxedoGestures);
        cell = static_cast<int>(CharacterIndex(character)) * 4 + frame - 20;
        scale *= static_cast<REAL>(art.base.standingHeight) / g.gestureStandingHeight[CharacterIndex(character)];
    } else if (frame >= 16) {
        atlas = &CharacterAtlas(character,g.jumpTreat,g.tuxedoJumpTreat);
        cell = static_cast<int>(CharacterIndex(character)) * 4 + frame - 16;
        scale *= static_cast<REAL>(art.base.standingHeight) / g.extraStandingHeight[CharacterIndex(character)];
    } else if (frame >= 8) {
        atlas = &art.actions; cell = frame - 8;
        scale *= static_cast<REAL>(art.base.standingHeight) / art.actions.standingHeight;
    }
    const Rect& source = atlas->frames[cell];
    const REAL width = source.Width * scale * scaleX, height = source.Height * scale * scaleY;
    const GraphicsState saved = graphics.Save();
    const REAL clearance = groundContact ? static_cast<REAL>(cat::render::GroundClearance(width, height, angle, centerPivot)) : 0;
    graphics.TranslateTransform(center, bottom - clearance - (centerPivot ? height / 2 : 0));
    graphics.RotateTransform(angle);
    graphics.ScaleTransform(flip ? -1.0f : 1.0f, 1.0f);
    const RectF destination = centerPivot ? RectF(-width / 2, -height / 2, width, height)
                                         : RectF(-width / 2, -height, width, height);
    ImageAttributes attrs; attrs.SetWrapMode(WrapModeTileFlipXY);
    const auto shape = frame == 16 ? cat::deform::Shape::Airborne :
        frame == 8 ? cat::deform::Shape::Stretch :
        frame == 15 ? cat::deform::Shape::TailChase :
        frame == 7 ? cat::deform::Shape::Eating :
        frame == 9 || frame == 10 ? cat::deform::Shape::Grooming :
        frame == 18 ? cat::deform::Shape::Treat :
        frame == 25 ? cat::deform::Shape::ReclineBack :
        frame == 24 || frame == 6 || frame >= 27 ? cat::deform::Shape::ReclineSide : cat::deform::Shape::Sitting;
    const bool articulated = newArt || frame == 4 || frame == 6 || frame == 7 || frame == 8 || frame == 9 || frame == 10 || frame == 15 || frame == 16 || frame == 18 || frame >= 24;
    if (articulated) {
        auto* selected=&atlas->skins[cell];
        if(idleActing&&frame==4&&cell==4&&atlas==&art.base&&!bodyOnly) {
            if(auto* proxy=IdleProxySkin(*atlas,height))selected=proxy;
        }
        auto& skin=*selected;
        if (PrepareSkin(skin, frame, joints, shape, bodyOnly,character)) {
            Bitmap* image = bodyOnly ? skin.bodyImage.get() : skin.image.get();
            if (frame == 4 && !bodyOnly && !cat::expression::Zero(face)) {
                const auto landmarks=cat::species::FaceFor(character);
                const auto& closed=art.base.skins[5];
                if (cat::expression::Apply(skin.deformed.data(), skin.width, skin.height,
                        skin.expression.data(), face, landmarks, joints,{closed.source.data(),closed.width,closed.height,cat::species::ClosedFaceFor(character)})) image = skin.expressionImage.get();
            } else if ((frame==24 || frame==25) && !bodyOnly && face.blink>0) {
                const auto& closed=art.base.skins[5];
                if(cat::recline::CloseEyes(skin.deformed.data(),skin.width,skin.height,skin.expression.data(),
                    character,frame,face.blink,{closed.source.data(),closed.width,closed.height,cat::species::ClosedFaceFor(character)}))
                    image=skin.expressionImage.get();
            }
            if(frame==4&&!bodyOnly&&cat::cursor_rig::Active(cursorReach)) {
                const int outputHeight=cat::cursor_rig::OutputHeight(skin.height);
                if(skin.cursorParts.width!=skin.width||skin.cursorParts.height!=skin.height) {
                    cat::cursor_rig::Prepare(skin.cursorParts,skin.source.data(),skin.width,skin.height);
                    auto& parts=CharacterAtlas(character,g.cursorParts,g.tuxedoCursorParts);
                    const auto& left=parts.skins[0];const auto& right=parts.skins[1];const auto& torso=parts.skins[2];
                    cat::cursor_rig::SetArms(skin.cursorParts,left.source.data(),left.width,left.height,
                        right.source.data(),right.width,right.height);
                    cat::cursor_rig::SetBody(skin.cursorParts,torso.source.data(),torso.width,torso.height);
                }
                if(!skin.cursorImage) {
                    skin.cursorPixels.resize(static_cast<std::size_t>(skin.width)*outputHeight);
                    skin.cursorImage=std::make_unique<Bitmap>(skin.width,outputHeight,skin.width*4,
                        PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(skin.cursorPixels.data()));
                }
                // Copy only the retained expressive head into the cached same-
                // coat torso. Arm segmentation and all storage are reused.
                const auto* headPixels=image==skin.expressionImage.get()?skin.expression.data():skin.deformed.data();
                cat::cursor_rig::UpdateHead(skin.cursorParts,headPixels);
                if(cat::cursor_rig::Render(skin.cursorParts,skin.cursorPixels.data(),skin.width,outputHeight,cursorReach)) {
                    const REAL margin=height*static_cast<REAL>(outputHeight-skin.height)/skin.height;
                    const RectF expanded(destination.X,destination.Y-margin,destination.Width,destination.Height+margin);
                    graphics.DrawImage(skin.cursorImage.get(),expanded,0,0,static_cast<REAL>(skin.width),
                        static_cast<REAL>(outputHeight),UnitPixel,&attrs);
                }
            } else graphics.DrawImage(image, destination, 0, 0, static_cast<REAL>(skin.width), static_cast<REAL>(skin.height), UnitPixel, &attrs);
        }
    } else {
        graphics.DrawImage(atlas->image.get(), destination, static_cast<REAL>(source.X), static_cast<REAL>(source.Y), static_cast<REAL>(source.Width), static_cast<REAL>(source.Height), UnitPixel, &attrs);
        joints = {};
    }
    graphics.Restore(saved);
}

void DrawBellyHead(Graphics& graphics, const cat::animation::Pose& pose, REAL center, REAL bottom, REAL scale,
                   cat::Character character, cat::Outfit /*outfit*/, const cat::nutrition::Visual& body) {
    const bool newArt=cat::species::UsesNewArt(character);
    auto& art = CurrentArt(character);
    auto dimensions = [&](int frame) {
        if(frame==26){const auto& source=CharacterAtlas(character,g.hanging,g.tuxedoHanging).frames[CharacterIndex(character)];const REAL factor=scale*art.base.standingHeight/source.Height;
            return std::pair<double,double>{source.Width*factor*body.bodyWidth*cat::hanging::BodyWidthScale(character),source.Height*factor*body.bodyHeight};}
        const auto& source = newArt ? (frame==4 ? art.base.frames[0] : frame==24 ? art.base.frames[7] : g.companionBack.frames[cat::species::ArtCell(character)]) :
            (frame == 4 ? art.base.frames[4] : CharacterAtlas(character,g.recline,g.tuxedoRecline).frames[static_cast<int>(CharacterIndex(character)) * 2 + frame - 24]);
        const REAL factor = newArt ? (frame==25 ? scale*art.base.standingHeight/250.0f : scale) : frame == 4 ? scale : scale * art.base.standingHeight / 440.0f;
        return std::pair<double, double>{source.Width * factor * body.bodyWidth,
            source.Height * factor * body.bodyHeight};
    };
    const int second = pose.blendFrame < 0 ? pose.frame : pose.blendFrame;
    const auto a = dimensions(pose.frame), b = dimensions(second), headSize = dimensions(4);
    auto bone = cat::belly::BlendBone(character,pose.frame, a.first, a.second,
        second, b.first, b.second, pose.blendFrame < 0 ? 0 : pose.blend);
    const auto headAnchor=cat::belly::HeadAnchor(character);
    const double headU=headAnchor.x,headV=headAnchor.y;
    if(pose.frame==26){
        // Hanging stretches the torso below the grip, never the face. The
        // head retains precisely the neutral pixel dimensions while its neck
        // meets the hanging body's unchanged paw/shoulder line.
        bone=cat::hanging::BoneFor(character,a.second,headSize.second);
    }
    auto joints = pose.joints;
    joints.frontLeft = joints.frontRight = joints.tailRaise = joints.breath = joints.crouch = 0;
    auto& skin = art.base.skins[newArt?0:4];
    if (!PrepareSkin(skin, 4, joints, cat::deform::Shape::Sitting, true,character)) return;
    Bitmap* headImage = skin.headImage.get();
    if (pose.frame==26 || !cat::expression::Zero(pose.face)) {
        const auto& closed=art.base.skins[5];
        if (cat::expression::Apply(skin.deformed.data(), skin.width, skin.height, skin.expression.data(), pose.face, cat::species::FaceFor(character), joints,{closed.source.data(),closed.width,closed.height,cat::species::ClosedFaceFor(character)})) {
            for (int y=0; y<skin.height; ++y) for (int x=0; x<skin.width; ++x) {
                const auto i=static_cast<std::size_t>(y)*skin.width+x;
                const cat::deform::Point uv{(x+.5)/skin.width,(y+.5)/skin.height};
                const double coverage=pose.frame==26?cat::hanging::HeadCoverage(character,uv):cat::belly::HeadCoverage(character,4,uv);
                skin.expression[i]=cat::belly::MaskPixel(skin.expression[i],coverage,true);
            }
            headImage=skin.expressionImage.get();
        }
    }
    const auto saved = graphics.Save();
    graphics.TranslateTransform(center, bottom);
    graphics.ScaleTransform(pose.flip ? -1.0f : 1.0f, 1.0f);
    graphics.TranslateTransform(static_cast<REAL>(bone.x), static_cast<REAL>(bone.y));
    graphics.RotateTransform(static_cast<REAL>(bone.angle));
    const REAL width = static_cast<REAL>(headSize.first), height = static_cast<REAL>(headSize.second);
    ImageAttributes attrs; attrs.SetWrapMode(WrapModeTileFlipXY);
    graphics.DrawImage(headImage, RectF(static_cast<REAL>(-headU*width),static_cast<REAL>(-headV*height),width,height),
        0, 0, static_cast<REAL>(skin.width), static_cast<REAL>(skin.height), UnitPixel, &attrs);
    graphics.TranslateTransform(static_cast<REAL>((.5-headU)*width),static_cast<REAL>((1-headV)*height));
    graphics.Restore(saved);
}
bool DrawOriginalWalkingPet(Graphics& graphics,const cat::animation::Pose& pose,
                           REAL center,REAL bottom,REAL scale,cat::Character character,
                           const cat::nutrition::Visual& body) {
    if (cat::species::UsesNewArt(character) || pose.frame < 0 || pose.frame >= 4) return false;
    const auto& source=CurrentArt(character).base.skins[pose.frame];
    if (!source.sourceImage) return false;
    // These are complete painted poses. Do not cut the shoulder into a second
    // layer or skin it with joints: the source has no hidden limb/torso artwork.
    // One common scale preserves the artist's proportions; the registered
    // solid sole is the support, with Box2D supplying all root translation.
    const REAL width=static_cast<REAL>(source.width*scale*body.bodyWidth);
    const REAL height=static_cast<REAL>(source.height*scale*body.bodyHeight);
    const auto saved=graphics.Save();
    graphics.TranslateTransform(center,bottom+source.groundInset*scale*static_cast<REAL>(body.bodyHeight));
    graphics.ScaleTransform(pose.flip?-1.0f:1.0f,1.0f);
    ImageAttributes attributes;attributes.SetWrapMode(WrapModeClamp,Color(0,0,0,0));
    const auto status=graphics.DrawImage(source.sourceImage.get(),RectF(-width/2,-height,width,height),
        0,0,static_cast<REAL>(source.width),static_cast<REAL>(source.height),UnitPixel,&attributes);
    graphics.Restore(saved);
    return status==Ok;
}

bool DrawJointWalkingPet(Graphics& graphics,const cat::animation::Pose& pose,
                         REAL center,REAL bottom,REAL scale,cat::Character character,
                         const cat::nutrition::Visual& body) {
    auto& art=CurrentArt(character);
    const auto& source=art.base.skins[1];
    if(source.source.empty())return false;
    if(!art.jointWalking) {
        auto skin=std::make_unique<JointWalkingSkin>();
        if(!skin->rig.Prepare(source.source.data(),source.width,source.height,source.width*4))return false;
        skin->image=std::make_unique<Bitmap>(skin->rig.Width(),skin->rig.Height(),skin->rig.Width()*4,
            PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(const_cast<std::uint32_t*>(skin->rig.Pixels())));
        if(skin->image->GetLastStatus()!=Ok)return false;
        art.jointWalking=std::move(skin);
    }
    auto& skin=*art.jointWalking;
    const double reference=110.0/std::max(1,art.base.standingHeight);
    const double widthBody=source.width*reference*body.bodyWidth;
    const double heightBody=source.height*reference*body.bodyHeight;
    if(!skin.valid || skin.width!=widthBody || skin.height!=heightBody ||
            !cat::gait::SameFeet(skin.feet,pose.jointFeet) ||
            !cat::walk_dynamics::Same(skin.dynamics,pose.jointDynamics)) {
        if(!skin.rig.Raster(pose.jointFeet,widthBody,heightBody,pose.jointDynamics))return false;
        skin.feet=pose.jointFeet;skin.width=widthBody;skin.height=heightBody;skin.valid=true;
        skin.dynamics=pose.jointDynamics;
    }
    const REAL width=static_cast<REAL>(skin.rig.Width()*scale*body.bodyWidth);
    const REAL height=static_cast<REAL>(skin.rig.Height()*scale*body.bodyHeight);
    const auto saved=graphics.Save();
    graphics.TranslateTransform(center,bottom+skin.rig.GroundInsetPixels()*scale*static_cast<REAL>(body.bodyHeight));
    graphics.ScaleTransform(pose.flip?-1.0f:1.0f,1);
    ImageAttributes attrs;attrs.SetWrapMode(WrapModeTileFlipXY);
    const auto status=graphics.DrawImage(skin.image.get(),RectF(-width/2,-height,width,height),
        0,0,static_cast<REAL>(skin.rig.Width()),static_cast<REAL>(skin.rig.Height()),UnitPixel,&attrs);
    graphics.Restore(saved);
    return status==Ok;
}

bool DrawWalkingPet(Graphics& graphics, const cat::animation::Pose& pose,
                    REAL center, REAL bottom, REAL scale, cat::Character character,
                    cat::Outfit /*outfit*/, const cat::nutrition::Visual& body) {
    auto& art = CurrentArt(character);
    const auto& source = art.base.skins[cat::species::UsesNewArt(character) ? 2 : 1];
    if (source.source.empty() || source.width <= 0 || source.height <= 0) return false;
    if (!art.walking) {
        auto walking = std::make_unique<WalkingSkin>();
        if (!walking->rig.Prepare(source.source.data(),source.width,source.height,source.width*4,
                cat::walk::ProfileFor(character))) return false;
        walking->image = std::make_unique<Bitmap>(walking->rig.Width(),walking->rig.Height(),
            walking->rig.Width()*4,PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(walking->rig.Pixels()));
        if (walking->image->GetLastStatus() != Ok) return false;
        art.walking = std::move(walking);
    }
    auto& walking = *art.walking;
    // The gait covers logical body pixels. Nutrition changes the picture's
    // width, but cannot lengthen its step or make planted paws drift.
    const double reference = 110.0 / std::max(1,art.base.standingHeight);
    const double widthBody = source.width*reference*body.bodyWidth;
    const double heightBody = source.height*reference*body.bodyHeight;
    if (walking.phase != pose.walkPhase || walking.stride != pose.walkStride ||
            walking.width != widthBody || walking.height != heightBody ||
            walking.duty != pose.walkDuty || walking.lift != pose.walkLift ||
            walking.feetValid != pose.walkFeetValid ||
            (pose.walkFeetValid && !cat::gait::SameFeet(walking.feet,pose.walkFeet))) {
        if (!walking.rig.Raster(pose.walkPhase,pose.walkStride,widthBody,heightBody,
                pose.walkDuty,pose.walkLift,pose.walkFeetValid?&pose.walkFeet:nullptr)) return false;
        walking.phase=pose.walkPhase; walking.stride=pose.walkStride;
        walking.width=widthBody; walking.height=heightBody;
        walking.duty=pose.walkDuty; walking.lift=pose.walkLift;
        walking.feet=pose.walkFeet;walking.feetValid=pose.walkFeetValid;
    }
    const REAL height = static_cast<REAL>(source.height*scale*body.bodyHeight);
    const REAL rasterWidth = static_cast<REAL>(walking.rig.Width()*scale*body.bodyWidth);
    const REAL inset = static_cast<REAL>(walking.rig.GroundInsetPixels()*height/source.height);
    const auto saved=graphics.Save();
    // Torso compression is a rigid translation, never a scale pulse. The
    // raster subtracts the same logical offset from every planted paw.
    const REAL compression=static_cast<REAL>(walking.rig.BodyOffset()*scale/reference);
    graphics.TranslateTransform(center,bottom+inset+compression);
    graphics.ScaleTransform(pose.flip ? -1.0f : 1.0f,1.0f);
    ImageAttributes attrs; attrs.SetWrapMode(WrapModeTileFlipXY);
    const auto status=graphics.DrawImage(walking.image.get(),RectF(-rasterWidth/2,-height,rasterWidth,height),
        0,0,static_cast<REAL>(walking.rig.Width()),static_cast<REAL>(walking.rig.Height()),UnitPixel,&attrs);
    graphics.Restore(saved);
    return status==Ok;
}

bool DrawRegisteredReclineLayers(const cat::animation::Pose& pose, REAL center, REAL bottom, REAL scale,
                                cat::Character character, const cat::nutrition::Visual& body,
                                Surface& from, Surface& to, int width, int height) {
    if(pose.bellyRig || pose.centerPivot || pose.angle!=0 || !pose.groundContact ||
       !cat::recline::Frame(pose.frame) || !cat::recline::Frame(pose.blendFrame) ||
       (pose.frame==4 && pose.blendFrame==4))return false;
    auto& art=CurrentArt(character);
    const bool added=cat::species::UsesNewArt(character);
    struct Layer { const std::uint32_t* pixels=nullptr;int width=0,height=0;cat::recline::Geometry size; };
    const double blink=std::max(pose.face.blink,cat::recline::TurnBlink(pose.frame,pose.blendFrame,pose.blend));
    const auto prepare=[&](int frame,Layer& layer){
        SpriteAtlas* atlas=&art.base;int cell=added?0:4;double factor=scale;
        if(frame>=24){
            if(added && frame==24)cell=7;
            else if(added){atlas=&g.companionBack;cell=cat::species::ArtCell(character);factor*=art.base.standingHeight/250.0;}
            else {atlas=&CharacterAtlas(character,g.recline,g.tuxedoRecline);cell=static_cast<int>(CharacterIndex(character))*2+frame-24;factor*=art.base.standingHeight/440.0;}
        }
        auto& skin=atlas->skins[cell];auto joints=pose.joints;
        const auto shape=frame==4?cat::deform::Shape::Sitting:frame==24?cat::deform::Shape::ReclineSide:cat::deform::Shape::ReclineBack;
        if(!PrepareSkin(skin,frame,joints,shape,false,character))return false;
        layer={skin.deformed.data(),skin.width,skin.height,
            {skin.width*factor*pose.scaleX*body.bodyWidth,skin.height*factor*pose.scaleY*body.bodyHeight}};
        if(frame>=24 && blink>0){
            const auto& closed=art.base.skins[5];
            if(!cat::recline::CloseEyes(skin.deformed.data(),skin.width,skin.height,skin.expression.data(),character,frame,blink,
                {closed.source.data(),closed.width,closed.height,cat::species::ClosedFaceFor(character)}))return false;
            layer.pixels=skin.expression.data();
        } else if(frame==4 && !cat::expression::Zero(pose.face)) {
            const auto& closed=art.base.skins[5];
            if(!cat::expression::Apply(skin.deformed.data(),skin.width,skin.height,skin.expression.data(),pose.face,
                cat::species::FaceFor(character),joints,{closed.source.data(),closed.width,closed.height,cat::species::ClosedFaceFor(character)}))return false;
            layer.pixels=skin.expression.data();
        }
        return true;
    };
    Layer first,second;cat::recline::Mesh mesh;
    if(!prepare(pose.frame,first)||!prepare(pose.blendFrame,second)||
       !cat::recline::Build(character,pose.frame,first.size,pose.blendFrame,second.size,pose.blend,mesh))return false;
    return cat::recline::Raster(first.pixels,first.width,first.height,reinterpret_cast<std::uint32_t*>(from.pixels),
               width,height,first.size,mesh,false,{center,bottom},pose.flip) &&
           cat::recline::Raster(second.pixels,second.width,second.height,reinterpret_cast<std::uint32_t*>(to.pixels),
               width,height,second.size,mesh,true,{center,bottom},pose.flip);
}

unsigned SpriteFrameFor(const cat::animation::Pose& pose,const cat::sprite_assets::Descriptor& layout) {
    if(!pose.spriteTimed)return pose.spriteFrame;
    auto options=pose.spriteOptions;options.sheetFrames=layout.frameCount;
    if(layout.program.stepCount)
        return cat::sprite_sequence::SampleProgram(layout.clip,layout.program,pose.spriteElapsedMs,options).frame;
    return cat::sprite_sequence::Sample(layout.clip,pose.spriteElapsedMs,options).frame;
}

const CareSpriteAtlas* CareSpriteFor(const cat::animation::Pose& pose,cat::Character character) {
    using Clip=cat::sprite_sequence::Clip;
    const auto clip=pose.fishMeal?Clip::Fish:pose.spriteClip;
    if(clip==Clip::None || (clip!=Clip::Jump && clip!=Clip::CursorPounce && clip!=Clip::Climb && !pose.groundContact))return nullptr;
    if(const auto* sprite=LoadedCareSprite(clip,character)) {
        const auto index=SpriteFrameFor(pose,*sprite->layout);
        if(index<sprite->layout->frameCount && (CareFrameResident(*sprite,character,index) || sprite->image))return sprite;
    }
    return nullptr;
}
bool DrawCareSprite(Graphics& graphics,const cat::animation::Pose& pose,REAL center,REAL bottom,REAL scale,
                    cat::Character character,const cat::nutrition::Visual& body) {
    const auto* sprite=CareSpriteFor(pose,character);
    if(!sprite)return false;
    unsigned index=SpriteFrameFor(pose,*sprite->layout);
    if(pose.jumpRig && std::string_view(sprite->layout->sourcePath).find("assets/video-actions/")!=0) {
        const auto* walk=LoadedCareSprite(cat::sprite_sequence::Clip::Walk,character);
        if(walk&&cat::video_ground_bridge::JumpTurns(*walk->layout).valid) {
            sprite=walk;index=cat::jump_animation::kSourceFrame;
        }
    }
    const auto& frame=sprite->layout->frames[index];
    const auto* appearance=CareStyle(*sprite,character);
    const auto anchor=appearance&&appearance->anchorCount?appearance->anchors[index]:frame.anchor;
    const double referenceHeight=appearance&&appearance->referenceHeight>0?
        appearance->referenceHeight:sprite->layout->referenceHeight;
    const double reference=scale*CurrentArt(character).base.standingHeight/referenceHeight;
    const REAL sx=static_cast<REAL>(reference*body.bodyWidth),sy=static_cast<REAL>(reference*body.bodyHeight);
    // Source rectangles retain their offsets and artist-authored support/root
    // anchors. Never resize an individual frame to its own tight alpha bounds.
    const auto saved=graphics.Save();graphics.TranslateTransform(center,bottom);
    graphics.ScaleTransform(pose.flip && sprite->layout->clip!=cat::sprite_sequence::Clip::Box?-1.0f:1.0f,1);
    ImageAttributes attributes;attributes.SetWrapMode(WrapModeClamp,Color(0,0,0,0));
    auto* isolated=CareFrame(*sprite,character,index);
    int sampleWidth=frame.rect.width,sampleHeight=frame.rect.height;
    if(pose.jumpRig&&index==cat::jump_animation::kSourceFrame&&sprite->layout->clip==cat::sprite_sequence::Clip::Walk) {
        const unsigned coat=CareCoatIndex(character);
        auto& proxy=sprite->jumpDisplayProxies[coat];
        const bool reduced=proxy.image&&frame.rect.width*sx<=proxy.width&&frame.rect.height*sy<=proxy.height;
        const auto& pixels=reduced?proxy.source:CarePixels(*sprite,character,index);
        auto& prior=reduced?proxy.controls:sprite->jumpRasterControls[coat];
        auto& valid=reduced?proxy.valid:sprite->jumpRasterValid[coat];
        auto& raster=reduced?proxy.raster:sprite->jumpRaster[coat];
        auto* rasterImage=reduced?proxy.image.get():sprite->jumpRasterImage[coat].get();
        if(reduced){sampleWidth=proxy.width;sampleHeight=proxy.height;}
        const auto& controls=pose.jumpControls;
        if(!rasterImage||raster.size()!=pixels.size()) {graphics.Restore(saved);return false;}
        if(!valid||prior.crouch!=controls.crouch||prior.fore!=controls.fore||
                prior.hind!=controls.hind||prior.tail!=controls.tail) {
            valid=cat::jump_animation::Warp(pixels.data(),sampleWidth,sampleHeight,raster.data(),controls);
            prior=controls;
        }
        if(!valid) {graphics.Restore(saved);return false;}
        isolated=rasterImage;
    }
    if(character!=cat::Character::Cream && !isolated){graphics.Restore(saved);return false;}
    const auto status=graphics.DrawImage(isolated?isolated:sprite->image.get(),
        RectF(static_cast<REAL>((cat::registration::Lead(static_cast<unsigned>(character),sprite->layout->clip,index)-anchor.x)*sx),
            static_cast<REAL>(-anchor.y*sy),frame.rect.width*sx,frame.rect.height*sy),
        isolated?0:frame.rect.x,isolated?0:frame.rect.y,sampleWidth,sampleHeight,UnitPixel,&attributes);
    graphics.Restore(saved);
    return status==Ok;
}

void DrawStyledAnimationDirect(Graphics& graphics, cat::animation::Pose pose, REAL center, REAL bottom, REAL scale,
                         cat::Character character, cat::Outfit outfit, const cat::nutrition::Visual& body,
                         Surface& blendFrom, Surface& blendTo, int canvasWidth, int canvasHeight) {
    if(DrawCareSprite(graphics,pose,center,bottom,scale,character,body))return;
    if(pose.originalWalk && !cat::species::UsesNewArt(character) &&
            DrawOriginalWalkingPet(graphics,pose,center,bottom,scale,character,body))return;
    if(pose.jointWalk && !cat::species::UsesNewArt(character) &&
            DrawJointWalkingPet(graphics,pose,center,bottom,scale,character,body))return;
    const bool useWalkingRig=pose.walkingRig || (pose.originalWalk && cat::species::UsesNewArt(character));
    if (useWalkingRig && DrawWalkingPet(graphics,pose,center,bottom,scale,character,outfit,body)) return;
    auto draw = [&](Graphics& target, int frame) {
        DrawPet(target, frame, center, bottom, scale, pose.flip,
                static_cast<REAL>(pose.scaleX * body.bodyWidth),
                static_cast<REAL>(pose.scaleY * body.bodyHeight), static_cast<REAL>(pose.angle), pose.centerPivot,
                pose.joints, pose.groundContact, pose.bellyRig, character, outfit, pose.face,pose.idleActing,pose.cursorReach);
    };
    if (pose.blendFrame < 0 || pose.blend <= 0 || !blendFrom.image || !blendTo.image) {
        draw(graphics, pose.frame);
        if (pose.bellyRig) DrawBellyHead(graphics, pose, center, bottom, scale, character, outfit, body);
        return;
    }
    if (pose.blend >= 1) {
        draw(graphics, pose.blendFrame);
        if (pose.bellyRig) DrawBellyHead(graphics, pose, center, bottom, scale, character, outfit, body);
        return;
    }
    auto layer = [&](Surface& buffer, int frame) {
        Graphics target(buffer.image.get());
        target.SetCompositingMode(CompositingModeSourceCopy); target.Clear(Color(0, 0, 0, 0));
        target.SetCompositingMode(CompositingModeSourceOver);
        target.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        target.SetSmoothingMode(SmoothingModeAntiAlias);
        target.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        draw(target, frame); target.Flush(FlushIntentionSync);
    };
    if(!DrawRegisteredReclineLayers(pose,center,bottom,scale,character,body,blendFrom,blendTo,canvasWidth,canvasHeight)) {
        layer(blendFrom, pose.frame); layer(blendTo, pose.blendFrame);
    }
    const unsigned weight = static_cast<unsigned>(std::lround(std::clamp(pose.blend, 0.0, 1.0) * 255));
    const std::size_t bytes = static_cast<std::size_t>(canvasWidth) * canvasHeight * 4;
    // Interpolate premultiplied BGRA itself. Drawing two translucent images over
    // one another would make the cat's opaque body transparent midway through.
    for (std::size_t i = 0; i < bytes; ++i)
        blendFrom.pixels[i] = static_cast<BYTE>((blendFrom.pixels[i] * (255 - weight) +
                                                 blendTo.pixels[i] * weight + 127) / 255);
    graphics.DrawImage(blendFrom.image.get(), Rect(0, 0, canvasWidth, canvasHeight),
                       0, 0, canvasWidth, canvasHeight, UnitPixel);
    if (pose.bellyRig) DrawBellyHead(graphics, pose, center, bottom, scale, character, outfit, body);
}

struct CarePresentationRenderer {
    cat::furniture::Player furnitureMovie;
    cat::ball_movie::Player ballMovie;
    bool sceneBlend=false;
    cat::care_presentation::Transition transition;
    cat::raster_transition::RegisteredMorph morph;
    Surface previous,from,target;
    double center=0,bottom=0,scale=0,bodyWidth=0,bodyHeight=0;
    bool geometry=false,targetOnly=false;
    unsigned lastRepresentation=0;
    void Reset() {transition.Reset();morph.Reset();geometry=false;targetOnly=false;lastRepresentation=0;sceneBlend=false;}
};
Surface oddEyeLayer;
cat::odd_eyes::Workspace oddEyeWork;
CarePresentationRenderer& PrimaryCarePresentation() {static CarePresentationRenderer state;return state;}
CarePresentationRenderer& CompanionCarePresentation() {static CarePresentationRenderer state;return state;}
bool PrepareBallMovie(bool companion,unsigned coat) {
    return (companion?CompanionCarePresentation():PrimaryCarePresentation()).ballMovie.Prepare(g.instance,coat);
}
bool BallMovieFailed(bool companion) {return (companion?CompanionCarePresentation():PrimaryCarePresentation()).ballMovie.Failed();}
void ReleaseBallMovie(bool companion) {(companion?CompanionCarePresentation():PrimaryCarePresentation()).ballMovie.Reset();}
bool PrepareFurnitureMovie(bool companion,cat::furniture::Kind kind,unsigned coat) {
    return (companion?CompanionCarePresentation():PrimaryCarePresentation()).furnitureMovie.Prepare(g.instance,kind,coat);
}
bool FurnitureMovieFailed(bool companion) {return (companion?CompanionCarePresentation():PrimaryCarePresentation()).furnitureMovie.Failed();}
void ReleaseFurnitureMovie(bool companion) {(companion?CompanionCarePresentation():PrimaryCarePresentation()).furnitureMovie.Reset();}
bool CarePresentationActive(std::uint64_t ticks) {
    return PrimaryCarePresentation().transition.Active(ticks)||
        (g.companionStore.enabled()&&CompanionCarePresentation().transition.Active(ticks));
}
void PausePrimaryCarePresentation(std::uint64_t milliseconds) {PrimaryCarePresentation().transition.Pause(milliseconds);}
void ResetPrimaryCarePresentation() {PrimaryCarePresentation().Reset();}
void ReleaseCarePresentation() {
    for(auto* state:{&PrimaryCarePresentation(),&CompanionCarePresentation()}) {
        state->ballMovie.Reset();state->furnitureMovie.Reset();state->Reset();state->previous.Reset();state->from.Reset();state->target.Reset();
    }
    oddEyeLayer.Reset();
}

void DrawStyledAnimation(Graphics& graphics, cat::animation::Pose pose, REAL center, REAL bottom, REAL scale,
                         cat::Character character, cat::Outfit outfit, const cat::nutrition::Visual& body,
                         Surface& blendFrom, Surface& blendTo, int canvasWidth, int canvasHeight,
                         CarePresentationRenderer* presentation=nullptr,std::uint64_t ticks=0,
                         std::uint64_t generation=0,bool paused=false) {
    const auto plain=[&](Graphics& target,const cat::animation::Pose& drawing) {
        if(drawing.ballPounce && presentation && presentation->ballMovie.Prepare(g.instance,static_cast<unsigned>(character)) &&
            presentation->ballMovie.Draw(target,drawing.spriteElapsedMs,center,bottom,
                scale*CurrentArt(character).base.standingHeight,body.bodyWidth,body.bodyHeight,drawing.flip))return;
        if(drawing.furnitureScene!=cat::furniture::Kind::None && presentation &&
            presentation->furnitureMovie.Draw(target,drawing.furnitureElapsedMs,center,bottom,
                scale*CurrentArt(character).base.standingHeight,body.bodyWidth,body.bodyHeight))return;
        DrawStyledAnimationDirect(target,drawing,center,bottom,scale,character,outfit,body,
            blendFrom,blendTo,canvasWidth,canvasHeight);
    };
    const auto direct=[&](Graphics& target,const cat::animation::Pose& drawing) {
        // A mirrored odd-eyed cat is drawn on its own layer first, so that its
        // irises can trade hue before anything else shares the canvas.
        const auto* film=character==cat::Character::OddEye&&drawing.flip?CareSpriteFor(drawing,character):nullptr;
        const bool mirrored=character==cat::Character::OddEye&&drawing.flip&&
            drawing.furnitureScene==cat::furniture::Kind::None&&
            !(film&&film->layout->clip==cat::sprite_sequence::Clip::Box);
        if(!mirrored||((oddEyeLayer.width!=canvasWidth||oddEyeLayer.height!=canvasHeight)&&
                !oddEyeLayer.Create(canvasWidth,canvasHeight))) {plain(target,drawing);return;}
        {
            Graphics layer(oddEyeLayer.image.get());
            layer.SetCompositingMode(CompositingModeSourceCopy);layer.Clear(Color(0,0,0,0));
            layer.SetCompositingMode(CompositingModeSourceOver);
            layer.SetCompositingQuality(target.GetCompositingQuality());
            layer.SetInterpolationMode(target.GetInterpolationMode());layer.SetSmoothingMode(target.GetSmoothingMode());
            layer.SetPixelOffsetMode(target.GetPixelOffsetMode());
            plain(layer,drawing);layer.Flush(FlushIntentionSync);
        }
        cat::odd_eyes::Trade(reinterpret_cast<std::uint32_t*>(oddEyeLayer.pixels),canvasWidth,canvasHeight,canvasWidth,oddEyeWork);
        target.DrawImage(oddEyeLayer.image.get(),Rect(0,0,canvasWidth,canvasHeight),0,0,canvasWidth,canvasHeight,UnitPixel);
    };
    if(cat::CharacterAvailable(character) && !g.careSprites.empty()) {
        if(pose.blendFrame>=0 && pose.blend>=.5)pose.frame=pose.blendFrame;
        pose.blendFrame=-1;pose.blend=0;
    }
    if(!presentation) {direct(graphics,pose);return;}
    auto& state=*presentation;
    const auto* authored=CareSpriteFor(pose,character);
    const bool scene=pose.furnitureScene!=cat::furniture::Kind::None||pose.ballPounce;
    using Clip=cat::sprite_sequence::Clip;
    const auto calm=[](Clip clip) {return clip==Clip::Groom||clip==Clip::Sleep||clip==Clip::Eat||
        clip==Clip::Treat||clip==Clip::Fish||clip==Clip::Knead||clip==Clip::ToyPlay||clip==Clip::FlyHunt||
        clip==Clip::Brake||clip==Clip::Slide||clip==Clip::Stumble||clip==Clip::Settle||
        clip==Clip::TailChase||clip==Clip::Roll||cat::animation::IsIdleGestureClip(clip);};
    const bool hasCalm=std::any_of(g.careSprites.begin(),g.careSprites.end(),[&](const auto& sprite) {
        return sprite->layout->character==cat::sprite_assets::AuthoredCharacter(static_cast<unsigned>(character))&&calm(sprite->layout->clip);
    });
    if(!hasCalm) {state.Reset();direct(graphics,pose);return;}
    const bool supportedHang=!authored&&pose.frame==26&&pose.bellyRig;
    const bool fixed=(pose.groundContact||supportedHang)&&!pose.jointWalk&&!pose.walkingRig&&!pose.originalWalk&&
        (!pose.bellyRig||supportedHang)&&!pose.centerPivot&&pose.x==0&&pose.lift==0&&pose.angle==0&&
        pose.scaleX==1&&pose.scaleY==1&&pose.blendFrame<0;
    // A stopped source turn may join anticipation or the already-completed
    // landing recovery. Flight, impact, planted paw contacts and moving gait
    // keep their exact source drawing and physical clock.
    const bool groundTurn=authored&&authored->layout->clip==Clip::Walk&&!pose.spriteTimed;
    const bool jumpBoundary=authored&&authored->layout->clip==Clip::Jump&&pose.spriteOptions.grounded&&
        (pose.spriteOptions.jump==cat::sprite_sequence::JumpPhase::Crouch||
         (pose.spriteOptions.jump==cat::sprite_sequence::JumpPhase::Landing&&
          pose.spriteOptions.contactElapsedMs+cat::care_presentation::Transition::DurationMs>=
              cat::sprite_sequence::Duration(authored->layout->program,authored->layout->program.outro)));
    const bool pawBoundary=authored&&(pose.spriteTimed||pose.spriteClip==Clip::BallPlay)&&
        (authored->layout->clip==Clip::Punch||authored->layout->clip==Clip::Reach||authored->layout->clip==Clip::BallPlay)&&
        (pose.spriteElapsedMs<=300||pose.spriteElapsedMs+500>=cat::sprite_sequence::ProgramDuration(authored->layout->program));
    const bool eligible=fixed&&(scene|| (authored?(calm(authored->layout->clip)||groundTurn||jumpBoundary||pawBoundary):pose.frame>=4&&pose.frame<cat::animation::kSpriteCount))&&
        pose.joints.pawReachX==0&&pose.joints.pawReachY==0&&pose.joints.pawAnchorX==0&&!cat::cursor_rig::Active(pose.cursorReach);
    if(!eligible) {
        state.Reset();direct(graphics,pose);
        // Preserve the exact last gallop drawing for a possible stop next
        // frame. The gait itself is still displayed directly, with no blend.
        if(authored&&authored->layout->clip==Clip::Run) {
            const bool sized=state.previous.image&&state.previous.width==canvasWidth&&state.previous.height==canvasHeight&&
                state.from.image&&state.target.image;
            if(!sized&&(!state.previous.Create(canvasWidth,canvasHeight)||!state.from.Create(canvasWidth,canvasHeight)||
                !state.target.Create(canvasWidth,canvasHeight)))return;
            Graphics history(state.previous.image.get());history.SetCompositingMode(CompositingModeSourceCopy);
            history.Clear(Color(0,0,0,0));history.SetCompositingMode(CompositingModeSourceOver);
            history.SetInterpolationMode(graphics.GetInterpolationMode());history.SetSmoothingMode(graphics.GetSmoothingMode());
            history.SetPixelOffsetMode(graphics.GetPixelOffsetMode());direct(history,pose);history.Flush(FlushIntentionSync);
            cat::care_presentation::Tag tag;tag.representation=1+static_cast<unsigned>(Clip::Run);
            tag.identity=static_cast<unsigned>(character);tag.generation=generation;tag.action=pose.presentationSerial;
            tag.eligible=tag.authored=true;tag.flip=pose.flip;state.transition.Update(tag,ticks,paused);
            state.lastRepresentation=tag.representation;state.center=center;state.bottom=bottom;state.scale=scale;
            state.bodyWidth=body.bodyWidth;state.bodyHeight=body.bodyHeight;state.geometry=true;
        }
        return;
    }
    const bool changed=!state.previous.image||!state.from.image||!state.target.image||
        state.previous.width!=canvasWidth||state.previous.height!=canvasHeight;
    if(changed && (!state.previous.Create(canvasWidth,canvasHeight)||!state.from.Create(canvasWidth,canvasHeight)||
            !state.target.Create(canvasWidth,canvasHeight))) {state.Reset();direct(graphics,pose);return;}
    const bool reshaped=state.geometry&&(std::abs(state.scale-scale)>.01||
        std::abs(state.bodyWidth-body.bodyWidth)>.015||std::abs(state.bodyHeight-body.bodyHeight)>.015);
    const float dx=float(center-state.center),dy=float(bottom-state.bottom);
    const bool translated=!changed&&!reshaped&&state.geometry&&(std::abs(dx)>.5||std::abs(dy)>.5)&&
        std::abs(dx)<48&&std::abs(dy)<48;
    const std::size_t bytes=static_cast<std::size_t>(canvasWidth)*canvasHeight*4;
    if(translated) {
        // A meal's lower prop safety inset moves the local floor and window
        // together. Register history to that floor instead of cancelling the
        // boundary. The actor's world position must not jump with the canvas.
        for(auto* buffer:{&state.previous,&state.from}) {
            std::memcpy(state.target.pixels,buffer->pixels,bytes);
            cat::raster_transition::RegisteredMorph::Translate(state.target.pixels,buffer->pixels,
                canvasWidth,canvasHeight,dx,dy);
        }
    } else if(changed||reshaped||(state.geometry&&(std::abs(dx)>.5||std::abs(dy)>.5)))state.transition.Reset();
    state.center=center;state.bottom=bottom;state.scale=scale;state.bodyWidth=body.bodyWidth;state.bodyHeight=body.bodyHeight;state.geometry=true;
    cat::care_presentation::Tag tag;
    tag.representation=pose.ballPounce?2100:scene?2000+static_cast<unsigned>(pose.furnitureScene):authored?1+static_cast<unsigned>(authored->layout->clip):1000+static_cast<unsigned>(pose.frame);
    tag.action=pose.presentationSerial;
    tag.identity=static_cast<unsigned>(character);tag.generation=generation;tag.eligible=true;
    tag.authored=scene||authored!=nullptr;tag.flip=pose.flip;tag.neutralBridge=false;
    const bool fromRun=state.lastRepresentation==1+static_cast<unsigned>(Clip::Run);
    const bool stopBoundary=authored&&(authored->layout->clip==Clip::Brake||authored->layout->clip==Clip::Slide||
        authored->layout->clip==Clip::Stumble);
    if(fromRun&&!stopBoundary)state.transition.Reset();
    const auto plan=state.transition.Update(tag,ticks,paused);
    if(plan.capture)state.sceneBlend=scene||state.lastRepresentation>=2000;
    if(plan.capture)state.targetOnly=jumpBoundary||state.lastRepresentation==1+static_cast<unsigned>(Clip::Jump)||
        !authored||state.lastRepresentation>=1000||(fromRun&&stopBoundary);
    state.lastRepresentation=tag.representation;
    if(plan.capture)std::memcpy(state.from.pixels,state.previous.pixels,bytes);
    auto drawing=pose;
    if(plan.bridge) {
        drawing.fishMeal=false;drawing.spriteClip=Clip::Sleep;drawing.spriteFrame=0;drawing.spriteTimed=false;
        cat::animation::UseAuthoredSprite(drawing);
    }
    {
        Graphics target(state.target.image.get());
        target.SetCompositingMode(CompositingModeSourceCopy);target.Clear(Color(0,0,0,0));
        target.SetCompositingMode(CompositingModeSourceOver);
        target.SetInterpolationMode(InterpolationModeHighQualityBicubic);target.SetSmoothingMode(SmoothingModeAntiAlias);
        target.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        direct(target,drawing);target.Flush(FlushIntentionSync);
    }
    if(!state.sceneBlend&&(plan.capture||(translated&&plan.blend)))state.morph.Prepare(state.from.pixels,state.target.pixels,canvasWidth,canvasHeight);
    if(plan.blend) {
        if(state.sceneBlend) {
            for(std::size_t i=0;i<bytes;++i)state.previous.pixels[i]=static_cast<BYTE>(
                state.from.pixels[i]*(1-plan.weight)+state.target.pixels[i]*plan.weight+.5);
        } else {
        // One cat is drawn at every instant. Two drawings are mixed only
        // when they register closely; a larger change bends the new drawing
        // alone, and a change of stance shows it whole and unbent.
        using Morph=cat::raster_transition::RegisteredMorph;
        const float mismatch=state.morph.Mismatch();
        const bool rendered=mismatch>Morph::Unregistered?
            state.morph.RenderRigid(state.from.pixels,state.target.pixels,state.previous.pixels,canvasWidth,canvasHeight,plan.weight):
            state.targetOnly||mismatch>Morph::Soft?
            state.morph.RenderTarget(state.from.pixels,state.target.pixels,state.previous.pixels,canvasWidth,canvasHeight,plan.weight):
            state.morph.Render(state.from.pixels,state.target.pixels,state.previous.pixels,canvasWidth,canvasHeight,plan.weight);
        if(!rendered)
            std::memcpy(state.previous.pixels,state.target.pixels,bytes);
        }
    }
    else std::memcpy(state.previous.pixels,state.target.pixels,bytes);
    graphics.DrawImage(state.previous.image.get(),Rect(0,0,canvasWidth,canvasHeight),0,0,canvasWidth,canvasHeight,UnitPixel);
}

void DrawAnimatedPet(Graphics& graphics, const cat::animation::Pose& pose, REAL center, REAL bottom, REAL scale,
                     CarePresentationRenderer* presentation=nullptr,std::uint64_t ticks=0) {
    DrawStyledAnimation(graphics, pose, center, bottom, scale, g.preferences.character, g.preferences.outfit,
        cat::appearance::VisualModifiers(g.nutrition,g.preferences.character), g.blendFrom, g.blendTo, g.surface.width, g.surface.height,
        presentation,ticks,0,g.menuOpen||g.dragging);
}
void DrawPetStyle(Graphics& graphics, cat::Character character, cat::Outfit outfit,
                  const cat::animation::Pose& pose, const cat::nutrition::Visual& body,
                  REAL center, REAL bottom, REAL desiredHeight,CarePresentationRenderer* presentation=nullptr,
                  std::uint64_t ticks=0,std::uint64_t generation=0,bool paused=false) {
    auto& from=g.styleBlendFrom; auto& to=g.styleBlendTo;
    RectF bounds; graphics.GetVisibleClipBounds(&bounds);
    const int width=std::max(1,static_cast<int>(std::ceil(bounds.X+bounds.Width)));
    const int height=std::max(1,static_cast<int>(std::ceil(bounds.Y+bounds.Height)));
    if ((!cat::CharacterAvailable(character) || g.careSprites.empty()) &&
            (from.width!=width || from.height!=height)) { from.Create(width,height); to.Create(width,height); }
    const REAL scale=desiredHeight/std::max(1,CurrentArt(character).base.standingHeight);
    DrawStyledAnimation(graphics,pose,center,bottom,scale,character,outfit,body,from,to,width,height,
        presentation,ticks,generation,paused);
}

bool DrawAuthoredBoxProp(Graphics& graphics,REAL localX,REAL ground,bool foreground=false) {
    if(g.toy!=ToyKind::Box || g.smallBoxEvent || !cat::CharacterAvailable(g.preferences.character) ||
            g.careSprites.empty() || !g.authoredBoxProp.image)return false;
    const auto& source=g.authoredBoxProp.frames[0];
    const auto visual=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
    const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
    const REAL width=static_cast<REAL>(105*g.dpiScale*growth*visual.bodyWidth);
    const REAL height=static_cast<REAL>(47*g.dpiScale*growth*visual.bodyHeight);
    const int cut=foreground?static_cast<int>(source.Height*.45):0;
    const REAL fraction=static_cast<REAL>(source.Height-cut)/source.Height;
    ImageAttributes attributes;attributes.SetWrapMode(WrapModeClamp,Color(0,0,0,0));
    return graphics.DrawImage(g.authoredBoxProp.image.get(),
        RectF(localX-width/2,ground-height*fraction,width,height*fraction),
        source.X,source.Y+cut,source.Width,source.Height-cut,UnitPixel,&attributes)==Ok;
}

void DrawToyBall(Graphics& graphics,REAL localX,REAL ground,REAL unit,const cat::toy::BallPose& ballPose) {
    const REAL lift=static_cast<REAL>(ballPose.lift*unit);
    SolidBrush shadow(Color(55,50,45,40));graphics.FillEllipse(&shadow,localX-13*unit,ground-4*unit,26*unit,4*unit);
    const auto saved=graphics.Save();graphics.TranslateTransform(localX,ground-12*unit-lift);
    graphics.RotateTransform(static_cast<REAL>(-ballPose.angle*180/cat::animation::kPi));
    SolidBrush ball(Color(255,236,111,76));Pen seam(Color(220,159,68,46),1.2f*unit);
    graphics.FillEllipse(&ball,-12*unit,-12*unit,24*unit,24*unit);
    graphics.DrawArc(&seam,-9*unit,-9*unit,18*unit,18*unit,210,145);graphics.Restore(saved);
    SolidBrush shine(Color(170,255,255,255));graphics.FillEllipse(&shine,localX-6*unit,ground-20*unit-lift,5*unit,5*unit);
}

void DrawToyBackground(Graphics& graphics, REAL localX, REAL ground, ULONGLONG ticks) {
    if (g.toy == ToyKind::None) return;
    const REAL u = static_cast<REAL>(g.dpiScale);
    if(DrawAuthoredBoxProp(graphics,localX,ground))return;
    (void)ticks;
    if (g.toy == ToyKind::Ball) {
        const auto ball=g.toyBall.RenderPose();
        localX+=static_cast<REAL>((ball.x-g.toyBall.x)*u);
        DrawToyBall(graphics,localX,ground,u,ball);
    } else if (g.toy == ToyKind::Box) {
        const REAL u = static_cast<REAL>(g.dpiScale * (g.smallBoxEvent ? .65 : 1.0) * std::max(1.35, 1.55 * cat::GrowthScale(g.pet.bornUtc, UtcNow()) * cat::appearance::VisualModifiers(g.nutrition,g.preferences.character).bodyWidth));
        SolidBrush back(Color(235, 188, 137, 82)); Pen edge(Color(220, 126, 82, 48), 1.3f*u);
        RectF box(localX-39*u, ground-48*u, 78*u, 48*u);
        graphics.FillRectangle(&back, box); graphics.DrawRectangle(&edge, box);
        PointF flapL[3]={{localX-39*u,ground-48*u},{localX-15*u,ground-62*u},{localX,ground-48*u}};
        PointF flapR[3]={{localX,ground-48*u},{localX+17*u,ground-62*u},{localX+39*u,ground-48*u}};
        SolidBrush flap(Color(230, 208, 157, 96)); graphics.FillPolygon(&flap,flapL,3); graphics.FillPolygon(&flap,flapR,3);
        SolidBrush inside(Color(255, 102, 71, 44)); graphics.FillEllipse(&inside,localX-32*u,ground-51*u,64*u,13*u);
    } else if (g.toy == ToyKind::PaperBag) {
        const REAL s = static_cast<REAL>(g.dpiScale * std::max(1.0, 1.16 * cat::GrowthScale(g.pet.bornUtc, UtcNow())));
        SolidBrush paper(Color(255, 190, 151, 105)), fold(Color(255, 158, 120, 79)), inside(Color(255, 91, 68, 47));
        Pen crease(Color(220, 130, 95, 61), 1.2f*s);
        PointF bag[4]={{localX-40*s,ground},{localX-46*s,ground-77*s},{localX+42*s,ground-77*s},{localX+38*s,ground}};
        graphics.FillPolygon(&paper,bag,4); graphics.DrawPolygon(&crease,bag,4);
        graphics.FillEllipse(&inside,localX-43*s,ground-84*s,86*s,16*s);
        PointF side[3]={{localX+26*s,ground},{localX+42*s,ground-77*s},{localX+38*s,ground}};
        graphics.FillPolygon(&fold,side,3);
        graphics.DrawLine(&crease,localX-29*s,ground-69*s,localX-24*s,ground-8*s);
    } else if (g.toy == ToyKind::Catnip) {
        SolidBrush cloth(Color(255, 197, 207, 146)), leaf(Color(255, 72, 139, 77)), light(Color(255, 117, 174, 95));
        Pen stem(Color(220, 65, 110, 58), 1.3f*u);
        graphics.FillEllipse(&cloth,localX-32*u,ground-8*u,64*u,8*u);
        for (int index=0; index<5; ++index) {
            const REAL x=localX+(index-2)*9*u, y=ground-(7+(index%2)*5)*u;
            graphics.DrawLine(&stem,x-5*u,y+3*u,x+6*u,y-5*u);
            graphics.FillEllipse(index%2 ? &leaf : &light,x-7*u,y-7*u,11*u,6*u);
            graphics.FillEllipse(&leaf,x,y-12*u,9*u,6*u);
        }
    } else if (g.toy == ToyKind::FishingRod) {
        Pen rod(Color(255, 105, 78, 63), 4*u), line(Color(200, 105, 111, 121), .9f*u);
        const bool pinned=g.toyEngaged&&g.toySession.phase==cat::toy::Phase::Interact&&
            g.motion==Motion::ToyPaw&&!g.waitingForStop&&g.physics.CurrentPose().grounded;
        REAL featherX=localX+static_cast<REAL>(g.toyLure.offset)*u;
        REAL featherY=ground-(3+static_cast<REAL>(std::abs(g.toyLure.offset))*.12f)*u;
        bool sourceFeather=false;
        if(pinned) {
            if(const auto* asset=LoadedCareSprite(cat::sprite_sequence::Clip::ToyPlay,g.preferences.character)) {
                cat::sprite_sequence::Options options;options.sheetFrames=asset->layout->frameCount;
                const auto frame=cat::sprite_sequence::SampleProgram(cat::sprite_sequence::Clip::ToyPlay,
                    asset->layout->program,static_cast<std::uint64_t>(g.toySession.elapsedMs),options).frame;
                const auto point=cat::video_actions::ToyProp(static_cast<unsigned>(g.preferences.character),frame);
                sourceFeather=cat::video_actions::ToyPropVisible(static_cast<unsigned>(g.preferences.character),frame);
                const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
                const auto growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
                featherX=localX+static_cast<REAL>((g.centerX-g.toyX)/g.dpiScale+point.x*growth*body.bodyWidth)*u;
                featherY=ground-static_cast<REAL>(point.y*growth*body.bodyHeight)*u;
            }
        }
        graphics.DrawLine(&rod,localX+49*u,ground-2*u,localX+34*u,ground-145*u);
        graphics.DrawLine(&line,localX+34*u,ground-145*u,featherX,featherY-6*u);
        SolidBrush base(Color(255, 138, 117, 99)); graphics.FillEllipse(&base,localX+34*u,ground-7*u,30*u,7*u);
        if(pinned&&sourceFeather)return;
        SolidBrush feather(g.preferences.character==cat::Character::Tuxedo?Color(255,152,113,84):Color(255,216,207,184));
        SolidBrush light(Color(255,233,224,201));Pen quill(Color(255,126,105,84),.8f*u);
        graphics.FillEllipse(&feather,featherX-14*u,featherY-3*u,22*u,6*u);
        graphics.FillEllipse(&light,featherX-2*u,featherY-2*u,15*u,4*u);
        graphics.DrawLine(&quill,featherX-16*u,featherY+u,featherX+14*u,featherY-u);
    } else if (g.toy == ToyKind::Cushion) {
        const REAL s=static_cast<REAL>(g.dpiScale * std::max(.95, cat::GrowthScale(g.pet.bornUtc,UtcNow())));
        SolidBrush edge(Color(255, 135, 151, 190)), top(Color(255, 178, 192, 222));
        Pen seam(Color(220, 111, 129, 171), 1.0f*s);
        graphics.FillEllipse(&edge,localX-64*s,ground-11*s,128*s,11*s);
        graphics.FillEllipse(&top,localX-62*s,ground-12*s,124*s,9*s);
        graphics.DrawEllipse(&seam,localX-57*s,ground-10*s,114*s,6*s);
    }
}

void DrawToyForeground(Graphics& graphics, REAL localX, REAL ground) {
    if(g.toy==ToyKind::Box && g.authoredBoxVisible)return;
    const bool smallBox=g.smallBoxEvent && g.toy==ToyKind::Box && g.motion==Motion::BoxSit;
    if ((!g.toyEngaged && !smallBox) || g.perch.active || g.perch.transitioning || !g.physics.CurrentPose().grounded) return;
    const auto phase=g.toySession.phase;
    const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
    if (std::abs(g.toyX-g.centerX)>60*g.dpiScale*growth ||
            (!smallBox && (phase==cat::toy::Phase::Discover || phase==cat::toy::Phase::Approach || phase==cat::toy::Phase::Inspect))) return;
    if(DrawAuthoredBoxProp(graphics,localX,ground,true))return;
    if (g.toy == ToyKind::PaperBag) {
        const REAL u=static_cast<REAL>(g.dpiScale*std::max(1.0,1.16*growth));
        SolidBrush front(Color(255, 201, 163, 118)); Pen edge(Color(230, 131, 95, 60),1.1f*u);
        RectF panel(localX-39*u,ground-49*u,78*u,50*u);
        graphics.FillRectangle(&front,panel); graphics.DrawRectangle(&edge,panel);
        graphics.DrawLine(&edge,localX-30*u,ground-42*u,localX+29*u,ground-39*u);
        graphics.DrawLine(&edge,localX+25*u,ground-40*u,localX+21*u,ground-3*u);
        return;
    }
    if (g.toy == ToyKind::Cushion) {
        const REAL u=static_cast<REAL>(g.dpiScale*std::max(.95,growth));
        SolidBrush front(Color(255, 135, 151, 190));
        graphics.FillEllipse(&front,localX-63*u,ground-3*u,126*u,4*u);
        return;
    }
    if (g.toy != ToyKind::Box) return;
    const REAL u = static_cast<REAL>(g.dpiScale * (smallBox ? .65 : 1.0) * std::max(1.35, 1.55 * cat::GrowthScale(g.pet.bornUtc, UtcNow()) * cat::appearance::VisualModifiers(g.nutrition,g.preferences.character).bodyWidth));
    SolidBrush front(Color(248, 201, 146, 87)); Pen edge(Color(230, 126, 82, 48), 1.3f*u);
    RectF panel(localX-40*u, ground-29*u, 80*u, 30*u);
    graphics.FillRectangle(&front,panel); graphics.DrawRectangle(&edge,panel);
    Pen tape(Color(180, 230, 203, 145), 4*u); graphics.DrawLine(&tape,localX,ground-28*u,localX,ground-1*u);
}

// Toys have their own click-through desktop layer, so walking away cannot
// clip them to the pet's 320-pixel drawing surface. They remain on the floor.
void RenderToy() {
    if (g.hidden || g.toy == ToyKind::None || (g.authoredBoxVisible && g.toy==ToyKind::Box)) {
        if (g.toyWindow) ShowWindow(g.toyWindow, SW_HIDE);
        return;
    }
    if (!g.toyWindow) {
        WNDCLASSEXW wc{}; wc.cbSize = sizeof(wc); wc.lpfnWndProc = DefWindowProcW;
        wc.hInstance = g.instance; wc.lpszClassName = L"YeopjariCat.Toy.v1";
        RegisterClassExW(&wc);
        g.toyWindow = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
            WS_EX_TOPMOST | WS_EX_NOACTIVATE, wc.lpszClassName, L"", WS_POPUP,
            0, 0, 1, 1, nullptr, nullptr, g.instance, nullptr);
    }
    if (!g.toyWindow) return;
    const int width = static_cast<int>(std::ceil(280 * g.dpiScale));
    const int height = static_cast<int>(std::ceil(200 * g.dpiScale));
    if ((g.toySurface.width != width || g.toySurface.height != height) && !g.toySurface.Create(width, height)) return;
    Graphics graphics(g.toySurface.image.get());
    graphics.SetCompositingMode(CompositingModeSourceCopy); graphics.Clear(Color(0,0,0,0));
    graphics.SetCompositingMode(CompositingModeSourceOver);
    graphics.SetSmoothingMode(SmoothingModeAntiAlias);
    DrawToyBackground(graphics, width / 2.0f, static_cast<REAL>(height - 1), GetTickCount64());
    graphics.Flush(FlushIntentionSync);
    POINT position{static_cast<LONG>(std::lround(g.toyX - width / 2.0)), g.work.bottom - height};
    SIZE size{width, height}; POINT origin{};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    HDC screen = GetDC(nullptr);
    UpdateLayeredWindow(g.toyWindow, screen, &position, &size, g.toySurface.dc, &origin, 0, &blend, ULW_ALPHA);
    ReleaseDC(nullptr, screen);
    SetWindowPos(g.toyWindow, g.window, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

// The companion ball has a fixed desktop coordinate system and its own
// click-through surface. It cannot clip or move with the actor's small window.
void RenderCompanionBall(const cat::companion::Snapshot& snapshot) {
    if(g.hidden||!snapshot.enabled||!snapshot.ballVisible) {
        if(g.companionBallWindow)ShowWindow(g.companionBallWindow,SW_HIDE);return;
    }
    if(!g.companionBallWindow) {
        WNDCLASSEXW wc{};wc.cbSize=sizeof(wc);wc.lpfnWndProc=DefWindowProcW;
        wc.hInstance=g.instance;wc.lpszClassName=L"YeopjariCat.CompanionBall.v1";RegisterClassExW(&wc);
        g.companionBallWindow=CreateWindowExW(WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_TOOLWINDOW|WS_EX_TOPMOST|WS_EX_NOACTIVATE,
            wc.lpszClassName,L"",WS_POPUP,0,0,1,1,nullptr,nullptr,g.instance,nullptr);
    }
    if(!g.companionBallWindow)return;
    const int width=int(std::ceil(96*g.dpiScale));
    const int height=int(std::ceil(std::max(200.,snapshot.ball.lift+32)*g.dpiScale));
    auto& surface=g.companionBallSurface;
    if((surface.width!=width||surface.height!=height)&&!surface.Create(width,height))return;
    Graphics graphics(surface.image.get());graphics.SetCompositingMode(CompositingModeSourceCopy);graphics.Clear(Color(0,0,0,0));
    graphics.SetCompositingMode(CompositingModeSourceOver);graphics.SetSmoothingMode(SmoothingModeAntiAlias);
    // The window follows the ball horizontally; its floor and shadow stay
    // registered to the desktop. Extra height contains an unusually high bounce.
    DrawToyBall(graphics,width/2.f,REAL(height-1),REAL(g.dpiScale),snapshot.ball);graphics.Flush(FlushIntentionSync);
    POINT position{LONG(std::lround(g.work.left+snapshot.ball.x*g.dpiScale-width/2.)),
        LONG(g.work.bottom-height)};
    SIZE size{width,height};POINT origin{};BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};HDC screen=GetDC(nullptr);
    UpdateLayeredWindow(g.companionBallWindow,screen,&position,&size,surface.dc,&origin,0,&blend,ULW_ALPHA);ReleaseDC(nullptr,screen);
    SetWindowPos(g.companionBallWindow,g.window,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_SHOWWINDOW);
}

// Shared by the desktop renderer and native video captures. State gates,
// landing/contact selection, authored transitions and final pose cannot drift.
cat::animation::Pose PrimaryDisplayedPose(ULONGLONG ticks,const cat::physics::Pose& physical) {
    const auto actionElapsed = ticks >= g.motionStart ? ticks - g.motionStart : 0;
    const Motion displayed = g.runningJump.active&&g.jumpPending&&PrimaryVideoGroundArt()?g.motion:cat::motion::DisplayedMotion(g.motion,g.walkingMotion,
        physical.grounded,g.waitingForStop,WalkingVelocity(physical));
    auto pose = cat::animation::Evaluate(displayed, actionElapsed, ticks, g.facing, g.gait);
    if(g.glance && displayed==Motion::Watch && pose.spriteClip==cat::sprite_sequence::Clip::Watch) {
        pose.spriteClip=cat::sprite_sequence::Clip::None;pose.spriteTimed=false;
    }
    // A loaf rests for as long as the behaviour asked, then plays its exit.
    if(pose.spriteTimed && (displayed==Motion::Eat || displayed==Motion::Treat || displayed==Motion::Punch ||
            displayed==Motion::Loaf))
        pose.spriteOptions.durationMs=g.nextDecision>=g.motionStart?g.nextDecision-g.motionStart:0;
    const bool authoredSleep=LoadedCareSprite(cat::sprite_sequence::Clip::Sleep,g.preferences.character)!=nullptr;
    if(displayed==Motion::Sleep) pose=cat::animation::EvaluateSleep(g.sleepVariant,actionElapsed,ticks,g.facing,g.perch.active&&!authoredSleep);
    if (displayed == Motion::Jump || displayed == Motion::Pounce) pose.lift = 0;
    if (physical.hanging) {
        pose=cat::animation::Evaluate(Motion::Hang,actionElapsed,ticks,g.facing,g.gait);
        pose.groundContact=false;
    } else if (!physical.grounded) {
        // Box2D owns height and landing time. Art follows the actual vertical
        // velocity, so changing weight or interrupting a jump cannot desync it.
        pose = cat::animation::AirbornePose(physical.velocityY, g.facing);
    } else if ((g.perch.preparing || g.jumpPending || g.waitingForStop) &&
            (displayed==Motion::Jump || displayed==Motion::Pounce)) {
        pose=cat::animation::JumpPreparationPose(actionElapsed,g.facing,displayed==Motion::Pounce);
    } else if (!g.perch.preparing && !g.waitingForStop && (g.jumpLaunched || !g.jumpPending) &&
            (displayed == Motion::Jump || displayed == Motion::Pounce)) {
        pose = cat::animation::LandingPose(g.landedAt && ticks>=g.landedAt ? ticks-g.landedAt : 280,
            g.landingStrength,g.facing);
    }
    if(physical.grounded && !g.jumpPending && !g.perch.preparing && g.landedAt && ticks>=g.landedAt &&
            (displayed==Motion::Jump || displayed==Motion::Pounce || displayed==Motion::Watch)) {
        if(const auto* jump=LoadedCareSprite(cat::sprite_sequence::Clip::Jump,g.preferences.character)) {
            const auto contactElapsed=ticks-g.landedAt;
            if(contactElapsed<cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.outro)) {
                cat::sprite_sequence::Options options;
                options.jump=cat::sprite_sequence::JumpPhase::Landing;options.contactElapsedMs=contactElapsed;
                cat::animation::AttachSprite(pose,cat::sprite_sequence::Clip::Jump,0,options);
            }
        }
    }
    if (!pose.bellyRig && pose.frame==4 && physical.grounded && g.landedAt && ticks>=g.landedAt) {
        pose.joints.crouch=std::max(pose.joints.crouch,
            cat::animation::LandingPose(ticks-g.landedAt,g.landingStrength,g.facing).joints.crouch);
    }
    if(displayed==Motion::Groom && physical.grounded && !g.waitingForStop) {
        pose=cat::cursor::GroomPose(actionElapsed,g.facing,
            g.nextDecision>=g.motionStart?g.nextDecision-g.motionStart:0);
        if(const auto* groom=LoadedCareSprite(cat::sprite_sequence::Clip::Groom,g.preferences.character))
            if(std::string_view(groom->layout->sourcePath).find("assets/video-actions/")==0)
                cat::animation::AttachSprite(pose,cat::sprite_sequence::Clip::Groom,actionElapsed);
    }
    const bool cursorAttack = ApplyCursorAttackPose(pose,ticks,physical);
    if(!cursorAttack)ApplyBallToyPose(pose,ticks,physical);
    if(displayed==Motion::Stretch && g.wakingFromSleep && g.sleepVariant==0 && physical.grounded &&
            (!physical.onPlatform || authoredSleep) && !g.waitingForStop &&
            !cursorAttack) {
        cat::sprite_sequence::Options sprite;sprite.sleep=cat::sprite_sequence::SleepStage::Waking;
        cat::animation::AttachSprite(pose,cat::sprite_sequence::Clip::Sleep,actionElapsed,sprite);
    }
    pose.fishMeal=displayed==Motion::Eat && g.fishMeal && physical.grounded && !cursorAttack;
    if(pose.fishMeal) {
        cat::sprite_sequence::Options sprite;
        sprite.durationMs=g.nextDecision>=g.motionStart?g.nextDecision-g.motionStart:0;
        cat::animation::AttachSprite(pose,cat::sprite_sequence::Clip::Fish,actionElapsed,sprite);
    }
    if(g.toy==ToyKind::Box && g.toyEngaged && physical.grounded && !physical.onPlatform &&
            !g.waitingForStop && !cursorAttack && std::abs(WalkingVelocity(physical))<=2 &&
            std::abs(g.centerX-g.toyX)<=4*g.dpiScale) {
        const auto phase=g.toySession.phase;
        if(phase==cat::toy::Phase::Interact || phase==cat::toy::Phase::Sleep || phase==cat::toy::Phase::BoxExit) {
            cat::sprite_sequence::Options options;
            if(phase==cat::toy::Phase::Sleep)options.stage=cat::sprite_sequence::Stage::Looping;
            if(phase==cat::toy::Phase::BoxExit)options.stage=cat::sprite_sequence::Stage::Exiting;
            cat::animation::AttachSprite(pose,cat::sprite_sequence::Clip::Box,
                static_cast<std::uint64_t>(std::max(0.0,g.toySession.elapsedMs)),options);
            if(phase==cat::toy::Phase::Sleep) {
                const auto* box=LoadedCareSprite(cat::sprite_sequence::Clip::Box,g.preferences.character);
                if(box && !box->layout->program.stepCount){pose.spriteFrame=7;pose.spriteTimed=false;}
            }
        }
    }
    cat::animation::ApplyAuthoredLocomotion(pose,displayed,g.gait,
        LoadedCareSprite(cat::animation::AuthoredLocomotionClip(g.gait),g.preferences.character)!=nullptr);
    if(pose.spriteClip==cat::sprite_sequence::Clip::Run&&pose.spriteTimed&&
            pose.spriteOptions.stage==cat::sprite_sequence::Stage::Automatic)
        pose.spriteOptions.cyclePhase=cat::video_actions::RunSourcePhase(static_cast<unsigned>(g.preferences.character),pose.spriteOptions.cyclePhase);
    // The final sheet's awake pose is the common neutral, not a different
    // legacy cat between every meal, grooming action and nap.
    if((displayed==Motion::Idle || displayed==Motion::Watch) && physical.grounded &&
            !cursorAttack && pose.spriteClip==cat::sprite_sequence::Clip::None &&
            LoadedCareSprite(cat::sprite_sequence::Clip::Sleep,g.preferences.character)) {
        pose.spriteClip=cat::sprite_sequence::Clip::Sleep;pose.spriteFrame=0;pose.spriteTimed=false;
    }
    const bool bridgeActive=g.groundArtBridge.Starting() || g.groundArtBridge.Stopping();
    const bool bridgeCompatible=pose.spriteClip==cat::sprite_sequence::Clip::None ||
        pose.spriteClip==cat::sprite_sequence::Clip::Sleep || pose.spriteClip==cat::sprite_sequence::Clip::Walk ||
        pose.spriteClip==cat::sprite_sequence::Clip::Run;
    if(const auto* walk=PrimaryVideoGroundArt();walk && physical.grounded && !cursorAttack && !EnvironmentBusy() &&
            (bridgeActive || bridgeCompatible) &&
            (cat::animation::Walking(g.motion) || g.motion==Motion::Idle || g.motion==Motion::Watch ||
             g.groundArtBridge.Stopping() ||
             ((PrimaryVideoSideMeal() || (g.jumpPending && (g.motion==Motion::Jump || g.motion==Motion::Pounce))) &&
                g.groundArtBridge.Starting()))) {
        const auto bridge=g.groundArtBridge.Sample(*walk);
        if(bridge.valid) {
            pose.spriteClip=cat::sprite_sequence::Clip::Walk;pose.spriteFrame=bridge.frame;pose.spriteTimed=false;
            pose.fishMeal=false;cat::animation::UseAuthoredSprite(pose);
        }
    }
    const auto* referenceSleep=LoadedCareSprite(cat::sprite_sequence::Clip::Sleep,g.preferences.character);
    cat::animation::ApplyReferenceSleepHold(pose,displayed,actionElapsed,physical.grounded,
        cat::animation::ReferenceSleepIntroMs(referenceSleep?&referenceSleep->layout->program:nullptr,
            referenceSleep?referenceSleep->layout->frameCount:0),
        !g.waitingForStop&&!g.groundArtBridge.Starting()&&!g.groundArtBridge.Stopping()&&!cursorAttack&&
            pose.spriteClip!=cat::sprite_sequence::Clip::Jump);
    cat::animation::ApplyReferenceNeutralHold(pose,displayed,physical.grounded,WalkingVelocity(physical),
        !g.waitingForStop&&g.groundArtBridge.Neutral()&&!g.jumpPending&&!cursorAttack&&!EnvironmentBusy()&&
            (!g.toyEngaged||g.toy==ToyKind::Ball)&&!g.approachingToy&&!g.approachingUser&&g.pendingCare<0,actionElapsed,IdleLook(ticks));
    using ActionClip=cat::sprite_sequence::Clip;
    if(!cursorAttack&&physical.grounded&&g.toyEngaged&&g.toy==ToyKind::FishingRod&&
            g.toySession.phase==cat::toy::Phase::Interact&&g.motion==Motion::ToyPaw&&!g.waitingForStop) {
        cat::animation::AttachSprite(pose,ActionClip::ToyPlay,static_cast<std::uint64_t>(g.toySession.elapsedMs));
        pose.flip=false; // The retained feather interaction is a frontal performance.
    }
    if(g.stopClip!=ActionClip::None&&ticks>=g.stopStarted&&ticks<g.stopUntil&&physical.grounded&&!cursorAttack) {
        cat::animation::AttachSprite(pose,g.stopClip,ticks-g.stopStarted);
        pose.flip=g.facing<0;
    }
    if(g.wallPhase==App::WallPhase::Climb&&ticks>=g.wallStarted) {
        cat::animation::AttachSprite(pose,ActionClip::Climb,ticks-g.wallStarted);
        pose.flip=false;pose.groundContact=physical.grounded;
    }
    if(g.flyActive&&g.flySerial==g.motionSerial&&physical.grounded&&!g.waitingForStop&&
            std::abs(WalkingVelocity(physical))<=2&&!cursorAttack) {
        cat::animation::AttachSprite(pose,ActionClip::FlyHunt,actionElapsed);
        pose.flip=g.flyFacing<0;
    }
    if(g.runningTurn.Active()&&physical.grounded) {
        cat::animation::AttachSprite(pose,ActionClip::RunningTurn,g.runningTurn.SpriteMs());
        pose.flip=g.runningTurn.From()<0;
    }
    if(KeyboardPlayActive()&&keyboardPlay.gaitTransition.Active()&&physical.grounded&&!g.runningTurn.Active()) {
        cat::sprite_sequence::Options options;
        options.stage=keyboardPlay.gaitTransition.ToRun()?cat::sprite_sequence::Stage::Entering:cat::sprite_sequence::Stage::Exiting;
        cat::animation::AttachSprite(pose,ActionClip::Run,keyboardPlay.gaitTransition.Elapsed(ticks),options);
        pose.flip=g.facing<0;
    }
    const auto* authored=CareSpriteFor(pose,g.preferences.character);
    g.authoredBoxVisible=authored && authored->layout->clip==cat::sprite_sequence::Clip::Box;
    if(authored)cat::animation::UseAuthoredSprite(pose);
    if(!cursorAttack && pose.spriteClip==cat::sprite_sequence::Clip::Jump && PrimaryVideoGroundArt()) {
        pose.jumpRig=true;
        const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
        if(!physical.grounded) {
            pose.jumpControls=g.jumpPresentation.Flight(physical.velocityY,physical.lift,growth);
            pose.spriteOptions.flightProgress=g.jumpPresentation.SourceFlightProgress();
        }
        else if(pose.spriteOptions.jump==cat::sprite_sequence::JumpPhase::Landing)
            pose.jumpControls=g.jumpPresentation.Land(pose.spriteOptions.contactElapsedMs,g.landingStrength,physical.lift);
        else {
            const auto sourcePreparation=PrimaryTakeoffMs(displayed==Motion::Pounce);
            const auto preparation=g.runningJump.active?cat::running_jump::Plan::PreparationMs:sourcePreparation;
            if(g.runningJump.active&&pose.spriteTimed)
                pose.spriteElapsedMs=cat::jump_animation::PreparationSourceClock(actionElapsed,preparation,sourcePreparation);
            pose.jumpControls=g.jumpPresentation.Prepare(actionElapsed,preparation,physical.lift);
        }
    } else if(physical.grounded)g.jumpPresentation.Ground(physical.lift);
    pose = g.poseTransition.Apply(pose,ticks,g.motionSerial,
        static_cast<unsigned>(g.preferences.character), !cursorAttack,g.motionStart);
    pose.presentationSerial=g.motionSerial;
    cat::animation::AttachFurniture(pose,g.furniture);
    return pose;
}

void RenderFrame(ULONGLONG ticks,bool withPresentation,bool submitWindow=true) {
    if (!g.window || !g.surface.image || g.hidden) return;
    const bool wide=g.furniture.Owned();
    const int width=static_cast<int>(std::round((wide?640:320)*g.dpiScale));
    const int height=static_cast<int>(std::round((wide?440:300)*g.dpiScale));
    if(g.surface.width!=width||g.surface.height!=height) {
        if(!g.surface.Create(width,height))return;
        g.blendFrom.Create(width,height);g.blendTo.Create(width,height);
    }
    const auto now = UtcNow();
    const REAL scale = static_cast<REAL>(110.0 * g.dpiScale * cat::GrowthScale(g.pet.bornUtc, now) / CurrentArt().base.standingHeight);
    const auto physical = g.physics.RenderPose();
    const auto pose=PrimaryDisplayedPose(ticks,physical);
    if(liveAuditRenderReceipt)*liveAuditRenderReceipt={pose,physical,ticks};
    const auto* authored=CareSpriteFor(pose,g.preferences.character);
    Graphics graphics(g.surface.image.get());
    graphics.SetCompositingMode(CompositingModeSourceCopy); graphics.Clear(Color(0, 0, 0, 0));
    graphics.SetCompositingMode(CompositingModeSourceOver); graphics.SetCompositingQuality(CompositingQualityHighQuality);
    graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic); graphics.SetSmoothingMode(SmoothingModeAntiAlias);
    graphics.SetPixelOffsetMode(PixelOffsetModeHighQuality); graphics.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    const LONG windowLeft = static_cast<LONG>(std::round(g.centerX - g.surface.width / 2.0));
    const REAL center = static_cast<REAL>(g.centerX - windowLeft);
    const double bodyScale = g.dpiScale * cat::GrowthScale(g.pet.bornUtc, now);
    auto placement = cat::render::BuildPlacement(g.work.bottom, g.surface.height,
        g.dpiScale, physical.lift, pose.lift, bodyScale);
    // Some props and airborne legs extend below the registered root. Reserve
    // transparent room below the registered root for props and airborne legs,
    // without lifting/resizing the cat to fit the image's bounding box.
    int bottomInset=0;
    if(authored) {
        bottomInset=cat::render::SpriteBottomSafetyInset(*authored->layout,110*bodyScale,
            cat::appearance::VisualModifiers(g.nutrition,g.preferences.character).bodyHeight);
        placement=cat::render::WithBottomSafetyInset(placement,bottomInset);
    }
    const REAL bottom = static_cast<REAL>(placement.localBottom);
    if (g.motion == Motion::Zoomies) {
        Pen trail(Color(100, 204, 171, 137), static_cast<REAL>(1.3 * g.dpiScale));
        for (int i = 0; i < 3; ++i) {
            const REAL x = static_cast<REAL>(center - g.direction * (48 + i * 7) * bodyScale);
            const REAL y = static_cast<REAL>(bottom - (18 + i * 7) * bodyScale);
            graphics.DrawLine(&trail, x, y, static_cast<REAL>(x - g.direction * 12 * bodyScale), y);
        }
    }
    const REAL toyLocalX = static_cast<REAL>(g.toyX - windowLeft);
    RenderToy();
    DrawAnimatedPet(graphics, pose, static_cast<REAL>(center + pose.x * bodyScale), bottom, scale,
        withPresentation?&PrimaryCarePresentation():nullptr,ticks);
    DrawToyForeground(graphics, toyLocalX, static_cast<REAL>(g.surface.height - 1-bottomInset));
    if (g.motion == Motion::Sleep) {
        Font font(L"Segoe UI", static_cast<REAL>(13 * g.dpiScale), FontStyleRegular, UnitPixel);
        SolidBrush text(Color(165, 140, 136, 150));
        const REAL rise = static_cast<REAL>((ticks % 2600) / 2600.0 * 13 * g.dpiScale);
        graphics.DrawString(L"z", -1, &font, PointF(center + 40 * g.dpiScale, bottom - 62 * g.dpiScale - rise), &text);
    }
    const bool updateBubble=CatUpdateBubbleVisible();
    if (updateBubble || (ticks < g.bubbleUntil && !g.bubble.empty())) {
        const auto* bubbleText=updateBubble?cat::update::kCatUpdateMessage:g.bubble.c_str();
        const bool twoLines = !updateBubble&&g.bubble.find(L'\n') != std::wstring::npos;
        Font font(L"Malgun Gothic", static_cast<REAL>(11 * g.dpiScale), FontStyleRegular, UnitPixel);
        // Grow the bubble to its text so longer lines are not cut off; the
        // bubble keeps its bottom edge at the same height above the cat.
        RectF measured{};
        graphics.MeasureString(bubbleText, -1, &font, PointF(0, 0), &measured);
        const REAL minimumWidth = static_cast<REAL>((KeyboardPlayActive()?236:132) * g.dpiScale);
        const REAL maximumWidth = static_cast<REAL>(g.surface.width) - static_cast<REAL>(8 * g.dpiScale);
        const REAL width = std::min(maximumWidth, std::max(minimumWidth, measured.Width + static_cast<REAL>(18 * g.dpiScale)));
        const REAL height = std::max(static_cast<REAL>((twoLines ? 44 : 28) * g.dpiScale), measured.Height + static_cast<REAL>(10 * g.dpiScale));
        const REAL x = std::clamp(center-width/2,static_cast<REAL>(g.work.left-windowLeft),
            static_cast<REAL>(g.work.right-windowLeft)-width), y = static_cast<REAL>(g.surface.height - bottomInset - 128 * g.dpiScale) - height;
        GraphicsPath bubble; RoundedRect(bubble, x, y, width, height, static_cast<REAL>(11 * g.dpiScale));
        SolidBrush fill(Color(239, 255, 250, 240)); Pen border(Color(210, 204, 181, 162), static_cast<REAL>(0.8 * g.dpiScale));
        graphics.FillPath(&fill, &bubble); graphics.DrawPath(&border, &bubble);
        SolidBrush text(Color(255, 110, 85, 68)); StringFormat format;
        format.SetAlignment(StringAlignmentCenter); format.SetLineAlignment(StringAlignmentCenter);
        graphics.DrawString(bubbleText, -1, &font, RectF(x, y, width, height), &format, &text);
    }
    graphics.Flush(FlushIntentionSync);
    if(!submitWindow)return;
    POINT destination{windowLeft, placement.windowTop};
    SIZE size{g.surface.width, g.surface.height}; POINT origin{};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, static_cast<BYTE>(std::lround(255*g.lifeCrossing.Opacity())), AC_SRC_ALPHA};
    HDC screen = GetDC(nullptr);
    UpdateLayeredWindow(g.window, screen, &destination, &size, g.surface.dc, &origin, 0, &blend, ULW_ALPHA);
    ReleaseDC(nullptr, screen);
}
void Render() {RenderFrame(g.frameEpoch?g.frameEpoch:GetTickCount64(),true);}
HICON CreateCatIcon() {
    Surface icon; if (!icon.Create(32, 32)) return CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
    {
        Graphics graphics(icon.image.get()); graphics.Clear(Color(0, 0, 0, 0));
        graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic); graphics.SetSmoothingMode(SmoothingModeAntiAlias);
        const auto& frame = CurrentArt().base.frames[4];
        const REAL scale = 31.0f / std::max(frame.Width, frame.Height);
        DrawPet(graphics, 4, 16, 32, scale, false); graphics.Flush(FlushIntentionSync);
    }
    HBITMAP mask = CreateBitmap(32, 32, 1, 1, nullptr);
    ICONINFO info{}; info.fIcon = TRUE; info.hbmColor = icon.bitmap; info.hbmMask = mask;
    HICON result = CreateIconIndirect(&info); DeleteObject(mask); return result ? result : CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
}
void UpdateTrayTip() {
    const auto age = cat::Age(g.pet.bornUtc, UtcNow());
    std::wstring tip = std::wstring(cat::CharacterName(g.preferences.character)) + L" · 함께 " + std::to_wstring(age.days + 1) + L"일\n밥 Ctrl+Alt+F · 츄르 Ctrl+Alt+T";
    // Maintenance runs every 1.5 s; only wake the shell when the text changes.
    wchar_t next[ARRAYSIZE(g.tray.szTip)]{};
    wcsncpy(next, tip.c_str(), ARRAYSIZE(next) - 1);
    if (wcscmp(next, g.tray.szTip) == 0) return;
    wcscpy(g.tray.szTip, next);
    g.tray.uFlags = NIF_TIP; Shell_NotifyIconW(NIM_MODIFY, &g.tray);
}
void AddTray() {
    g.tray = {}; g.tray.cbSize = sizeof(g.tray); g.tray.hWnd = g.window; g.tray.uID = 1;
    g.tray.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP; g.tray.uCallbackMessage = kTrayMessage; g.tray.hIcon = g.trayIcon;
    wcsncpy(g.tray.szTip, kTitle, ARRAYSIZE(g.tray.szTip) - 1);
    Shell_NotifyIconW(NIM_ADD, &g.tray); g.tray.uVersion = NOTIFYICON_VERSION_4; Shell_NotifyIconW(NIM_SETVERSION, &g.tray); UpdateTrayTip();
}
void Speak(const std::wstring& message, ULONGLONG duration = 2600) { g.bubble = message; g.bubbleUntil = GetTickCount64() + duration; }
UINT TrackPetContextMenu(HMENU menu,HWND owner,POINT point);
#include "companion_host.hpp"
void MaybeAnnounceUpdate(ULONGLONG ticks) {
    cat::update::NoticeContext context;
    context.now = ticks; context.notBefore = g.updateAnnounceAfter;
    context.enabled = updates.automatic && updates.hasUpdate;
    context.visible = !g.hidden;
    context.calm = g.motion == Motion::Idle || g.motion == Motion::Watch || g.motion == Motion::Walk;
    context.busy = g.closing || g.menuOpen || g.dragging || updates.applying ||
        updates.operation != UpdateState::Operation::None || g.prank.Active() ||
        !g.physics.CurrentPose().grounded;
    context.bubbleVisible = ticks < g.bubbleUntil;
    if (!updates.announcement.Ready(context)) return;
    updates.announcement.MarkAnnounced();
    // Optional notice history is independent of birthday and nutrition records. An unwritable history must not interrupt the desktop pet.
    SaveUpdateAnnouncement();
}
void CareFood(cat::feeding::FoodKind kind) {
    if(g.furniture.Owned())return;
    if (!cat::feeding::IsValid(kind) ||
        (kind == cat::feeding::FoodKind::Fish && !cat::feeding::CanOfferFish(g.preferences.character))) return;
    if (!g.initialized || g.closing || updates.applying || g.menuOpen || g.dragging) return;
    StopKeyboardPlay(false,false);
    const bool snack = cat::feeding::IsTreat(kind);
    const auto ticks = GetTickCount64();
    if(g.landedAt && ticks>=g.landedAt) {
        const auto* jump=LoadedCareSprite(cat::sprite_sequence::Clip::Jump,g.preferences.character);
        if(jump && ticks-g.landedAt<cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.outro)) {
            g.pendingCare=static_cast<int>(kind);return;
        }
    }
    if (g.perch.transitioning || !g.physics.CurrentPose().grounded) {
        g.pendingCare = static_cast<int>(kind);
        return;
    }
    g.pendingCare = -1;
    SyncNutrition(UtcNow());
    const auto result = cat::feeding::TryFeed(g.nutrition, g.nutrition.updatedUtc, kind, Random(0, 1));
    g.pet.hunger = g.nutrition.fullness;
    if (result != cat::nutrition::FeedResult::Accepted) {
        // Repeated hotkeys neither add food/care counts nor restart the reply.
        if (ticks < g.nextCareReply) return;
        g.nextCareReply = ticks + 12000;
        if (result == cat::nutrition::FeedResult::Full) {
            static constexpr const wchar_t* replies[]{L"배불러…\n조금 이따 먹을래", L"지금은 배가 빵빵해 ♡", L"조금만 쉬었다 먹을래"};
            Speak(replies[std::uniform_int_distribution<int>(0, 2)(g.random)], 3400);
        } else Speak(L"아직 소화 중이야 ♡", 2600);
        Render();
        return;
    }
    g.prank.Clear();
    if (g.brain) g.brain->Fed(ticks, snack);
    // Keep the established lifetime counts/affection, with nutrition as the
    // sole owner of fullness and elapsed-time body changes.
    cat::Feed(g.pet, g.nutrition.updatedUtc, snack);
    Remember(cat::feeding::MemoryEvent(kind));
    g.pet.hunger = g.nutrition.fullness;
    g.nextCareReply = ticks + 6500;
    const auto foodClip=snack?cat::sprite_sequence::Clip::Treat:
        kind==cat::feeding::FoodKind::Fish?cat::sprite_sequence::Clip::Fish:cat::sprite_sequence::Clip::Eat;
    const auto* foodAsset=LoadedCareSprite(foodClip,g.preferences.character);
    const bool authoredFood=foodAsset!=nullptr;
    const auto foodDuration=authoredFood && foodAsset->layout->program.stepCount?
        cat::sprite_sequence::ProgramDuration(foodAsset->layout->program):
        authoredFood?cat::sprite_sequence::CareDuration(foodClip,0):
        snack?cat::animation::kTreatDurationMs:3300;
    SetMotion(snack ? Motion::Treat : Motion::Eat,
        foodDuration);
    g.fishMeal = kind == cat::feeding::FoodKind::Fish;
    g.nextDecision=g.motionStart+foodDuration;
    UpdatePrimaryGroundArt(ticks);
    NotifyCompanionFood();
    Speak(snack ? L"츄르다! 할짝할짝 ♡" : g.fishMeal ? L"생선이다! 냠냠 ♡" : L"냠냠, 잘 먹을게 ♡", 3000);
    SavePet(); Render();
}
void Care(bool snack) {
    CareFood(snack ? cat::feeding::FoodKind::Treat : cat::feeding::FoodKind::Meal);
}
void ResumePendingCare() {
    if (g.pendingCare < 0) return;
    const auto kind = static_cast<cat::feeding::FoodKind>(g.pendingCare);
    g.pendingCare = -1;
    CareFood(kind);
}
void MaybeAskForFood(ULONGLONG ticks) {
    if (g.hidden || g.menuOpen || g.dragging || g.closing || updates.applying || g.prank.Active() ||
        ticks < g.foodRequestAfter || ticks < g.bubbleUntil) return;
    // Quiet requests wait for a calm, awake moment; never interrupt sleeping,
    // eating, a jump, or the screen-punch effect, and never activate the window.
    if (g.motion != Motion::Idle && g.motion != Motion::Walk && g.motion != Motion::Watch) return;
    const bool request = cat::nutrition::NeedsFoodRequest(g.nutrition, std::max(UtcNow(), g.nutrition.updatedUtc));
    g.pet.hunger = g.nutrition.fullness;
    if (!request) return;
    static constexpr const wchar_t* requests[]{L"냥… 밥 조금 줄래?", L"배가 꼬르륵… 밥 줄래?", L"밥 먹고 같이 쉬자 ♡"};
    Speak(requests[std::uniform_int_distribution<int>(0, 2)(g.random)], 4200);
    SavePet(false); // Persist the two-hour request cooldown across restarts.
}
void SetHidden(bool hidden) {
    if (g.hidden == hidden) return;
    StopKeyboardPlay(false,true);
    g.hidden = hidden;
    g.prank.Clear();
    if (g.hidden) { ShowWindow(g.window, SW_HIDE); if (g.toyWindow) ShowWindow(g.toyWindow, SW_HIDE); }
    else { g.foodRequestAfter = std::max(g.foodRequestAfter, GetTickCount64() + 30000); g.updateAnnounceAfter = std::max(g.updateAnnounceAfter, GetTickCount64() + 30000); KeepOnWorkArea(); Render(); ShowWindow(g.window, SW_SHOWNOACTIVATE); SetWindowPos(g.window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE); }
    RefreshAnimationTimer();
}
// Every person-initiated hide/show (hotkey, menu, tray, second launch).
void ToggleHidden() {
    SetHidden(!g.hidden);
    g.autoQuiet.PersonToggled(g.hidden);
}
// A full-screen window on the cat's monitor: video, game, slideshow. Ordinary
// maximized windows keep the taskbar visible and never count.
bool FullscreenAppOnCatMonitor() {
    QUERY_USER_NOTIFICATION_STATE state{};
    if (FAILED(SHQueryUserNotificationState(&state))) return false;
    const bool exclusive = state == QUNS_RUNNING_D3D_FULL_SCREEN;
    if (!exclusive && state != QUNS_BUSY && state != QUNS_PRESENTATION_MODE) return false;
    const HWND foreground = GetForegroundWindow();
    if (!foreground || !IsWindowVisible(foreground)) return exclusive;
    DWORD process = 0; GetWindowThreadProcessId(foreground, &process);
    if (process == GetCurrentProcessId()) return false;
    wchar_t name[32]{}; GetClassNameW(foreground, name, ARRAYSIZE(name));
    if (!wcscmp(name, L"Progman") || !wcscmp(name, L"WorkerW") || !wcscmp(name, L"Shell_TrayWnd")) return false;
    MONITORINFO info{}; info.cbSize = sizeof(info);
    if (!g.monitor || !GetMonitorInfoW(g.monitor, &info)) return exclusive;
    RECT window{};
    if (FAILED(DwmGetWindowAttribute(foreground, DWMWA_EXTENDED_FRAME_BOUNDS, &window, sizeof(window))) &&
            !GetWindowRect(foreground, &window)) return exclusive;
    return window.left <= info.rcMonitor.left && window.top <= info.rcMonitor.top &&
        window.right >= info.rcMonitor.right && window.bottom >= info.rcMonitor.bottom;
}
void UpdateAutoQuiet() {
    if (!g.autoQuietEnabled || !g.initialized || g.closing) return;
    cat::auto_quiet::Signals signals;
    signals.locked = g.sessionLocked; signals.displayOff = g.displayOff;
    signals.fullscreen = !signals.locked && !signals.displayOff && FullscreenAppOnCatMonitor();
    const auto action = g.autoQuiet.Update(signals, g.hidden, g.menuOpen || g.dragging || updates.applying);
    if (action == cat::auto_quiet::Action::Hide) SetHidden(true);
    else if (action == cat::auto_quiet::Action::Show) SetHidden(false);
}
const wchar_t* PrimaryPersonalityLabel() {
    if (g.life.enabled() && g.life.state.temperament != cat::life::Temperament::Legacy)
        return cat::life::TemperamentName(g.life.state.temperament);
    return g.brain ? cat::behavior::ArchetypeName(g.brain->GetArchetype()) : L"시크냥";
}
const wchar_t* PersonalityLabel() { return PrimaryPersonalityLabel(); }
void StartPunch() {
    if (g.hidden) ToggleHidden();
    // A paw contact effect requires the cat to be standing at its drawn feet.
    if (g.perch.transitioning || !g.physics.CurrentPose().grounded) return;
    g.prank.Clear();
    g.direction = g.centerX < (g.work.left + g.work.right) / 2.0 ? 1 : -1;
    g.bubbleUntil = 0;
    SetMotion(Motion::Punch, cat::animation::kPunchDurationMs);
}
void SelectCharacter(cat::Character character) {
    if(!cat::CharacterAvailable(character))return;
    if (!cat::IsValid(character)) return;
    if (character == g.preferences.character && !g.preferencesInvalid && !g.preferencesRecovered) return;
    const cat::Preferences selected{character, g.preferences.outfit};
    // Without a companion only the chosen coat stays decoded (~138 MB each).
    const auto secondary=g.companionStore.enabled()?g.companionStore.state.preferences.character:character;
    if(!EnsureCareCoats(character,secondary))return;
    if (!SavePreferences(selected)) {EnsureCareCoats(g.preferences.character,secondary);return;}
    g.preferences = selected;
    g.preferencesRecovered = g.preferencesInvalid = false;
    if (g.brain) g.brain->Interrupt(GetTickCount64());
    g.prank.Clear(); SetMotion(Motion::Idle, 3500);
    const HICON previous = g.trayIcon;
    g.trayIcon = CreateCatIcon();
    g.tray.hIcon = g.trayIcon; g.tray.uFlags = NIF_ICON;
    Shell_NotifyIconW(NIM_MODIFY, &g.tray);
    if (previous) DestroyIcon(previous);
    UpdateTrayTip();
    Speak(cat::CharacterName(character), 2200);
    Render();
}

void RetireRemovedBox() {
    const bool box = cat::toy::Retired(g.toy) || cat::toy::Retired(g.toySession.kind);
    const bool boxPose = g.motion == Motion::BoxSit;
    if (box || g.smallBoxEvent || boxPose) {
        const bool owned = g.smallBoxEvent || boxPose ||
            (box && g.toyEngaged && g.motion == g.toyMotion);
        if (g.smallBoxEvent) g.lifeSequenceCount = 0;
        g.smallBoxEvent = false; g.authoredBoxVisible = false;
        if (cat::toy::Retired(g.toy)) g.toy = ToyKind::None;
        if (box) {
            g.toySession.Cancel(); g.toyEngaged = g.approachingToy = false;
            g.toyContact = g.toyRewardPending = false; g.nextToyAction = 0;
        }
        if (owned && !g.manualMotionActive) g.retiredBoxPending = true;
        if (g.toyWindow && g.toy == ToyKind::None) ShowWindow(g.toyWindow,SW_HIDE);
    }
    if (cat::toy::Retired(g.automaticToy.ActiveKind())) g.automaticToy = {};
    // Removing an old prop never resets a body or interrupts a real flight.
    // SetMotion revokes this pending cleanup when newer care/manual work starts.
    if (g.retiredBoxPending && g.physicsReady && g.physics.CurrentPose().grounded &&
            !g.dragging && !g.perch.transitioning && !g.physics.Hanging())
        BeginAutonomousRest();
}

void PlaceToy(ToyKind toy) {
    if (cat::toy::Retired(toy)) return; // Stored IDs and archived sprites remain readable.
    if (g.hidden && toy!=ToyKind::None) return;
    const auto ticks=GetTickCount64();
    if (g.brain) g.brain->Interrupt(ticks);
    g.toy = toy;
    g.toyEngaged=false; g.approachingToy=false; g.toyContact=false;
    // Items now appear through autonomous events, never through user care.
    g.toyRewardPending=false;
    g.toyLure={};
    if (toy == ToyKind::None) {
        g.toySession.Cancel();
        if (!g.perch.transitioning) SetMotion(Motion::Idle, 2600);
        Speak(L"장난감은 치워둘게 냥", 2200);
        Render();
        return;
    }
    const double offset = (toy == ToyKind::Ball || toy == ToyKind::FishingRod ? 105.0 : 110.0) * g.dpiScale;
    const double margin = std::min(96.0 * g.dpiScale, (g.work.right - g.work.left) / 2.0);
    const double low = g.work.left + margin, high = g.work.right - margin;
    // A toy set down where the other cat is resting would have this cat play
    // on top of its friend; the free side is used instead when there is one.
    if(g.companionStore.enabled()&&g.companionModel.Bound()&&g.physicsReady) {
        const auto other=g.companionModel.View(ticks).physical;
        const auto crowded=[&](int side) {
            return std::abs((cat::toy::ClampCenter(g.centerX+side*offset,low,high)-g.work.left)/g.dpiScale-other.x)<72;
        };
        if(other.grounded&&std::abs(other.lift-g.physics.CurrentPose().lift)<=8&&crowded(g.direction)&&!crowded(-g.direction))
            g.direction=-g.direction;
    }
    g.toyX = cat::toy::ClampCenter(g.centerX + g.direction * offset, low, high);
    g.toyBall.Reset(g.toyX / g.dpiScale);
    g.direction = g.toyX < g.centerX ? -1 : 1;
    if(toy!=ToyKind::Ball)g.facing = g.direction;
    g.ballContactTracker.Reset();
    g.toySession.Start(toy,g.direction); g.toyAppliedRevision=0;
    g.nextToyAction=ticks;
    // A toy lives on the taskbar floor. Leave a supporting window through
    // gravity instead of resetting the cat to the toy's position.
    if (g.perch.active && !g.perch.transitioning && !g.pet.roamingPaused)
        BeginPerchTransition(nullptr, {}, false);
    if (!g.perch.transitioning && g.physics.CurrentPose().grounded && !g.pet.roamingPaused) {
        g.toyDispatching=true; SetMotion(Motion::Watch,250); g.toyDispatching=false;
        g.toyMotion=Motion::Watch; g.toyEngaged=true;
    }
    const wchar_t* message=L"새 장난감이다!";
    switch(toy) {
    case ToyKind::Ball: message=L"공이다! 잡아볼까냥"; break;
    case ToyKind::Catnip: message=L"킁킁… 좋은 냄새다냥"; break;
    case ToyKind::FishingRod: message=L"깃털이다! 잡아줄게냥"; break;
    case ToyKind::Cushion: message=L"폭신해 보인다 ♡"; break;
    default: break;
    }
    Speak(message,2200);
    Render();
}
bool CursorNear(POINT* position = nullptr) {
    POINT cursor{};
    if (!GetCursorPos(&cursor)) return false;
    if (position) *position = cursor;
    return MonitorFromPoint(cursor, MONITOR_DEFAULTTONULL) == g.monitor &&
        std::abs(cursor.x - g.centerX) < 235 * g.dpiScale &&
        cursor.y >= CurrentGroundY(GetTickCount64()) - 230 * g.dpiScale &&
        cursor.y <= CurrentGroundY(GetTickCount64()) + 55 * g.dpiScale;
}

cat::cursor::Geometry CursorAttackGeometry(cat::Character character = g.preferences.character);

struct CursorInteraction {
    cat::environment::CursorSession session;
    Motion motion = Motion::Watch;
    cat::cursor::PawContact contacts;
    double cursorX = 0, cursorHeight = 0, cursorWorldHeight = 0;
    bool available = false, landingContact = false;
    unsigned awardedContacts=0;
    bool hopFlightLaunched=false;
    bool runningTakeoff=false;
    double takeoffVelocity=0;
    double launchVelocityY=0;
    double airPawHeight=55;
    cat::environment::CursorAction lastAttack=cat::environment::CursorAction::None;
    ULONGLONG hopLandedAt=0,hopLaunchedAt=0;
    double hopSupportHeight=0;
} cursorInteraction;

bool EnvironmentBusy() { return cursorInteraction.session.Active(); }
double CursorReactionVelocity() { return cursorInteraction.session.Velocity(); }
bool CursorChasing() { return cursorInteraction.session.Action()==cat::environment::CursorAction::Chase; }
bool CursorNeedsFineCadence(ULONGLONG ticks) {
    const auto& cursor=cursorInteraction;
    if(!cursor.session.OwnsSerial(g.motionSerial)||g.motion!=cursor.motion)return false;
    if(cursor.session.Active())return true;
    if(cursor.hopFlightLaunched&&cursor.hopLandedAt&&ticks>=cursor.hopLandedAt) {
        if(const auto* art=LoadedCareSprite(cat::sprite_sequence::Clip::CursorPounce,g.preferences.character))
            return ticks-cursor.hopLandedAt<cat::sprite_sequence::Duration(art->layout->program,art->layout->program.outro);
    }
    return false;
}
bool CursorTravellingPounce() {
    return cursorInteraction.runningTakeoff&&cursorInteraction.session.Action()==cat::environment::CursorAction::Pounce&&
        !cursorInteraction.hopLandedAt&&cursorInteraction.session.OwnsSerial(g.motionSerial);
}
ULONGLONG CursorTakeoffMs() {
    if(const auto* asset=LoadedCareSprite(cat::sprite_sequence::Clip::CursorPounce,g.preferences.character))
        return cat::sprite_sequence::Duration(asset->layout->program,asset->layout->program.intro);
    return PrimaryTakeoffMs(true);
}

void PauseCursorReaction(ULONGLONG elapsedMs) {
    cursorInteraction.session.Pause(elapsedMs,
        {g.motion == cursorInteraction.motion, g.waitingForStop, g.motionStart, g.motionSerial});
}

void UpdateCursorReactionSample(ULONGLONG ticks, ULONGLONG elapsedMs, POINT cursor, bool available) {
    auto& interaction = cursorInteraction;
    cat::environment::CursorInput input;
    input.nowMs = ticks;
    input.pouncePreparationMs=CursorTakeoffMs();
    input.enabled = g.cursorPlay;
    input.repeatNearby=true;
    input.pursuePointer=true;input.finishAfterRecovery=g.furniture.Requested();
    input.canAttack=!g.runningTurn.Active();
    input.canApproach=!g.pet.roamingPaused;
    const auto physical = g.physics.CurrentPose();
    input.grounded = physical.grounded;
    input.catVelocityX=WalkingVelocity(physical);
    input.catFacing=g.facing;
    input.pawEndsPlanted=true;
    input.pawExitMs=cat::video_actions::PunchExitMs(static_cast<unsigned>(g.preferences.character));
    input.sizeScale = cat::GrowthScale(g.pet.bornUtc, UtcNow());
    input.movementScale = cat::appearance::VisualModifiers(g.nutrition,g.preferences.character).speed *
        cat::species::ProfileFor(g.preferences.character).movementSpeedMultiplier;
    if(const auto* air=LoadedCareSprite(cat::sprite_sequence::Clip::CursorPounce,g.preferences.character)) {
        const auto frame=air->layout->program.loop.first+air->layout->program.loop.count/2;
        const auto paw=cat::video_actions::CursorPouncePaws(static_cast<unsigned>(g.preferences.character),frame)[0];
        const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
        input.airPawX=paw.x*body.bodyWidth;input.airPawHeight=paw.y*body.bodyHeight;
    }
    interaction.airPawHeight=input.airPawHeight;
    const auto pawGeometry = cat::cursor::Bounded(CursorAttackGeometry());
    input.pawStandOff = std::max(6.0,(pawGeometry.pawAnchorX-.5)*pawGeometry.width+3);
    input.pawDurationMs=cat::cursor::DurationMs(cat::cursor::AttackKind::Gentle);
    input.punchDurationMs=cat::cursor::DurationMs(cat::cursor::AttackKind::Strong);
    if(const auto* swat=LoadedCareSprite(cat::sprite_sequence::Clip::Punch,g.preferences.character))
        input.pawDurationMs=input.punchDurationMs=cat::sprite_sequence::ProgramDuration(swat->layout->program);
    input.tiptoeDurationMs=cat::cursor::DurationMs(cat::cursor::AttackKind::Tiptoe);
    input.bothPawsDurationMs=cat::cursor::DurationMs(cat::cursor::AttackKind::BothPaws);
    if(const auto* reach=LoadedCareSprite(cat::sprite_sequence::Clip::Reach,g.preferences.character)) {
        input.tiptoeDurationMs=input.bothPawsDurationMs=cat::sprite_sequence::ProgramDuration(reach->layout->program);
        input.settleDurationMs=cat::video_actions::ReachSettleDuration(static_cast<unsigned>(g.preferences.character));
    }
    if(const auto* jump=LoadedCareSprite(cat::sprite_sequence::Clip::CursorPounce,g.preferences.character))
        input.landingRecoveryMs=cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.outro);
    const bool protectedCare=g.motion==Motion::Eat||g.motion==Motion::Treat||g.motion==Motion::Groom||g.motion==Motion::Sleep||
        (g.motion==Motion::Stretch&&g.wakingFromSleep)||PrimaryAuthoredCareHolding(ticks);
    input.canContinue = !g.furniture.Owned() && !g.companionReaction && !g.companionModel.SocialActive() && !KeyboardPlayActive() && !protectedCare && !g.manualMotionActive && g.physicsReady && (physical.grounded || interaction.session.InFlight()) &&
        !g.hidden && !g.menuOpen && !g.dragging && !g.closing && !updates.applying &&
        !g.perch.transitioning && !g.lifeSequenceCount && !g.lifeCrossing.Active() && !g.physics.Hanging() &&
        !g.approachingToy && !g.toyEngaged && !g.approachingUser &&
        !g.memorySequenceCount && g.pendingCare < 0;
    input.canStart = !g.furniture.Requested() && input.canContinue && !g.waitingForStop &&
        (g.motion == Motion::Idle || g.motion == Motion::Watch || g.motion == Motion::Walk ||
         g.motion == Motion::Stalk || (g.motion == Motion::Loaf && ticks>=g.nextDecision));
    input.available = available;
    input.cursorX = (cursor.x - g.work.left) / g.dpiScale;
    interaction.cursorWorldHeight = (g.work.bottom-cursor.y)/g.dpiScale;
    input.cursorHeight = interaction.cursorWorldHeight-physical.lift;
    if(const auto* swat=LoadedCareSprite(cat::sprite_sequence::Clip::Punch,g.preferences.character)) {
        const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
        double best=1e9;
        for(unsigned frame=0;frame<swat->layout->frameCount;++frame) {
            if(!cat::cursor::SourceSwatContact(static_cast<unsigned>(g.preferences.character),frame))continue;
            const auto paw=cat::video_actions::PunchPaws(static_cast<unsigned>(g.preferences.character),frame)[0];
            if(paw.x<16)continue;
            const double error=std::abs(paw.y*body.bodyHeight-input.cursorHeight/input.sizeScale);
            if(error<best){best=error;input.pawStandOff=std::clamp(paw.x*body.bodyWidth,12.,80.);}
        }
    }
    input.supportHeight = physical.lift;
    input.catX = physical.x;
    interaction.cursorX = input.cursorX; interaction.cursorHeight = input.cursorHeight;
    interaction.available = available;
    const auto bounds = MovementBoundsLogical();
    input.minX = bounds.first; input.maxX = bounds.second;
    input.interest = (g.brain ? g.brain->GetPersonality().curiosity : .5) *
        cat::species::ProfileFor(g.preferences.character).cursorInterest;
    input.roll = interaction.session.Active()?.5:Random(0,1);
    const bool wasActive=interaction.session.Active();
    const auto previousAction=interaction.session.Action();
    const auto output = interaction.session.Step(input, elapsedMs,
        {g.motion == interaction.motion, g.waitingForStop, g.motionStart, g.motionSerial});
    if (output.changed) {
        if(!wasActive && g.brain)g.brain->Interrupt(ticks);
        using Action = cat::environment::CursorAction;
        switch (output.action) {
        case Action::Hunt: case Action::Sneak: case Action::ApproachSit: interaction.motion = Motion::Stalk; break;
        case Action::Chase: interaction.motion = Motion::Zoomies; break;
        case Action::Pounce: interaction.motion = Motion::Pounce; break;
        case Action::Sniff: interaction.motion = Motion::Sniff; break;
        case Action::Paw: case Action::Punch: case Action::Tiptoe:case Action::BothPaws: interaction.motion = Motion::ToyPaw; break;
        case Action::Sit: interaction.motion = Motion::Loaf; break;
        case Action::Abandon: interaction.motion = Motion::EarFlick; break;
        default: interaction.motion = Motion::Watch; break;
        }
        interaction.runningTakeoff=output.action==Action::Pounce&&previousAction==Action::Chase&&
            !g.pet.roamingPaused&&physical.grounded&&!physical.onPlatform&&
            std::abs(WalkingVelocity(physical))>12&&WalkingVelocity(physical)*output.direction>0;
        interaction.takeoffVelocity=interaction.runningTakeoff?WalkingVelocity(physical):0;
        SetMotion(interaction.motion, output.action == Action::None ? 1800 : 8000,ticks);
        if(interaction.runningTakeoff) {
            g.waitingForStop=false;
            g.groundArtBridge.ContinueLocomotion(ticks);
        }
        if(output.action==Action::Paw||output.action==Action::Punch||output.action==Action::Pounce||output.action==Action::Tiptoe||output.action==Action::BothPaws)
            interaction.lastAttack=output.action;
        if(output.action==Action::Rest&&(previousAction==Action::Pounce||previousAction==Action::Paw||previousAction==Action::Punch)) {
            // Land/retract in the source four-paw stance while the motor
            // absorbs momentum. A seated stop would hide the actual landing.
            g.waitingForStop=false;
        }
        if(output.action==Action::Chase&&(previousAction==Action::Rest||previousAction==Action::Pounce||
                previousAction==Action::Paw||previousAction==Action::Punch))
            g.groundArtBridge.ContinueLocomotion(ticks);
        interaction.session.AdoptMotion(g.motionStart, g.waitingForStop, g.motionSerial);
        interaction.contacts.Reset();
        interaction.landingContact = false;
        if(output.action==Action::Pounce) {
            interaction.hopFlightLaunched=false;interaction.hopLandedAt=interaction.hopLaunchedAt=0;
        }
    }
    if (interaction.session.Active()) g.direction = output.direction;
    if(wasActive&&output.action==cat::environment::CursorAction::None&&g.furniture.Requested())
        BeginAutonomousRest(ticks);
}

void UpdateCursorReaction(ULONGLONG ticks, ULONGLONG elapsedMs) {
    POINT cursor{};
    const bool available = liveAuditPointer?liveAuditPointer(cursor,false):
        GetCursorPos(&cursor) && MonitorFromPoint(cursor, MONITOR_DEFAULTTONULL) == g.monitor;
    UpdateCursorReactionSample(ticks, elapsedMs, cursor, available);
}

bool CursorPlaybackAllowed() {
    return g.cursorPlay && !KeyboardPlayActive() && !g.manualMotionActive && !g.hidden && !g.menuOpen &&
        !g.dragging && !g.closing && !updates.applying && g.pendingCare < 0;
}

bool TryCursorPounce(ULONGLONG ticks) {
    auto& interaction = cursorInteraction;
    if (interaction.session.Action() != cat::environment::CursorAction::Pounce ||
            interaction.session.InFlight() || !CursorPlaybackAllowed() || !interaction.available ||
            !interaction.session.OwnsSerial(g.motionSerial) || g.motion != Motion::Pounce ||
            g.waitingForStop || ticks < g.motionStart+CursorTakeoffMs())
        return false;
    const auto bounds = MovementBoundsLogical();
    const double growth = cat::GrowthScale(g.pet.bornUtc, UtcNow());
    const double jump = cat::appearance::VisualModifiers(g.nutrition,g.preferences.character).jump *
        cat::species::ProfileFor(g.preferences.character).jumpHeightMultiplier;
    const double supportHeight=g.physics.CurrentPose().lift;
    const bool launched = interaction.runningTakeoff?
        cat::cursor::LaunchRunningReachHop(g.physics,interaction.session.TargetHeight(),bounds.first,bounds.second,growth,jump,interaction.airPawHeight):
        cat::cursor::LaunchReachHop(g.physics, interaction.session.TargetX(),interaction.session.TargetHeight(),
            bounds.first, bounds.second, growth, jump,!g.pet.roamingPaused,interaction.airPawHeight);
    if(launched){interaction.hopFlightLaunched=true;interaction.hopLandedAt=0;interaction.hopLaunchedAt=ticks;interaction.hopSupportHeight=supportHeight;
        interaction.launchVelocityY=g.physics.CurrentPose().velocityY;}
    interaction.session.ConfirmLaunch(launched);
    return launched;
}

cat::cursor::Geometry CursorAttackGeometry(cat::Character character) {
    const auto& art = CurrentArt(character);
    const bool newArt = cat::species::UsesNewArt(character);
    const auto& frame = art.base.frames[newArt ? 0 : 4];
    const auto body = cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
    const double scale = 110.0 / std::max(1, art.base.standingHeight);
    return {frame.Width*scale*body.bodyWidth, frame.Height*scale*body.bodyHeight, newArt ? .80 : .69};
}

bool ApplyCursorAttackPose(cat::animation::Pose& pose, ULONGLONG ticks, const cat::physics::Pose& physical) {
    const auto& interaction = cursorInteraction;
    const auto action = interaction.session.Action();
    const auto* jump=LoadedCareSprite(cat::sprite_sequence::Clip::CursorPounce,g.preferences.character);
    const auto recovery=jump?cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.outro):1240;
    const bool recoveringHop=interaction.hopFlightLaunched&&interaction.hopLandedAt&&ticks>=interaction.hopLandedAt&&
        ticks-interaction.hopLandedAt<recovery&&
        interaction.lastAttack==cat::environment::CursorAction::Pounce&&physical.grounded&&!KeyboardPlayActive();
    const bool hopVisual=interaction.session.InFlight()||recoveringHop;
    const bool prelaunchHop=action==cat::environment::CursorAction::Pounce&&g.jumpPending;
    if((hopVisual||prelaunchHop)&&g.motion==interaction.motion&&interaction.session.OwnsSerial(g.motionSerial)&&!g.waitingForStop&&
            (hopVisual||(interaction.available&&CursorPlaybackAllowed()&&interaction.session.ContactAllowed()))) {
        const auto elapsed=ticks>=g.motionStart?ticks-g.motionStart:0;
        const auto visualElapsed=interaction.hopFlightLaunched&&ticks>=interaction.hopLaunchedAt?
            280+ticks-interaction.hopLaunchedAt:std::min<ULONGLONG>(280,elapsed*280/std::max<ULONGLONG>(1,CursorTakeoffMs()));
        const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
        const double targetX=interaction.hopFlightLaunched?interaction.session.TargetX():interaction.cursorX;
        const double targetHeight=interaction.hopFlightLaunched?
            interaction.hopSupportHeight+interaction.session.TargetHeight():interaction.cursorWorldHeight;
        pose=cat::cursor::HopPose(visualElapsed,interaction.hopFlightLaunched,physical.grounded,physical.velocityY,
            interaction.hopLandedAt&&ticks>=interaction.hopLandedAt?ticks-interaction.hopLandedAt:0,g.direction,
            (targetX-physical.x)/growth,(targetHeight-physical.lift)/growth,CursorAttackGeometry());
        if(jump&&std::string_view(jump->layout->sourcePath).find("assets/video-actions/")==0) {
            cat::sprite_sequence::Options options;
            options.grounded=physical.grounded;options.velocityY=physical.velocityY;
            if(interaction.hopFlightLaunched&&interaction.launchVelocityY>0)
                options.flightProgress=std::clamp((interaction.launchVelocityY-physical.velocityY)/(2*interaction.launchVelocityY),0.,1.);
            options.jump=interaction.hopFlightLaunched?cat::sprite_sequence::JumpPhase::Landing:
                cat::sprite_sequence::JumpPhase::Crouch;
            options.contactElapsedMs=interaction.hopLandedAt&&ticks>=interaction.hopLandedAt?ticks-interaction.hopLandedAt:0;
            cat::animation::AttachSprite(pose,cat::sprite_sequence::Clip::CursorPounce,elapsed,options);
            pose.spritePaws=cat::video_actions::CursorPouncePaws(static_cast<unsigned>(g.preferences.character),
                SpriteFrameFor(pose,*jump->layout));
            pose.spritePawsValid=true;
        }
        return true;
    }
    if(action==cat::environment::CursorAction::Rest&&
            interaction.session.OwnsSerial(g.motionSerial)&&g.motion==interaction.motion&&physical.grounded&&
            CursorPlaybackAllowed()&&!g.waitingForStop) {
        const bool swat=interaction.lastAttack==cat::environment::CursorAction::Paw||
            interaction.lastAttack==cat::environment::CursorAction::Punch;
        if(const auto* reach=LoadedCareSprite(swat?cat::sprite_sequence::Clip::Punch:cat::sprite_sequence::Clip::Reach,g.preferences.character)) {
            pose={};pose.flip=g.direction<0;
            const auto elapsed=ticks>=g.motionStart?ticks-g.motionStart:0;
            const auto coat=static_cast<unsigned>(g.preferences.character);
            const bool alreadySettled=swat||interaction.lastAttack==cat::environment::CursorAction::Tiptoe||
                interaction.lastAttack==cat::environment::CursorAction::BothPaws;
            const auto start=cat::video_actions::ReachSettleStart(coat);
            const auto settleElapsed=interaction.lastAttack==cat::environment::CursorAction::Pounce&&
                interaction.hopFlightLaunched&&interaction.hopLandedAt?
                (ticks-interaction.hopLandedAt>recovery?ticks-interaction.hopLandedAt-recovery:0):elapsed;
            cat::animation::AttachSprite(pose,swat?cat::sprite_sequence::Clip::Punch:cat::sprite_sequence::Clip::Reach,
                alreadySettled?cat::sprite_sequence::ProgramDuration(reach->layout->program):start+settleElapsed);
            pose.spritePaws=swat?cat::video_actions::PunchPaws(coat,SpriteFrameFor(pose,*reach->layout)):
                cat::video_actions::ReachPaws(coat,SpriteFrameFor(pose,*reach->layout));pose.spritePawsValid=true;
            return true;
        }
    }
    if (!interaction.session.Active() || !interaction.session.ContactAllowed() || !CursorPlaybackAllowed() ||
            (action != cat::environment::CursorAction::Paw && action != cat::environment::CursorAction::Punch &&
                action!=cat::environment::CursorAction::Tiptoe&&action!=cat::environment::CursorAction::BothPaws) ||
            g.motion != interaction.motion || !interaction.session.OwnsSerial(g.motionSerial) || g.waitingForStop || !physical.grounded ||
            std::abs(WalkingVelocity(physical)) > 2 || !interaction.available)
        return false;
    const auto kind=action==cat::environment::CursorAction::Tiptoe?cat::cursor::AttackKind::Tiptoe:
        action==cat::environment::CursorAction::BothPaws?cat::cursor::AttackKind::BothPaws:
        action==cat::environment::CursorAction::Punch?cat::cursor::AttackKind::Strong:cat::cursor::AttackKind::Gentle;
    const double growth = cat::GrowthScale(g.pet.bornUtc, UtcNow());
    pose = cat::cursor::AttackPose(kind, ticks >= g.motionStart ? ticks-g.motionStart : 0, g.direction,
        (interaction.cursorX-physical.x)/growth, (interaction.cursorWorldHeight-physical.lift)/growth, CursorAttackGeometry());
    if(kind==cat::cursor::AttackKind::Gentle||kind==cat::cursor::AttackKind::Strong) {
        if(const auto* swat=LoadedCareSprite(cat::sprite_sequence::Clip::Punch,g.preferences.character)) {
            cat::animation::AttachSprite(pose,cat::sprite_sequence::Clip::Punch,ticks>=g.motionStart?ticks-g.motionStart:0);
            pose.spritePaws=cat::video_actions::PunchPaws(static_cast<unsigned>(g.preferences.character),SpriteFrameFor(pose,*swat->layout));
            pose.spritePawsValid=true;
        }
    }
    if(kind==cat::cursor::AttackKind::Tiptoe||kind==cat::cursor::AttackKind::BothPaws) {
        if(const auto* reach=LoadedCareSprite(cat::sprite_sequence::Clip::Reach,g.preferences.character)) {
            const auto elapsed=ticks>=g.motionStart?ticks-g.motionStart:0;
            cat::animation::AttachSprite(pose,cat::sprite_sequence::Clip::Reach,
                elapsed);
            pose.spritePaws=cat::video_actions::ReachPaws(static_cast<unsigned>(g.preferences.character),
                SpriteFrameFor(pose,*reach->layout));
            pose.spritePawsValid=true;
        }
    }
    return true;
}

cat::animation::Pose BallToyPawPose(ULONGLONG,const cat::physics::Pose& physical,const cat::toy::BallPose& ball) {
    const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
    const auto elapsed=static_cast<std::uint64_t>(std::max(0.,g.toySession.elapsedMs));
    auto pose=cat::cursor::BallPawPose(elapsed,g.facing,
        (ball.x-(g.work.left/g.dpiScale+physical.x))/growth,
        (ball.lift+cat::toy::PhysicsBall::Radius-physical.lift)/growth,CursorAttackGeometry());
    using C=cat::sprite_sequence::Clip;
    if(const auto* asset=LoadedCareSprite(C::BallPlay,g.preferences.character)) {
        cat::sprite_sequence::Options options;options.sheetFrames=asset->layout->frameCount;
        cat::animation::AttachSprite(pose,C::BallPlay,elapsed,options);
        pose.spriteFrame=cat::sprite_sequence::SampleProgram(C::BallPlay,asset->layout->program,elapsed,options).frame;
        pose.ballPounce=g.toySession.BallPounce();
        if(pose.ballPounce)pose.spriteFrame=cat::ball_movie::Frame(elapsed);
        pose.spriteTimed=false;pose.spritePawsValid=true;
        const auto paw=cat::toy::PlayPaw(g.toySession,static_cast<unsigned>(g.preferences.character),pose.spriteFrame);
        pose.spritePaws={paw,paw};
        const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
        for(auto& paw:pose.spritePaws){paw.x*=body.bodyWidth;paw.y*=body.bodyHeight;}
        cat::animation::UseAuthoredSprite(pose);
    }
    return pose;
}
cat::deform::Point BallToyPawWorldPoint(ULONGLONG ticks,const cat::physics::Pose& physical) {
    const auto pose=BallToyPawPose(ticks,physical,g.toyBall.CurrentPose());
    const auto paw=cat::cursor::PawPosition(pose,CursorAttackGeometry());
    const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
    return {g.work.left/g.dpiScale+physical.x+paw.x*growth,physical.lift+paw.y*growth};
}
double BallPawStandOff() {
    const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
    if(LoadedCareSprite(cat::sprite_sequence::Clip::BallPlay,g.preferences.character)) {
        const auto paw=cat::toy::PlayPaw(g.toySession,static_cast<unsigned>(g.preferences.character),
            cat::toy::PlayStandOffFrame(g.toySession,static_cast<unsigned>(g.preferences.character)));
        const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
        return cat::toy::PawStandOff(paw.x*growth*body.bodyWidth,paw.y*growth*body.bodyHeight,growth);
    }
    const auto pose=cat::cursor::BallPawPose(490,1,45,cat::toy::PhysicsBall::Radius/growth,CursorAttackGeometry());
    const auto paw=cat::cursor::PawPosition(pose,CursorAttackGeometry());
    return std::max(16.,paw.x*growth+cat::toy::PhysicsBall::Radius+4*growth-4);
}
bool ApplyBallToyPose(cat::animation::Pose& pose,ULONGLONG ticks,const cat::physics::Pose& physical) {
    if(g.toy!=ToyKind::Ball||!g.toyEngaged||g.toySession.phase!=cat::toy::Phase::Interact||
            g.motion!=Motion::ToyPaw||g.waitingForStop||!physical.grounded||physical.onPlatform||
            std::abs(WalkingVelocity(physical))>2)return false;
    pose=BallToyPawPose(ticks,physical,g.toyBall.RenderPose());return true;
}
bool UpdateBallPlayContact(ULONGLONG ticks,const cat::physics::Pose& physical) {
    if(g.toy!=ToyKind::Ball||!g.toyEngaged||g.toySession.phase!=cat::toy::Phase::Interact||g.motion!=Motion::ToyPaw)return false;
    const auto rendered=g.physics.RenderPose();const auto ball=g.toyBall.RenderPose();
    const auto paw=BallToyPawWorldPoint(ticks,rendered);
    const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
    const bool available=ToyInteractionAvailable()&&physical.grounded&&!physical.onPlatform&&
        std::abs(WalkingVelocity(physical))<=2&&!g.waitingForStop&&!EnvironmentBusy();
    const auto coat=static_cast<unsigned>(g.preferences.character);
    const auto hit=g.ballContactTracker.Observe(g.motionSerial*2+cat::toy::PlayContactStroke(g.toySession,coat),ticks,static_cast<std::uint64_t>(g.toySession.elapsedMs),
        paw.x,paw.y,ball,growth,g.facing,available,cat::toy::PlayContactStart(g.toySession,coat),cat::toy::PlayContactEnd(g.toySession,coat));
    if(!hit.contact)return false;
    g.toyContact=true;g.lastBallPawDistance=hit.distance;
    g.toyBall.Strike(hit.nx,hit.ny,hit.pawVx,hit.pawVy,hit.closingSpeed,cat::toy::PlayContactStrength(g.toySession,coat));++g.ballKickSerial;
    return true;
}

bool UpdateCursorContact(ULONGLONG ticks, const cat::physics::Pose& physical) {
    auto& interaction = cursorInteraction;
    if(interaction.hopFlightLaunched&&physical.landed)interaction.hopLandedAt=ticks;
    const bool allowed = interaction.session.Active() && interaction.session.ContactAllowed() &&
        interaction.available && CursorPlaybackAllowed() && !g.waitingForStop &&
        g.motion == interaction.motion && interaction.session.OwnsSerial(g.motionSerial);
    const double growth = cat::GrowthScale(g.pet.bornUtc, UtcNow());
    bool contact = false;
    cat::animation::Pose pose;
    const auto displayed=g.physics.RenderPose();
    if (allowed && ApplyCursorAttackPose(pose,ticks,displayed)) {
        const auto action=interaction.session.Action();
        const auto kind=action==cat::environment::CursorAction::Tiptoe?cat::cursor::AttackKind::Tiptoe:
            action==cat::environment::CursorAction::BothPaws?cat::cursor::AttackKind::BothPaws:
            action==cat::environment::CursorAction::Punch?cat::cursor::AttackKind::Strong:cat::cursor::AttackKind::Gentle;
        unsigned contactIndex=interaction.session.InFlight()?1:
            action==cat::environment::CursorAction::Pounce?0:cat::cursor::ContactIndex(kind,ticks>=g.motionStart?ticks-g.motionStart:0);
        if(pose.spriteClip==cat::sprite_sequence::Clip::Punch) {
            const auto* swat=LoadedCareSprite(pose.spriteClip,g.preferences.character);
            contactIndex=swat?cat::cursor::SourceSwatContact(static_cast<unsigned>(g.preferences.character),SpriteFrameFor(pose,*swat->layout)):0;
        }
        if(pose.spriteClip==cat::sprite_sequence::Clip::Reach) {
            const auto* reach=LoadedCareSprite(pose.spriteClip,g.preferences.character);
            contactIndex=reach?cat::video_actions::ReachContact(static_cast<unsigned>(g.preferences.character),SpriteFrameFor(pose,*reach->layout)):0;
        }
        if(pose.spriteClip==cat::sprite_sequence::Clip::CursorPounce&&interaction.session.InFlight()) {
            const auto* catchArt=LoadedCareSprite(pose.spriteClip,g.preferences.character);
            const auto frame=catchArt?SpriteFrameFor(pose,*catchArt->layout):0;
            const bool extending=g.preferences.character==cat::Character::Tuxedo?frame>=19&&frame<=31:frame>=18&&frame<=34;
            if(!extending)contactIndex=0;
        }
        const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
        const auto paws=cat::cursor::PawPositions(pose,CursorAttackGeometry());
        for(unsigned pawIndex=0;pawIndex<(interaction.session.InFlight()?2u:1u);++pawIndex) {
            const auto& paw=paws[pawIndex];
            contact=interaction.contacts.Observe(contactIndex,true,displayed.x+paw.x*growth*body.bodyWidth,paw.y*growth*body.bodyHeight,
                interaction.cursorX,interaction.cursorWorldHeight-displayed.lift,7*growth)||contact;
        }
    }
    if (contact) {Remember(cat::memory::Event::Play);++interaction.awardedContacts;
        if(interaction.session.InFlight())interaction.landingContact=true;
    }
    return contact;
}

void PetCat() {
    g.prank.Clear();
    const auto ticks = GetTickCount64();
    if (g.perch.transitioning || !g.physics.CurrentPose().grounded || g.motion == Motion::Eat || g.motion == Motion::Treat) return;
    // A sleeping cat occasionally chooses its nap; interaction need not always be obedience.
    if (g.motion == Motion::Sleep && Random(0, 1) < .55) { Speak(L"…쿨쿨", 1600); return; }
    Remember(cat::memory::Event::Pet);
    if (g.brain) g.brain->Pet(ticks);
    const double sociability = g.brain ? g.brain->GetPersonality().sociability : .5;
    const double familiarity = g.memory.enabled() ? .3 + .7 * cat::memory::Summarize(g.memory.state).bond / 100.0 : 1.0;
    if (Random(0, 1) < (.15 + sociability * .6) * familiarity) {
        Speak(L"골골… ♡", 1800); SetMotion(Motion::Idle, 1800);
    } else {
        g.bubbleUntil = 0; SetMotion(Motion::Watch, 2200);
    }
}
void ShowPetStatus() {
    if (g.menuOpen || g.closing || updates.applying) return;
    SyncNutrition(UtcNow()); const auto age = cat::Age(g.pet.bornUtc, UtcNow());
    const wchar_t* stage = age.years >= 7 ? L"느긋한 어른 고양이" : age.years >= 1 ? L"어른 고양이" : L"아기 고양이";
    const wchar_t* activity = g.nutrition.bodyCondition < 35 ? L"기운이 적어 천천히 걷고 낮게 뛰어요"
        : g.nutrition.bodyCondition >= 70 ? L"몸이 무거워 천천히 걷고 낮게 뛰어요" : L"가볍게 걷고 잘 뛰어요";
    std::wostringstream text;
    text << L"함께한 지 " << age.days + 1 << L"일 · " << stage << L"\n실제 나이: " << age.years << L"년 " << age.months << L"개월\n"
         << L"처음 만난 날: " << DateText(g.pet.bornUtc) << L"\n캐릭터: " << cat::CharacterName(g.preferences.character)
         << L"\n성격: " << PersonalityLabel() << L"\n\n"
         << L"배부름: " << static_cast<int>(std::round(g.pet.hunger)) << L" / 100\n"
         << L"몸 상태: " << cat::nutrition::BodyDescription(g.nutrition) << L"\n움직임: " << activity << L"\n"
         << L"함께 먹은 밥: " << g.pet.feedCount << L"번\n함께 먹은 간식·츄르: " << g.pet.snackCount << L"번\n\n";
    if (g.memory.enabled()) {
        SyncExperience();
        const auto memory = cat::memory::Summarize(g.memory.state);
        const wchar_t* bondName = memory.bond >= 75 ? L"오랜 단짝" : memory.bond >= 50 ? L"마음을 연 사이" :
            memory.bond >= 25 ? L"익숙한 친구" : L"천천히 알아가는 중";
        text << L"친밀도: " << bondName << L" (" << static_cast<int>(std::lround(memory.bond)) << L" / 100)\n"
             << L"기억하는 취향: " << (memory.petPreference >= .3 ? L"쓰다듬는 손이 좋아요 · " : L"")
             << (memory.treatPreference >= .3 ? L"츄르 시간이 기다려져요" : L"함께한 시간을 쌓고 있어요") << L"\n"
             << L"친밀도는 실제 돌봄으로 천천히 쌓이고, 바빠도 잊지 않아요.\n\n";
    } else text << L"친밀도·기억: 기존 파일 확인이 필요해 학습을 쉬고 있어요.\n\n";
    if (age.reachedTenYears) text << L"열 번째 생일도 함께 보냈어요. 앞으로도 계속 같이 살아요.\n";
    else text << L"열 번째 생일: " << DateText(age.tenthAnniversary) << L"\n";
    text << L"\n시간과 체형은 실제 날짜에 따라 천천히 변해요.\n알맞게 먹으면 몸 상태도 서서히 돌아와요.\n캐릭터를 바꿔도 생일과 기록은 이어지고, 바빠도 사라지지 않아요.\n\n밥: Ctrl+Alt+F    츄르: Ctrl+Alt+T\n숨기기/보이기: Ctrl+Alt+H\n고양이를 끌면 다른 모니터로 옮길 수 있어요.\n\n우클릭 메뉴에서 캐릭터를 고르고 밥과 츄르를 줄 수 있어요. 걷기·달리기·점프는 행동시키기 메뉴에서 부탁할 수 있어요. 다른 행동과 장난감 놀이는 스스로 시작해요.\n냥냥펀치의 화면 금은 잠깐 보였다 사라지는 장난이에요.";
    UpdateMessage(text.str().c_str(), kTitle, MB_OK | MB_ICONINFORMATION);
}
void ExportBackup() {
    if (g.menuOpen || g.closing || updates.applying) return;
    SavePet();
    wchar_t file[32768] = L"YeopjariCat-backup.ini";
    OPENFILENAMEW dialog{}; dialog.lStructSize = sizeof(dialog); dialog.hwndOwner = g.window;
    dialog.lpstrFilter = L"고양이 성장 기록 (*.ini)\0*.ini\0모든 파일\0*.*\0"; dialog.lpstrFile = file; dialog.nMaxFile = ARRAYSIZE(file);
    dialog.lpstrDefExt = L"ini"; dialog.lpstrTitle = L"고양이의 생일과 기록을 안전한 곳에 보관하기";
    dialog.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    g.menuOpen = true; g.prank.Clear();
    const BOOL selected = GetSaveFileNameW(&dialog);
    g.menuOpen = false;
    if (selected) {
        if (_wcsicmp(file, g.savePath.c_str()) == 0 || _wcsicmp(file, g.backupPath.c_str()) == 0 ||
            _wcsicmp(file, g.nutritionPath.c_str()) == 0 || _wcsicmp(file, g.nutritionBackupPath.c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\memory.ini").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\memory.bak").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\preferences.ini").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\preferences.bak").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\sound-settings.ini").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\sound-settings.bak").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\life.ini").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\life.bak").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\companion.ini").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\companion.bak").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\interaction-settings.ini").c_str()) == 0 ||
            _wcsicmp(file, (g.directory + L"\\interaction-settings.ini.bak").c_str()) == 0) {
            UpdateMessage(L"지금 사용 중인 기록 파일 대신 다른 폴더나 파일 이름을 선택해 주세요.", kTitle, MB_OK | MB_ICONINFORMATION); return;
        }
        const std::wstring temporary = std::wstring(file) + L".tmp";
        if (WriteBytes(temporary, cat::Serialize(g.pet)) && MoveFileExW(temporary.c_str(), file, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) Balloon(L"기록을 보관했어요", L"이 파일은 첫 동물의 생일·성장 기록이에요. 두 번째 동물·친밀도·기분·의상·설정까지 옮기려면 기록 폴더 전체를 함께 보관해 주세요.");
        else UpdateMessage(L"선택한 위치에 백업하지 못했어요. 다른 폴더를 선택해 주세요.", kTitle, MB_OK | MB_ICONERROR);
    }
}
bool ManualMotionAvailable() {
    const auto physical = g.physics.CurrentPose();
    return !g.furniture.Owned() && g.initialized && g.physicsReady && !g.hidden && !g.menuOpen && !g.dragging &&
        !g.closing && !updates.applying && physical.grounded && !physical.onPlatform &&
        !g.perch.active && !g.perch.transitioning && !g.perch.preparing &&
        !g.physics.Hanging() && !g.lifeCrossing.Active() && g.pendingCare < 0;
}

void StopKeyboardPlay(bool announce,bool settle) {
    if(keyboardPlay.companion)g.companionModel.EndKeyboard(GetTickCount64());
    keyboardPlay.companion=false;
    const bool owned=keyboardPlay.ownsMotion&&keyboardPlay.serial==g.motionSerial&&g.manualMotionActive;
    const bool wasActive=KeyboardPlayActive();
    keyboardPlay.input.Stop();keyboardPlay.requested=false;keyboardPlay.ownsMotion=false;
    keyboardPlay.waitForRelease.fill(false);
    keyboardPlay.direction=0;keyboardPlay.running=false;keyboardPlay.jumping=false;
    keyboardPlay.queuedJump=false;keyboardPlay.gaitTransition.Reset();
    keyboardPlay.returning=false;
    keyboardPlay.foreground=nullptr;
    if(keyboardPlay.hook){UnhookWindowsHookEx(keyboardPlay.hook);keyboardPlay.hook=nullptr;}
    if(owned) {
        g.manualMotionActive=false;
        if(settle&&g.physicsReady&&g.physics.CurrentPose().grounded&&!g.jumpPending) {
            SetMotion(Motion::Idle,2400);g.speed=0;
        }
    }
    if(announce&&wasActive&&!g.hidden&&!g.closing)Speak(L"잘 놀았다냥 ♡",1600);
}

bool KeyboardSystemChord() {
    return (GetAsyncKeyState(VK_CONTROL)&0x8000)||(GetAsyncKeyState(VK_MENU)&0x8000)||
        (GetAsyncKeyState(VK_LWIN)&0x8000)||(GetAsyncKeyState(VK_RWIN)&0x8000);
}
cat::keyboard_play::Edges ApplyKeyboardPlayInput(unsigned key,bool down,bool systemChord=false) {
    auto result=keyboardPlay.input.Event(key,down,systemChord);
    // Shift is observed as a run modifier but stays OS-visible, preserving
    // Shift+Alt+Tab and every system shortcut even when play ends mid-chord.
    if(key==VK_SHIFT||key==VK_LSHIFT||key==VK_RSHIFT)result.consume=false;
    if(result.exit)StopKeyboardPlay(!systemChord,true);
    return result;
}
LRESULT CALLBACK KeyboardPlayHook(int code,WPARAM message,LPARAM data) {
    if(code==HC_ACTION&&keyboardPlay.input.Active()) {
        if(!g.initialized||!g.physicsReady||g.hidden||g.menuOpen||g.dragging||g.companionWindow.Interacting()||g.closing||updates.applying||
                !g.manualMotionActive||keyboardPlay.serial!=g.motionSerial) {
            StopKeyboardPlay(false,false);
            return CallNextHookEx(nullptr,code,message,data);
        }
        const auto& event=*reinterpret_cast<const KBDLLHOOKSTRUCT*>(data);
        const bool down=message==WM_KEYDOWN||message==WM_SYSKEYDOWN;
        const bool up=message==WM_KEYUP||message==WM_SYSKEYUP;
        if(event.vkCode<keyboardPlay.waitForRelease.size()&&keyboardPlay.waitForRelease[event.vkCode]) {
            if(up)keyboardPlay.waitForRelease[event.vkCode]=false;
            return CallNextHookEx(nullptr,code,message,data);
        }
        const HWND foreground=GetForegroundWindow();
        const bool lostForeground=keyboardPlay.foreground&&foreground!=keyboardPlay.foreground;
        const bool systemSwitch=event.vkCode==VK_LWIN||event.vkCode==VK_RWIN||
            (event.vkCode==VK_TAB&&(GetAsyncKeyState(VK_MENU)&0x8000));
        if(lostForeground||(down&&(systemSwitch||
                (cat::keyboard_play::Mapped(event.vkCode)&&KeyboardSystemChord())))) {
            // Alt+Tab, Windows and editor/browser shortcuts remain OS-owned.
            // Exit immediately and release all held play keys before forwarding.
            StopKeyboardPlay(false,true);
        } else if(down||up) {
            const auto result=ApplyKeyboardPlayInput(event.vkCode,down);
            if(result.consume)return 1;
        }
    }
    return CallNextHookEx(nullptr,code,message,data);
}
bool BeginKeyboardCapture(ULONGLONG ticks) {
    if(keyboardPlay.companion&&!g.companionModel.BeginKeyboard(ticks))return false;
    keyboardPlay.waitForRelease.fill(false);
    if(!keyboardPlay.fixture) {
        for(unsigned key:std::array<unsigned,8>{{VK_LEFT,VK_RIGHT,'A','D',VK_SHIFT,VK_LSHIFT,VK_RSHIFT,VK_SPACE}})
            keyboardPlay.waitForRelease[key]=(GetAsyncKeyState(static_cast<int>(key))&0x8000)!=0;
        keyboardPlay.hook=SetWindowsHookExW(WH_KEYBOARD_LL,KeyboardPlayHook,g.instance,0);
        if(!keyboardPlay.hook){
            if(keyboardPlay.companion)g.companionModel.EndKeyboard(ticks);
            keyboardPlay.requested=false;Speak(L"키보드 놀이를 켜지 못했어요",2400);return false;
        }
    }
    keyboardPlay.input.Start();keyboardPlay.requested=false;
    const HWND foreground=keyboardPlay.fixture?keyboardPlay.fixtureForeground:GetForegroundWindow();
    keyboardPlay.foreground=foreground==g.window?nullptr:foreground;
    cursorInteraction={};
    if(g.brain)g.brain->Interrupt(ticks);
    SetMotion(Motion::Idle,3600000,ticks);g.speed=0;g.manualMotionActive=true;
    keyboardPlay.ownsMotion=true;keyboardPlay.serial=g.motionSerial;
    keyboardPlay.direction=0;keyboardPlay.running=false;keyboardPlay.jumping=false;
    keyboardPlay.queuedJump=false;keyboardPlay.gaitTransition.Reset();
    keyboardPlay.returning=false;
    Speak(L"← → 걷기 · Shift 달리기\nSpace 점프 · Esc 끝",6500);
    return true;
}
void ToggleKeyboardPlay(bool companion) {
    if(KeyboardPlayActive()){StopKeyboardPlay(true,true);return;}
    if(!g.initialized||g.hidden||g.dragging||g.menuOpen||g.closing||updates.applying||!g.physicsReady)return;
    keyboardPlay.requested=true;keyboardPlay.requestedAt=GetTickCount64();
    keyboardPlay.companion=companion;
    const HWND foreground=keyboardPlay.fixture?keyboardPlay.fixtureForeground:GetForegroundWindow();
    keyboardPlay.foreground=foreground==g.window?nullptr:foreground;
    // Waking uses the existing authored curl -> stretch -> neutral path. Food,
    // grooming and an airborne cat finish safely before the hook is installed.
    if(g.motion==Motion::Sleep||g.motion==Motion::SleepTalk)SetMotion(Motion::Stretch,3500);
    else if(g.physics.CurrentPose().grounded&&
            (g.motion==Motion::Walk||g.motion==Motion::Stalk||g.motion==Motion::Zoomies||EnvironmentBusy())) {
        cursorInteraction={};SetMotion(Motion::Idle,1800);
    }
    Speak(L"잠깐만, 발부터 가지런히 ♡",1700);
}
void UpdateKeyboardPlay(ULONGLONG ticks,double elapsed) {
    (void)elapsed;
    if(!KeyboardPlayActive())return;
    const HWND foreground=keyboardPlay.fixture?keyboardPlay.fixtureForeground:GetForegroundWindow();
    if(!keyboardPlay.foreground&&foreground!=g.window)keyboardPlay.foreground=foreground;
    cat::keyboard_play::Safety safety;
    safety.initialized=g.initialized;safety.groundReady=g.physicsReady&&!g.perch.active&&
        !g.perch.transitioning&&!g.perch.preparing&&!g.physics.Hanging()&&!g.lifeCrossing.Active();
    safety.hidden=g.hidden;safety.menu=g.menuOpen;safety.drag=g.dragging||g.companionWindow.Interacting();
    safety.closing=g.closing;safety.updating=updates.applying;
    safety.foregroundChanged=keyboardPlay.foreground&&foreground!=keyboardPlay.foreground;
    safety.owned=!keyboardPlay.ownsMotion||(keyboardPlay.serial==g.motionSerial&&g.manualMotionActive);
    if(!safety.Allowed()){StopKeyboardPlay(false,safety.owned);return;}
    if(keyboardPlay.requested) {
        const bool calm=g.motion==Motion::Idle||g.motion==Motion::Watch;
        if(ManualMotionAvailable()&&calm&&!g.waitingForStop&&!g.groundArtBridge.Starting()&&!g.groundArtBridge.Stopping())
            BeginKeyboardCapture(ticks);
        else if(ticks-keyboardPlay.requestedAt>30000)StopKeyboardPlay(false,false);
        return;
    }
    const bool jumpRequest=keyboardPlay.input.TakeJump();
    if(keyboardPlay.companion) {
        if(!g.companionStore.enabled()){StopKeyboardPlay(false,true);return;}
        g.companionModel.KeyboardDrive(keyboardPlay.input.Direction(),keyboardPlay.input.Running(),jumpRequest);
        return;
    }
    keyboardPlay.queuedJump=keyboardPlay.queuedJump||jumpRequest;
    const auto physical=g.physics.CurrentPose();
    if(keyboardPlay.gaitTransition.Finish(ticks))
        g.gait.SetAuthoredPhase(cat::video_actions::GaitArrivalPhase(static_cast<unsigned>(g.preferences.character),keyboardPlay.gaitTransition.ToRun()));
    if(keyboardPlay.jumping) {
        if(g.jumpPending||!physical.grounded||!g.landedAt||ticks<g.landedAt)return;
        ULONGLONG settleMs=650;
        if(const auto* jump=LoadedCareSprite(cat::sprite_sequence::Clip::Jump,g.preferences.character))
            settleMs=std::max<ULONGLONG>(settleMs,cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.outro));
        if(ticks-g.landedAt<settleMs)return;
        // Return through the same planted side pose used by ordinary jumps.
        SetMotion(Motion::Idle,3600000,ticks);g.manualMotionActive=true;
        keyboardPlay.serial=g.motionSerial;keyboardPlay.jumping=false;keyboardPlay.direction=0;
        keyboardPlay.returning=true;
        return;
    }
    if(keyboardPlay.returning) {
        if(g.waitingForStop||!g.groundArtBridge.Neutral())return;
        keyboardPlay.returning=false;
    }
    const int direction=keyboardPlay.input.Direction();
    const bool running=keyboardPlay.input.Running();
    if(direction)g.direction=direction;
    if(g.runningTurn.Active()||keyboardPlay.gaitTransition.Active()) {
        const double speed=keyboardPlay.gaitTransition.Active()?keyboardPlay.gaitTransition.MotorSpeed(ticks):
            running?RegisteredRunSpeed():RegisteredWalkSpeed();
        g.speed=direction&&direction==g.facing?speed*g.dpiScale:0;
        keyboardPlay.direction=direction;keyboardPlay.running=running;
        return;
    }
    if(keyboardPlay.queuedJump&&physical.grounded&&!g.jumpPending) {
        keyboardPlay.queuedJump=false;
        SetMotion(Motion::Jump,5000,ticks,true);g.speed=0;g.manualMotionActive=true;
        keyboardPlay.serial=g.motionSerial;keyboardPlay.jumping=true;keyboardPlay.direction=0;
        return;
    }
    const Motion desired=direction?(running?Motion::Zoomies:Motion::Walk):Motion::Idle;
    if(g.motion!=desired) {
        if(cat::animation::Walking(g.motion)&&cat::animation::Walking(desired)) {
            // Speed intent is not a new action owner. Keep the stance, stride,
            // entrance and serial instead of replaying their first drawing.
            if(direction==g.facing) {
                const bool actualRun=g.gait.AuthoredMode()==cat::authored_locomotion::Mode::Run;
                if(running!=actualRun&&g.groundArtBridge.Side()&&std::abs(WalkingVelocity(physical))>4)
                    if(const auto* run=LoadedCareSprite(cat::sprite_sequence::Clip::Run,g.preferences.character)) {
                        const auto range=running?run->layout->program.intro:run->layout->program.outro;
                        keyboardPlay.gaitTransition.Begin(running,ticks,cat::sprite_sequence::Duration(run->layout->program,range),
                            std::abs(WalkingVelocity(physical))/(cat::appearance::VisualModifiers(g.nutrition,g.preferences.character).speed*
                                cat::species::ProfileFor(g.preferences.character).movementSpeedMultiplier),running?RegisteredRunSpeed():RegisteredWalkSpeed());
                    }
                g.motion=desired;g.walkingMotion=desired;
            }
        } else {
            SetMotion(desired,3600000,ticks,true);g.manualMotionActive=true;keyboardPlay.serial=g.motionSerial;
        }
    }
    g.speed=(direction?(running?RegisteredRunSpeed():RegisteredWalkSpeed()):0)*g.dpiScale;
    if(keyboardPlay.gaitTransition.Active())g.speed=keyboardPlay.gaitTransition.MotorSpeed(ticks)*g.dpiScale;
    keyboardPlay.direction=direction;keyboardPlay.running=running;
}

void StartManualMotion(Motion motion,ULONGLONG actionTicks=0) {
    // Recheck at dispatch: a supporting window or update can change after the menu opens.
    if (!ManualMotionAvailable()) return;
    if(motion==Motion::Jump && g.jumpPending)return;
    if(g.manualWakePending&&g.motion==Motion::Stretch&&g.wakingFromSleep) {
        g.manualWakeMotion=motion;return;
    }
    const auto ticks = actionTicks?actionTicks:GetTickCount64();
    if (g.brain) g.brain->Interrupt(ticks);
    cursorInteraction = {};
    g.prank.Clear(); g.bubbleUntil = 0;
    if(g.motion==Motion::Sleep) {
        SetMotion(Motion::Stretch,3500,ticks);
        g.manualWakePending=true;g.manualWakeMotion=motion;g.manualMotionActive=true;
        g.toyRewardPending=false;return;
    }
    // Use the existing safe motor bounds and head toward the larger clear space.
    const auto bounds = MovementBoundsLogical();
    if(motion!=Motion::Jump||std::abs(WalkingVelocity(g.physics.CurrentPose()))<8)
        g.direction = g.physics.CurrentPose().x <= (bounds.first + bounds.second) * .5 ? 1 : -1;
    SetMotion(motion, motion == Motion::Walk ? 5000 : motion == Motion::Zoomies ? 3200 : 3000,ticks);
    g.speed = (motion == Motion::Walk ? RegisteredWalkSpeed() :
        motion == Motion::Zoomies ? RegisteredRunSpeed() : 0) * g.dpiScale;
    g.manualMotionActive = true;
    // SetMotion cancels any approach/story and disengages a held box or toy.
    // The prop remains on the floor and can be rediscovered after the quiet interval.
    g.toyRewardPending = false;
}

void StartWallClimb(ULONGLONG actionTicks=0) {
    if(!ManualMotionAvailable()||g.wallPhase!=App::WallPhase::None)return;
    using C=cat::sprite_sequence::Clip;
    if(!LoadedCareSprite(C::Climb,g.preferences.character))return;
    const auto ticks=actionTicks?actionTicks:GetTickCount64();
    if(g.brain)g.brain->Interrupt(ticks);
    cursorInteraction={};g.prank.Clear();g.bubbleUntil=0;
    SetMotion(Motion::Walk,45000,ticks);
    const double width=(g.work.right-g.work.left)/g.dpiScale;
    const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
    const auto bounds=MovementBoundsLogical();
    const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
    const double edge=std::max(bounds.second,width-48*growth*body.bodyWidth);
    const auto budget=static_cast<ULONGLONG>(std::max(45000.,
        std::max(0.,edge-g.physics.CurrentPose().x)/std::max(10.,std::min(55.,RegisteredWalkSpeed()))*1000+15000));
    g.physics.SetBounds(bounds.first,edge);
    g.wallBounds=true;g.wallPhase=App::WallPhase::Approach;g.wallDeadline=ticks+budget;g.nextDecision=ticks+budget;
    g.direction=g.facing=1;g.speed=RegisteredWalkSpeed()*g.dpiScale;
    g.manualMotionActive=true;g.toyRewardPending=false;
}

void StartFlyHunt(ULONGLONG actionTicks=0) {
    if(!ManualMotionAvailable())return;
    using C=cat::sprite_sequence::Clip;
    const auto* asset=LoadedCareSprite(C::FlyHunt,g.preferences.character);
    if(!asset)return;
    const auto ticks=actionTicks?actionTicks:GetTickCount64();
    if(g.brain)g.brain->Interrupt(ticks);
    cursorInteraction={};g.prank.Clear();g.bubbleUntil=0;
    SetMotion(Motion::Watch,cat::sprite_sequence::ProgramDuration(asset->layout->program),ticks);
    g.flyActive=true;g.flySerial=g.motionSerial;
    g.flyFacing=g.physics.CurrentPose().x<(g.work.right-g.work.left)/g.dpiScale/2?1:-1;
    g.manualMotionActive=true;g.speed=0;g.toyRewardPending=false;
    g.nextFlyHunt=ticks+static_cast<ULONGLONG>(Random(120000,300000));
}

void FinishManualMotion(ULONGLONG ticks) {
    if(g.manualWakePending&&g.manualMotionActive&&g.motion==Motion::Stretch&&ticks>=g.nextDecision&&
            !g.waitingForStop&&g.physics.CurrentPose().grounded) {
        const auto requested=g.manualWakeMotion;g.manualWakePending=false;
        StartManualMotion(requested,ticks);return;
    }
    const auto* jump=LoadedCareSprite(cat::sprite_sequence::Clip::Jump,g.preferences.character);
    const bool jumpRecovered=g.motion==Motion::Jump&&g.jumpLaunched&&g.landedAt&&ticks>=g.landedAt&&
        jump&&ticks-g.landedAt>=cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.outro);
    if (g.wallPhase==App::WallPhase::None && !g.runningTurn.Active() && !KeyboardPlayActive() && g.manualMotionActive && (ticks >= g.nextDecision||jumpRecovered) && !g.waitingForStop &&
            g.physics.CurrentPose().grounded && !g.jumpPending)
        BeginAutonomousRest(ticks);
}

void RunCommand(UINT command,ULONGLONG actionTicks=0) {
    if(command==2305)return; // Retired mode command remains inert, including queued messages.
    if(command!=kKeyboardPlayCommand)StopKeyboardPlay(false,true);
    if(command>=kCharacterCommandBase && command<kCharacterCommandBase+cat::kCharacterCount){if(!g.furniture.Owned())SelectCharacter(static_cast<cat::Character>(command-kCharacterCommandBase));return;}
    switch (command) {
    case kFurnitureFirst: RequestPrimaryFurniture(cat::furniture::Kind::Tower); break;
    case kFurnitureFirst+1: RequestPrimaryFurniture(cat::furniture::Kind::Scratcher); break;
    case kFurnitureFirst+2: RequestPrimaryFurniture(cat::furniture::Kind::Box); break;
    case kManualWalkCommand: StartManualMotion(Motion::Walk,actionTicks); break;
    case kManualRunCommand: StartManualMotion(Motion::Zoomies,actionTicks); break;
    case kManualJumpCommand: StartManualMotion(Motion::Jump,actionTicks); break;
    case kWallClimbCommand: StartWallClimb(actionTicks); break;
    case kFlyHuntCommand: StartFlyHunt(actionTicks); break;
    case kWorkInterferenceCommand: ChangeInteractionSettings(true); break;
    case kSeasonalEventsCommand: ChangeInteractionSettings(false); break;
    case kCursorPlayCommand: ChangeInteractionSettings(false,true); break;
    case kKeyboardPlayCommand: ToggleKeyboardPlay(); break;
    case kCompanionToggle: ToggleCompanion(); break;
    case kCompanionFeed: FeedCompanion(false); break;
    case kCompanionTreat: FeedCompanion(true); break;
    case kCompanionFish: FeedCompanionFood(cat::feeding::FoodKind::Fish); break;
    case kCompanionStatus: ShowCompanionStatus(); break;
    case FeedCommand: Care(false); break;
    case SnackCommand: Care(true); break;
    case kFishCommand: CareFood(cat::feeding::FoodKind::Fish); break;
    case StatusCommand: ShowPetStatus(); break;
    case PauseCommand: if (g.brain) g.brain->Interrupt(GetTickCount64()); g.pet.roamingPaused = !g.pet.roamingPaused; g.prank.Clear(); SetMotion(Motion::Idle, 5000); SavePet(); break;
    case HideCommand: ToggleHidden(); break;
    case BackupCommand: ExportBackup(); break;
    case FolderCommand: ShellExecuteW(g.window, L"open", g.directory.c_str(), nullptr, nullptr, SW_SHOWNORMAL); break;
    case QuitCommand: PostMessageW(g.window, WM_CLOSE, 0, 0); break;
    case CreamCommand: SelectCharacter(cat::Character::Cream); break;
    case SilverCommand: break; // Retired saved command.
    case UpdateCheckCommand: StartUpdateCheck(true); break;
    case UpdateViewCommand: ShowUpdateDetails(); break;
    case UpdateAutomaticCommand: ToggleAutomaticUpdates(); break;
    }
}
HMENU BuildPetMenu() {
    HMENU menu = CreatePopupMenu();
    if (!menu) return nullptr;
    const auto age = cat::Age(g.pet.bornUtc, UtcNow());
    const std::wstring title = L"옆자리 고양이 · 함께 " + std::to_wstring(age.days + 1) + L"일";
    AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, title.c_str()); AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, FeedCommand, L"밥 주기\tCtrl+Alt+F");
    AppendMenuW(menu, MF_STRING, SnackCommand, L"츄르 주기\tCtrl+Alt+T");
    AppendMenuW(menu, MF_STRING | (cat::feeding::CanOfferFish(g.preferences.character) ? MF_ENABLED : MF_GRAYED),
        kFishCommand, L"생선 주기");
    HMENU actions = CreatePopupMenu();
    const UINT actionEnabled = ManualMotionAvailable() ? MF_ENABLED : MF_GRAYED;
    AppendMenuW(actions,MF_STRING | (g.furniture.Requested()?MF_GRAYED:MF_ENABLED),kFurnitureFirst,L"버섯 캣타워 오르내리기");
    AppendMenuW(actions,MF_STRING | (g.furniture.Requested()?MF_GRAYED:MF_ENABLED),kFurnitureFirst+1,L"선인장 스크래처 긁기");
    AppendMenuW(actions,MF_STRING | (g.furniture.Requested()?MF_GRAYED:MF_ENABLED),kFurnitureFirst+2,L"고양이 귀 박스에 쏙!");
    AppendMenuW(actions, MF_STRING | actionEnabled, kManualWalkCommand, L"걷기");
    AppendMenuW(actions, MF_STRING | actionEnabled, kManualRunCommand, L"달리기");
    AppendMenuW(actions, MF_STRING | actionEnabled, kManualJumpCommand, L"점프하기");
    AppendMenuW(actions, MF_STRING | actionEnabled, kWallClimbCommand, L"오른쪽 가장자리 오르기");
    AppendMenuW(actions, MF_STRING | actionEnabled, kFlyHuntCommand, L"파리 사냥하기");
    AppendMenuW(menu, MF_POPUP | MF_STRING, reinterpret_cast<UINT_PTR>(actions), L"행동시키기");
    HMENU companionMenu = CreatePopupMenu();
    AppendMenuW(companionMenu, MF_STRING | (g.companionStore.enabled() ? MF_CHECKED : MF_UNCHECKED),
        kCompanionToggle, g.companionStore.available() ? L"두 번째 동물 함께 지내기" : L"두 번째 동물 만나기");
    if (g.companionStore.available()) {
        const UINT enabled = g.companionStore.enabled() ? MF_ENABLED : MF_GRAYED;
        AppendMenuW(companionMenu, MF_STRING | enabled, kCompanionFeed, L"두 번째 동물에게 밥 주기");
        AppendMenuW(companionMenu, MF_STRING | enabled, kCompanionTreat, L"두 번째 동물에게 간식 주기");
        AppendMenuW(companionMenu, MF_STRING | enabled |
            (cat::feeding::CanOfferFish(g.companionStore.state.preferences.character) ? MF_ENABLED : MF_GRAYED),
            kCompanionFish, L"두 번째 고양이에게 생선 주기");
        AppendMenuW(companionMenu, MF_STRING, kCompanionStatus, L"두 번째 동물의 성장 기록");
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(companionMenu), L"두 마리 함께 키우기");
    HMENU characters = CreatePopupMenu();
    for(auto character:cat::kAvailableCharacters) AppendMenuW(characters,MF_STRING,kCharacterCommandBase+static_cast<int>(character),cat::CharacterName(character));
    CheckMenuRadioItem(characters,kCharacterCommandBase,kCharacterCommandBase+cat::kCharacterCount-1,kCharacterCommandBase+static_cast<int>(g.preferences.character),MF_BYCOMMAND);
    AppendMenuW(menu, MF_POPUP | MF_STRING, reinterpret_cast<UINT_PTR>(characters), L"캐릭터 선택");

    AppendMenuW(menu, MF_STRING, StatusCommand, L"생일과 성장 기록"); AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (g.pet.roamingPaused ? MF_CHECKED : MF_UNCHECKED), PauseCommand, L"이 자리에서 쉬기");
    AppendMenuW(menu, MF_STRING | (g.workInterference ? MF_CHECKED : MF_UNCHECKED), kWorkInterferenceCommand, L"업무 방해 모드 · 커서와 놀기");
    AppendMenuW(menu, MF_STRING | (g.cursorPlay ? MF_CHECKED : MF_UNCHECKED),kCursorPlayCommand,L"마우스 포인터와 놀기");
    AppendMenuW(menu, MF_STRING | (KeyboardPlayActive()?MF_CHECKED:MF_UNCHECKED),kKeyboardPlayCommand,L"키보드로 놀기\tCtrl+Alt+M");
    AppendMenuW(menu, MF_STRING | (g.interactionSettings.seasonalEvents ? MF_CHECKED : MF_UNCHECKED), kSeasonalEventsCommand, L"계절·기념일 이벤트");
    AppendMenuW(menu, MF_STRING, HideCommand, g.hidden ? L"고양이 보이기\tCtrl+Alt+H" : L"잠깐 숨기기\tCtrl+Alt+H");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr); AppendMenuW(menu, MF_STRING, BackupCommand, L"성장 기록 따로 백업하기…");
    AppendMenuW(menu, MF_STRING, FolderCommand, L"기록 폴더 열기");
    HMENU updateMenu = CreatePopupMenu();
    AppendMenuW(updateMenu, MF_STRING | MF_GRAYED, 0, L"현재 버전 " YEOPJARI_VERSION_WSTRING);
    if(g.meshWalkReview)AppendMenuW(updateMenu,MF_STRING|MF_GRAYED,0,L"새 걷기 검토 모드 (미승인)");
    const bool updateBusy = updates.operation != UpdateState::Operation::None;
    const wchar_t* checkLabel = updates.operation == UpdateState::Operation::Downloading ? L"업데이트 다운로드 중…"
        : updates.operation == UpdateState::Operation::Checking ? L"새 버전 확인 중…" : L"업데이트 확인…";
    AppendMenuW(updateMenu, MF_STRING | (updateBusy ? MF_GRAYED : MF_ENABLED), UpdateCheckCommand, checkLabel);
    if (updates.hasUpdate) {
        const auto label = L"v" + UpdateText(updates.available.versionText) + L" 변경 내용과 업데이트…";
        AppendMenuW(updateMenu, MF_STRING | (updateBusy ? MF_GRAYED : MF_ENABLED), UpdateViewCommand, label.c_str());
    }
    AppendMenuW(updateMenu, MF_STRING | (updates.automatic ? MF_CHECKED : MF_UNCHECKED) | (updates.feed.empty() ? MF_GRAYED : MF_ENABLED),
        UpdateAutomaticCommand, L"새 버전 자동 알림");
    AppendMenuW(menu, MF_POPUP | MF_STRING, reinterpret_cast<UINT_PTR>(updateMenu), L"프로그램 업데이트");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, QuitCommand, L"오늘은 여기까지 · 종료");
    return menu;
}
POINT PetMenuAnchor(const RECT& actor,const RECT& work,UINT& alignment) {
    const bool right=work.right-actor.right>=actor.left-work.left;
    alignment=right?TPM_LEFTALIGN:TPM_RIGHTALIGN;
    return {right?actor.right:actor.left,std::clamp<LONG>(actor.top,work.top,std::max(work.top,work.bottom-1))};
}
UINT TrackPetContextMenu(HMENU menu,HWND owner,POINT point) {
    RECT actor{};
    if(!GetWindowRect(owner,&actor))return 0;
    if(owner==g.window && g.surface.pixels) {
        RECT alpha{g.surface.width,g.surface.height,0,0};
        for(int y=0;y<g.surface.height;++y)for(int x=0;x<g.surface.width;++x)
            if(g.surface.pixels[(static_cast<std::size_t>(y)*g.surface.width+x)*4+3]>22) {
                alpha.left=std::min<LONG>(alpha.left,x);alpha.top=std::min<LONG>(alpha.top,y);
                alpha.right=std::max<LONG>(alpha.right,x+1);alpha.bottom=std::max<LONG>(alpha.bottom,y+1);
            }
        if(alpha.right>alpha.left && alpha.bottom>alpha.top) {
            alpha.left+=actor.left;alpha.right+=actor.left;
            alpha.top+=actor.top;alpha.bottom+=actor.top;actor=alpha;
        }
    }
    // A taskbar-height popup is moved upward by Windows. Anchoring it inside
    // the clicked body can consequently cover the entire layered cat. Keep
    // the popup beside the actor, including its transparent-window margins.
    InflateRect(&actor,12,12);
    const bool visible=IsWindowVisible(owner)!=FALSE;
    const bool bodyClick=visible&&PtInRect(&actor,point);
    MONITORINFO monitor{};monitor.cbSize=sizeof(monitor);
    const auto target=bodyClick?MonitorFromRect(&actor,MONITOR_DEFAULTTONEAREST):MonitorFromPoint(point,MONITOR_DEFAULTTONEAREST);
    if(!GetMonitorInfoW(target,&monitor))return 0;
    UINT alignment=TPM_LEFTALIGN;
    if(bodyClick)point=PetMenuAnchor(actor,monitor.rcWork,alignment);
    else {
        // Tray and keyboard/cursor invocation keeps its own screen anchor.
        point.x=std::clamp<LONG>(point.x,monitor.rcWork.left,monitor.rcWork.right-1);
        point.y=std::clamp<LONG>(point.y,monitor.rcWork.top,monitor.rcWork.bottom-1);
    }
    TPMPARAMS placement{};placement.cbSize=sizeof(placement);
    if(visible)placement.rcExclude=actor;
    return TrackPopupMenuEx(menu,TPM_RETURNCMD|TPM_NONOTIFY|TPM_RIGHTBUTTON|
        alignment,point.x,point.y,owner,&placement);
}
void ShowMenu(POINT point) {
    if (g.menuOpen || g.closing || updates.applying) return;
    StopKeyboardPlay(false,true);
    HMENU menu = BuildPetMenu();
    if (!menu) return;
    if (point.x == -1 && point.y == -1) GetCursorPos(&point);
    g.menuOpen = true; g.prank.Clear();
    SetForegroundWindow(g.window); // Only after an explicit context-menu request, never from a timer or care hotkey.
    UINT choice = TrackPetContextMenu(menu,g.window,point);
    PostMessageW(g.window, WM_NULL, 0, 0); DestroyMenu(menu); g.menuOpen = false;
    if (choice) RunCommand(choice);
}
bool ToyInteractionAvailable() {
    const auto physical=g.physics.CurrentPose();
    return !g.furniture.Owned() && !cat::toy::Retired(g.toy) && !cat::toy::Retired(g.toySession.kind) &&
        cat::toy::InteractionAllowed(physical.grounded,physical.onPlatform,g.pet.roamingPaused,
        g.manualMotionActive || g.hidden || g.menuOpen || g.dragging || g.perch.active || g.perch.transitioning || g.waitingForStop ||
        g.lifeSequenceCount || g.lifeCrossing.Active() || g.physics.Hanging() || g.smallBoxEvent);
}

void AdvanceToyObjects(double elapsed) {
    const bool paused=g.pet.roamingPaused || g.hidden || g.menuOpen || g.dragging;
    if (g.toy==ToyKind::Ball) {
        g.toySession.ballPounceEnabled=true;
        PrepareBallMovie(false,static_cast<unsigned>(g.preferences.character));
        g.toySession.ballPounceUnavailable|=BallMovieFailed(false);
        // Floor toys retain work-area bounds while the cat visits a window.
        const double width=(g.work.right-g.work.left)/g.dpiScale;
        const double margin=std::min(96.0,width*.5);
        // Activity selection must never shrink a live physics world. Both
        // source programs can approach these fixed, reachable floor bounds.
        const auto [low,high]=cat::toy::RollingBounds(width,margin,width-margin,12.);
        g.toyBall.Advance(elapsed,g.work.left/g.dpiScale+low,g.work.left/g.dpiScale+high,paused);
        g.toyX=g.toyBall.x*g.dpiScale;
    } else {
        ReleaseBallMovie(false);
        if(g.toy==ToyKind::FishingRod)g.toyLure.Advance(elapsed,paused||
            (g.toyEngaged&&(g.toySession.phase==cat::toy::Phase::Inspect||g.toySession.phase==cat::toy::Phase::Interact)));
    }
}

void AdvanceAutomaticToy(double elapsed) {
    RetireRemovedBox();
    const auto physical=g.physics.CurrentPose();
    cat::toy::AutoInput input;
    input.paused=g.manualMotionActive || g.pet.roamingPaused || g.hidden || g.menuOpen || g.dragging;
    if (input.paused || !std::isfinite(elapsed) || elapsed<=0 || elapsed>.25) return;
    input.visibleKind=g.toy;
    input.phase=g.toySession.phase;
    input.ballSettled=g.toyBall.grounded && std::abs(g.toyBall.velocity)<.5 &&
        std::abs(g.toyBall.verticalVelocity)<.5;
    input.protectedUse=g.smallBoxEvent;
    const bool calm=g.motion==Motion::Idle || g.motion==Motion::Watch || g.motion==Motion::Loaf;
    input.eligible=calm && CanStartAutonomousStory(GetTickCount64()) && ToyInteractionAvailable() && std::abs(WalkingVelocity(physical))<=2 &&
        !g.toyEngaged && !g.approachingUser && !g.memorySequenceCount && !EnvironmentBusy() &&
        !g.companionModel.Busy() && g.pendingCare<0 && !g.jumpPending && !g.jumpLaunched;
    const auto decision=g.automaticToy.Advance(elapsed,input,static_cast<std::uint32_t>(g.random()));
    if (decision.action==cat::toy::AutoAction::Place) {
        PlaceToy(decision.kind);
    } else if (decision.action==cat::toy::AutoAction::Retire && g.toy==decision.kind) {
        const bool wasEngaged=g.toyEngaged;
        g.toy=ToyKind::None; g.toyEngaged=false; g.approachingToy=false;
        g.toyContact=false; g.toyRewardPending=false; g.toySession.Cancel();
        g.toyLure={}; g.nextToyAction=0;
        // Expiry can interrupt a stuck approach, but a finished item's cleanup
        // must not replace a meal, companion interaction or other new action.
        if (wasEngaged) SetMotion(Motion::Watch,900);
        if (g.toyWindow) ShowWindow(g.toyWindow,SW_HIDE);
    }
}

Motion ToySessionMotion() {
    if(cat::toy::Retired(g.toy)||cat::toy::Retired(g.toySession.kind))return Motion::Idle;
    using Phase=cat::toy::Phase;
    switch(g.toySession.phase) {
    case Phase::Approach: case Phase::Exit: return Motion::Walk;
    case Phase::Enter: return Motion::Stalk;
    case Phase::Inspect: return g.toy==ToyKind::Catnip ? Motion::Groom : Motion::Watch;
    case Phase::Interact:
        if (g.toy==ToyKind::Ball || g.toy==ToyKind::FishingRod) return Motion::ToyPaw;
        if (g.toy==ToyKind::Catnip) return Motion::BellyRoll;
        if (g.toy==ToyKind::Cushion) return Motion::Knead;
        return Motion::Watch;
    case Phase::Rest: return g.toy==ToyKind::Ball?Motion::Watch:Motion::Groom;
    case Phase::Sleep: return Motion::Sleep;
    case Phase::BoxExit: return Motion::Watch; // Retired cardboard-box phase.
    default: return Motion::Watch;
    }
}

void ApplyToyPhase(ULONGLONG ticks) {
    RetireRemovedBox();
    if (g.toy == ToyKind::None) return;
    if (g.toyAppliedRevision==g.toySession.revision) return;
    const auto phase=g.toySession.phase;
    // A cat napping on the cushion wakes with its own filmed stretch before it
    // walks off. Starting the next phase at once cut from the curled sleeper to
    // a seated cat in a single frame. The phase stays unapplied until then.
    if(phase!=cat::toy::Phase::Sleep&&g.toyEngaged) {
        if(g.motion==Motion::Sleep) {
            g.toyDispatching=true;SetMotion(Motion::Stretch,3500,ticks);g.toyDispatching=false;
            return;
        }
        if(g.motion==Motion::Stretch&&g.wakingFromSleep&&ticks<g.nextDecision)return;
    }
    g.toyAppliedRevision=g.toySession.revision;
    if (phase==cat::toy::Phase::Wait) {
        g.toyEngaged=false; g.approachingToy=false;
        g.nextToyAction=ticks+static_cast<ULONGLONG>(cat::toy::Duration(g.toy,phase));
        g.toyDispatching=true; SetMotion(Motion::Watch,900,ticks); g.toyDispatching=false;
        return;
    }
    g.toyMotion=ToySessionMotion();
    using Clip=cat::sprite_sequence::Clip;
    const auto phaseClip=g.toyMotion==Motion::Groom?Clip::Groom:g.toyMotion==Motion::Knead?Clip::Knead:
        phase==cat::toy::Phase::Interact&&g.toy==ToyKind::Ball?Clip::BallPlay:
        phase==cat::toy::Phase::Interact&&g.toy==ToyKind::FishingRod?Clip::ToyPlay:Clip::None;
    if(const auto* asset=LoadedCareSprite(phaseClip,g.preferences.character))
        g.toySession.authoredPhaseMs=cat::sprite_sequence::ProgramDuration(asset->layout->program);
    if(phase==cat::toy::Phase::Interact&&g.toySession.BallPounce())
        g.toySession.authoredPhaseMs=cat::ball_movie::Find(static_cast<unsigned>(g.preferences.character))->durationMs;
    if (g.toyMotion==Motion::ToyPaw) {
        const double target=g.toyX+(g.toy==ToyKind::FishingRod ? g.toyLure.offset*g.dpiScale : 0);
        g.direction=target<g.centerX ? -1 : 1;
        if(g.toy!=ToyKind::Ball&&std::abs(WalkingVelocity(g.physics.CurrentPose()))<=.5) {
            g.facing=g.direction;g.groundDrive.Reset(g.direction);
        }
    }
    const auto duration=cat::toy::Travels(phase) ? 30000ULL :
        static_cast<ULONGLONG>(g.toySession.PhaseDuration()+100);
    g.toyDispatching=true; SetMotion(g.toyMotion,duration,ticks); g.toyDispatching=false;
    g.speed=38*g.dpiScale;
    g.approachingToy=cat::toy::Travels(phase);
    // Autonomous play is not evidence that the user provided care.
    g.toyRewardPending=false;
}

bool MaybePlayWithToy(ULONGLONG ticks) {
    RetireRemovedBox();
    if (g.toy==ToyKind::None || !ToyInteractionAvailable()) return false;
    if (g.automaticToy.ActiveKind()==g.toy &&
            (g.automaticToy.WaitingToRetire() || g.toySession.phase==cat::toy::Phase::Wait)) return false;
    if (g.toyEngaged) return true;
    if (!CanStartAutonomousStory(ticks)) return false;
    if (EnvironmentBusy() || g.memorySequenceCount || g.companionModel.Busy() ||
            g.approachingUser || g.pendingCare>=0) return false;
    if (ticks<g.nextToyAction) return false;
    if (g.motion!=Motion::Idle && g.motion!=Motion::Walk && g.motion!=Motion::Watch &&
            g.motion!=Motion::Loaf && g.motion!=Motion::Groom) return false;
    if (g.brain) g.brain->Interrupt(ticks);
    g.toySession.Start(g.toy,g.toyX<g.centerX ? -1 : 1);
    g.toyEngaged=true;
    ApplyToyPhase(ticks);
    return true;
}

void DecideMotion() {
    if (!g.brain) { SetMotion(Motion::Idle, 10000); return; }
    const auto ticks = GetTickCount64();
    SYSTEMTIME local{}; GetLocalTime(&local);
    POINT cursor{}; const bool nearby = CursorNear(&cursor);
    const auto age = cat::Age(g.pet.bornUtc, UtcNow());
    SyncExperience();
    if (g.life.enabled() && WorkInterferenceEnabled() && !g.pet.roamingPaused && nearby &&
            !g.perch.active && std::abs(cursor.x-g.centerX)<90*g.dpiScale) {
        const double bond=g.memory.enabled() ? cat::memory::Summarize(g.memory.state).bond : 0;
        const auto feeling=cat::life::Summarize(g.life.state,bond);
        if (bond<35 && Random(0,1)<.16*feeling.shyness) {
            g.direction=cursor.x<g.centerX ? 1 : -1;g.speed=38*g.dpiScale;
            SetMotion(Motion::Walk,1800);return;
        }
    }
    const auto plan = g.brain->Next({ticks, age.years, g.pet.hunger, g.pet.affection,
                                    static_cast<int>(local.wHour), nearby, g.pet.roamingPaused});
    Motion selected = Motion::Idle;
    using Action = cat::behavior::Action;
    switch (plan.action) {
    case Action::Idle: selected = Motion::Idle; break;
    case Action::Walk: selected = Motion::Walk; break;
    case Action::Sleep: selected = Motion::Sleep; break;
    case Action::Groom: selected = Motion::Groom; break;
    case Action::Stretch: selected = Motion::Stretch; break;
    case Action::Watch: selected = Motion::Watch; break;
    case Action::Stalk: selected = Motion::Stalk; break;
    case Action::Pounce: selected = Motion::Pounce; break;
    case Action::Zoomies: selected = Motion::Walk; break; // The explicit minute-scale scheduler owns random runs.
    case Action::TailChase: selected = Motion::TailChase; break;
    case Action::Punch: StartPunch(); return;
    case Action::Jump: selected = Motion::Jump; break;
    case Action::EarFlick: selected = Motion::EarFlick; break;
    case Action::TailRaise: selected = Motion::TailRaise; break;
    case Action::BellyRoll: selected = Motion::BellyRoll; break;
    case Action::Loaf: selected = Motion::Loaf; break;
    case Action::Knead: selected = Motion::Knead; break;
    case Action::Peek: selected = Motion::Peek; break;
    case Action::Scratch: selected = Motion::Scratch; break;
    case Action::Sneeze: selected = Motion::Sneeze; break;
    }
    if ((selected == Motion::Watch || selected == Motion::Stalk || selected == Motion::Pounce) && nearby)
        g.direction = cursor.x < g.centerX ? -1 : 1;
    else if (selected == Motion::Walk || selected == Motion::Zoomies) g.direction = Random(0, 1) < .5 ? -1 : 1;
    g.speed = (selected==Motion::Walk?RegisteredWalkSpeed(plan.speed):
        selected==Motion::Zoomies?RegisteredRunSpeed(plan.speed):plan.speed) * g.dpiScale;
    SetMotion(selected, plan.durationMs);
    if (selected == Motion::Sneeze) {
        // The filmed sneeze winds up for about 1.3 seconds before it lands.
        Speak(L"에취!", LoadedCareSprite(cat::sprite_sequence::Clip::Sneeze,g.preferences.character)?1900:1200);
    }
}
bool ContinueMemorySequence() {
    if (!g.memorySequenceCount) return false;
    const Motion next = g.memorySequence[0];
    auto remainder = g.memorySequence;
    const auto count = g.memorySequenceCount - 1;
    for (unsigned i = 0; i < count; ++i) remainder[i] = remainder[i + 1];
    const ULONGLONG duration = next == Motion::Sleep ? 60000 : next == Motion::Loaf ? 12000 :
        next == Motion::Knead ? 5200 : next == Motion::BellyRoll ? cat::animation::kBellyRollDurationMs : 5000;
    SetMotion(next, duration);
    g.memorySequence = remainder; g.memorySequenceCount = count;
    return true;
}
bool MaybeMemoryRoutine(ULONGLONG ticks) {
    if(!CanStartAutonomousStory(ticks))return false;
    if (!g.memory.enabled() || ticks < g.nextMemoryRoutineAttempt) return false;
    const auto now = UtcNow();
    cat::routine::Context context;
    context.nowUtc = now;
    SYSTEMTIME local{}; GetLocalTime(&local);
    context.localDay = cat::DaysFromCivil(local.wYear, local.wMonth, local.wDay);
    context.localHour = local.wHour;
    context.roamingPaused = g.pet.roamingPaused;
    context.allowRare = !g.life.enabled(); // Unified life quota owns migrated long-term sequences.
    context.busy = !g.initialized || g.hidden || g.menuOpen || g.dragging || g.closing || updates.applying ||
        g.perch.transitioning || EnvironmentBusy() || g.toyEngaged || g.approachingToy || g.approachingUser || g.memorySequenceCount ||
        g.lifeSequenceCount || g.lifeCrossing.Active() || g.physics.Hanging() ||
        g.pendingCare >= 0 || ticks < g.bubbleUntil || g.prank.Active() || !g.physics.CurrentPose().grounded ||
        (g.motion != Motion::Idle && g.motion != Motion::Watch && g.motion != Motion::Walk);
    if (context.busy) return false;
    auto nutrition = g.nutrition;
    cat::nutrition::Advance(nutrition, now);
    context.canRequestFood = ticks >= g.foodRequestAfter && cat::routine::CanRequestFood(g.nutrition, now);
    context.hunger = nutrition.fullness;
    context.canRequestTreat = ticks >= g.foodRequestAfter && cat::routine::CanRequestTreat(g.nutrition, now);
    POINT cursor{};
    const bool nearby = CursorNear(&cursor);
    const auto [low, high] = MovementBoundsLogical();
    const double cursorX = (cursor.x - g.work.left) / g.dpiScale;
    const auto target = cat::memory::ApproachTarget((g.centerX - g.work.left) / g.dpiScale, cursorX, low, high);
    context.cursorReachable = WorkInterferenceEnabled() && !g.companionModel.Busy() && nearby && target.has_value();
    auto decision = cat::routine::Peek(g.memory.state, context, Random(0, 1));
    using Decision = cat::routine::Decision;
    // Keep the dawn memory opportunity readable, without a second independent
    // run clock bypassing the requested 2–7 minute gap.
    if(decision==Decision::DawnZoomies)return false;
    if (decision == Decision::None) return false;
    // Persist the accepted schedule before showing it: restart cannot replay a
    // rare event. Failure leaves both the opportunity and UI state unchanged.
    const auto prior = g.memory.state;
    if (!cat::routine::Commit(g.memory.state, context, decision)) return false;
    if (!SaveMemory()) { g.memory.state = prior; g.nextMemoryRoutineAttempt = ticks + 30000; return false; }
    if (decision == Decision::LunchRequest || decision == Decision::TreatRequest) {
        if (!cat::routine::AcceptRequest(g.nutrition, decision, now)) return false;
        if (decision == Decision::LunchRequest) {
            Speak(L"점심시간이네…\n나도 밥 먹을래", 4200);
        } else {
            Speak(L"그때 그 츄르…\n조금만 줄래?", 4200);
        }
        SavePet(false);
        return true;
    }
    if (g.brain) g.brain->Interrupt(ticks);
    switch (decision) {
    case Decision::MorningStretch: SetMotion(Motion::Stretch, 3200); break;
    case Decision::DawnZoomies:
        g.speed = 120 * g.dpiScale * std::max(.45, 1.0 - std::max(0, cat::Age(g.pet.bornUtc, now).years - 6) * .065);
        g.direction = Random(0, 1) < .5 ? -1 : 1;
        SetMotion(Motion::Zoomies, 3200);
        break;
    case Decision::Approach:
        SetMotion(Motion::Walk, 30000);
        g.userTargetX = *target; g.approachingUser = true;
        break;
    case Decision::RareKnead:
        SetMotion(Motion::Knead, 5200);
        g.memorySequence[0] = Motion::Loaf; g.memorySequenceCount = 1;
        Speak(L"네 옆이 편해졌어 ♡", 3200);
        break;
    case Decision::RareGreeting:
        SetMotion(Motion::TailRaise, cat::animation::kTailRaiseDurationMs);
        g.memorySequence[0] = Motion::BellyRoll; g.memorySequence[1] = Motion::Watch; g.memorySequenceCount = 2;
        Speak(L"오래 함께한 너니까 ♡", 3200);
        break;
    case Decision::RareBond:
        SetMotion(Motion::Stretch, 3200);
        g.memorySequence = {Motion::Knead, Motion::Loaf, Motion::Sleep}; g.memorySequenceCount = 3;
        Speak(L"앞으로도 쭉…\n네 옆에 있을게", 4200);
        break;
    default: break;
    }
    return true;
}

cat::life::EventContext LifeEventContext(ULONGLONG ticks, bool decisionBoundary = false) {
    cat::life::EventContext context;
    context.nowUtc=UtcNow();
    SYSTEMTIME local{};GetLocalTime(&local);
    context.localDay=cat::DaysFromCivil(local.wYear,local.wMonth,local.wDay);
    context.sleeping=g.motion==Motion::Sleep;
    context.perched=g.perch.active;
    context.roamingPaused=g.pet.roamingPaused;
    context.seasonalEnabled=g.interactionSettings.seasonalEvents;
    context.bond=g.memory.enabled() ? cat::memory::Summarize(g.memory.state).bond : 0;
    context.inheritedRareUtc=g.memory.enabled() ? g.memory.state.lastRareUtc : 0;
    context.fullness=g.nutrition.fullness;
    context.crownWorn=false; // Legacy wardrobe values are retained only in storage.
    context.boxAvailable=false; // Cardboard box events are retired; stored event IDs stay readable.
    const auto elapsed=ticks>=g.motionStart ? ticks-g.motionStart : 0;
    unsigned requiredHits=2;
    if(const auto* punch=LoadedCareSprite(cat::sprite_sequence::Clip::Punch,g.preferences.character);
            punch && punch->layout->program.stepCount) {
        requiredHits=0;
        for(unsigned i=0;i<punch->layout->program.cueCount;++i)
            if(punch->layout->program.cues[i].events&cat::sprite_sequence::Contact)++requiredHits;
    }
    if(g.motion==Motion::Punch && elapsed>=650 && requiredHits &&
            g.punchHits>=static_cast<int>(requiredHits) && g.prank.Active()) context.trigger=cat::life::Trigger::Punch;
    else if(g.motion==Motion::TailChase && elapsed>=1600) context.trigger=cat::life::Trigger::TailChase;
    else if(g.motion==Motion::Sneeze && elapsed>=
            (LoadedCareSprite(cat::sprite_sequence::Clip::Sneeze,g.preferences.character)?1700u:1200u))
        context.trigger=cat::life::Trigger::Sneeze; // Only after the filmed sneeze has landed.
    const auto physical=g.physics.CurrentPose();
    const auto [low,high]=MovementBoundsLogical();
    context.edgeDistanceLogical=std::max(0.0,std::min(physical.x-low,high-physical.x));
    const double width=(g.work.right-g.work.left)/g.dpiScale;
    if(g.perch.active && g.physics.OnPlatform()) {
        const double left=(std::max(g.perch.rect.left,g.work.left)-g.work.left)/g.dpiScale;
        const double right=(std::min(g.perch.rect.right,g.work.right)-g.work.left)/g.dpiScale;
        const double edge=physical.x<(left+right)/2 ? left : right;
        context.edgeSupported=edge>=96 && edge<=width-96 && std::abs(physical.x-edge)<=90;
    }
    context.screenCrossingSafe=!g.perch.active && width>480 && context.edgeDistanceLogical<20 &&
        !g.toyEngaged && !g.toyContact;
    const bool calm=g.motion==Motion::Idle || g.motion==Motion::Watch || g.motion==Motion::Walk || context.sleeping;
    context.busy=!g.initialized || g.hidden || g.menuOpen || g.dragging || g.closing || updates.applying ||
        !g.physicsReady || !physical.grounded || g.perch.transitioning || g.waitingForStop || EnvironmentBusy() ||
        g.approachingToy || g.toyEngaged || g.approachingUser || g.memorySequenceCount || g.lifeSequenceCount ||
        g.lifeCrossing.Active() || g.physics.Hanging() || g.pendingCare>=0 || ticks<g.bubbleUntil ||
        (g.prank.Active() && context.trigger!=cat::life::Trigger::Punch) ||
        (!decisionBoundary && !calm && context.trigger==cat::life::Trigger::None);
    return context;
}

void ObserveLife(ULONGLONG ticks) {
    if(!g.life.enabled())return;
    const auto now=UtcNow();SYSTEMTIME local{};GetLocalTime(&local);
    cat::life::Observe(g.life.state,now,{static_cast<int>(local.wHour),g.motion==Motion::Sleep || g.motion==Motion::SleepTalk,
        now<g.lifeInteractionUntil,!g.hidden && !g.menuOpen && !g.dragging && !g.closing,g.nutrition.fullness});
    if(ticks<g.nextLifeEventAttempt)return;
    const auto prior=g.life.state;
    if(cat::life::UnlockSeasonal(g.life.state,LifeEventContext(ticks)) && !SaveLife(false)) {
        g.life.state=prior;g.nextLifeEventAttempt=ticks+30000;
    }
}

bool TryBeginEdgeHang() {
    if(!g.perch.active || !g.physics.OnPlatform())return false;
    const double left=(std::max(g.perch.rect.left,g.work.left)-g.work.left)/g.dpiScale;
    const double right=(std::min(g.perch.rect.right,g.work.right)-g.work.left)/g.dpiScale;
    const auto physical=g.physics.CurrentPose();
    return g.physics.BeginHang(physical.x<(left+right)/2 ? left : right,(g.work.bottom-g.perch.rect.top)/g.dpiScale);
}

bool ContinueLifeSequence() {
    if(!g.lifeSequenceCount)return false;
    if(g.lifeSequence[0]==Motion::BoxSit) {
        g.lifeSequenceCount=0;BeginAutonomousRest();return true;
    }
    const auto next=g.lifeSequence[0];auto remainder=g.lifeSequence;
    const auto count=g.lifeSequenceCount-1;
    for(unsigned i=0;i<count;++i)remainder[i]=remainder[i+1];
    const ULONGLONG duration=next==Motion::Sleep ? 60000 : next==Motion::Loaf ? 12000 :
        next==Motion::Knead ? 5200 : next==Motion::Zoomies ? 1800 : next==Motion::Startled ? 1000 :
        next==Motion::BellyRoll ? cat::animation::kBellyRollDurationMs : 3200;
    if(g.pet.roamingPaused && cat::animation::Travels(next)) {
        g.lifeSequenceCount=0;SetMotion(Motion::Watch,3200);return true;
    }
    g.lifeDispatching=true;SetMotion(next,duration);g.lifeDispatching=false;
    g.lifeSequence=remainder;g.lifeSequenceCount=count;g.smallBoxEvent=false;
    return true;
}

bool DispatchLifeEvent(cat::life::Event event, ULONGLONG ticks) {
    using Event=cat::life::Event;
    if(event==Event::None || event==Event::SmallBox)return false;
    if(event==Event::EdgeHang && !TryBeginEdgeHang())return false;
    if(g.brain)g.brain->Interrupt(ticks);
    switch(event) {
    case Event::PunchStartle:case Event::TailStartle:case Event::SneezeStartle:
        g.direction=g.centerX<(g.work.left+g.work.right)/2.0 ? 1 : -1;
        g.speed=125*g.dpiScale;SetMotion(Motion::Startled,850);
        g.lifeSequence[0]=Motion::Zoomies;g.lifeSequence[1]=Motion::Watch;g.lifeSequenceCount=2;
        Speak(event==Event::PunchStartle ? L"내가 했나?!" : event==Event::SneezeStartle ? L"…깜짝이야!" : L"앗, 내 꼬리!",1200);break;
    case Event::Yawn:SetMotion(Motion::Yawn,2400);break;
    case Event::SleepTalk:
        SetMotion(Motion::SleepTalk,2600);g.lifeSequence[0]=Motion::Sleep;g.lifeSequenceCount=1;
        Speak(L"냐… 츄르…",1800);break;
    case Event::Peek:SetMotion(Motion::Peek,cat::animation::kPeekDurationMs);break;
    case Event::SmallBox:return false; // Retired without renumbering saved event identifiers.
    case Event::CrownPride:SetMotion(Motion::Pride,3500);Speak(L"짐이 바로 고양이랴",2600);break;
    case Event::EdgeHang:
        SetMotion(Motion::Hang,1600);g.lifeHangUntil=ticks+1400;g.waitingForStop=false;break;
    case Event::ScreenCrossing:
        // A stroll must remain a visible physical journey. The old fade-out
        // event reset the body at the opposite edge, even on a clear desktop.
        g.lifeCrossing={};
        g.direction=g.physics.CurrentPose().x<(MovementBoundsLogical().first+MovementBoundsLogical().second)/2?1:-1;
        SetMotion(Motion::Walk,12000,ticks);g.speed=RegisteredWalkSpeed()*g.dpiScale;break;
    case Event::BondKnead:
        SetMotion(Motion::Knead,5200);g.lifeSequence[0]=Motion::Loaf;g.lifeSequenceCount=1;
        Speak(L"네 옆이 편해졌어 ♡",3200);break;
    case Event::BondGreeting:
        SetMotion(Motion::TailRaise,cat::animation::kTailRaiseDurationMs);
        g.lifeSequence[0]=Motion::BellyRoll;g.lifeSequence[1]=Motion::Watch;g.lifeSequenceCount=2;
        Speak(L"오래 함께한 너니까 ♡",3200);break;
    case Event::BondLifetime:
        SetMotion(Motion::Stretch,3200);g.lifeSequence={Motion::Knead,Motion::Loaf,Motion::Sleep};g.lifeSequenceCount=3;
        Speak(L"앞으로도 쭉…\n네 옆에 있을게",4200);break;
    case Event::Birthday:case Event::FirstWeek:case Event::FirstYear:case Event::FifthYear:
        SetMotion(Motion::TailRaise,cat::animation::kTailRaiseDurationMs);
        g.lifeSequence[0]=Motion::Knead;g.lifeSequenceCount=1;
        Speak(event==Event::FirstWeek ? L"우리 만난 지 일주일 ♡" : event==Event::FirstYear ? L"함께한 첫 일 년 ♡" :
            event==Event::FifthYear ? L"벌써 오 년…\n내 집사는 너야 ♡" : L"오늘은 내 생일이랴 ♡",4200);break;
    case Event::None:return false;
    }
    return true;
}

bool MaybeLifeEvent(ULONGLONG ticks, bool decisionBoundary) {
    if(!g.life.enabled() || ticks<g.nextLifeEventAttempt)return false;
    const auto context=LifeEventContext(ticks,decisionBoundary);
    const bool open=CanStartAutonomousStory(ticks);
    if(!open && (!decisionBoundary || ticks<g.nextDecision ||
            (context.trigger==cat::life::Trigger::None && !context.sleeping)))return false;
    const auto event=cat::life::PeekEvent(g.life.state,context);
    if(event==cat::life::Event::None)return false;
    if(!open && event!=cat::life::Event::SleepTalk && event!=cat::life::Event::PunchStartle &&
            event!=cat::life::Event::TailStartle && event!=cat::life::Event::SneezeStartle)return false;
    const auto prior=g.life.state;
    if(!cat::life::CommitEvent(g.life.state,context,event))return false;
    if(!SaveLife()) {g.life.state=prior;g.nextLifeEventAttempt=ticks+30000;return false;}
    if(DispatchLifeEvent(event,ticks))return true;
    // A moving ledge can invalidate the final physics acceptance. Restore the
    // opportunity rather than spending the pet's daily event on a failed grip.
    g.life.state=prior;SaveLife(false);g.nextLifeEventAttempt=ticks+30000;return false;
}

void UpdateLifeEvent(ULONGLONG ticks, double elapsed) {
    if(g.physics.Hanging() && !g.physics.WallClimbing() && ticks>=g.lifeHangUntil) {
        g.physics.EndHang(true);g.lifeHangUntil=0;
        g.airborneMotion=Motion::Jump;SetMotion(Motion::Startled,2000);
    }
    // Legacy in-memory crossing state has no relocation authority. The event
    // dispatcher now starts an ordinary physical walk with the normal turn.
    (void)elapsed;
    g.lifeCrossing={};
}

// Two cats that end a stroll at the same spot sit one on top of the other, and
// the one behind disappears. A strolling cat that would stop within a body's
// width of the other keeps walking a little further instead.
bool CrowdedStop(ULONGLONG ticks) {
    if(g.motion!=Motion::Walk||ticks<g.nextDecision||g.crowdHolds>=10||g.toyEngaged||g.approachingToy||
            g.approachingUser||g.manualMotionActive||!g.companionStore.enabled()||!g.companionModel.Bound())return false;
    const auto own=g.physics.CurrentPose();const auto other=g.companionModel.View(ticks).physical;
    return own.grounded&&other.grounded&&std::abs(own.lift-other.lift)<=8&&std::abs(own.x-other.x)<72;
}

void DispatchAutonomousMotion(ULONGLONG ticks) {
    if(CrowdedStop(ticks)) {g.nextDecision=ticks+400;++g.crowdHolds;return;}
    if(g.runningTurn.Active() || g.randomZoomies.Active() || g.manualMotionActive || EnvironmentBusy() || g.lifeCrossing.Active() || g.waitingForStop || g.approachingToy ||
            g.approachingUser || g.toyEngaged || g.pendingCare>=0 || g.perch.transitioning ||
            g.physics.Hanging() || ticks<g.nextDecision || !g.physics.CurrentPose().grounded ||
            g.autonomousClaimedAt==ticks || (g.companionReaction && g.companionModel.Busy()) ||
            PrimaryAuthoredCareHolding(ticks))return;
    g.autonomousDispatching=true;g.autonomousTick=ticks;
    const auto choose=[&] {
        if(g.furniture.Requested()&&!g.physics.CurrentPose().onPlatform) {
            if(!g.autonomousResting) {if(g.brain)g.brain->Interrupt(ticks);BeginAutonomousRest(ticks);}
            return;
        }
        if(!g.autonomousResting) {
            if(ContinueLifeSequence() || ContinueMemorySequence())return;
            if(MaybeLifeEvent(ticks,true))return; // Matching completed-act reactions only.
            if(g.brain && g.brain->HasContinuation()) {DecideMotion();return;}
            if(g.motion==Motion::Sleep) {SetMotion(Motion::Stretch,3500);return;}
            BeginAutonomousRest();return;
        }
        if(!CanStartAutonomousStory(ticks))return;
        if(!g.pet.roamingPaused&&g.toy==ToyKind::None&&ticks>=g.nextFlyHunt) {
            StartFlyHunt(ticks);if(g.flyActive)return;
        }
        const auto before=g.motionSerial;
        MaybeVisitWindow(ticks);
        if(g.motionSerial!=before)return;
        if(MaybeLifeEvent(ticks,true))return;
        if(MaybeMemoryRoutine(ticks)) {
            if(g.motionSerial==before)BeginAutonomousRest();
            return;
        }
        if(MaybePlayWithToy(ticks))return;
        DecideMotion();
    };
    choose();g.autonomousDispatching=false;
}

// Shared shipping host and native command tests: Box2D owns all translation, takeoff and landing.
bool AdvanceWallMotion(ULONGLONG ticks,double elapsed) {
    if(g.wallPhase==App::WallPhase::None)return false;
    const double growth=cat::GrowthScale(g.pet.bornUtc,UtcNow());
    const double width=(g.work.right-g.work.left)/g.dpiScale;
    const double normalHigh=width-std::min(96.,width/2);
    const auto body=cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
    const double wallX=std::max(normalHigh,width-48*growth*body.bodyWidth);
    auto physical=g.physics.CurrentPose();
    double speed=0;
    if(g.wallPhase==App::WallPhase::Approach) {
        if(ticks>=g.wallDeadline) {
            g.wallPhase=App::WallPhase::Return;
        } else {
            speed=cat::toy::ApproachVelocity(wallX-physical.x,std::min(55.,RegisteredWalkSpeed()),260);
            if(wallX-physical.x<2.2&&std::abs(physical.velocityX)<2) {
                SetMotion(Motion::Hang,10000,ticks);
                if(g.physics.BeginWallClimb(std::min(150.*growth,std::max(20.,(g.work.bottom-g.work.top)/g.dpiScale-180)))) {
                    g.wallPhase=App::WallPhase::Climb;g.wallStarted=ticks;g.direction=g.facing=1;
                    g.manualMotionActive=true;g.groundArtBridge.Reset();g.waitingForStop=false;
                } else g.wallPhase=App::WallPhase::Return;
            }
        }
    }
    if(g.wallPhase==App::WallPhase::Climb) {
        const auto age=ticks>=g.wallStarted?ticks-g.wallStarted:0;
        g.physics.SetWallClimbSpeed(cat::lively::ClimbSpeed(age)*growth);
        if(age>=5000)g.physics.EndWallClimb();
        if(age>=6583&&physical.grounded) {
            SetMotion(Motion::Walk,10000,ticks);
            g.wallPhase=App::WallPhase::Return;g.manualMotionActive=true;g.direction=-1;g.facing=1;g.groundDrive.Reset(1);
            if(LoadedCareSprite(cat::sprite_sequence::Clip::RunningTurn,g.preferences.character)) {
                g.runningTurn.Begin(1,-1,cat::video_actions::TurnTiming(static_cast<unsigned>(g.preferences.character)));
                g.groundArtBridge.ContinueLocomotion(ticks);
            } else g.facing=-1;
        }
    }
    if(g.wallPhase==App::WallPhase::Return&&physical.grounded) {
        g.direction=-1;
        speed=cat::toy::ApproachVelocity(normalHigh-12-physical.x,std::min(55.,RegisteredWalkSpeed()),260);
        speed=g.runningTurn.Motor(speed);
        if(!g.runningTurn.Active()&&physical.x<=normalHigh-8&&std::abs(physical.velocityX)<2) {
            g.wallPhase=App::WallPhase::None;g.wallBounds=false;
            const auto bounds=MovementBoundsLogical();g.physics.SetBounds(bounds.first,bounds.second);
            BeginAutonomousRest(ticks);return false;
        }
    }
    // The wall controller shares the ordinary planted entrance. Its motor
    // cannot move the body while the source is still standing and turning.
    if(g.groundArtBridge.HoldMotor())speed=0;
    const auto before=g.physics.RenderPose();
    g.physics.SetTargetVelocity(speed);g.physics.Update(elapsed);
    const auto rendered=g.physics.RenderPose();
    g.centerX=g.work.left+rendered.x*g.dpiScale;
    ConfigurePrimaryAuthoredStride();
    g.gait.Advance(Motion::Walk,(rendered.relativeTravelX-before.relativeTravelX)/growth,elapsed,rendered.grounded);
    if(g.groundArtBridge.ConsumeLoopReady()) {
        g.gait.SetAuthoredPhase(cat::video_actions::WalkBoundaryPhase(
            static_cast<unsigned>(g.preferences.character),g.groundArtBridge.LoopFromReversedExit()));
        // A cat already at a run when it finishes standing up accelerates
        // out of that standing drawing.
        if(g.gait.AuthoredMode()==cat::authored_locomotion::Mode::Run)g.gait.BeginAuthoredShift(true);
    }
    return true;
}

void AdvancePrimaryMotion(ULONGLONG ticks, double elapsed) {
    if(g.stopClip!=cat::sprite_sequence::Clip::None&&ticks>=g.stopUntil) {
        const auto body=g.physics.CurrentPose(),visible=g.physics.RenderPose();
        if(body.grounded&&std::max(std::abs(WalkingVelocity(body)),std::abs(WalkingVelocity(visible)))>.5) {
            // Preserve the last supported recovery drawing if real friction
            // needs another step. Never start an unrelated story mid-slide.
            g.stopUntil=ticks+16;
        } else {
            g.stopClip=cat::sprite_sequence::Clip::None;g.stopStarted=g.stopUntil=0;
            g.physics.SetBrakeGrip(1);
            if(body.grounded&&g.motion==Motion::Idle) {
                // Each stopping movie has already returned to the front rest.
                // Replaying a side-to-front Walk outro here snapped it back
                // sideways. Begin the actual quiet interval after recovery.
                g.groundArtBridge.Reset(ticks);g.waitingForStop=false;
                g.motionStart=ticks;g.autonomousClaimedAt=ticks;
                g.nextDecision=ticks+cat::behavior::Brain::NeutralRestDuration(g.random());
            }
        }
    }
    UpdatePrimaryGroundArt(ticks);
    const auto turnBody=g.physics.CurrentPose(),turnDisplay=g.physics.RenderPose();
    const bool wasTurning=g.runningTurn.Active();
    if(g.runningTurn.Advance(elapsed,turnBody.grounded,WalkingVelocity(turnBody),WalkingVelocity(turnDisplay))) {
        g.direction=g.facing=g.runningTurn.To();g.groundDrive.Reset(g.facing);
    }
    if(wasTurning&&!g.runningTurn.Active()) {
        g.groundArtBridge.ContinueLocomotion(ticks);g.gait.SetAuthoredPhase(cat::video_actions::TurnArrivalPhase(
            static_cast<unsigned>(g.preferences.character),g.gait.AuthoredMode()==cat::authored_locomotion::Mode::Run));
    }
    if(AdvanceWallMotion(ticks,elapsed))return;
    if(g.wallBounds&&g.physics.CurrentPose().grounded) {
        const auto bounds=MovementBoundsLogical();
        if(g.physics.CurrentPose().x<=bounds.second) {
            g.physics.SetBounds(bounds.first,bounds.second);g.wallBounds=false;
        }
    }
    cat::motion::AdvanceGroundStop(g.waitingForStop,g.physics.CurrentPose().grounded &&
        g.stopClip==cat::sprite_sequence::Clip::None && !g.groundArtBridge.Stopping() && !g.groundArtBridge.StartingForSideAction(),
        WalkingVelocity(g.physics.CurrentPose()),g.groundDrive,ticks,g.motionStart,g.nextDecision);
    const auto actionElapsed = ticks >= g.motionStart ? ticks - g.motionStart : 0;
    const auto body = cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
    const double growth = cat::GrowthScale(g.pet.bornUtc, UtcNow());
    const bool pounceLanded = g.motion == Motion::Pounce && g.jumpLaunched && g.physics.CurrentPose().grounded;
    double targetSpeed = cat::animation::Travels(g.motion) && (!g.pet.roamingPaused || g.manualMotionActive) && !pounceLanded ?
        g.direction * g.speed / g.dpiScale * body.speed * cat::animation::TravelFactor(g.motion, actionElapsed) : 0;
    if(!KeyboardPlayActive()&&!g.runningJump.active)
        targetSpeed*=cat::lively::Pace(actionElapsed,g.motion==Motion::Zoomies,static_cast<unsigned>(g.motionSerial));
    if (EnvironmentBusy()) targetSpeed = CursorReactionVelocity() * body.speed;
    if (g.lifeCrossing.Active() || g.physics.Hanging()) targetSpeed=0;
    if (g.approachingUser) {
        POINT cursor{};
        const auto [low, high] = MovementBoundsLogical();
        g.userTargetX = std::clamp(g.userTargetX, low, high);
        const double distance = g.userTargetX - (g.centerX - g.work.left) / g.dpiScale;
        const bool gone = !WorkInterferenceEnabled() || !CursorNear(&cursor) ||
            std::abs((cursor.x - g.work.left) / g.dpiScale - g.userTargetX) > 150;
        if (g.pet.roamingPaused || gone || ticks >= g.nextDecision ||
            (std::abs(distance) <= 2 && std::abs(WalkingVelocity(g.physics.CurrentPose())) <= 3)) {
            SetMotion(Motion::Watch, 5000); targetSpeed = 0;
        } else {
            targetSpeed = cat::toy::ApproachVelocity(distance, 18 * body.speed);
            if (targetSpeed != 0) g.direction = targetSpeed < 0 ? -1 : 1;
        }
    }
    if (g.toy==ToyKind::None) { g.toyEngaged=false; g.approachingToy=false; }
    else if (!g.toyEngaged && ticks>=g.nextToyAction) MaybePlayWithToy(ticks);
    if (g.toyEngaged) {
        const bool available=ToyInteractionAvailable();
        const auto toyBounds=MovementBoundsLogical();
        const double toyCenter=g.toyX/g.dpiScale+(g.toy==ToyKind::FishingRod ? g.toyLure.offset : 0);
        const auto catPhysical=g.physics.CurrentPose();
        const auto ballChase=g.toy==ToyKind::Ball?cat::toy::ChaseBall(g.work.left/g.dpiScale+catPhysical.x,WalkingVelocity(catPhysical),
            g.toyBall.CurrentPose(),BallPawStandOff(),g.toySession.entryDirection,
            g.work.left/g.dpiScale+toyBounds.first,g.work.left/g.dpiScale+toyBounds.second,RegisteredWalkSpeed()*body.speed):cat::toy::BallChase{};
        const auto distanceToTarget=[&]() {
            return cat::toy::SessionTarget(g.toySession,toyCenter,g.centerX/g.dpiScale,growth,
                g.work.left/g.dpiScale+toyBounds.first,g.work.left/g.dpiScale+toyBounds.second)-g.centerX/g.dpiScale;
        };
        if (available) {
            ApplyToyPhase(ticks);
            const bool arrived=g.toy==ToyKind::Ball?(ballChase.arrived&&g.facing==ballChase.direction&&!g.runningTurn.Active()):
                std::abs(distanceToTarget())<=2 && std::abs(WalkingVelocity(g.physics.CurrentPose()))<=3;
            if(g.toy==ToyKind::FishingRod&&g.toySession.phase==cat::toy::Phase::Interact&&
                    g.toySession.elapsedMs+elapsed*1000>=g.toySession.PhaseDuration()) {
                const auto point=cat::video_actions::ToyProp(static_cast<unsigned>(g.preferences.character),255);
                g.toyLure.offset=(g.centerX-g.toyX)/g.dpiScale+point.x*growth*body.bodyWidth;
                g.toyLure.velocity=0;
            }
            const bool sourceReady=!(g.toySession.phase==cat::toy::Phase::Inspect&&g.toySession.BallPounce())||
                PrepareBallMovie(false,static_cast<unsigned>(g.preferences.character));
            if (g.toySession.Advance(elapsed,sourceReady,arrived)) ApplyToyPhase(ticks);
        }
        targetSpeed=0;
        if (g.toyEngaged && available && cat::toy::Travels(g.toySession.phase) &&
                g.toyAppliedRevision==g.toySession.revision) {
            const double speed=g.toySession.phase==cat::toy::Phase::Enter ? 22 :
                g.toy==ToyKind::Ball || g.toy==ToyKind::FishingRod ? 58 : 38;
            if(g.toy==ToyKind::Ball) {
                g.toySession.entryDirection=ballChase.direction;targetSpeed=ballChase.velocity;
                g.direction=targetSpeed!=0?(targetSpeed<0?-1:1):ballChase.direction;
            } else targetSpeed=cat::toy::ApproachVelocity(distanceToTarget(),speed*body.speed);
            if (g.toy!=ToyKind::Ball&&targetSpeed!=0) g.direction=targetSpeed<0 ? -1 : 1;
        }
        if (g.toyEngaged && g.toy!=ToyKind::Ball && g.toySession.phase==cat::toy::Phase::Interact && g.motion==Motion::ToyPaw) {
            if (!g.toyContact&&g.toySession.elapsedMs>=1400&&g.toySession.elapsedMs<1800&&
                    std::abs(toyCenter-g.centerX/g.dpiScale)<=6*growth&&available) {
                g.toyContact=true;
                if (g.toy==ToyKind::FishingRod) g.toyLure.Touch(g.direction);
                if (g.toyRewardPending) { Remember(cat::memory::Event::Play); g.toyRewardPending=false; }
            }
        }
    }
    if(g.furniture.Owned())targetSpeed=g.furniture.Velocity(g.physics.CurrentPose().x,RegisteredWalkSpeed());
    targetSpeed *= cat::species::ProfileFor(g.preferences.character).movementSpeedMultiplier;
    if(g.runningJump.active)targetSpeed=g.runningJump.velocityX;
    if(CursorTravellingPounce())targetSpeed=cursorInteraction.takeoffVelocity;
    // Targeted play already brakes toward a reachable, clamped destination.
    // Free-roaming edge avoidance stopped a small cat short of a rod placed
    // at that same edge, so its approach never reached the interaction gate.
    if (!g.furniture.Owned() && !g.toyEngaged && !g.runningJump.active && g.physics.CurrentPose().grounded && targetSpeed != 0) {
        const auto support = g.physics.CurrentPose();
        const auto [low, high] = MovementBoundsLogical();
        if (cat::motion::BrakeBeforeEdge(support.x, WalkingVelocity(support), targetSpeed, low, high)) {
            if(!KeyboardPlayActive()&&!g.toyEngaged)g.direction = targetSpeed < 0 ? 1 : -1;
            if(g.motion==Motion::Zoomies&&!KeyboardPlayActive()&&!g.runningTurn.Active()&&
                    LoadedCareSprite(cat::sprite_sequence::Clip::RunningTurn,g.preferences.character)) {
                g.runningTurn.Begin(g.facing,g.direction,cat::video_actions::TurnTiming(static_cast<unsigned>(g.preferences.character)));g.groundArtBridge.ContinueLocomotion(ticks);g.waitingForStop=false;
            }
            targetSpeed = 0;
            const bool scheduledRun=g.randomZoomies.Active() && g.motion==Motion::Zoomies &&
                g.motionSerial==g.randomZoomiesSerial;
            // A scheduled run owns its entire moving-time budget. Reverse its
            // ordinary target, then let the common drive plant and turn;
            // switching to Watch here would silently cancel it at the edge.
            if (g.motion != Motion::Pounce && g.motion!=Motion::Zoomies && !scheduledRun && !KeyboardPlayActive()&&!g.toyEngaged&&!g.approachingUser) {
                if(targetSpeed>=0&&g.direction<0&&!g.pet.roamingPaused&&g.random()%5==0) {
                    StartWallClimb(ticks);if(g.wallPhase!=App::WallPhase::None)return;
                }
                BeginAutonomousRest(ticks);
            }
        }
    }
    if (g.waitingForStop) targetSpeed = 0;
    if(!g.runningJump.active && !CursorTravellingPounce() && g.groundArtBridge.HoldMotor())targetSpeed=0;
    else if(!g.runningJump.active && !CursorTravellingPounce() && g.groundArtBridge.Starting())
        targetSpeed=std::clamp(targetSpeed,-RegisteredWalkSpeed()*body.speed,
            RegisteredWalkSpeed()*body.speed);
    const auto motorPose=g.physics.CurrentPose();
    if(KeyboardPlayActive()&&g.direction!=g.facing&&!g.runningTurn.Active())targetSpeed=0;
    targetSpeed=g.runningTurn.Motor(targetSpeed);
    targetSpeed=g.groundDrive.Update(targetSpeed,WalkingVelocity(motorPose),
        WalkingVelocity(g.physics.RenderPose()),motorPose.grounded,elapsed);
    if(motorPose.grounded)g.facing=g.groundDrive.Facing();
    g.physics.SetTargetVelocity(targetSpeed);
    if (!g.waitingForStop && g.jumpPending) {
        const ULONGLONG takeoff = g.runningJump.active?cat::running_jump::Plan::PreparationMs:
            cursorInteraction.session.Action()==cat::environment::CursorAction::Pounce?CursorTakeoffMs():PrimaryTakeoffMs(g.motion==Motion::Pounce);
        if (actionElapsed >= takeoff) {
            g.jumpPending = false;
            const double speciesJump = cat::species::ProfileFor(g.preferences.character).jumpHeightMultiplier;
            const bool cursorPounce = cursorInteraction.session.Action() == cat::environment::CursorAction::Pounce;
            const bool launched = cursorPounce ? TryCursorPounce(ticks) :
                g.motion == Motion::Jump ? (g.runningJump.active?
                    g.physics.JumpWithMomentum(55 * growth * body.jump * speciesJump):
                    g.physics.Jump(55 * growth * body.jump * speciesJump)) :
                g.physics.Pounce(g.direction, 30 * growth * body.jump * speciesJump, g.pet.roamingPaused ? 0 : std::abs(targetSpeed));
            if (launched) {
                g.jumpLaunched = true; g.airborneMotion = g.motion;
                if(g.runningJump.active){g.runningJump.launched=true;g.runningJump.velocityX=g.physics.CurrentPose().velocityX;}
            } else g.runningJump={};
        }
    }
    const auto previousRendered = g.physics.RenderPose();
    g.physics.Update(elapsed);
    const auto physical = g.physics.CurrentPose();
    const auto rendered = g.physics.RenderPose();
    UpdateCursorContact(ticks, physical);
    UpdateBallPlayContact(ticks,physical);
    g.centerX = g.work.left + rendered.x * g.dpiScale;
    if (g.perch.active && physical.grounded && !physical.onPlatform) {
        // A moved ledge can be missed during an ordinary jump. A floor
        // contact must not leave the cat constrained to that old window.
        g.perch.landingOnWindow = false;
        FinishPerchTransition(ticks);
    }
    if (std::abs(WalkingVelocity(physical)) > 2) g.facing = WalkingVelocity(physical) < 0 ? -1 : 1;
    else if(physical.grounded) g.facing = g.groundDrive.Facing();
    if (g.motion == Motion::Walk || g.motion == Motion::Stalk || g.motion == Motion::Zoomies) g.walkingMotion = g.motion;
    const Motion gaitMotion=cat::motion::DisplayedMotion(g.motion,g.walkingMotion,
        rendered.grounded,g.waitingForStop,WalkingVelocity(rendered));
    ConfigurePrimaryAuthoredStride();
    g.gait.Advance(gaitMotion, (rendered.relativeTravelX-previousRendered.relativeTravelX) / growth, elapsed, rendered.grounded);
    if(g.groundArtBridge.ConsumeLoopReady()) {
        g.gait.SetAuthoredPhase(cat::video_actions::WalkBoundaryPhase(
            static_cast<unsigned>(g.preferences.character),g.groundArtBridge.LoopFromReversedExit()));
        // A cat already at a run when it finishes standing up accelerates
        // out of that standing drawing.
        if(g.gait.AuthoredMode()==cat::authored_locomotion::Mode::Run)g.gait.BeginAuthoredShift(true);
    }
    if (physical.landed) {
        g.landedAt = ticks;
        g.landingStrength = std::clamp(physical.landingSpeed / 230.0, .35, 1.0);
        if(g.runningJump.active && g.runningJump.launched) {
            const auto carried=g.runningJump;
            const bool manual=g.manualMotionActive;
            g.runningJump={};g.jumpLaunched=false;g.landedAt=0;
            Motion resume=carried.resume;
            if(KeyboardPlayActive())resume=keyboardPlay.input.Direction()?
                (keyboardPlay.input.Running()?Motion::Zoomies:Motion::Walk):Motion::Idle;
            SetMotion(resume,carried.resumeDurationMs,ticks,manual);
            g.speed=carried.baseSpeed*g.dpiScale;g.manualMotionActive=manual;
            g.groundArtBridge.ContinueLocomotion(ticks);
            if(KeyboardPlayActive()){
                keyboardPlay.serial=g.motionSerial;keyboardPlay.jumping=keyboardPlay.returning=false;
            }
        } else if(g.motion==Motion::Jump || g.motion==Motion::Pounce) {
            if(const auto* jump=LoadedCareSprite(cat::sprite_sequence::Clip::Jump,g.preferences.character))
                g.nextDecision=std::max<ULONGLONG>(g.nextDecision,ticks+
                    cat::sprite_sequence::Duration(jump->layout->program,jump->layout->program.outro));
        }
    }
    if (cat::animation::Travels(g.motion) && targetSpeed != 0) {
        const auto [low, high] = MovementBoundsLogical();
        const bool atLeft = targetSpeed < 0 && physical.x <= low + .3;
        const bool atRight = targetSpeed > 0 && physical.x >= high - .3;
        if ((atLeft || atRight)&&!g.toyEngaged) {
            if(!KeyboardPlayActive())g.direction = atLeft ? 1 : -1;
            if (!KeyboardPlayActive() && (g.motion == Motion::Walk || g.motion == Motion::Stalk)) SetMotion(Motion::Watch, 2400);
        }
    }
    if (!g.waitingForStop && g.motion == Motion::Punch) {
        int hits=cat::animation::PunchHits(actionElapsed);
        bool contact=cat::animation::PunchContact(actionElapsed);
        double contactHeight=74;
        if(const auto* punch=LoadedCareSprite(cat::sprite_sequence::Clip::Punch,g.preferences.character);
                punch && punch->layout->program.stepCount) {
            cat::sprite_sequence::Options options;options.sheetFrames=punch->layout->frameCount;
            options.durationMs=g.nextDecision-g.motionStart;
            const auto events=g.punchCues.Consume(cat::sprite_sequence::Clip::Punch,
                punch->layout->program,actionElapsed,options);
            hits=g.punchHits+static_cast<int>(events.contactCount);
            contact=cat::sprite_sequence::ProgramContactActive(cat::sprite_sequence::Clip::Punch,
                punch->layout->program,actionElapsed,options);
            contactHeight=38.89;
        }
        if (hits > g.punchHits) {
            // Consume skipped contacts after a menu or scheduler stall; don't crack
            // the screen later while the cat is already sitting innocently again.
            g.punchHits = hits;
            if (contact) {
                const double bodyScale = g.dpiScale * cat::GrowthScale(g.pet.bornUtc, UtcNow());
                const auto body = cat::appearance::VisualModifiers(g.nutrition,g.preferences.character);
                POINT paw{static_cast<LONG>(std::round(g.centerX + g.direction * 38 * bodyScale * body.bodyWidth)),
                          static_cast<LONG>(std::round(CurrentGroundY(ticks) - contactHeight * bodyScale * body.bodyHeight))};
                g.prank.Trigger(paw, g.work, g.dpiScale);
            }
        }
        if (actionElapsed >= 1000 && g.bubbleUntil < g.motionStart) Speak(L"…나 아니야", 1300);
    }
    if (g.pendingCare >= 0 && physical.grounded) ResumePendingCare();
}

void FreezePrimaryMotion(ULONGLONG ticks, ULONGLONG clockDelta) {
    const auto frozen = std::min(clockDelta, ticks >= g.motionStart ? ticks - g.motionStart : 0);
    g.motionStart += frozen; g.nextDecision += frozen;
    if (g.perch.active) g.perch.leaveAfter += frozen;
    if (g.landedAt) g.landedAt += frozen;
    if (g.lifeHangUntil) g.lifeHangUntil += frozen;
    if(g.stopUntil){g.stopStarted+=clockDelta;g.stopUntil+=clockDelta;}
    if(g.wallPhase!=App::WallPhase::None){g.wallStarted+=clockDelta;g.wallDeadline+=clockDelta;}
    g.physics.Update(0, true);
    PauseCursorReaction(clockDelta);
    g.poseTransition.Pause(clockDelta);
    g.groundArtBridge.Freeze(clockDelta);
    keyboardPlay.gaitTransition.Pause(clockDelta);
    PausePrimaryCarePresentation(clockDelta);
}

void AdvanceRandomZoomies(ULONGLONG ticks,double elapsed) {
    const bool suspended=g.hidden || g.dragging || g.menuOpen || g.closing || updates.applying;
    const bool clockAllowed=g.initialized && !suspended && !g.pet.roamingPaused &&
        std::isfinite(elapsed) && elapsed>0 && elapsed<=.25;
    const auto physical=g.physics.RenderPose();
    const bool owned=g.motion==Motion::Zoomies && g.motionSerial==g.randomZoomiesSerial &&
        !g.manualMotionActive && !g.pet.roamingPaused && !EnvironmentBusy();
    const bool mayStart=clockAllowed && CanStartAutonomousStory(ticks) && !g.perch.active &&
        !physical.onPlatform && !g.physics.Hanging() && !g.companionModel.Busy();
    const bool moving=owned && !g.runningTurn.Active() && physical.grounded && !g.waitingForStop &&
        !g.groundArtBridge.Starting() && !g.groundArtBridge.Stopping() &&
        std::abs(WalkingVelocity(physical))>10;
    const auto draw=[](std::uint64_t low,std::uint64_t high) {
        return std::uniform_int_distribution<std::uint64_t>(low,high)(g.randomZoomiesRandom);
    };
    const bool interruptedByCursor=g.randomZoomies.Active() && !owned &&
        g.motion==Motion::Zoomies && g.motionSerial==g.randomZoomiesSerial && EnvironmentBusy();
    std::uint64_t elapsedMs=0;
    if(clockAllowed) {
        const double preciseMs=elapsed*1000+g.randomZoomiesMsRemainder;
        elapsedMs=static_cast<std::uint64_t>(preciseMs);
        g.randomZoomiesMsRemainder=preciseMs-elapsedMs;
    }
    const auto event=g.randomZoomies.Update(elapsedMs,
        clockAllowed,mayStart,moving,owned,draw);
    if(interruptedByCursor)BeginAutonomousRest(ticks);
    if(event.started) {
        if(g.brain)g.brain->Interrupt(ticks);
        const auto bounds=MovementBoundsLogical();
        g.direction=physical.x<=(bounds.first+bounds.second)*.5?1:-1;
        SetMotion(Motion::Zoomies,event.runDurationMs+20000,ticks);
        g.speed=RegisteredRunSpeed()*g.dpiScale;
        g.randomZoomiesSerial=g.motionSerial;
    } else if(event.turn) {
        // Existing drive decelerates, settles the paws, turns at the neutral
        // pose and accelerates again. Never mirror a body still moving.
        g.direction=-g.direction;
    } else if(event.finished && owned)BeginAutonomousRest(ticks);
}

#include "furniture_host.hpp"

// Optional diagnostics only; ordinary startup leaves this null.
std::array<double,6>* liveAuditTimings=nullptr;
void Tick() {
    double auditMark=liveAuditTimings?MotionClock():0;
    const auto auditStep=[&](unsigned stage) {if(liveAuditTimings){const auto current=MotionClock();
        (*liveAuditTimings)[stage]=(current-auditMark)*1000;auditMark=current;}};
    PollUpdates();
    if (g.closing) return;
    const auto ticks = GetTickCount64();
    struct EpochScope {ULONGLONG prior=g.frameEpoch;explicit EpochScope(ULONGLONG now){g.frameEpoch=now;}~EpochScope(){g.frameEpoch=prior;}} epoch(ticks);
    const auto clockDelta = ticks >= g.lastTick ? ticks - g.lastTick : 0;
    g.lastTick = ticks;
    const double motionNow = MotionClock();
    double elapsed = std::max(0.0, motionNow - g.lastPhysicsTime);
    g.lastPhysicsTime = motionNow;
    RetireRemovedBox();
    const bool suspended = g.hidden || g.dragging || g.menuOpen;
    if (suspended || elapsed > .25) {
        // Freeze action time as well as the body through menus, sleep/resume,
        // and long scheduler stalls. No late takeoff or catch-up teleport.
        FreezePrimaryMotion(ticks, clockDelta);
        elapsed = 0;
        // A paused body resumes the same stride. Actual drag/teleport paths
        // already reset gait through ResetMovement().

    }
    if (!suspended && elapsed>0 && g.pet.roamingPaused && g.toyEngaged) {
        // A paused toy keeps its contact/pose clock aligned with Session time.
        // The physics update below still brakes any remaining walking speed.
        const auto frozen=std::min(clockDelta,ticks>=g.motionStart ? ticks-g.motionStart : 0);
        g.motionStart+=frozen; g.nextDecision+=frozen;
    }
    UpdateKeyboardPlay(ticks,elapsed);
    g.prank.Tick(ticks);
    if (ticks >= g.nextMaintenance) {
        KeepOnWorkArea(); SyncNutrition(UtcNow()); UpdateTrayTip(); UpdateAutoQuiet(); g.nextMaintenance = ticks + 1500;
        {static unsigned beats=0;if(++beats==20||beats==120)MemoryCheckpoint(beats==20?"running_30s":"running_180s");}
        if (!g.hidden) SetWindowPos(g.window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    auditStep(0);
    UpdatePrimaryFurniture(ticks,suspended?0:elapsed);
    auditStep(1);
    TickCompanion(ticks, elapsed);
    auditStep(2);
    if (ticks >= g.nextSave) { SavePet(); g.nextSave = ticks + 60000; }
    RefreshAnimationTimer();
    if (!g.furniture.Owned() && !g.manualMotionActive) ObserveLife(ticks);
    if (!suspended) {
        if(!g.furniture.Owned())UpdateLifeEvent(ticks,elapsed);
        AdvanceToyObjects(elapsed);
        AdvanceAutomaticToy(elapsed);
        if(!g.furniture.Owned())MaintainPerch(ticks);
        if (g.perch.transitioning) {
            UpdatePerchTransition(ticks, elapsed);
            Render();
            return;
        }
        if(elapsed>0&&!g.furniture.Owned())UpdateCursorReaction(ticks, clockDelta);
        if(elapsed>0&&!g.furniture.Owned()) { FinishManualMotion(ticks); AdvanceRandomZoomies(ticks,elapsed); DispatchAutonomousMotion(ticks); }
        if (g.perch.transitioning) { UpdatePerchTransition(ticks, elapsed); Render(); return; }
        auditStep(3);
        AdvancePrimaryMotion(ticks, elapsed);
        auditStep(4);
        MaybeAnnounceUpdate(ticks);
        if (!g.furniture.Owned() && !g.manualMotionActive && !g.waitingForStop && !EnvironmentBusy()) {
            MaybeAskForFood(ticks);
        }
        Render();
        auditStep(5);
    }
}
LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == g.taskbarCreated && g.initialized) { AddTray(); return 0; }
    switch (message) {
    case kFrameTick: if(g.frameTimer.Consume(wParam)){Tick();g.frameTimer.Complete(wParam);}return 0;
    case WM_TIMER: if (wParam == kTickTimer) Tick(); return 0;
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: { PAINTSTRUCT paint{}; BeginPaint(window, &paint); EndPaint(window, &paint); return 0; }
    case WM_NCHITTEST: {
        if(g.lifeCrossing.Opacity()<.15)return HTTRANSPARENT;
        POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        // The visible body above the ledge remains clickable (including the
        // update menu). Only the supporting app's own rectangle passes through.
        if (g.perch.active && PtInRect(&g.perch.rect, point)) return HTTRANSPARENT;
        ScreenToClient(window, &point);
        if (g.surface.pixels && point.x >= 0 && point.y >= 0 && point.x < g.surface.width && point.y < g.surface.height) {
            const BYTE alpha = g.surface.pixels[(static_cast<size_t>(point.y) * g.surface.width + point.x) * 4 + 3];
            if (alpha > 22) return HTCLIENT;
        }
        return HTTRANSPARENT;
    }
    case WM_LBUTTONDOWN: {
        if(g.furniture.Owned())return 0;
        StopKeyboardPlay(false,true);
        g.prank.Clear();
        GetCursorPos(&g.dragStart); g.dragOffset = g.centerX - g.dragStart.x;
        if (g.brain) g.brain->Interrupt(GetTickCount64());
        g.approachingToy = g.approachingUser = false; g.memorySequenceCount = 0;
        g.lifeSequenceCount=0;g.smallBoxEvent=false;g.lifeCrossing={};
        g.dragging = true; g.moved = false; SetCapture(window); return 0;
    }
    case WM_MOUSEMOVE: if (g.dragging) {
        POINT cursor{}; GetCursorPos(&cursor);
        if (!g.moved && (std::abs(cursor.x - g.dragStart.x) > 4 || std::abs(cursor.y - g.dragStart.y) > 4)) {
            if (g.perch.active || g.perch.transitioning) CancelPerch();
            g.moved = true;
        }
        if (g.moved) {
            HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
            if (monitor != g.monitor) { g.monitor = monitor; KeepOnWorkArea(true); }
            g.centerX = cursor.x + g.dragOffset; KeepOnWorkArea(); ResetMovement(); SetMotion(Motion::Idle, 3000); Render();
        }
        return 0;
    } break;
    case WM_LBUTTONUP: if (g.dragging) {
        ReleaseCapture(); g.dragging = false;
        if (!g.moved) PetCat();
        SavePet(); Render(); return 0;
    } break;
    case WM_CAPTURECHANGED: g.dragging = false; break;
    case WM_LBUTTONDBLCLK: PetCat(); Render(); return 0;
    case WM_CONTEXTMENU: ShowMenu({GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)}); return 0;
    case WM_HOTKEY:
        if (wParam == kFeedHotkey) Care(false);
        else if (wParam == kSnackHotkey) Care(true);
        else if (wParam == kHideHotkey) ToggleHidden();
        else if (wParam == kKeyboardHotkey) ToggleKeyboardPlay();
        return 0;
    case kShowExisting:
        if (g.hidden) ToggleHidden();
        Speak(L"나 여기 있어 ♡", 3000); Render(); return 0;
    case kTrayMessage: {
        if (g.menuOpen || g.closing || updates.applying) return 0;
        const UINT event = LOWORD(lParam);
        if (event == WM_CONTEXTMENU || event == WM_RBUTTONUP) {
            POINT cursor{GET_X_LPARAM(wParam), GET_Y_LPARAM(wParam)};
            if (event == WM_RBUTTONUP) GetCursorPos(&cursor); ShowMenu(cursor);
        } else if (event == WM_LBUTTONDBLCLK) { if (g.hidden) ToggleHidden(); else ShowPetStatus(); }
        return 0;
    }
    case WM_DISPLAYCHANGE: case WM_SETTINGCHANGE: if (g.initialized) { g.prank.Clear(); KeepOnWorkArea(); Render(); } return 0;
    case WM_DPICHANGED: if (g.initialized) { g.prank.Clear(); KeepOnWorkArea(); Render(); } return 0;
    case WM_WTSSESSION_CHANGE:
        if (wParam == WTS_SESSION_LOCK || wParam == WTS_SESSION_UNLOCK) {
            g.sessionLocked = wParam == WTS_SESSION_LOCK; UpdateAutoQuiet();
        }
        return 0;
    case WM_POWERBROADCAST:
        if (wParam == PBT_POWERSETTINGCHANGE && lParam) {
            const auto* setting = reinterpret_cast<const POWERBROADCAST_SETTING*>(lParam);
            if (setting->PowerSetting == kConsoleDisplayState && setting->DataLength >= sizeof(DWORD)) {
                DWORD value = 1; std::memcpy(&value, setting->Data, sizeof(value));
                g.displayOff = value == 0; UpdateAutoQuiet();
            }
        }
        return TRUE;
    case WM_QUERYENDSESSION: SavePet(false); return TRUE;
    case WM_ENDSESSION: if (wParam) { SavePet(false); } return 0;
    case WM_CLOSE: if (!g.closing) { StopKeyboardPlay(false,false);g.closing = true; updates.cancel.store(true); SavePet(false); DestroyWindow(window); } return 0;
    case WM_DESTROY:
        g.frameTimer.Disable();
        StopKeyboardPlay(false,false);
        g.prank.Shutdown();
        if (g.preciseTimer) { timeEndPeriod(1); g.preciseTimer = false; }
        KillTimer(window, kTickTimer); UnregisterHotKey(window, kFeedHotkey); UnregisterHotKey(window, kSnackHotkey); UnregisterHotKey(window, kHideHotkey);
        UnregisterHotKey(window,kKeyboardHotkey);
        if (g.tray.hWnd) Shell_NotifyIconW(NIM_DELETE, &g.tray);
        if (g.autoQuietEnabled) WTSUnRegisterSessionNotification(window);
        if (g.displayNotify) { UnregisterPowerSettingNotification(g.displayNotify); g.displayNotify = nullptr; }
        PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

int NativePerchHitTest() {
    // Exercise the production Win32 procedure on a hidden popup. No message
    // loop, visible window, mouse-up/save path or application data is involved.
    if (!g.surface.pixels || g.surface.width != 420 || g.surface.height != 320) return 50;
    constexpr wchar_t testClass[] = L"YeopjariCat.Native.PerchHitSelfTest";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc); wc.lpfnWndProc = WindowProc;
    wc.hInstance = g.instance; wc.lpszClassName = testClass;
    if (!RegisterClassExW(&wc)) return 51;
    HWND window = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        testClass, L"", WS_POPUP, 100, 100, 420, 320,
        nullptr, nullptr, g.instance, nullptr);
    if (!window) { UnregisterClassW(testClass, g.instance); return 52; }

    const int result = [&]() -> int {
        POINT origin{};
        if (!ClientToScreen(window, &origin)) return 53;
        POINT opaque{-1, -1}, transparent{-1, -1};
        for (int y = 0; y < 280; ++y) for (int x = 0; x < 420; ++x) {
            const BYTE alpha = g.surface.pixels[(static_cast<std::size_t>(y) * 420 + x) * 4 + 3];
            if (alpha >= 245 && opaque.x < 0) opaque = {x, y};
            if (alpha == 0 && transparent.x < 0) transparent = {x, y};
        }
        if (opaque.x < 0) return 54;
        if (transparent.x < 0) return 55;
        const auto hit = [&](POINT client) {
            return SendMessageW(window, WM_NCHITTEST, 0,
                MAKELPARAM(origin.x + client.x, origin.y + client.y));
        };
        g.perch.active = true; g.perch.transitioning = false;
        g.perch.hwnd = window;
        g.perch.rect = {origin.x, origin.y + 280, origin.x + 420, origin.y + 600};
        if (hit(opaque) != HTCLIENT) return 56;
        if (hit(transparent) != HTTRANSPARENT) return 57;
        // An opaque shadow/accessory over the supporting app still passes
        // through to its title bar. Restore the actual rendered pixel afterward.
        const std::size_t offset = static_cast<std::size_t>(290 * 420 + 210) * 4;
        const std::array<BYTE, 4> saved{{g.surface.pixels[offset], g.surface.pixels[offset + 1],
            g.surface.pixels[offset + 2], g.surface.pixels[offset + 3]}};
        std::fill_n(g.surface.pixels + offset, 4, static_cast<BYTE>(255));
        const auto supportHit = hit({210, 290});
        std::copy(saved.begin(), saved.end(), g.surface.pixels + offset);
        if (supportHit != HTTRANSPARENT) return 58;
        g.perch.active = false; g.perch.transitioning = true;
        if (hit(opaque) != HTCLIENT) return 59;
        g.perch.active = true; g.perch.transitioning = false;

        g.physics.Reset(500, 40, 960); g.physicsReady = true;
        g.physics.SetPlatform(250, 900, 180);
        if (!g.physics.LaunchTo(500, 180)) return 60;
        for (int i = 0; i < 180; ++i) g.physics.Update(cat::physics::kFixedStepSeconds);
        if (!g.physics.OnPlatform() || !g.physics.CurrentPose().grounded) return 61;
        const auto before = g.physics.CurrentPose();
        SendMessageW(window, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(opaque.x, opaque.y));
        if (!g.perch.active || !g.physics.OnPlatform() || !g.physics.CurrentPose().grounded ||
                g.physics.CurrentPose().lift != before.lift || !g.dragging || g.moved) return 62;
        return 0;
    }();
    if (GetCapture() == window) ReleaseCapture();
    g.dragging = g.moved = false;
    g.perch = {};
    g.physics.RemovePlatform(); g.physicsReady = false;
    DestroyWindow(window); // WM_DESTROY does not enter the save/close path.
    UnregisterClassW(testClass, g.instance);
    return result;
}

#include "native_expanded_tests.hpp"
#include "native_care_sprite_tests.hpp"
#include "native_care_cache_tests.hpp"
#include "native_frame_timer_tests.hpp"
#include "native_care_presentation_tests.hpp"
#include "native_coat_tests.hpp"
#include "native_reference_sleep_tests.hpp"
#include "native_ground_drive_tests.hpp"
#include "native_mesh_walk_tests.hpp"

int RenderSelfTest(bool meshOnly=false) {
    // Native GDI+ regression path: resources and offscreen DIBs only. This
    // deliberately runs before LoadPet, instance windows, audio or updates.
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(com)) return 30;
    GdiplusStartupInput startup;
    ULONG_PTR token = 0;
    if (GdiplusStartup(&token, &startup, nullptr) != Ok) {
        CoUninitialize();
        return 31;
    }
    int result = 0;
    std::string context = "initialization";
    try {
        result = [&]() -> int {
            if (!LoadAtlas()) return 32;
            if (!g.surface.Create(420, 320) || !g.blendFrom.Create(420, 320) ||
                    !g.blendTo.Create(420, 320)) return 33;
            const auto birthday = cat::ToUnix({2025, 1, 1});
            g.pet = cat::NewPet(birthday);
            g.nutrition = cat::nutrition::NewState(birthday, birthday);
            g.dpiScale = 1;
            if(meshOnly)return NativeMeshWalkReview(context,true);
            if(const int spriteTest=NativeCareSpriteRenderTest(context))return spriteTest;
            if(const int cacheTest=NativeCareCacheCapacityTest(context))return cacheTest;
            if(const int actualSpriteTest=NativeActualCareSpriteRenderTest(context))return actualSpriteTest;
            if(const int presentationTest=NativeCarePresentationRenderTest(context))return presentationTest;
            if(const int walkingTest=NativeAuthoredWalkingRenderTest(context))return walkingTest;
            if(const int coatTest=NativeCoatRenderTest(context))return coatTest;
            if(const int sleepReference=NativeReferenceSleepTest(context))return sleepReference;
            if(const int driveTest=NativeGroundDriveReview(context))return driveTest;
            // Archived mesh experiments are opt-in; production validates its registered authored assets above.
            DisabledCareSpriteScope canonicalArtwork;
            constexpr REAL center = 210, floor = 280;
            constexpr std::uint64_t fixedTicks = 500000;
            const auto draw = [&](const cat::animation::Pose& pose, REAL scale) {
                Graphics graphics(g.surface.image.get());
                graphics.SetCompositingMode(CompositingModeSourceCopy);
                graphics.Clear(Color(0, 0, 0, 0));
                graphics.SetCompositingMode(CompositingModeSourceOver);
                graphics.SetCompositingQuality(CompositingQualityHighQuality);
                graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
                graphics.SetSmoothingMode(SmoothingModeAntiAlias);
                graphics.SetPixelOffsetMode(PixelOffsetModeHighQuality);
                DrawAnimatedPet(graphics, pose, center + static_cast<REAL>(pose.x),
                    floor - static_cast<REAL>(pose.lift), scale);
                graphics.Flush(FlushIntentionSync);
                return graphics.GetLastStatus() == Ok;
            };
            const auto snapshot = [&] {
                return std::vector<BYTE>(g.surface.pixels,
                    g.surface.pixels + static_cast<std::size_t>(420 * 320 * 4));
            };
            constexpr std::array<cat::Outfit, 4> outfits{{cat::Outfit::None,
                cat::Outfit::BowTie, cat::Outfit::Scarf, cat::Outfit::Crown}};
            constexpr std::array<std::uint64_t, 4> samples{{0, 360, 1500, 3500}};
            for (int character=0;character<1;++character) {
                g.preferences.character = cat::Character::Cream;
                const REAL scale = 110.0f / CurrentArt().base.standingHeight;
                for (int motion = 0; motion <= static_cast<int>(Motion::BoxSit); ++motion) {
                    for (const auto elapsed : samples) {
                        const auto pose = cat::animation::Evaluate(static_cast<Motion>(motion),
                            elapsed, fixedTicks, character ? -1 : 1);
                        std::vector<BYTE> body;
                        std::size_t bodyOpaque = 0;
                        for (const auto outfit : outfits) {
                            g.preferences.outfit = outfit;
                            context = "character=" + std::to_string(character) + " motion=" + std::to_string(motion) +
                                " elapsed=" + std::to_string(elapsed) + " outfit=" + std::to_string(static_cast<int>(outfit));
                            if (!draw(pose, scale)) return 34;
                            std::size_t opaque = 0, visible = 0, coveredBody = 0;
                            for (std::size_t i = 0; i < 420 * 320 * 4; i += 4) {
                                const auto* pixel = g.surface.pixels + i;
                                const unsigned alpha = pixel[3];
                                if (pixel[0] > alpha + 1 || pixel[1] > alpha + 1 || pixel[2] > alpha + 1)
                                    return 35;
                                if (alpha >= 245) ++opaque;
                                if (alpha >= 32) ++visible;
                                if (!body.empty() && body[i + 3] >= 245 && alpha >= 245) ++coveredBody;
                            }
                            // A rendered accessory alone cannot satisfy the body
                            // coverage check. None is always the first outfit.
                            if (opaque < 500 || visible < 2000) return 36;
                            if (outfit == cat::Outfit::None) {
                                body = snapshot(); bodyOpaque = opaque;
                            } else if (coveredBody * 100 < bodyOpaque * 95 || snapshot()!=body) return 37;
                        }
                    }
                }

                // Real flight uses the velocity-driven joint pose, not the
                // elapsed-time demonstration sequence above. Exercise its
                // exact GDI+ skin path across ascent, apex and descent.
                for (const double velocity : {720.0, 120.0, 1.0, 0.0, -1.0, -120.0, -720.0}) {
                    for (const int facing : {-1, 1}) {
                        context = "airborne character=" + std::to_string(character) + " vy=" + std::to_string(velocity) + " facing=" + std::to_string(facing);
                        const auto flight = cat::animation::AirbornePose(velocity, facing);
                        if (!draw(flight, scale)) return 45;
                        std::size_t visible = 0;
                        for (std::size_t offset = 0; offset < 420 * 320 * 4; offset += 4) {
                            const auto* pixel = g.surface.pixels + offset;
                            if (pixel[0] > pixel[3] + 1 || pixel[1] > pixel[3] + 1 || pixel[2] > pixel[3] + 1)
                                return 46;
                            if (pixel[3] >= 32) ++visible;
                        }
                        if (visible < 2000) return 47;
                    }
                }

                // Ear motion must leave the planted lower body bit-identical,
                // even when the cached native Bitmap is reused and rewarped.
                g.preferences.outfit = cat::Outfit::None;
                const auto neutral = cat::animation::Evaluate(Motion::EarFlick, 0, fixedTicks, 1);
                if (!draw(neutral, scale)) return 38;
                const auto baseline = snapshot();
                const double height = CurrentArt().base.frames[4].Height * scale;
                const int firstRow = std::clamp(static_cast<int>(std::ceil(floor - .55 * height)), 0, 319);
                for (const auto elapsed : {360ULL, 1110ULL, 0ULL}) {
                    context = "ear character=" + std::to_string(character) + " elapsed=" + std::to_string(elapsed);
                    const auto pose = cat::animation::Evaluate(Motion::EarFlick, elapsed, fixedTicks, 1);
                    if (!draw(pose, scale)) return 38;
                    std::size_t compared = 0, changed = 0;
                    for (std::size_t offset = 0; offset < baseline.size(); offset += 4)
                        if ((baseline[offset + 3] >= 32 || g.surface.pixels[offset + 3] >= 32) &&
                                std::memcmp(baseline.data() + offset, g.surface.pixels + offset, 4) != 0)
                            ++changed;
                    for (int y = firstRow; y < 320; ++y) for (int x = 0; x < 420; ++x) {
                        const auto offset = static_cast<std::size_t>(y * 420 + x) * 4;
                        // The original published PNGs have interior alpha
                        // mostly 252/253, with fewer than 30 alpha255 pixels
                        // across an entire atlas. Compare their opaque-looking
                        // body pixels exactly; do not require impossible alpha255.
                        if (baseline[offset + 3] < 245) continue;
                        ++compared;
                        if (std::memcmp(baseline.data() + offset, g.surface.pixels + offset, 4) != 0)
                            return 39;
                    }
                    if (compared < 500) { context += " compared=" + std::to_string(compared); return 40; }
                    if (elapsed && changed < 5) return 42;
                }

                // At the start of a belly roll the separately rendered head
                // and body still occupy the canonical sitting pose. Their
                // source-over composition must not cut a transparent neck.
                context = "belly composition character=" + std::to_string(character);
                cat::animation::Pose canonical;
                canonical.frame = 4; canonical.joints = {};
                if (!draw(canonical, scale)) return 38;
                const auto wholeCat = snapshot();
                const auto belly = cat::animation::Evaluate(Motion::BellyRoll, 0, fixedTicks, 1);
                if (!draw(belly, scale)) return 38;
                std::size_t visibleCompared = 0, visibleLoss = 0;
                for (std::size_t offset = 0; offset < wholeCat.size(); offset += 4) {
                    if (wholeCat[offset + 3] < 32) continue;
                    ++visibleCompared;
                    const int loss = static_cast<int>(wholeCat[offset + 3]) - g.surface.pixels[offset + 3];
                    if (loss > 12) {
                        context += " loss=" + std::to_string(loss) + " x=" + std::to_string(offset / 4 % 420) +
                            " y=" + std::to_string(offset / 4 / 420);
                        return 43;
                    }
                    if (loss > 8) ++visibleLoss;
                }
                if (visibleCompared < 2000 || visibleLoss > 12) {
                    context += " compared=" + std::to_string(visibleCompared) + " lossCount=" + std::to_string(visibleLoss);
                    return 44;
                }
            }
            const int expanded = NativeExpandedRenderTest(context);
            if (expanded) return expanded;
            context = "native perch hit testing and mouse-down support";
            return NativePerchHitTest();
        }();
    } catch (...) {
        result = 41;
    }
    WriteBytes(L"render-self-test.txt", "exit=" + std::to_string(result) + " " + context + "\n");
    ReleaseAtlases();
    g.surface.Reset(); g.blendFrom.Reset(); g.blendTo.Reset();
    GdiplusShutdown(token);
    CoUninitialize();
    const std::wstring diagnostic = L"YeopjariCat --render-self-test exit=" + std::to_wstring(result) + L"\n";
    OutputDebugStringW(diagnostic.c_str());
    return result;
}

int NativeLifeHostTest() {
    // Exercise the actual host dispatch with an isolated in-memory cat. No
    // files, windows, audio devices, wall-clock aging or update requests.
    const auto now=UtcNow();
    g.pet=cat::NewPet(now-6*366*cat::life::Day);
    g.pet.updatedUtc=now;g.nutrition=cat::nutrition::NewState(g.pet.bornUtc,now,80);
    const auto savedPet=cat::Serialize(g.pet);
    g.brain=std::make_unique<cat::behavior::Brain>(g.pet.bornUtc,42);
    const std::wstring legacyPersonality=cat::behavior::ArchetypeName(g.brain->GetArchetype());
    g.life.state=cat::life::FromLegacy(g.pet,now);g.life.outcome=cat::life::storage::Outcome::Migrated;
    g.memory.state=cat::memory::FromLegacy(g.pet,now);g.memory.state.bond=80;
    g.memory.outcome=cat::memory::storage::Outcome::Migrated;
    g.work={0,0,1200,900};g.dpiScale=1;g.centerX=96;ResetMovement();
    const auto ticks=GetTickCount64();
    using Event=cat::life::Event;
    for(const auto entry:{std::pair<Event,Motion>{Event::PunchStartle,Motion::Startled},
        {Event::TailStartle,Motion::Startled},{Event::SneezeStartle,Motion::Startled},
        {Event::Yawn,Motion::Yawn},{Event::SleepTalk,Motion::SleepTalk},{Event::Peek,Motion::Peek},
        {Event::CrownPride,Motion::Pride},
        {Event::BondKnead,Motion::Knead},{Event::BondGreeting,Motion::TailRaise},
        {Event::BondLifetime,Motion::Stretch},{Event::Birthday,Motion::TailRaise},
        {Event::FirstWeek,Motion::TailRaise},{Event::FirstYear,Motion::TailRaise},{Event::FifthYear,Motion::TailRaise}}) {
        if(!DispatchLifeEvent(entry.first,ticks)||g.motion!=entry.second)return 160;
        if(cat::Serialize(g.pet)!=savedPet)return 161;
    }
    DispatchLifeEvent(Event::BondLifetime,ticks);
    for(const auto expected:{Motion::Knead,Motion::Loaf,Motion::Sleep})
        if(!ContinueLifeSequence()||g.motion!=expected)return 162;
    if(ContinueLifeSequence())return 163;
    SetMotion(Motion::Watch,2000);
    const auto beforeRetiredEvent=g.motionSerial;
    if(DispatchLifeEvent(Event::SmallBox,ticks) || g.motionSerial!=beforeRetiredEvent)return 164;
    if(g.smallBoxEvent||g.lifeSequenceCount)return 165;
    DispatchLifeEvent(Event::ScreenCrossing,ticks);
    // The former opposite-edge fade is now an ordinary, continuously visible
    // physical walk. A companion does not take over this owned story.
    if(!CompanionContext(ticks,0).primaryBusy)return 175;
    const auto strollStart=g.physics.RenderPose().x;auto priorStroll=g.physics.RenderPose();
    for(unsigned i=1;i<=180;++i) {
        const auto nowTicks=ticks+i*1000ULL/60;
        UpdateLifeEvent(nowTicks,1./60);AdvancePrimaryMotion(nowTicks,1./60);
        const auto current=g.physics.RenderPose();
        if(std::abs(current.x-priorStroll.x)>std::max(std::abs(current.velocityX),std::abs(priorStroll.velocityX))/60+1 ||
                g.lifeCrossing.Opacity()!=1)return 166;
        priorStroll=current;
    }
    if(g.lifeCrossing.Active()||g.lifeCrossing.Opacity()!=1||g.physics.CurrentPose().x-strollStart<10||
        g.physics.CurrentPose().x-strollStart>200||g.motion!=Motion::Walk||
        !g.physics.CurrentPose().grounded||g.physics.CurrentPose().lift>.1)return 166;
    g.centerX=500;ResetMovement();
    if(!g.physics.LaunchToPlatform(300,900,400,370,45))return 167;
    for(int i=0;i<600&&!g.physics.OnPlatform();++i)g.physics.Update(1.0/60);
    if(!g.physics.OnPlatform())return 168;
    g.perch.active=true;g.perch.rect={300,500,900,850};
    if(!DispatchLifeEvent(Event::EdgeHang,ticks)||!g.physics.Hanging()||g.motion!=Motion::Hang)return 169;
    for(int i=0;i<80;++i)g.physics.Update(1.0/60);
    if(!g.physics.CurrentPose().hanging)return 170;
    UpdateLifeEvent(ticks+1500,.016);
    if(g.physics.Hanging())return 171;
    g.life.state.temperament=cat::life::Temperament::Coward;
    if(std::wstring(PrimaryPersonalityLabel())!=L"겁쟁이")return 172;
    g.life.state.temperament=cat::life::Temperament::Legacy;
    if(std::wstring(PrimaryPersonalityLabel())!=legacyPersonality)return 173;
    if(cat::Serialize(g.pet)!=savedPet)return 174;
    return 0;
}

int NativeToyHostTest() {
    // This runs only from --self-test, after other in-memory host fixtures.
    // No application window, AppData loader, audio startup, save or update path.
    g.initialized=false; g.window=nullptr; g.hidden=g.menuOpen=g.dragging=g.closing=false;
    g.memory.outcome=cat::memory::storage::Outcome::Blocked;
    g.brain.reset();
    g.lifeSequenceCount=0; g.lifeCrossing={}; g.smallBoxEvent=false;
    g.lifeDispatching=false; g.toyDispatching=false;
    const auto now=UtcNow();
    g.pet=cat::NewPet(now-366*cat::life::Day);
    g.pet.updatedUtc=now;
    g.nutrition=cat::nutrition::NewState(g.pet.bornUtc,now,80);
    g.work={0,0,1280,900}; g.dpiScale=1; g.centerX=400; g.direction=g.facing=1;
    g.toy=ToyKind::None; g.toyEngaged=false; g.toySession.Cancel();
    ResetMovement();
    const auto birthdayRecord=cat::Serialize(g.pet);

    ULONG_PTR token=0;
    GdiplusStartupInput input;
    if (GdiplusStartup(&token,&input,nullptr)!=Ok) return 190;
    int result=0;
    {
        Surface canvas;
        result=[&]() -> int {
            if (!canvas.Create(320,220)) return 191;
            const auto painted=[&](bool foreground) {
                Graphics graphics(canvas.image.get());
                graphics.SetCompositingMode(CompositingModeSourceCopy); graphics.Clear(Color(0,0,0,0));
                graphics.SetCompositingMode(CompositingModeSourceOver);
                if (foreground) DrawToyForeground(graphics,160,190);
                else DrawToyBackground(graphics,160,190,GetTickCount64());
                graphics.Flush(FlushIntentionSync);
                unsigned count=0;
                for (std::size_t pixel=0;pixel<320*220;++pixel) count+=canvas.pixels[pixel*4+3]>16;
                return count;
            };
            const auto walkTo=[&](double target) {
                for (unsigned frame=0;frame<1200;++frame) {
                    const auto pose=g.physics.CurrentPose();
                    const double distance=target-g.centerX;
                    if (std::abs(distance)<=2 && std::abs(WalkingVelocity(pose))<=3) {
                        g.physics.SetTargetVelocity(0);
                        for (int settle=0;settle<20;++settle) g.physics.Update(1.0/60);
                        g.centerX=g.physics.RenderPose().x;
                        return true;
                    }
                    g.physics.SetTargetVelocity(cat::toy::ApproachVelocity(distance,38));
                    g.physics.Update(1.0/60);
                    g.centerX=g.physics.RenderPose().x;
                }
                return false;
            };
            const auto before=g.physics.CurrentPose().x;
            const auto beforeRejected=g.motionSerial;
            for(const auto retired:{ToyKind::Box,ToyKind::PaperBag}) {
                PlaceToy(retired);
                if(g.toy!=ToyKind::None || g.motionSerial!=beforeRejected)return 192;
            }
            PlaceToy(ToyKind::Cushion);
            if (g.toy!=ToyKind::Cushion || !g.toyEngaged || g.toySession.phase!=cat::toy::Phase::Discover ||
                    g.physics.CurrentPose().x!=before || !MaybePlayWithToy(GetTickCount64())) return 192;
            g.toySession.Set(cat::toy::Phase::Approach); ApplyToyPhase(GetTickCount64());
            if (g.motion!=Motion::Walk || !g.approachingToy) return 193;
            const auto bounds=MovementBoundsLogical();
            if (!walkTo(cat::toy::SessionTarget(g.toySession,g.toyX,g.centerX,1,bounds.first,bounds.second))) return 194;
            g.toySession.Set(cat::toy::Phase::Inspect); ApplyToyPhase(GetTickCount64());
            if (g.motion!=Motion::Watch || !walkTo(g.toyX)) return 195;
            g.toySession.Set(cat::toy::Phase::Interact); ApplyToyPhase(GetTickCount64());
            if (g.motion!=Motion::Knead || !g.toyEngaged || painted(false)<500 || painted(true)<100) return 196;
            g.toySession.Set(cat::toy::Phase::Exit); ApplyToyPhase(GetTickCount64());
            if (g.motion!=Motion::Walk || painted(true)<100) return 197;
            g.perch.active=true;
            if (painted(true)!=0) return 198;
            g.perch.active=false;

            SetMotion(Motion::Eat,2100);
            if (g.toyEngaged || g.approachingToy || g.nextToyAction<g.motionStart+3600 ||
                    MaybePlayWithToy(g.motionStart+300)) return 199;
            g.pet.roamingPaused=true;
            PlaceToy(ToyKind::Ball);
            if (g.toyEngaged || MaybePlayWithToy(GetTickCount64())) return 200;
            const auto ballX=g.toyBall.x,ballVelocity=g.toyBall.velocity;
            AdvanceToyObjects(.1);
            if (g.toyBall.x!=ballX || g.toyBall.velocity!=ballVelocity) return 201;
            g.pet.roamingPaused=false;

            for (const auto entry:{std::pair<ToyKind,Motion>{ToyKind::Catnip,Motion::BellyRoll},
                    {ToyKind::FishingRod,Motion::ToyPaw},
                    {ToyKind::Cushion,Motion::Knead}}) {
                PlaceToy(entry.first);
                if (!g.toyEngaged || painted(false)<100) return 202;
                g.toySession.Set(cat::toy::Phase::Interact); ApplyToyPhase(GetTickCount64());
                if (g.motion!=entry.second) return 203;
            }
            PlaceToy(ToyKind::None);
            if (g.toy!=ToyKind::None || g.toyEngaged || g.approachingToy || g.toyWindow ||
                    cat::Serialize(g.pet)!=birthdayRecord) return 204;

            // Retired box/bag state may be present in an older runtime fixture.
            // Remove its prop/session, preserve a newer meal, and never reset
            // a physical flight merely to reach the quiet interval.
            for(const auto retired:{ToyKind::Box,ToyKind::PaperBag}) {
                SetMotion(Motion::Eat,2100);
                g.toy=retired;g.toySession.Start(g.toy);g.toyEngaged=false;
                const auto mealSerial=g.motionSerial;
                RetireRemovedBox();
                if(g.toy!=ToyKind::None || g.toySession.kind!=ToyKind::None ||
                        g.motion!=Motion::Eat || g.motionSerial!=mealSerial)return 231;
                SetMotion(Motion::BoxSit,5000);
                if(g.motion!=Motion::Idle)return 231;
                g.lifeSequence[0]=Motion::BoxSit;g.lifeSequenceCount=1;
                if(!ContinueLifeSequence()||g.motion!=Motion::Idle||g.lifeSequenceCount)return 231;
            }
            for(const auto retired:{ToyKind::Box,ToyKind::PaperBag})for(const bool newerCare:{false,true}) {
                g.toy=retired;g.toySession.Start(g.toy);g.toyEngaged=true;
                g.toyMotion=g.motion=Motion::BoxSit;g.smallBoxEvent=true;g.lifeSequenceCount=2;
                if(!g.physics.Jump(55))return 232;
                g.physics.Update(.016);
                const auto flight=g.physics.CurrentPose();
                RetireRemovedBox();
                const auto afterRemoval=g.physics.CurrentPose();
                if(g.toy!=ToyKind::None || g.toyEngaged || g.approachingToy || g.smallBoxEvent ||
                        g.lifeSequenceCount || !g.retiredBoxPending ||
                        flight.x!=afterRemoval.x || flight.lift!=afterRemoval.lift ||
                        flight.velocityX!=afterRemoval.velocityX || flight.velocityY!=afterRemoval.velocityY)return 232;
                if(newerCare)SetMotion(Motion::Eat,2100);
                for(unsigned frame=0;frame<600 && !g.physics.CurrentPose().grounded;++frame)
                    g.physics.Update(1.0/60);
                RetireRemovedBox();
                if(!g.physics.CurrentPose().grounded || g.retiredBoxPending ||
                        g.motion!=(newerCare?Motion::Eat:Motion::Idle) ||
                        cat::Serialize(g.pet)!=birthdayRecord)return 233;
            }

            // Drive the real automatic host hook, with all persistence still
            // blocked. Remember() changes this interaction clock even when
            // memory writes are blocked, so it detects accidental care credit.
            g.automaticToy={}; g.random.seed(42);
            g.approachingUser=false; g.memorySequenceCount=0;
            cursorInteraction={};
            SetMotion(Motion::Watch,5000);
            const auto interactionClock=g.lifeInteractionUntil;
            const auto memoryBefore=cat::memory::Serialize(g.memory.state);
            const auto positionBefore=g.physics.CurrentPose().x;
            g.pet.roamingPaused=true;
            for (unsigned step=0;step<1000;++step) AdvanceAutomaticToy(.25);
            if (g.toy!=ToyKind::None || g.automaticToy.RemainingSeconds()!=0) return 205;
            g.pet.roamingPaused=false;
            AdvanceAutomaticToy(7200); // Resuming the computer must not replay offline events.
            if (g.toy!=ToyKind::None || g.automaticToy.RemainingSeconds()!=0) return 205;
            g.memorySequenceCount=1;
            for (unsigned step=0;step<1000;++step) AdvanceAutomaticToy(.25);
            if (g.toy!=ToyKind::None || g.automaticToy.RemainingSeconds()!=0) return 206;
            g.memorySequenceCount=0;
            // The item countdown is due, but an uncompleted quiet action must
            // still keep this independent owner from replacing its pose.
            AdvanceAutomaticToy(.25);
            if(g.toy!=ToyKind::None)return 216;
            g.autonomousResting=true;g.nextDecision=GetTickCount64();
            g.autonomousClaimedAt=std::numeric_limits<ULONGLONG>::max();
            AdvanceAutomaticToy(.25);
            if (g.toy==ToyKind::None || g.automaticToy.ActiveKind()!=g.toy || !g.toyEngaged ||
                    g.toyRewardPending || g.physics.CurrentPose().x!=positionBefore) return 207;
            g.toySession.Set(cat::toy::Phase::Interact); ApplyToyPhase(GetTickCount64());
            if (g.toyRewardPending || g.lifeInteractionUntil!=interactionClock ||
                    cat::memory::Serialize(g.memory.state)!=memoryBefore ||
                    cat::Serialize(g.pet)!=birthdayRecord) return 208;
            g.toySession.Set(cat::toy::Phase::Wait); ApplyToyPhase(GetTickCount64());
            if (MaybePlayWithToy(GetTickCount64()+60000)) return 209;
            SetMotion(Motion::Eat,2100); // Cleanup must leave this newer care action alone.
            const auto careStart=g.motionStart,careEnd=g.nextDecision;
            AdvanceAutomaticToy(.25);
            if (g.toy!=ToyKind::None || g.toyEngaged || g.approachingToy ||
                    g.motion!=Motion::Eat || g.motionStart!=careStart || g.nextDecision!=careEnd ||
                    g.automaticToy.ActiveKind()!=ToyKind::None || g.automaticToy.RemainingSeconds()<180 ||
                    g.physics.CurrentPose().x!=positionBefore || cat::Serialize(g.pet)!=birthdayRecord) return 210;

            // A paused item must yield on resumption as well as first placement.
            PlaceToy(ToyKind::Cushion); SetMotion(Motion::Watch,5000); g.nextToyAction=0;
            g.autonomousResting=true;g.nextDecision=GetTickCount64();
            g.autonomousClaimedAt=std::numeric_limits<ULONGLONG>::max();
            const auto ownerStart=g.motionStart;
            const auto resumeBlocked=[&] {
                return !MaybePlayWithToy(GetTickCount64()) && !g.toyEngaged && g.motionStart==ownerStart;
            };
            g.memorySequenceCount=1;
            if (!resumeBlocked()) return 211;
            g.memorySequenceCount=0;
            cat::environment::CursorInput cursor;
            cursor.nowMs=GetTickCount64(); cursor.catX=g.physics.CurrentPose().x;
            cursor.cursorX=cursor.catX+30; cursor.cursorHeight=40;
            cursor.minX=96; cursor.maxX=1184;
            cursor.available=cursor.enabled=cursor.canStart=cursor.canContinue=true;
            cursorInteraction.session.Step(cursor,16,{true,false,ownerStart});
            if (!EnvironmentBusy() || !resumeBlocked()) return 212;
            cursorInteraction={};
            g.approachingUser=true;
            if (!resumeBlocked()) return 213;
            g.approachingUser=false; g.pendingCare=0;
            if (!resumeBlocked()) return 213;
            g.pendingCare=-1;
            g.companionStore.state=cat::companion::NewState(now);
            g.companionModel.Bind(g.companionStore.state);
            g.companionModel.Reset(96,1184,740);
            cat::companion::Context social;
            social.nowUtc=now; social.ticks=GetTickCount64(); social.primaryVisible=true;
            social.primary=g.physics.CurrentPose(); social.primaryMotion=Motion::Watch;
            if (!g.companionModel.TrySocial(cat::companion::Interaction::Follow,social) ||
                    !g.companionModel.Busy() || !resumeBlocked()) return 214;
            g.companionStore.state.enabled=false;
            if (!MaybePlayWithToy(GetTickCount64()) || !g.toyEngaged) return 215;
            // An unrelated autonomous story may start only after a complete
            // neutral interval; repeated polling cannot shorten it. Explicit
            // care can still replace that interval immediately.
            PlaceToy(ToyKind::None);
            SetMotion(Motion::Groom,6000);
            g.waitingForStop=false;
            const auto pacedStart=g.motionStart,pacedSerial=g.motionSerial;
            for(const auto offset:{0ULL,1000ULL,5999ULL}) {
                MaybeVisitWindow(pacedStart+offset);
                MaybeMemoryRoutine(pacedStart+offset);
                MaybePlayWithToy(pacedStart+offset);
                if(g.motionSerial!=pacedSerial || g.motion!=Motion::Groom)return 217;
            }
            const auto finished=GetTickCount64();
            g.motionStart=finished>=6000?finished-6000:0;g.nextDecision=finished;
            DispatchAutonomousMotion(finished);
            if(g.motion!=Motion::Idle || !g.autonomousResting ||
                    g.nextDecision-g.motionStart<cat::behavior::Brain::NeutralRestMinMs || g.nextDecision-g.motionStart>cat::behavior::Brain::NeutralRestMaxMs)return 218;
            const auto restSerial=g.motionSerial,restDeadline=g.nextDecision;
            DispatchAutonomousMotion(finished);DispatchAutonomousMotion(finished+1);
            if(g.motionSerial!=restSerial || g.nextDecision!=restDeadline)return 219;
            SetMotion(Motion::Eat,3300);
            if(g.motion!=Motion::Eat || g.autonomousResting || g.motionSerial==restSerial)return 219;
            if(const int heldCare=NativeAuthoredHoldHostTest())return heldCare;

            // Join a real running primary through the production host context.
            // Matching its story must not restart the primary's run or permit
            // an unrelated social gesture to replace unfinished care.
            SetMotion(Motion::Zoomies,5000);
            g.physics.SetTargetVelocity(70);
            for(unsigned frame=0;frame<30;++frame)g.physics.Update(.016);
            g.companionStore.state=cat::companion::NewState(now);
            g.companionStore.state.pet.position=std::clamp(
                (g.physics.CurrentPose().x-60-96)/(1184.0-96),0.0,1.0);
            g.companionModel.Bind(g.companionStore.state);g.companionModel.Reset(96,1184,740);
            const auto runSerial=g.motionSerial;
            auto paired=CompanionContext(GetTickCount64(),.016);
            if(paired.primaryBusy || paired.primaryMotion!=Motion::Zoomies)return 235;
            if(!g.companionModel.TrySocial(cat::companion::Interaction::RunTogether,paired))return 236;
            const auto pairedStart=paired.ticks;
            // This host test runs before PNG decoding; the companion reads
            // the compiled registration independently of the renderer cache.
            const auto* pairedWalk=cat::sprite_assets::Find(cat::sprite_sequence::Clip::Walk,
                static_cast<unsigned>(g.companionStore.state.preferences.character),cat::sprite_assets::kCareSprites);
            const auto entrance=pairedWalk?cat::sprite_sequence::Duration(
                pairedWalk->program,pairedWalk->program.intro):0;
            const auto motorDelay=pairedWalk?pairedWalk->movementDelayMs:0;
            // A new partner turns from front to side before its first step.
            // Test that real motor hold, then allow the complete registered
            // entrance plus bounded acceleration before requiring running.
            const unsigned pairedFrames=std::max(30u,static_cast<unsigned>((entrance+500+15)/16));
            for(unsigned frame=0;frame<pairedFrames;++frame) {
                g.physics.Update(.016);paired=CompanionContext(paired.ticks+16,.016);
                g.companionModel.Tick(paired);
                if(paired.ticks-pairedStart<motorDelay &&
                        std::abs(g.companionModel.Physical().velocityX)>.5)return 237;
            }
            if(g.companionModel.Physical().velocityX<30 || g.companionStore.state.mutualPlay!=1 ||
                    g.motionSerial!=runSerial || cat::Serialize(g.pet)!=birthdayRecord)return 237;
            g.physics.SetTargetVelocity(0);
            for(unsigned frame=0;frame<80;++frame)g.physics.Update(.016);
            for(const auto protectedMotion:{Motion::Eat,Motion::Treat,Motion::Groom,Motion::Punch}) {
                SetMotion(protectedMotion,5000);
                if(g.waitingForStop || !CompanionContext(GetTickCount64(),.016).primaryBusy)return 238;
            }
            SetMotion(Motion::Zoomies,5000);g.lifeSequenceCount=1;
            if(!CompanionContext(GetTickCount64(),.016).primaryBusy)return 238;
            g.lifeSequenceCount=0;
            return 0;
        }();
    }
    GdiplusShutdown(token);
    g.toy=ToyKind::None; g.toyEngaged=false; g.approachingToy=false; g.toySession.Cancel();
    g.automaticToy={}; g.memorySequenceCount=0;
    cursorInteraction={}; g.approachingUser=false; g.pendingCare=-1;
    g.companionStore.state.enabled=false;
    g.pet.roamingPaused=false; g.perch={}; g.physics.SetTargetVelocity(0);
    return result;
}

// Inspect actual Win32 menus, including nested radio/check/disabled state.
// The fixture runs only in --self-test, before LoadPet or any application files.
int NativeMenuContractTest() {
    static_assert(FeedCommand == 1010 && SnackCommand == 1011 && StatusCommand == 1012 &&
        PauseCommand == 1013 && HideCommand == 1014 && BackupCommand == 1015 &&
        FolderCommand == 1016 && QuitCommand == 1017 && CreamCommand == 1020 &&
        SilverCommand == 1021 && UpdateCheckCommand == 1024 && UpdateViewCommand == 1025 &&
        UpdateAutomaticCommand == 1026 && OutfitNoneCommand == 1032 &&
        OutfitBowCommand == 1033 && OutfitScarfCommand == 1034 && OutfitCrownCommand == 1035,
        "Retired command IDs must not renumber the remaining commands");
    static_assert(kManualWalkCommand==2800 && kManualRunCommand==2801 && kManualJumpCommand==2802 &&
        kWallClimbCommand==2803 && kFlyHuntCommand==2804 && kFishCommand==2302 && kCompanionFish==2405 &&
        static_cast<int>(cat::feeding::FoodKind::Meal)==0 &&
        static_cast<int>(cat::feeding::FoodKind::Treat)==1 &&
        static_cast<int>(cat::feeding::FoodKind::Fish)==2,
        "Deferred food kinds and new IDs must not reuse retired commands");
    // Old installed versions used these IDs for manual motions, sound and toys.
    constexpr UINT retired[]{1018, 1019, 1022, 1023, 1027, 1028, 1029, 1030, 1031,
        1032, 1033, 1034, 1035, 1036, 1037, 1038, 1039, 1040, 1041, 1042, 1043, 1044, 1045, 2305};
    struct Item { UINT id, state, type; };
    const auto collect = [](auto&& self, HMENU menu, std::vector<Item>& items) -> bool {
        const int count = GetMenuItemCount(menu);
        if (count < 0) return false;
        for (int index = 0; index < count; ++index) {
            MENUITEMINFOW item{}; item.cbSize = sizeof(item);
            item.fMask = MIIM_ID | MIIM_STATE | MIIM_FTYPE | MIIM_SUBMENU;
            if (!GetMenuItemInfoW(menu, index, TRUE, &item)) return false;
            if (item.hSubMenu) { if (!self(self, item.hSubMenu, items)) return false; }
            else if (!(item.fType & MFT_SEPARATOR) && item.wID != 0)
                items.push_back({item.wID, item.fState, item.fType});
        }
        return true;
    };
    const auto now = UtcNow();
    g.window = nullptr; g.initialized = true; g.closing = false;
    g.hidden = false; g.menuOpen = false; g.dragging = false;
    g.pet = cat::NewPet(now - 86400); g.pet.updatedUtc = now;
    g.nutrition = cat::nutrition::NewState(g.pet.bornUtc, now, 65);
    g.preferences = {cat::Character::Tuxedo, cat::Outfit::Scarf};
    g.life.outcome = cat::life::storage::Outcome::Blocked;
    g.memory.outcome = cat::memory::storage::Outcome::Blocked;
    g.companionStore.state = cat::companion::NewState(now);
    g.companionStore.outcome = cat::companion::Outcome::Adopted;
    updates.applying = false;
    for (int variant = 0; variant < 3; ++variant) {
        const bool enabled = variant == 0;
        g.pet.roamingPaused = enabled; g.workInterference = enabled;
        g.interactionSettings.seasonalEvents = enabled;
        g.companionStore.state.enabled = enabled;
        if (variant == 2) g.companionStore.outcome = cat::companion::Outcome::Missing;
        updates.operation = enabled ? UpdateState::Operation::None : UpdateState::Operation::Checking;
        updates.automatic = enabled; updates.hasUpdate = enabled;
        updates.feed = enabled ? "https://example.invalid/latest.txt" : "";
        updates.available.versionText = "2.0.2";
        HMENU menu = BuildPetMenu();
        if (!menu) return 220;
        std::vector<Item> items;
        const bool read = collect(collect, menu, items);
        DestroyMenu(menu);
        if (!read) return 221;
        std::vector<UINT> actual, expected{1010, 1011, 1012, 1013, 1014, 1015, 1016, 1017,
            1024, 1026, 2300, 2301, 2302, 2303, 2304, 2400, 2800, 2801, 2802, 2803, 2804, 2820, 2821, 2822};
        if (enabled) expected.push_back(1025);
        if (variant != 2) for (UINT id : {2401u, 2402u, 2403u, 2405u}) expected.push_back(id);
        for (auto c:cat::kAvailableCharacters) expected.push_back(2500 + static_cast<int>(c));
        for (const auto& item : items) actual.push_back(item.id);
        std::sort(actual.begin(), actual.end()); std::sort(expected.begin(), expected.end());
        if (actual != expected) return 222; // Also catches duplicates and removed commands in submenus.
        for (UINT id : retired) if (std::binary_search(actual.begin(), actual.end(), id)) return 223;
        const auto state = [&](UINT id) {
            for (const auto& item : items) if (item.id == id) return item.state;
            return static_cast<UINT>(-1);
        };
        for (UINT id : {1013u, 2300u, 2301u, 2400u, 1026u})
            if (((state(id) & MFS_CHECKED) != 0) != enabled) return 224;
        for (auto c:cat::kAvailableCharacters)
            if (((state(2500 + static_cast<int>(c)) & MFS_CHECKED) != 0) !=
                    (c == g.preferences.character)) return 225;

        for (UINT id : {1024u, 1026u})
            if (((state(id) & MFS_DISABLED) != 0) == enabled) return 226;
        if (variant != 2) for (UINT id : {2401u, 2402u, 2405u})
            if (((state(id) & MFS_DISABLED) != 0) == enabled) return 226;
        for (UINT id : {1010u, 1011u, 1012u, 1013u, 1014u, 1015u, 1016u, 1017u, 2302u, 2400u})
            if (state(id) & MFS_DISABLED) return 226;
    }
    // Both menu locations offer fish to cats only, independently of the
    // other pet's character. Meals and treats remain enabled for all animals.
    g.companionStore.outcome=cat::companion::Outcome::Adopted;
    g.companionStore.state.enabled=true;
    for(int index=0;index<cat::kCharacterCount;++index) {
        g.preferences.character=static_cast<cat::Character>(index);
        g.companionStore.state.preferences.character=static_cast<cat::Character>((index+1)%cat::kCharacterCount);
        HMENU menu=BuildPetMenu();if(!menu)return 229;
        std::vector<Item> items;const bool read=collect(collect,menu,items);DestroyMenu(menu);
        if(!read)return 229;
        for(const auto& item:items) {
            if(item.id==kFishCommand && (((item.state&MFS_DISABLED)==0)!=cat::feeding::CanOfferFish(g.preferences.character)))return 229;
            if(item.id==kCompanionFish && (((item.state&MFS_DISABLED)==0)!=cat::feeding::CanOfferFish(g.companionStore.state.preferences.character)))return 229;
        }
    }
    g.preferences.character=cat::Character::SilverTabby;
    // Exercise the real dispatcher with all normal dispatch preconditions met.
    // No retained command is invoked: those may open dialogs or persist care.
    updates.operation = UpdateState::Operation::None;
    g.pet.roamingPaused = false; g.brain.reset(); g.perch = {};
    g.work = {0, 0, 1200, 900}; g.dpiScale = 1; g.centerX = 600;
    g.physics.Reset(600, 50, 1150); g.physicsReady = true;
    g.motion = Motion::Watch; g.motionStart = 1234; g.nextDecision = 5678; g.fishMeal=false;
    g.pendingCare = -1; g.bubble = L"menu fixture"; g.bubbleUntil = 8765;
    g.toy = ToyKind::Ball; g.toySession.Start(ToyKind::Ball);
    g.approachingToy = false; g.toyEngaged = false;
    const auto snapshot = [] {
        const auto physical = g.physics.CurrentPose();
        std::wostringstream out; out.precision(17);
        out << cat::Serialize(g.pet).c_str() << cat::SerializePreferences(g.preferences).c_str()
            << cat::nutrition::Serialize(g.nutrition).c_str()
            << cat::companion::Serialize(g.companionStore.state).c_str()
            << static_cast<int>(g.motion) << L'|' << g.motionStart << L'|' << g.nextDecision
            << L'|' << g.hidden << L'|' << g.initialized << L'|' << g.closing << L'|' << g.menuOpen
            << L'|' << g.direction << L'|' << g.facing << L'|' << g.speed << L'|' << g.centerX
            << L'|' << g.bubble << L'|' << g.bubbleUntil << L'|' << g.pendingCare << L'|' << g.fishMeal
            << L'|' << static_cast<int>(g.toy) << L'|' << g.toyX << L'|' << g.toyEngaged
            << L'|' << g.approachingToy << L'|' << g.toyContact << L'|' << g.nextToyAction
            << L'|' << static_cast<int>(g.toySession.kind) << L'|' << static_cast<int>(g.toySession.phase)
            << L'|' << g.toySession.revision << L'|' << g.toySession.activeMs
            << L'|' << physical.x << L'|' << physical.lift << L'|' << physical.velocityX
            << L'|' << physical.velocityY << L'|' << physical.grounded << L'|' << physical.onPlatform
            << L'|' << g.jumpPending << L'|' << g.jumpLaunched << L'|' << g.waitingForStop
            << L'|' << g.workInterference << L'|' << g.interactionSettings.seasonalEvents
            << L'|' << static_cast<int>(updates.operation) << L'|' << updates.automatic
            << L'|' << updates.hasUpdate << L'|' << updates.applying;
        return out.str();
    };
    const auto unchanged = snapshot();
    for (UINT id : retired) { RunCommand(id); if (snapshot() != unchanged) return 227; }
    for (int i=0;i<cat::kOutfitCount;++i) { RunCommand(kOutfitCommandBase+i); if(snapshot()!=unchanged)return 227; }
    // A stale Ctrl+Alt+B WM_HOTKEY notification must also have no effect.
    WindowProc(nullptr, WM_HOTKEY, 4, 0);
    if (snapshot() != unchanged) return 228;
    // Exercise the real deferred-care host without writing application files:
    // full cats refuse on landing, so only the queued kind and natural time
    // may change. Fish must stay kind2 rather than being converted to Treat.
    g.nutritionReady=true;g.nutrition.fullness=g.pet.hunger=100;
    g.nextCareReply=std::numeric_limits<ULONGLONG>::max();
    for(const auto kind:{cat::feeding::FoodKind::Meal,cat::feeding::FoodKind::Treat,cat::feeding::FoodKind::Fish}) {
        g.pendingCare=-1;g.perch.transitioning=true;
        const auto petBefore=cat::Serialize(g.pet);
        CareFood(kind);
        if(g.pendingCare!=static_cast<int>(kind) || cat::Serialize(g.pet)!=petBefore)return 230;
        g.perch.transitioning=false;ResumePendingCare();
        if(g.pendingCare!=-1 || g.pet.feedCount || g.pet.snackCount || g.fishMeal)return 230;
    }
    // A character switch while food is queued cannot leave the care gate
    // blocked forever or serve a fish to a dog/rabbit.
    g.pendingCare=static_cast<int>(cat::feeding::FoodKind::Fish);
    g.preferences.character=cat::Character::Rabbit;
    const auto petBefore=cat::Serialize(g.pet);ResumePendingCare();
    if(g.pendingCare!=-1 || cat::Serialize(g.pet)!=petBefore)return 230;
    g.preferences.character=cat::Character::SilverTabby;
    SetMotion(Motion::Eat,3300);g.fishMeal=true;
    CareFood(cat::feeding::FoodKind::Fish);
    if(!g.fishMeal)return 230; // A refusal must not replace an accepted meal.
    SetMotion(Motion::Watch,1000);if(g.fishMeal)return 230;
    g.initialized = false; g.toy = ToyKind::None; g.toySession.Cancel();
    return 0;
}

#include "native_cursor_tests.hpp"
#include "native_perch_tests.hpp"
#include "native_manual_motion_tests.hpp"
#include "native_moving_jump_capture.hpp"
#include "native_video_walk_capture.hpp"
#include "native_video_motion_capture.hpp"
#include "native_cute_idle_capture.hpp"
#include "native_cursor_play_capture.hpp"
#include "native_cursor_jitter_diagnostic.hpp"
#include "native_controls_capture.hpp"
#include "native_groom_review.hpp"
#include "native_ball_play_capture.hpp"
#include "native_ball_contact_review.hpp"
#include "native_furniture_review.hpp"
#include "native_fish_review.hpp"
#include "native_fly_review.hpp"
#include "native_identity_turn_review.hpp"
#include "native_lively_review.hpp"
#include "native_action_continuity_review.hpp"
#include "native_source_audit.hpp"
#include "native_boundary_review.hpp"
#include "native_menu_visibility_tests.hpp"
#include "native_live_motion_audit.hpp"

int SelfTest(HINSTANCE instance) {
    if(const int cadence=native_frame_timer::Run(instance))return cadence;
    const auto start = cat::ToUnix({2026, 10, 31, 0, 0, 0});
    cat::PetState original = cat::NewPet(start), parsed; std::string error;
    if (!cat::Parse(cat::Serialize(original), parsed, error) || parsed.bornUtc != start) return 10;
    cat::Feed(parsed, start + 600, false); cat::Feed(parsed, start + 601, true);
    if (parsed.feedCount != 1 || parsed.snackCount != 1 || parsed.bornUtc != start) return 11;
    const auto ninth = cat::Anniversary(start, 9);
    cat::Advance(parsed, ninth);
    if (parsed.bornUtc != start || cat::Age(start, ninth).years != 9 || cat::Age(start, ninth).reachedTenYears) return 12;
    if (!cat::Age(start, cat::Anniversary(start, 10)).reachedTenYears || parsed.hunger < 20) return 13;
    const auto leap = cat::ToUnix({2024, 2, 29});
    const auto anniversary = cat::FromUnix(cat::Anniversary(leap, 10));
    if (anniversary.year != 2034 || anniversary.month != 2 || anniversary.day != 28) return 14;
    const auto before = parsed.bornUtc;
    if (cat::Parse("broken", parsed, error) || parsed.bornUtc != before) return 15;
    // Retired sound resources must never reappear in a silent release.
    for (int id = 301; id <= 314; ++id)
        if (FindResourceW(instance, MAKEINTRESOURCEW(id), RT_RCDATA)) return id;
    const auto record=[](const char* stage,int result) {
        CreateDirectoryW(L"render-self-test",nullptr);
        WriteBytes(L"render-self-test/self-test-stage.txt",std::string(stage)+" exit="+std::to_string(result)+"\n");
        return result;
    };
    const int perchResult = record("perch",NativePerchTransitionTest(instance));
    if (perchResult) return perchResult;
    const int lifeResult = record("life",NativeLifeHostTest());
    if (lifeResult) return lifeResult;
    const int toyResult = record("toy",NativeToyHostTest());
    if (toyResult) return toyResult;
    const int menuResult = record("menu",NativeMenuContractTest());
    if (menuResult) return menuResult;
    const int updateNoticeResult=record("automatic-update-notice",NativeAutomaticUpdateNoticeTest());
    if(updateNoticeResult)return updateNoticeResult;
    const int cursorResult = record("cursor",NativeCursorHostTest(instance));
    if (cursorResult) return cursorResult;
    return record("manual-motion",NativeManualMotionTest(instance));
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR commandLine, int) {
    if(commandLine&&wcsstr(commandLine,L"--framebuffer-visibility-audit"))return native_live_motion_audit::VisibilityProbe(instance);
    if(commandLine&&wcsstr(commandLine,L"--movie-cancel-audit"))return native_live_motion_audit::QueueProbe(instance);
    if(commandLine&&wcsstr(commandLine,L"--live-motion-audit")) {
        int count=0;auto args=CommandLineToArgvW(GetCommandLineW(),&count);
        if(!args||count<7){if(args)LocalFree(args);return 974;}
        const unsigned coat=wcstoul(args[2],nullptr,10),first=wcstoul(args[3],nullptr,10),last=wcstoul(args[4],nullptr,10),repeat=wcstoul(args[5],nullptr,10);
        const std::wstring encoder=args[6];bool appFrames=false;unsigned companionCoat=coat,ageDays=366;double dpi=1;
        for(int index=7;index<count;++index){const std::wstring option=args[index];
            if(option==L"--framebuffer")appFrames=true;
            else if(option==L"--furniture-from-sleep")native_live_motion_audit::furnitureWakeFixture=true;
            else if(option==L"--nearby-furniture")native_live_motion_audit::nearbyFurnitureFixture=true;
            else if(option==L"--companion-coat"&&index+1<count)companionCoat=wcstoul(args[++index],nullptr,10);
            else if(option==L"--age-days"&&index+1<count)ageDays=wcstoul(args[++index],nullptr,10);
            else if(option==L"--dpi-scale"&&index+1<count)dpi=wcstod(args[++index],nullptr);}
        LocalFree(args);
        if(!cat::CharacterAvailable(static_cast<cat::Character>(coat))||!cat::CharacterAvailable(static_cast<cat::Character>(companionCoat))||first>last||last>46||repeat<1||repeat>3||ageDays>36500||!std::isfinite(dpi)||dpi<.5||dpi>2)return 974;
        return native_live_motion_audit::Run(instance,coat,first,last,repeat,encoder,appFrames,companionCoat,ageDays,dpi);
    }
    if(commandLine && wcsstr(commandLine,L"--render-jump-review"))return NativeManualMotionTest(instance,false,true);
    if(commandLine && wcsstr(commandLine,L"--render-update-notice"))return NativeBoundaryReview(instance,true);
    if(commandLine && wcsstr(commandLine,L"--life-host-self-test")){g.instance=instance;return NativeLifeHostTest();}
    if(commandLine && wcsstr(commandLine,L"--render-pose-handoffs"))return NativeActionContinuityReview(instance,true);
    if(commandLine && wcsstr(commandLine,L"--render-action-continuity"))return NativeActionContinuityReview(instance);
    if(commandLine && wcsstr(commandLine,L"--render-stop-continuity"))return NativeActionContinuityReview(instance,false,true);
    if(commandLine && wcsstr(commandLine,L"--render-boundary-review"))return NativeBoundaryReview(instance);
    if(commandLine && wcsstr(commandLine,L"--keyboard-jitter-diagnostic"))return NativeKeyboardJitterDiagnostic(instance);
    if(commandLine && wcsstr(commandLine,L"--cursor-jitter-diagnostic"))return NativeCursorJitterDiagnostic(instance);
    if(commandLine && wcsstr(commandLine,L"--cursor-host-self-test"))return NativeCursorHostTest(instance);
    if(commandLine && wcsstr(commandLine,L"--render-source-audit"))return NativeSourceAudit(instance);
    if(commandLine && wcsstr(commandLine,L"--render-identity-turn-review"))return NativeIdentityTurnReview(instance);
    if(commandLine && wcsstr(commandLine,L"--render-fly-review"))return NativeFlyReview(instance);
    if(commandLine && wcsstr(commandLine,L"--render-fish-review"))return NativeFishReview(instance);
    if(commandLine && wcsstr(commandLine,L"--manual-motion-self-test"))return NativeManualMotionTest(instance);
    if(commandLine && wcsstr(commandLine,L"--render-lively-review"))return NativeLivelyReview(instance);
    if(commandLine && wcsstr(commandLine,L"--menu-self-test"))return NativeMenuVisibilityTest(instance);
    if(commandLine && wcsstr(commandLine,L"--render-walk-video"))return NativeVideoWalkCapture(instance);
    if(commandLine && wcsstr(commandLine,L"--render-motion-video"))return NativeVideoMotionCapture(instance);
    if(commandLine && wcsstr(commandLine,L"--render-idle-video"))return NativeCuteIdleCapture(instance);
    if(commandLine && wcsstr(commandLine,L"--render-moving-jump-video"))return NativeMovingJumpCapture(instance);
    if(commandLine && wcsstr(commandLine,L"--companion-keyboard-self-test"))return NativeManualMotionTest(instance,true);
    if(commandLine && wcsstr(commandLine,L"--render-controls-video"))return NativeControlsCapture(instance);
    if(commandLine && wcsstr(commandLine,L"--render-companion-controls"))return NativeControlsCapture(instance,true);
    if(commandLine && wcsstr(commandLine,L"--render-cursor-play-video")) {
        return NativeCursorPlayCapture(instance);
    }
    if(commandLine && wcsstr(commandLine,L"--render-groom-review"))return NativeGroomReview(instance);
    if(commandLine && wcsstr(commandLine,L"--furniture-review")){unsigned coat=0,actor=0,kind=1,scenario=0,film=1;swscanf(wcsstr(commandLine,L"--furniture-review"),L"--furniture-review %u %u %u %u %u",&coat,&actor,&kind,&scenario,&film);return NativeFurnitureReview(instance,coat,actor!=0,kind,scenario,film!=0);}
    if(commandLine && wcsstr(commandLine,L"--ball-review-all"))return NativeBallContactSuite(instance);
    if(commandLine && wcsstr(commandLine,L"--ball-review")){unsigned coat=0,actor=0,scenario=0,film=1;swscanf(wcsstr(commandLine,L"--ball-review"),L"--ball-review %u %u %u %u",&coat,&actor,&scenario,&film);return NativeBallContactReview(instance,coat,actor!=0,film!=0,scenario);}
    if(commandLine && wcsstr(commandLine,L"--render-ball-play"))return NativeBallPlayCapture(instance);
    if(commandLine && wcsstr(commandLine,L"--render-mesh-walk-review")) {
        g.instance=instance;return RenderSelfTest(true);
    }
    if (commandLine && wcsstr(commandLine, L"--render-self-test")) {
        g.instance = instance;
        const int standard=RenderSelfTest();
        if(standard)return standard;
        const int lively=NativeLivelyReview(instance);
        if(lively)return lively;
        const int fish=NativeFishReview(instance);
        if(fish)return fish;
        const int fly=NativeFlyReview(instance);
        if(fly)return fly;
        const int identity=NativeIdentityTurnReview(instance);
        if(identity)return identity;
        const int source=NativeSourceAudit(instance);
        return source?source:NativeControlsCapture(instance);
    }
    if (const auto helperResult = cat::update::HandleUpdateHelperCommandLine()) return *helperResult;
    if (commandLine && wcsstr(commandLine, L"--self-test")) return SelfTest(instance);
    if(commandLine && wcsstr(commandLine,L"--mesh-walk-review")) {
        // Keep old preview shortcuts working with the current complete cat art.
        // The discarded experimental limb assembly is never a desktop actor.
        g.meshWalkReview=false;
    }
    g.instance = instance;
    g.instanceMutex = CreateMutexW(nullptr, TRUE, L"Local\\YeopjariCat.OneInstance.v1");
    if (!g.instanceMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (g.instanceMutex) CloseHandle(g.instanceMutex);
        if (HWND existing = FindWindowW(kClass, nullptr)) { PostMessageW(existing, kShowExisting, 0, 0); return 0; }
        MessageBoxW(nullptr, L"고양이는 이미 곁에 있어요.\n\nCtrl+Alt+H로 보이게 하거나, 작업표시줄 오른쪽 숨겨진 아이콘에서 고양이를 찾아 주세요.", kTitle, MB_OK | 0); return 0;
    }
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (!LoadPet()) { ReleaseMutex(g.instanceMutex); CloseHandle(g.instanceMutex); if (SUCCEEDED(com)) CoUninitialize(); return 1; }
    LoadNutrition();
    LoadMemory();
    LoadLife();
    LoadCompanion();
    LoadPreferences();
    LoadInteractionSettings();
    InitializeUpdates();
    g.brain = std::make_unique<cat::behavior::Brain>(g.pet.bornUtc,
        static_cast<std::uint64_t>(g.random()) << 32 | g.random());
    SyncExperience();
    GdiplusStartupInput startup;
    if (GdiplusStartup(&g.gdiplusToken, &startup, nullptr) != Ok || !LoadAtlas() ||
            !EnsureCareCoats(g.preferences.character,g.companionStore.enabled()?
                g.companionStore.state.preferences.character:g.preferences.character)) {
        MessageBoxW(nullptr, L"고양이 그림을 불러오지 못했어요. 실행 파일을 다시 받아 주세요. 성장 기록은 그대로 남아 있어요.", kTitle, 0);
        ReleaseAtlases();
        if (g.gdiplusToken) GdiplusShutdown(g.gdiplusToken);
        ReleaseMutex(g.instanceMutex); CloseHandle(g.instanceMutex); if (SUCCEEDED(com)) CoUninitialize(); return 2;
    }
    MemoryCheckpoint("coats_ensured");
    WNDCLASSEXW wc{}; wc.cbSize = sizeof(wc); wc.style = CS_DBLCLKS; wc.lpfnWndProc = WindowProc; wc.hInstance = instance; wc.hCursor = LoadCursorW(nullptr, IDC_ARROW); wc.lpszClassName = kClass;
    RegisterClassExW(&wc);
    g.taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g.window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, kClass, kTitle, WS_POPUP, 0, 0, 260, 210, nullptr, nullptr, instance, nullptr);
    if (!g.window) {
        ReleaseAtlases(); GdiplusShutdown(g.gdiplusToken);
        ReleaseMutex(g.instanceMutex); CloseHandle(g.instanceMutex); if (SUCCEEDED(com)) CoUninitialize(); return 3;
    }
    g.prank.Initialize(instance);
    g.autoQuietEnabled = true;
    g.moodEnabled = true;
    WTSRegisterSessionNotification(g.window, NOTIFY_FOR_THIS_SESSION);
    g.displayNotify = RegisterPowerSettingNotification(g.window, &kConsoleDisplayState, DEVICE_NOTIFY_WINDOW_HANDLE);
    POINT cursor{}; GetCursorPos(&cursor); g.monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY); KeepOnWorkArea(true);
    g.trayIcon = CreateCatIcon(); AddTray();
    const UINT modifiers = MOD_CONTROL | MOD_ALT | MOD_NOREPEAT;
    if (!RegisterHotKey(g.window, kFeedHotkey, modifiers, 'F')) g.hotkeyFailures.push_back(L"Ctrl+Alt+F (밥)");
    if (!RegisterHotKey(g.window, kSnackHotkey, modifiers, 'T')) g.hotkeyFailures.push_back(L"Ctrl+Alt+T (츄르)");
    if (!RegisterHotKey(g.window, kHideHotkey, modifiers, 'H')) g.hotkeyFailures.push_back(L"Ctrl+Alt+H (숨기기)");
    if (!RegisterHotKey(g.window, kKeyboardHotkey, modifiers, 'M')) g.hotkeyFailures.push_back(L"Ctrl+Alt+M (키보드 놀이)");
    g.initialized = true; g.lastTick = GetTickCount64(); g.nextMaintenance = g.lastTick + 1500; g.nextSave = g.lastTick + 60000;
    g.foodRequestAfter = g.lastTick + 180000;
    g.updateAnnounceAfter = g.lastTick + 30000;
    g.nextCuriosity = g.lastTick + 20000;
    g.perch.nextTry = g.lastTick + static_cast<ULONGLONG>(Random(30000, 60000));
    SetMotion(Motion::Idle, 5000); Speak(L"안녕. 오늘도 네 옆에 ♡", 4500);
    Render(); ShowWindow(g.window, SW_SHOWNOACTIVATE); RefreshAnimationTimer();
    MemoryCheckpoint("first_frame");
    if (!SavePet()) UpdateMessage(L"고양이 기록을 저장할 수 없어요. 기록 폴더의 권한과 디스크 공간을 확인해 주세요. 지금은 정상 저장을 보장할 수 없어요.", kTitle, MB_OK | MB_ICONWARNING);
    if (!g.nutritionNotice.empty()) {
        if (g.restoredBackup) g.nutritionNotice += L" 성장 기록도 백업에서 복구했어요.";
        if (!g.hotkeyFailures.empty()) g.nutritionNotice += L" 겹친 단축키는 우클릭 메뉴로 대신할 수 있어요.";
        Balloon(L"몸 상태 기록 안내", g.nutritionNotice, true);
    } else if (!g.hotkeyFailures.empty()) {
        std::wstring failures = L"다른 프로그램과 겹쳐 사용할 수 없는 단축키:\n";
        for (const auto& shortcut : g.hotkeyFailures) failures += shortcut + L"\n";
        failures += L"고양이나 트레이 아이콘을 우클릭하면 같은 동작을 할 수 있어요.";
        Balloon(L"단축키가 겹쳤어요", failures, true);
    } else if (g.restoredBackup) Balloon(L"이전 기록에서 안전하게 돌아왔어요", L"기본 기록을 읽지 못해 백업으로 복구했어요. 생일은 바꾸지 않았어요. 손상된 파일도 기록 폴더에 보관했어요.");
    else if (g.preferencesRecovered) Balloon(L"캐릭터 선택을 복구했어요", L"이전 선택에서 고양이를 불러왔어요. 생일과 성장 기록은 그대로예요.");
    else if (g.preferencesInvalid) Balloon(L"캐릭터를 다시 골라 주세요", L"캐릭터 선택 파일을 읽지 못해 기본 고양이로 표시했어요. 성장 기록은 그대로예요. 우클릭 메뉴에서 다시 선택할 수 있어요.", true);
    if (!g.memoryNotice.empty()) Balloon(L"친밀도 기록 안내", g.memoryNotice, !g.memory.enabled());
    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) { TranslateMessage(&message); DispatchMessageW(&message); }
    updates.Stop();
    g.companionWindow.Close();
    if (g.toyWindow) DestroyWindow(g.toyWindow);
    g.toySurface.Reset();
    if(g.companionBallWindow)DestroyWindow(g.companionBallWindow);
    g.companionBallSurface.Reset();
    StopKeyboardPlay(false,false);
    g.prank.Shutdown(); g.surface.Reset(); g.blendFrom.Reset(); g.blendTo.Reset(); ReleaseAtlases();
    if (g.trayIcon) DestroyIcon(g.trayIcon); GdiplusShutdown(g.gdiplusToken);
    ReleaseMutex(g.instanceMutex); CloseHandle(g.instanceMutex); if (SUCCEEDED(com)) CoUninitialize();
    return static_cast<int>(message.wParam);
}
