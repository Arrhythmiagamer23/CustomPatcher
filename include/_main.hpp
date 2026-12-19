#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/MDPopup.hpp>
#include <Geode/loader/Log.hpp>
#include <Geode/loader/Hook.hpp>
#include <functional>

using namespace geode::prelude;

#define SETTING(type, key_name) Mod::get()->getSettingValue<type>(key_name)

#define public_cast(value, member) [](auto* v) { \
    class FriendClass__; \
    using T = std::remove_pointer<decltype(v)>::type; \
    class FriendeeClass__: public T { \
    protected: \
        friend FriendClass__; \
    }; \
    class FriendClass__ { \
    public: \
        auto& get(FriendeeClass__* v) { return v->member; } \
    } c; \
    return c.get(reinterpret_cast<FriendeeClass__*>(v)); \
}(value)

namespace geode::cocos {
    inline MDPopup* createWideMDPopup(
        char const* title,
        std::string const& content,
        char const* btn1,
        char const* btn2 = nullptr,
        float width = 400.f,
        std::function<void(bool)> selected = nullptr,
        bool doShow = true
    ) {
        auto pop = MDPopup::create(
            title,
            content,
            btn1,
            btn2,
            std::move(selected)
        );
        if (pop) {
            if (pop->m_mainLayer) {
                auto size = pop->m_mainLayer->getContentSize();
                pop->m_mainLayer->setContentSize({ width, size.height });
                pop->m_mainLayer->updateLayout();
            }
            if (doShow) {
                pop->show();
            }
        }
        return pop;
    }
}

namespace geode::utils {
    inline std::vector<unsigned char> intToBytes(int value) {
        auto bytes = toBytes(static_cast<int32_t>(value));
        return std::vector<unsigned char>(bytes.begin(), bytes.end());
    }
}

namespace geode::utils::string {
    inline std::vector<std::string> explode(std::string_view separator, std::string_view input) {
        std::vector<std::string> vec;
        for (auto part : split(input, separator)) {
            vec.emplace_back(part);
        }
        if (vec.empty()) {
            vec.emplace_back(input);
        }
        return vec;
    }
}

template<typename Addr>
inline void patch(Addr addr, ByteVector const& data, std::string_view comment = "") {
    uintptr_t target = reinterpret_cast<uintptr_t>(reinterpret_cast<void*>(addr));

    for (auto* p : Mod::get()->getPatches()) {
        if (p->getAddress() == target) {
            auto update = p->updateBytes(data);
            if (update.isErr()) {
                log::error("PATCH UPDATE FAILED: {} ({})", update.unwrapErr(), comment);
            }
            return;
        }
    }

    auto newp = Mod::get()->patch(reinterpret_cast<void*>(target), data);
    if (newp.isErr()) {
        log::error("FAILED TO CREATE PATCH: {} ({})", newp.unwrapErr(), comment);
    }
}