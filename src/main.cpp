#include "_main.hpp"
#include <Geode/modify/ItemInfoPopup.hpp>
#include <fstream>

inline void PB10(std::string_view str_addr, std::string_view str_int10_list, std::string_view comment = "") {
    auto cleanAddr = string::replace(std::string(str_addr), "GeometryDash.exe+", "");
    auto offset = numFromString<uintptr_t>(cleanAddr, 16).unwrapOr(0);
    if (offset == 0) return;

    ByteVector data;
    for (auto str_byte : string::split(str_int10_list, " ")) {
        if (!str_byte.empty()) {
            data.push_back(numFromString<uint8_t>(str_byte, 10).unwrapOr(0));
        }
    }

    patch(base::get() + offset, data, comment);
}

void ruinGame() {
    auto Fonts = utils::intToBytes(static_cast<int>(SETTING(int64_t, "Fonts")));
    auto Backgrounds = utils::intToBytes(static_cast<int>(SETTING(int64_t, "Backgrounds")));
    auto Grounds = utils::intToBytes(static_cast<int>(SETTING(int64_t, "Grounds")));
    auto MiddleGrounds = utils::intToBytes(static_cast<int>(SETTING(int64_t, "MiddleGrounds")));
    auto LoadingLayerBackground = utils::intToBytes(static_cast<int>(SETTING(int64_t, "LoadingLayerBackground")));

#define v3(...) __VA_ARGS__[0], __VA_ARGS__[1], __VA_ARGS__[2], __VA_ARGS__[3]

    // TODO: Replace every offset below with GeometryDash.exe 2.2091 addresses!

    //======================================Fonts===================================
    PB10("GeometryDash.exe+1797CA", fmt::format("184 {} {} {} {}", v3(Fonts)), "//");
    PB10("GeometryDash.exe+27C8BC", fmt::format("184 {} {} {} {}", v3(Fonts)), "// - Font array");
    PB10("GeometryDash.exe+27C7B2", fmt::format("187 {} {} {} {}", v3(Fonts)), "// - Font visibility");

    PB10("GeometryDash.exe+17987A", fmt::format("184 {} {} {} {}", v3(Fonts)), "// - Font 1");
    PB10("GeometryDash.exe+181A22", fmt::format("187 {} {} {} {}", v3(Fonts)), "// - Font 2");
    PB10("GeometryDash.exe+1FFAE7", fmt::format("187 {} {} {} {}", v3(Fonts)), "// - Font 3");
    PB10("GeometryDash.exe+2CB650", fmt::format("187 {} {} {} {}", v3(Fonts)), "// - Font 4");
    PB10("GeometryDash.exe+A4E78",  fmt::format("191 {} {} {} {}", v3(Fonts)), "// - Font 5");
    PB10("GeometryDash.exe+A51CF",  fmt::format("131 248 {} 15 76", Fonts[0]), "// - Font 6");
    PB10("GeometryDash.exe+19D82C", fmt::format("187 {} {} {} {}", v3(Fonts)), "// - Font 7");
    PB10("GeometryDash.exe+383E3A", fmt::format("187 {} {} {} {}", v3(Fonts)), "// - Font 9");
    PB10("GeometryDash.exe+487140", fmt::format("187 {} {} {} {}", v3(Fonts)), "// - Font 10");

    //======================================Backgrounds===================================
    PB10("GeometryDash.exe+49D190", fmt::format("131 255 {} 126 203", Backgrounds[0]), "// - BG 1");
    PB10("GeometryDash.exe+495F70", fmt::format("184 {} {} {} {}", v3(Backgrounds)), "// - BG 2");
    PB10("GeometryDash.exe+1FC6A0", fmt::format("131 255 {} 15 76", v3(Backgrounds)), "// - BG 3");
    PB10("GeometryDash.exe+1E949F", fmt::format("184 {} {} {} {}", v3(Backgrounds)), "// - BG 4");

    PB10("GeometryDash.exe+1FC630", fmt::format("189 {} {} {} {}", v3(Backgrounds)), "// - In-game BG");
    PB10("GeometryDash.exe+310B99", fmt::format("185 {} {} {} {}", v3(Backgrounds)), "// - Main menu BG");
    PB10("GeometryDash.exe+30DD22", fmt::format("186 {} {} {} {}", v3(LoadingLayerBackground)), "// - LoadingLayer BG");
    PB10("GeometryDash.exe+301D54", fmt::format("65 189 {} {} {} {}", v3(Backgrounds)), "// - BG button array");

    PB10("GeometryDash.exe+44644F", fmt::format("184 {} {} {} {}", v3(Backgrounds)), "// - BG button 1");
    PB10("GeometryDash.exe+445BCD", fmt::format("184 {} {} {} {}", v3(Backgrounds)), "// - BG button 2");
    PB10("GeometryDash.exe+2FF5CA", fmt::format("186 {} {} {} {}", v3(Backgrounds)), "// - BG button 3");
    PB10("GeometryDash.exe+2FF5C5", fmt::format("131 250 {} 126 7", Backgrounds[0]), "// - BG button 4");

    //======================================Grounds===================================
    PB10("GeometryDash.exe+179C2A", fmt::format("184 {} {} {} {}", v3(Grounds)), "// - Main menu Ground");
    PB10("GeometryDash.exe+26C0FB", fmt::format("184 {} {} {} {}", v3(Grounds)), "// - In-game Ground");
    PB10("GeometryDash.exe+301D7B", fmt::format("65 189 {} {} {} {}", v3(Grounds)), "// - Ground button array");
    PB10("GeometryDash.exe+495E34", fmt::format("184 {} {} {} {}", v3(Grounds)), "// - Grounds");

    //=====================================MiddleGrounds============================
    PB10("GeometryDash.exe+301DB1", fmt::format("68 141 104 {} 235", v3(MiddleGrounds)), "// - MG button array");
    PB10("GeometryDash.exe+1799DA", fmt::format("184 {} {} {} {}", v3(MiddleGrounds)), "// - MG 1");
    PB10("GeometryDash.exe+179C8C", fmt::format("131 248 {} 119 43", v3(MiddleGrounds)), "// - MG 2");
    PB10("GeometryDash.exe+26CF16", fmt::format("184 {} {} {} {}", v3(MiddleGrounds)), "// - MG 3");
    PB10("GeometryDash.exe+495D22", fmt::format("184 {} {} {} {}", v3(MiddleGrounds)), "// - MG 4");
    PB10("GeometryDash.exe+26D136", fmt::format("65 184 {} {} {} {}", v3(MiddleGrounds)), "// - MG 5");

#undef v3
}

