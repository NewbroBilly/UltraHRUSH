#pragma once
#include "scene.hpp"

class BootScene : public Scene {
public:
    void Enter(AppContext&) override { t_ = 0; played_ = false; }
    std::unique_ptr<Scene> Update(float dt, const Input& in, Draw& d, AppContext& ctx) override {
        t_ += dt;
        if (!played_ && t_ >= kSoundAt) { d.Sound("boot_telek"); played_ = true; }
        if (t_ >= 0.5f && (in.confirm || in.back)) return ctx.makeMenu();
        if (t_ >= kTotal) return ctx.makeMenu();
        return nullptr;
    }
    void Render(Draw& d) override {
        float a = 1.f;
        if (t_ < kFadeIn) a = t_ / kFadeIn;
        if (t_ > kTotal - kFadeOut) a = (kTotal - t_) / kFadeOut;
        if (a < 0) a = 0;
        if (a > 1) a = 1;
        d.Rect(0, 0, 320, 240, 0x000000FF);
        d.Image("telek_logo", 60, 60);
        d.Fade(1.f - a);
    }
private:
    static constexpr float kFadeIn = 0.6f, kFadeOut = 0.6f, kTotal = 3.4f, kSoundAt = 0.6f;
    float t_ = 0;
    bool played_ = false;
};
