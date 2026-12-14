// Vitox M8C.3: an optional, separate host root for the FIRMWARE devices only (os0, vs0, sa0, pd0), read by the guarded
// substitution of vita3k/io/src/device.cpp construct_emulated_path(). Unset (default) = upstream behaviour: every device
// under vita_fs_path. The staged-firmware probes set it to firmware-staging\vita-fs so a guest app installed in the
// ACTIVE vita-fs (ux0) can use the STAGED firmware without anything being promoted or written into the staging tree.
#pragma once

#include <filesystem>
#include <string>

const std::filesystem::path *vitox_firmware_root(); // nullptr when unset
void vitox_set_firmware_root(const std::filesystem::path *root); // nullptr clears

// Game Vault 0.1.0.18: the game's own folder, ux0:app/<TITLE_ID> (app0:), read straight from where the installer put it
// (app-staging\<TITLE_ID>) instead of a second full copy in vita-fs\ux0\app (two copies of a 1-3 GB game filled the
// Dev storage: the copy failed and the game never started; and the copy was made again at every start).
// vitox_app_root: the folder for that title, or nullptr (then every ux0:app path is under vita_fs_path, as upstream).
const std::filesystem::path *vitox_app_root(const std::string &title_id);
void vitox_set_app_root(const std::string &title_id, const std::filesystem::path *dir); // nullptr clears