void settingChanged(std::string_view key, bool checkNewOnes = false, bool first = false) {
    ruinGame();
    std::string errors;
    auto settings = Mod::get()->getMetadata().getRawJSON()["settings"];

    auto checkAssets = [&](std::string_view settingKey, auto&& validator) {
        if (!first && key != settingKey) return;
        int64_t min = first ? 1 : (checkNewOnes ? settings[settingKey]["default"].asInt().unwrapOr(0) : 0);
        int64_t count = first ? 1 : SETTING(int64_t, settingKey);
        for (int64_t i = count; i > min; i--) {
            validator(i);
        }
    };

    checkAssets("Fonts", [&](int64_t i) {
        auto ifnt = fmt::format("gjFont{:02d}.fnt", i);
        if (!cocos::fileExistsInSearchPaths(ifnt.c_str()))
            errors += fmt::format("- <cr>font</c> <co>{}</c> <cr>isnt exists</c>\n", ifnt);

        auto ipng = fmt::format("gjFont{:02d}.png", i);
        if (!cocos::fileExistsInSearchPaths(ipng.c_str()))
            errors += fmt::format("- <cr>font texture</c> <co>{}</c> <cr>isnt exists</c>\n", ipng);
    });

    checkAssets("Backgrounds", [&](int64_t i) {
        auto ipng = fmt::format("game_bg_{:02d}_001.png", i);
        if (!cocos::fileExistsInSearchPaths(ipng.c_str()))
            errors += fmt::format("- <cr>bg texture</c> <co>{}</c> <cr>isnt exists</c>\n", ipng);
    });

    checkAssets("Grounds", [&](int64_t i) {
        auto ipng = fmt::format("groundSquare_{:02d}_001.png", i);
        if (!cocos::fileExistsInSearchPaths(ipng.c_str()))
            errors += fmt::format("- <cr>ground texture</c> <co>{}</c> <cr>isnt exists</c>\n", ipng);
    });

    checkAssets("MiddleGrounds", [&](int64_t i) {
        auto ipng = fmt::format("fg_{:02d}_001.png", i);
        if (!cocos::fileExistsInSearchPaths(ipng.c_str()))
            errors += fmt::format("- <cr>fg texture</c> <co>{}</c> <cr>isnt exists</c>\n", ipng);
    });

    auto loadingBg = SETTING(int64_t, "LoadingLayerBackground");
    auto loadingBgPng = fmt::format("game_bg_{:02d}_001.png", loadingBg);
    if (!cocos::fileExistsInSearchPaths(loadingBgPng.c_str())) {
        errors += fmt::format("- <cr>bg texture</c> <co>{}</c> <cr>isnt exists</c>\n", loadingBgPng);
    }

    if (!errors.empty()) createWideMDPopup("Checks Warn", errors, "Oh Ok");
}

