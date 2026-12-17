#pragma once
#include <array>
#include "scene.hpp"

class TutorialScene : public Scene {
public:
    void Enter(AppContext&) override { step_ = 0; timer_ = 0; moved_ = 0; }
    std::unique_ptr<Scene> Update(float dt, const Input& in, Draw&, AppContext& ctx) override {
        if (step_ >= kSteps) { ctx.tutorialDone = true; return ctx.makeMenu(); }
        bool done = false;
        switch (step_) {
        case 0: if (in.moveX * in.moveX + in.moveY * in.moveY > 0.04f) moved_ += dt; done = moved_ >= 2.0f; break;
        case 1: done = in.jump; break;
        case 2: done = in.dash; break;
        case 3: done = in.shoot; break;
        case 4: done = in.parry; break;
        default: done = true; break;
        }
        if (done) { timer_ += dt; if (timer_ >= 1.5f) { ++step_; timer_ = 0; moved_ = 0; } }
        return nullptr;
    }
    void Render(Draw& d) override {
        d.Rect(0, 0, 320, 240, 0x1E1E1EFF);
        d.Text(16, 16, "ЗАДАНИЕ: НАЙТИ УКРАДЕННЫЙ ДИСКОВОД", 0xE8C24AFF);
        if (step_ < kSteps) { d.Text(16, 180, kTexts[step_], 0xFFFFFFFF); d.Text(16, 200, kHints[step_], 0x888888FF); }
    }
private:
    static constexpr int kSteps = 6;
    static constexpr std::array<const char*, kSteps> kTexts = {
        "Двигайся стиком, чтобы пройти вперёд", "Нажми ПРЫЖОК",
        "ДЭШ: рывок в сторону движения", "Стреляй из ТТ: кнопка ОГОНЬ",
        "ЛЕЩ: отбей снаряд в момент касания", "Стиль растёт от разнообразия. Найди дисковод"};
    static constexpr std::array<const char*, kSteps> kHints = {
        "идти 2 секунды", "кнопка прыжка", "кнопка дэша", "кнопка огня", "кнопка лещ", "далее"};
    int step_ = 0;
    float timer_ = 0, moved_ = 0;
};
