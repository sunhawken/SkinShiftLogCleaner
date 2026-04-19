#include <Windows.h>
#include <ShlObj.h>
#include <KnownFolders.h>
#include <string>

typedef unsigned int UInt32;

// ── Old-style API (SE / VR) ──────────────────────────────────────────────────

struct PluginInfo {
    enum { kInfoVersion = 1 };
    UInt32      infoVersion;
    const char* name;
    UInt32      type;     // kPluginType_SKSE = 2; must be present or version reads wrong slot
    UInt32      version;
};

struct SKSEInterface {
    UInt32 skseVersion;
    UInt32 runtimeVersion;
    UInt32 editorVersion;
    UInt32 isEditor;
};

// ── AE-style version data (SKSE64 2.1+) ─────────────────────────────────────

struct SKSEPluginVersionData {
    enum { kVersion = 1 };
    enum {
        kVersionIndependent_AddressLibrary_All = 1 << 0,
        kVersionIndependentEx_NoStructUse      = 1 << 0,
    };
    UInt32 dataVersion;
    UInt32 pluginVersion;
    char   name[256];
    char   author[256];
    char   supportEmail[252];
    UInt32 versionIndependenceEx;
    UInt32 versionIndependence;
    UInt32 compatibleVersions[16];  // zero-terminated; empty = version-independent
    UInt32 seVersionRequired;
};

// AE SKSE reads this exported data object instead of calling SKSEPlugin_Query.
// Declaring it version-independent means SKSE won't refuse to load us on any
// game build — safe here because we touch no game memory or addresses at all.
extern "C" __declspec(dllexport) SKSEPluginVersionData SKSEPlugin_Version = {
    SKSEPluginVersionData::kVersion,
    1,
    "SkinShiftLogCleaner",
    "", "",
    SKSEPluginVersionData::kVersionIndependentEx_NoStructUse,
    SKSEPluginVersionData::kVersionIndependent_AddressLibrary_All,
    {}, 0
};

// ── Implementation ───────────────────────────────────────────────────────────

static void DeleteLogs()
{
    wchar_t* docs = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_Documents, KF_FLAG_DEFAULT, nullptr, &docs)))
        return;

    std::wstring base = docs;
    CoTaskMemFree(docs);

    // Try both — DeleteFileW is a silent no-op when the file doesn't exist.
    DeleteFileW((base + L"\\My Games\\Skyrim Special Edition\\SKSE\\RemoveNormals_Actions.txt").c_str());
    DeleteFileW((base + L"\\My Games\\Skyrim VR\\SKSE\\RemoveNormals_Actions.txt").c_str());
}

extern "C" {

// SE / VR: SKSE calls this to query the plugin before loading.
__declspec(dllexport) bool SKSEPlugin_Query(const SKSEInterface* skse, PluginInfo* info)
{
    info->infoVersion = PluginInfo::kInfoVersion;
    info->name        = "SkinShiftLogCleaner";
    info->type        = 2; // kPluginType_SKSE
    info->version     = 1;
    return skse->isEditor == 0;
}

// All versions: called after query/version check passes.
__declspec(dllexport) bool SKSEPlugin_Load(const SKSEInterface*)
{
    DeleteLogs();
    return true;
}

} // extern "C"
