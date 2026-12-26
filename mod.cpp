// SADX Kill Planes: toggles the display of kill planes (death planes) in game.
#include <windows.h>
#include <cstring>
#include "SADXModLoader.h"

// In the level kill plane check (0x44AEE0), the game does:
//   44AF30  mov cl, [flag]      <- flag address stored at 44AF32
//   44AF3B  call DrawKillPlane  <- skipped when flag < 0
static Sint8** const FlagPointer = (Sint8**)0x44AF32;
static void* const RenderCall = (void*)0x44AF3B;
static Sint8* const VanillaFlag = (Sint8*)0x3B0F0EC;

static const Sint8 Hidden = -1;
static const Sint8 Visible = 1;

// Kept as a 4-byte 0x000000FF: SADX Trainer reads it as an int.
static int OwnFlag = 0xFF;

static bool Enabled = false;
static bool KeyWasDown = false;
static int ToggleKey = 'K';
static int ToggleButton = 0;
static bool ShowMessage = true;
static int MessageTimer = 0;

// Based on RenderDeathPlanes from SADX Debug Mode by PkR:
// https://gitlab.com/PiKeyAr/sadx-debug-mode
static void __cdecl DrawKillPlane(NJS_OBJECT* object)
{
	SetTextureToCommon();
	njPushMatrix(0);
	njControl3D_Backup();
	njControl3D_Add(NJD_CONTROL_3D_CONSTANT_MATERIAL | NJD_CONTROL_3D_ENABLE_ALPHA | NJD_CONTROL_3D_CONSTANT_ATTR);
	BackupConstantAttr();
	AddConstantAttr(0, NJD_FLAG_USE_ALPHA);
	SetMaterialAndSpriteColor_Float(0.5f, 1.0f, 0.0f, 0.0f);
	DrawQueueDepthBias = 47952.0f;
	ProcessModelNode(object, (QueuedModelFlagsB)4, 1.0f);
	njPopMatrix(1u);
	DrawQueueDepthBias = 0.0f;
	RestoreConstantAttr();
	njControl3D_Restore();
}

struct NamedValue { const char* Name; int Value; };

static const NamedValue ButtonNames[] = {
	{ "None", 0 },
	{ "DPadUp", Buttons_Up }, { "DPadDown", Buttons_Down },
	{ "DPadLeft", Buttons_Left }, { "DPadRight", Buttons_Right },
	{ "C", Buttons_C }, { "D", Buttons_D }, { "Z", Buttons_Z },
};

static int ParseKey(const char* s)
{
	if (!_stricmp(s, "None"))
		return 0;
	if (s[0] && !s[1]) // A-Z, 0-9: virtual key code == ASCII code
		return toupper((unsigned char)s[0]);
	if (toupper((unsigned char)s[0]) == 'F')
	{
		int n = atoi(s + 1);
		if (n >= 1 && n <= 12)
			return VK_F1 + n - 1;
	}
	return 'K';
}

static void LoadConfig(const char* path)
{
	char relative[MAX_PATH], file[MAX_PATH], value[32];
	_snprintf_s(relative, _TRUNCATE, "%s\\config.ini", path);
	// Without a full path, Windows would look in C:\Windows
	if (!GetFullPathNameA(relative, MAX_PATH, file, nullptr))
		return;
	GetPrivateProfileStringA("General", "ToggleKey", "K", value, sizeof(value), file);
	ToggleKey = ParseKey(value);
	GetPrivateProfileStringA("General", "ToggleButton", "None", value, sizeof(value), file);
	for (const auto& b : ButtonNames)
		if (!_stricmp(value, b.Name))
			ToggleButton = b.Value;
	GetPrivateProfileStringA("General", "EnabledAtStart", "False", value, sizeof(value), file);
	Enabled = !_stricmp(value, "True");
	GetPrivateProfileStringA("General", "ShowMessage", "True", value, sizeof(value), file);
	ShowMessage = _stricmp(value, "False") != 0;
}

static bool IsTogglePressed()
{
	bool down = false;
	if (ToggleKey)
	{
		DWORD pid = 0;
		GetWindowThreadProcessId(GetForegroundWindow(), &pid);
		down = pid == GetCurrentProcessId() && (GetAsyncKeyState(ToggleKey) & 0x8000);
	}
	const bool pressed = down && !KeyWasDown;
	KeyWasDown = down;
	return pressed || (ToggleButton && ControllerPointers[0] && (ControllerPointers[0]->PressedButtons & ToggleButton));
}

extern "C"
{
	__declspec(dllexport) void __cdecl Init(const char* path, const HelperFunctions& helperFunctions)
	{
		LoadConfig(path);
	}

	// Runs once every mod is initialized, so the load order doesn't matter.
	__declspec(dllexport) void __cdecl OnInitEnd()
	{
		// Debug Mode already redirects the flag and the renderer: share its flag.
		if (*FlagPointer == VanillaFlag)
		{
			WriteCall(RenderCall, (void*)DrawKillPlane);
			WriteData(FlagPointer, (Sint8*)&OwnFlag);
		}
	}

	__declspec(dllexport) void __cdecl OnFrame()
	{
		Sint8* flag = *FlagPointer;

		if (IsTogglePressed())
		{
			Enabled = *flag < 0;
			*flag = Enabled ? Visible : Hidden;
			MessageTimer = 90;
		}
		else if (Enabled && *flag < 0)
		{
			*flag = Visible; // Debug Mode hides them again on death
		}

		if (ShowMessage && MessageTimer > 0)
		{
			MessageTimer--;
			const auto color = DebugFontColor;
			const auto size = DebugFontSize;
			SetDebugFontSize((unsigned __int16)(12 * VerticalResolution / 480));
			SetDebugFontColor(Enabled ? 0xFFFF6060 : 0xFFBFBFBF);
			DisplayDebugStringFormatted(NJM_LOCATION(2, 37), "KILL PLANES: %s", Enabled ? "ON" : "OFF");
			DebugFontColor = color;
			DebugFontSize = size;
		}
	}

	__declspec(dllexport) ModInfo SADXModInfo = { ModLoaderVer };
}
