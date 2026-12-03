#ifndef HEALTH_DISPLAY_H
#define HEALTH_DISPLAY_H

#include <string>

#include "enviro.h"
#include "game_rules.h"

using namespace enviro;

class HealthDisplayController : public Process, public AgentInterface {
public:
    void init() override {
        watch("game_start", [this](Event&) { show_lives(runner::max_lives); });
        watch("game_over", [this](Event&) {
            label("GAME OVER · PRESS SPACE TO RESTART", -150, -5);
        });
        watch("update_lives", [this](Event& event) {
            show_lives(event.value().at("lives"));
        });
    }

    void start() override { label("PRESS SPACE TO START", -100, -5); }
    void update() override {}
    void stop() override {}

private:
    void show_lives(int lives) {
        label("♥ : " + std::to_string(lives), -35, -5);
    }
};

class HealthDisplay : public Agent {
public:
    HealthDisplay(json spec, World& world) : Agent(spec, world) {
        add_process(controller_);
        prevent_rotation();
    }

private:
    HealthDisplayController controller_;
};

DECLARE_INTERFACE(HealthDisplay)

#endif
