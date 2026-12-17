#pragma once
#include <functional>
#include <memory>
#include "input.hpp"
#include "draw.hpp"

struct Scene;
struct AppContext {
    bool quit = false;
    bool tutorialDone = false;
    std::function<std::unique_ptr<Scene>()> makeMenu;
    std::function<std::unique_ptr<Scene>()> makeTutorial;
};
struct Scene {
    virtual ~Scene() = default;
    virtual void Enter(AppContext&) {}
    virtual std::unique_ptr<Scene> Update(float dt, const Input& in, Draw& d, AppContext& ctx) = 0;
    virtual void Render(Draw& d) = 0;
};
