#pragma once

class CMenu
{
public:
    CMenu(IDirect3DDevice9* pDevice)
    {
        iToggle = 2;
        iCurrentTab = 0;
        bOpen = false;
        fFadeAlpha = 0.f;
        ImGui::CreateContext();
        ImGui::GetIO().IniFilename = NULL;
        ImGui_ImplWin32_Init(GetActiveWindow());
        ImGui_ImplDX9_Init(pDevice);
        pFont = ImGui::GetIO().Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\verdanab.ttf", 13.1f);
        Theme();
    };

    ~CMenu()
    {
        ImGui_ImplDX9_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
    };

    void Update();
    void Render();
    void Theme();

    int iToggle, iCurrentTab;
    bool bOpen;

    ImFont* pFont;

private:
    void Tab(const char* label, int id);
    void Tooltip(const char* szText);
    float fFadeAlpha;
};

extern CMenu* pMenu;