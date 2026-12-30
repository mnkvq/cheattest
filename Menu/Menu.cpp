#include "main.h"
#include "ImGui/imgui_internal.h"

CMenu* pMenu;

void CMenu::Update()
{
    if (!FrontEndMenuManager.m_bMenuActive)
    {
        if (bOpen)
        {
            fFadeAlpha = min(fFadeAlpha + ImGui::GetIO().DeltaTime * 6.0f, 1.0f);
            ImGui::GetStyle().Alpha = fFadeAlpha;
            pSAMP->toggleSAMPCursor(1);
            ImGui::GetIO().MouseDrawCursor = true;
        }
        else if (iToggle == 0)
        {
            fFadeAlpha = 0.f;
            pSAMP->toggleSAMPCursor(0);
            ImGui::GetIO().MouseDrawCursor = false;
            iToggle = 3;
        }
    }
    else if (bOpen) pSAMP->toggleSAMPCursor(0);
}

void CMenu::Theme()
{
    ImGuiStyle& style = ImGui::GetStyle();
    style.Alpha = 1.0f;
    style.WindowPadding = { 12, 12 };
    style.WindowRounding = 4.0f;
    style.FrameRounding = 3.0f;
    style.ItemSpacing = { 8, 6 };
    style.ScrollbarSize = 6.0f;
    style.GrabRounding = 3.0f;
    style.AntiAliasedLines = true;
    style.AntiAliasedFill = true;
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.09f, 0.11f, 0.98f);
    style.Colors[ImGuiCol_ChildBg] = ImVec4(0.11f, 0.12f, 0.15f, 0.98f);
    style.Colors[ImGuiCol_Border] = ImVec4(0.18f, 0.19f, 0.22f, 1.00f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.14f, 0.15f, 0.18f, 1.00f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.18f, 0.20f, 0.24f, 1.00f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.15f, 0.17f, 0.21f, 1.00f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.20f, 0.23f, 0.28f, 1.00f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.12f, 0.14f, 0.18f, 1.00f);
    style.Colors[ImGuiCol_Header] = ImVec4(0.18f, 0.22f, 0.28f, 1.00f);
    style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.22f, 0.27f, 0.34f, 1.00f);
    style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.18f, 0.22f, 0.28f, 1.00f);
    style.Colors[ImGuiCol_CheckMark] = ImVec4(0.65f, 0.72f, 0.85f, 1.00f);
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.40f, 0.45f, 0.55f, 1.00f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.55f, 0.62f, 0.75f, 1.00f);
    style.Colors[ImGuiCol_Text] = ImVec4(0.88f, 0.90f, 0.94f, 1.00f);
    style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.45f, 0.47f, 0.52f, 1.00f);
}

void CMenu::Tooltip(const char* szText)
{
    if (strlen(szText) && ImGui::IsItemHovered())
    {
        ImGui::BeginTooltip();
        ImGui::TextUnformatted(szText);
        ImGui::EndTooltip();
    }
}

void CMenu::Tab(const char* label, int id)
{
    ImGui::PushStyleColor(ImGuiCol_Button, iCurrentTab == id ? ImVec4(0.20f, 0.25f, 0.33f, 1.00f) : ImVec4(0.f, 0.f, 0.f, 0.f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.18f, 0.22f, 0.28f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.20f, 0.25f, 0.33f, 1.00f));
    if (ImGui::Button(label, { 0, 26 })) iCurrentTab = id;
    ImGui::PopStyleColor(3);
}