$on_mod(Loaded) {
    listenForAllSettingChanges([](std::string_view key, std::shared_ptr<SettingV3> setting) {
        settingChanged(key);
    });
}

class $modify(ItemInfoPopupExt, ItemInfoPopup) {
    static ItemInfoPopup* create(int p0, UnlockType p1) {
        auto __this = ItemInfoPopup::create(p0, p1);
        if (!__this) return nullptr;

        CCLabelBMFont* title = nullptr;
        CCLabelBMFont* box_title = nullptr;
        TextArea* box_text = nullptr;

        for (auto* node : CCArrayExt<CCNode*>(__this->m_mainLayer->getChildren())) {
            if (auto* label = typeinfo_cast<CCLabelBMFont*>(node)) {
                if (!title) title = label;
                else if (!box_title) box_title = label;
            } else if (auto* text = typeinfo_cast<TextArea*>(node)) {
                box_text = text;
            }
        }

        if (!title) return __this;

        auto readTextFile = [](std::string const& filename) -> std::optional<std::string> {
            if (!cocos::fileExistsInSearchPaths(filename.c_str())) return std::nullopt;
            auto path = CCFileUtils::get()->fullPathForFilename(filename.c_str(), false);
            std::ifstream in(path);
            if (!in.is_open()) return std::nullopt;
            return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        };

        if (!box_title) {
            box_title = CCLabelBMFont::create("", title->getFntFile());
            __this->m_buttonMenu->addChild(box_title);
            box_title->setScale(0.55f);
            box_title->setPositionY(98.f);

            auto filename = fmt::format("{} Title.txt", title->getString());
            if (auto content = readTextFile(filename)) {
                box_title->setString(content->c_str());
            } else {
                box_title->setString(fmt::format("Can't find \"{}\"!", filename).c_str());
            }
        }

        if (!box_text) {
            box_text = TextArea::create("", "bigFont.fnt", 1.0f, 1000.f, { 0.5f, 0.5f }, 42.f, false, 0);
            __this->m_buttonMenu->addChild(box_text);
            box_text->setScale(0.35f);
            box_text->setPositionY(65.f);

            auto filename = fmt::format("{} Text.txt", title->getString());
            if (auto content = readTextFile(filename)) {
                box_text->setString(content->c_str());
            } else {
                box_text->setString(fmt::format("<cr>And can't find \"</c><co>{}</c><cr>\"...</c>", filename).c_str());
            }
        }

        return __this;
    }
};
