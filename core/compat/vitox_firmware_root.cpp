// Vitox M8C.3 - see vitox_firmware_root.h.
#include "vitox_firmware_root.h"

#include <atomic>
#include <cstring>

namespace {
std::filesystem::path g_root;
std::atomic<bool> g_set{ false };
} // namespace

const std::filesystem::path *vitox_firmware_root() { return g_set ? &g_root : nullptr; }

namespace {
std::string g_app_title;
std::filesystem::path g_app_dir;
std::atomic<bool> g_app_set{ false };
} // namespace

const std::filesystem::path *vitox_app_root(const std::string &title_id) {
    return g_app_set && _stricmp(title_id.c_str(), g_app_title.c_str()) == 0 ? &g_app_dir : nullptr;
}

void vitox_set_app_root(const std::string &title_id, const std::filesystem::path *dir) {
    g_app_set = false;
    if (dir) {
        g_app_title = title_id;
        g_app_dir = *dir;
        g_app_set = true;
    }
}

void vitox_set_firmware_root(const std::filesystem::path *root) {
    g_set = false;
    if (root) {
        g_root = *root;
        g_set = true;
    }
}