void CMenu::Render()
{
    if (!bOpen) return;

    ImGui::SetNextWindowSize({ 520, 360 });
    ImGui::SetNextWindowPos({ ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f }, ImGuiCond_Once, { 0.5f, 0.5f });

    if (ImGui::Begin("STEALTH", &bOpen, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar))
    {
        Tab("Aimbot", 0); ImGui::SameLine();
        Tab("Visuals", 1); ImGui::SameLine();
        Tab("Misc", 2); ImGui::SameLine();
        Tab("Config", 3);

        ImGui::Separator();
        ImGui::Spacing();

        switch (iCurrentTab)
        {
        case 0:
        {
            ImGui::BeginChild("##aimbot", { 0, 0 }, false);
            ImGui::Checkbox("Silent Aimbot", &g_Config.g_Aimbot.bSilent);
            ImGui::Checkbox("Disable First", &g_Config.g_Aimbot.bDisableFirst); Tooltip("Не работает на первый выстрел");
            ImGui::Checkbox("Smooth Aimbot", &g_Config.g_Aimbot.bSmooth);
            ImGui::Checkbox("Only First", &g_Config.g_Aimbot.bOnlyFirst); Tooltip("Только на первый выстрел");
            ImGui::SliderFloat("Smooth Speed", &g_Config.g_Aimbot.fSmoothSpeed, 0.05f, 1.0f, "%.2f");
            ImGui::SliderFloat("Smooth Sharpness", &g_Config.g_Aimbot.fSmoothSharpness, 1.0f, 10.0f, "%.1f");
            ImGui::Checkbox("Triggerbot", &g_Config.g_Aimbot.bTriggerbot);
            ImGui::Checkbox("Team Protect", &g_Config.g_Aimbot.bTeamProtect);
            ImGui::Checkbox("Lock Through Objects", &g_Config.g_Aimbot.bLockThroughObjects);
            ImGui::Checkbox("Ignore AFK", &g_Config.g_Aimbot.bIgnoreAFK);
            ImGui::Checkbox("Ignore Max Distance", &g_Config.g_Aimbot.bIgnoreMaxDistance);
            ImGui::EndChild();
            break;
        }
        case 1:
        {
            ImGui::BeginChild("##visuals", { 0, 0 }, false);
            ImGui::Checkbox("ESP Name", &g_Config.g_Visuals.bNameTagsESP);
            ImGui::Checkbox("ESP Box", &g_Config.g_Visuals.bBoxESP);
            ImGui::Checkbox("ESP Bones", &g_Config.g_Visuals.bBoneESP);
            ImGui::Checkbox("ESP Snipeline", &g_Config.g_Visuals.bSnipelineESP);
            ImGui::Checkbox("ESP Distance", &g_Config.g_Visuals.bDistanceESP);
            ImGui::Checkbox("ESP Weapon", &g_Config.g_Visuals.bWeaponESP);
            ImGui::Checkbox("Vehicle ESP", &g_Config.g_Visuals.bVehicleNameTagsESP);
            ImGui::Checkbox("Disable for Teammates", &g_Config.g_Visuals.bESPTeammates);
            ImGui::SliderFloat("ESP Thickness", &g_Config.g_Visuals.fESPThickness, 1.0f, 3.0f, "%.1f");
            ImGui::EndChild();
            break;
        }
        case 2:
        {
            ImGui::BeginChild("##misc", { 0, 0 }, false);
            ImGui::Checkbox("Speedhack", &g_Config.g_Player.bFastSprint);
            ImGui::SliderFloat("Speed", &g_Config.g_Player.fFastSprint, 1.0f, 1.5f, "%.1f");
            ImGui::Checkbox("AirBreak", &g_Config.g_Player.bAirBreak);
            ImGui::SliderInt("AirBreak Speed", &g_Config.g_Player.iAirBreak, 1, 100);
            ImGui::Checkbox("ClickWarp", &g_Config.g_Player.bClickWarp);
            ImGui::Checkbox("No Fall", &g_Config.g_Player.bNoFall);
            ImGui::Checkbox("Infinite Energy", &g_Config.g_Player.bInfiniteRun);
            ImGui::EndChild();
            break;
        }
        case 3:
        {
            ImGui::BeginChild("##config", { 0, 0 }, false);
            ImGui::TextUnformatted("Configs");
            ImGui::EndChild();
            break;
        }
        }

        ImGui::End();
    }
}