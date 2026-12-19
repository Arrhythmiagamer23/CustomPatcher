#include <Geode/Geode.hpp>
#include <Geode/modify/AppDelegate.hpp>
#include <asp/fs.hpp>

using namespace geode::prelude;

void CopyFromLocal() {
    auto at_config_dir = Mod::get()->getConfigDir() / "settings.json";
    auto at_save_dir = Mod::get()->getSaveDir() / "settings.json";

    if (!asp::fs::exists(at_config_dir)) return;

    (void)asp::fs::copy(at_config_dir, at_save_dir);

    auto link = Mod::get()->getSaveDir() / "REAL CONFIG DIR LINK";
    if (asp::fs::exists(link)) {
        (void)asp::fs::remove(link);
    }
    (void)asp::fs::createDirSymlink(Mod::get()->getConfigDir(), link);
}

void CopyFromData() {
    auto at_config_dir = Mod::get()->getConfigDir() / "settings.json";
    auto at_save_dir = Mod::get()->getSaveDir() / "settings.json";

    if (!asp::fs::exists(at_save_dir)) return;

    (void)asp::fs::rename(at_save_dir, at_config_dir);
}

$on_mod(Loaded) {
    CopyFromLocal();
    (void)Mod::get()->loadData();
}

class $modify(AppDelegate) {
    void trySaveGame(bool p0) {
        AppDelegate::trySaveGame(p0);
        CopyFromData();
    }
};
