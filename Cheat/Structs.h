#pragma once

#include <Windows.h>
#include <d3d9.h>
#include <string>
#include <map>
#include <vector>

// ---------- Aimbot config ----------
struct stAimbotConfig
{
    bool  bAimbot = false;
    bool  bDrawRange = false;
    int   iRangeStyle = 0;
    bool  bDrawTracer = false;
    float fOutlineThickness = 1.5f;
    ImColor colorRange = ImColor(255, 255, 255, 255);

    bool  bSilent = false;
    float fSilentAccuracy = 80.f;

    bool  bSmooth = false;
    bool  bSmoothIsFire = false;
    bool  bStopOnBody = false;
    bool  bSmoothLockY = false;

    bool  bTriggerbot = false;
    bool  bTriggerDelay = false;
    int   iTriggerDelay = 0;
    bool  bTriggerSync = false;

    bool  bTeamProtect = false;
    bool  bLockThroughObjects = false;
    bool  bIgnoreAFK = false;
    bool  bIgnoreMaxDistance = false;
    bool  bIgnoreEverything = false;

    bool  bAimbotEnabled[55] = {};
    int   iAimbotConfig[55][3] = {}; // [RANGE][SILENT][SMOOTH]

    // NEW
    bool  bOnlyFirst = false;
    bool  bDisableFirst = false;
    float fSmoothSpeed = 0.25f;
    float fSmoothSharpness = 4.0f;
};

// ---------- Visuals config ----------
struct stVisualsConfig
{
    bool  bNameTagsESP = false;
    bool  bBoxESP = false;
    bool  bBoneESP = false;
    bool  bSnipelineESP = false;
    bool  bDistanceESP = false;
    bool  bWeaponESP = false;
    bool  bChamsESP = false; // оставлено, но меню не показывает
    bool  bESPTeammates = false;
    bool  bESPCustomColors = false;
    ImColor colorVisible = ImColor(255, 255, 255, 255);
    ImColor colorNotVisible = ImColor(255, 0, 0, 255);
    float fESPThickness = 1.5f;
    int   iBoxStyle = 0;
    bool  bFilledBox = false;
    int   iSnipelineStyle = 0;

    bool  bVehicleNameTagsESP = false;
    bool  bVehicleHPESP = false;
    bool  bVehicleEngineESP = false;
    bool  bVehicleStatusESP = false;
    bool  bVehicleDistanceESP = false;
    bool  bVehicleBoundingBoxESP = false;

    bool  bAspectRatio = false;
    float fAspectRatio = 1.0f;
    bool  bDMGInformer = false;
    int   iFontSize = 14;
    float fDMGTick = 1.0f;
    ImColor colorDMG = ImColor(255, 255, 255, 255);

    bool  bFPSFuncs = false;
    bool  bFPSUnlock = false;
    bool  bFPSBoost = false;
    bool  bFakeFPS = false;
    int   iMinFPS = 60;
    int   iMaxFPS = 120;

    bool  bWeatherChanger = false;
    int   iWeather = 0;
    bool  bTimeChanger = false;
    int   iTime = 12;
    bool  bNoDrugsEffect = false;
};

// ---------- Combat config ----------
struct stCombatConfig
{
    bool  bNoReload = false;
    bool  bAllowCBug = false;
    bool  bCBugFreeze = false;
    bool  bCBugAnim = false;
    bool  bCBugText = false;
    bool  bCBugWeapon = false;
    bool  bRapidFire = false;
    float fRapidFire = 1.0f;
    bool  bNoRecoil = false;
    bool  bFastCrosshair = false;
    bool  bWeaponSwitcher = false;
    bool  bFastSwitch = false;
    bool  bAutoScroll = false;
    bool  bAutoCBug = false;
    int   iCBugDelay[2] = {};
};

// ---------- Player config ----------
struct stPlayerConfig
{
    bool  bAntiStun = false;
    int   iAntiStunChance = 100;
    bool  bFastRotation = false;
    int   iFastRotation = 50;
    bool  bFastSprint = false;
    float fFastSprint = 1.0f;
    bool  bAirBreak = false;
    int   iAirBreak = 50;
    bool  bMapRun = false;
    int   iMapRun = 50;
    bool  bInfiniteRun = false;
    bool  bInfiniteOxygen = false;
    bool  bFastRespawn = false;
    bool  bNoFall = false;
    bool  bMegaJump = false;
    float fMegaJump = 1.0f;
    bool  bStopOnExitVehicle = false;
    int   iStopOnExitVehicle = 500;
    bool  bAutoBikeSpam = false;
    bool  bMotorBikeSpam = false;
    bool  bChangeSkin = false;
    int   iSkinID = 0;

    bool  bUpsideMode = false;
    bool  bInvertWalk = false;
    bool  bShakeMode = false;
    bool  bInvalidAimZ = false;
    bool  bInvisible = false;
    bool  bFakeLag = false;
    int   iFakeLag = 50;

    // NEW
    bool  bClickWarp = false;
};

// ---------- Developer config ----------
struct stDeveloperConfig
{
    bool  bDamager = false;
    bool  bDelay = false;
    int   iDelay = 0;
    bool  bTeamProtect = false;
    bool  bSendBulletData = false;
    bool  bTeleportToPlayer = false;
    bool  bCustomWeapon = false;
    int   iWeaponID = 0;
    bool  bCustomDamage = false;
    float fDamage = 0.f;
};

// ---------- Style ----------
struct stStyleConfig
{
    int  iTheme = 0;
    int  iCheckbox = 0;
    ImVec4 vecTheme[ImGuiCol_COUNT];
};

// ---------- Hotkeys ----------
struct stHotkeysConfig
{
    int iWeaponSwitch[5] = {};
    int iAutoBikeSpam = 0;
    int iMotorBikeSpam = 0;
};

// ---------- Root config ----------
struct stConfig
{
    stAimbotConfig    g_Aimbot;
    stVisualsConfig   g_Visuals;
    stCombatConfig    g_Combat;
    stPlayerConfig    g_Player;
    stDeveloperConfig g_Developer;
    stStyleConfig     g_Style;
    stHotkeysConfig   g_Hotkeys;
};

extern stConfig g_Config;