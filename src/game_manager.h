#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <chrono>
#include <random>

#include "enviro.h"

using namespace enviro;

class GameManagerController : public Process, public AgentInterface {
public:
    void init() override {
        watch("game_start", [this](Event&) {
            playing_ = true;
            pending_spawn_ = "deploy_cactus";
        });
        watch("game_over", [this](Event&) {
            playing_ = false;
            pending_spawn_ = nullptr;
        });
        watch("item_cleared", [this](Event&) {
            if (playing_ && !pending_spawn_) {
                pending_spawn_ = choose_spawn(roll_(random_));
            }
        });
    }

    void start() override {}
    void stop() override {}

    void update() override {
        // Deploy outside collision callbacks, after the cleared item is marked inactive.
        if (pending_spawn_) {
            const char* event_name = pending_spawn_;
            pending_spawn_ = nullptr;
            emit(Event(event_name));
        }
    }

private:
    static const char* choose_spawn(int roll) {
        if (roll < 40) return "deploy_cactus";
        if (roll < 65) return "deploy_crow";
        if (roll < 90) return "deploy_star";
        return "deploy_heart";
    }

    std::mt19937 random_{static_cast<std::mt19937::result_type>(
        std::chrono::steady_clock::now().time_since_epoch().count())};
    std::uniform_int_distribution<int> roll_{0, 99};
    const char* pending_spawn_ = nullptr;
    bool playing_ = false;
};

class GameManager : public Agent {
public:
    GameManager(json spec, World& world) : Agent(spec, world) {
        add_process(controller_);
        prevent_rotation();
    }

private:
    GameManagerController controller_;
};

DECLARE_INTERFACE(GameManager)

#endif
