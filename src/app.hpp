#pragma once
#include <memory>
#include "scene.hpp"
#include "boot_scene.hpp"
#include "menu_scene.hpp"
#include "tutorial_scene.hpp"

class App {
public:
    App() {
        ctx_.makeMenu = [] { return std::unique_ptr<Scene>(new MenuScene()); };
        ctx_.makeTutorial = [] { return std::unique_ptr<Scene>(new TutorialScene()); };
        current_ = std::unique_ptr<Scene>(new BootScene());
        current_->Enter(ctx_);
    }
    bool Frame(float dt, const Input& in, Draw& d) {
        auto next = current_->Update(dt, in, d, ctx_);
        if (next) { current_ = std::move(next); current_->Enter(ctx_); }
        current_->Render(d);
        return !ctx_.quit;
    }
    const AppContext& Context() const { return ctx_; }
private:
    AppContext ctx_;
    std::unique_ptr<Scene> current_;
};
