#pragma once
#include <array>
#include "scene.hpp"

class MenuScene : public Scene {
public:
    void Enter(AppContext& ctx) override { lastDone_ = ctx.tutorialDone; }
    std::unique_ptr<Scene> Update(float, const Input& in, Draw&, AppContext& ctx) override {
        bool up = in.up && !prevUp_, down = in.down && !prevDown_;
        bool confirm = in.confirm && !prevConfirm_;
        prevUp_ = in.up; prevDown_ = in.down; prevConfirm_ = in.confirm;
        if (up) cursor_ = (cursor_ + kCount - 1) % kCount;
        if (down) cursor_ = (cursor_ + 1) % kCount;
        if (!confirm) return nullptr;
        switch (cursor_) {
        case 0: return ctx.makeTutorial();
        case 1: if (ctx.tutorialDone) return ctx.makeTutorial(); break;
        case 2: break;
        case 3: ctx.quit = true; break;
        }
        return nullptr;
    }
    void Render(Draw& d) override {
        static const std::array<const char*, kCount> kItems = {"Новая игра", "Продолжить", "Настройки", "Выход"};
        d.Rect(0, 0, 320, 240, 0x101018FF);
        d.Text(120, 24, "СЧЁТЧИК", 0xE8C24AFF, 2);
        for (int i = 0; i < kCount; ++i) {
            bool locked = (i == 1 && !lastDone_);
            uint32_t col = (i == cursor_) ? 0xE8C24AFF : (locked ? 0x555555FF : 0xCCCCCCFF);
            d.Text(110, 90 + i * 22, i == cursor_ ? ">" : " ", col);
            d.Text(126, 90 + i * 22, kItems[i], col);
        }
    }
private:
    static constexpr int kCount = 4;
    int cursor_ = 0;
    bool prevUp_ = false, prevDown_ = false, prevConfirm_ = false;
    bool lastDone_ = false;
};
