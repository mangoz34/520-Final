#ifndef TREX_H
#define TREX_H

#include <chrono>

#include "enviro.h"
#include "game_rules.h"

using namespace enviro;

class Ready : public State, public AgentInterface {
public:
    Ready() : State("Ready") {}
    void entry(const Event&) override {
        teleport(runner::player_x, runner::ground_y, 0);
        omni_apply_force(0, 0);
    }
    void during() override {}
    void exit(const Event&) override {}
};

class Running : public State, public AgentInterface {
public:
    Running() : State("Running") {}
    void entry(const Event&) override {
        teleport(runner::player_x, runner::ground_y, 0);
        omni_apply_force(0, 0);
    }
    void during() override {
        teleport(runner::player_x, runner::ground_y, 0);
    }
    void exit(const Event&) override {}
};

class Jumping : public State, public AgentInterface {
public:
    Jumping() : State("Jumping") {}
    void entry(const Event&) override {
        teleport(runner::player_x, runner::ground_y, 0);
        jump_started_ = std::chrono::steady_clock::now();
        omni_apply_force(0, -8500);
    }
    void during() override {
        const auto elapsed = std::chrono::steady_clock::now() - jump_started_;
        // The ground collider leaves the runner slightly above its nominal resting Y.
        if (elapsed >= std::chrono::milliseconds(180) && vy() >= 0 && y() >= runner::ground_y - 3) {
            emit(Event("land"));
            return;
        }
        omni_apply_force((runner::player_x - x()) * 12 - vx() * 6, 1000);
    }
    void exit(const Event&) override {}

private:
    std::chrono::steady_clock::time_point jump_started_;
};

class Dead : public State, public AgentInterface {
public:
    Dead() : State("Dead") {}
    void entry(const Event&) override {
        crash_x_ = x();
        crash_y_ = y();
    }
    void during() override {
        teleport(crash_x_, crash_y_, 0);
        omni_apply_force(0, 0);
    }
    void exit(const Event&) override {}

private:
    double crash_x_ = runner::player_x;
    double crash_y_ = runner::ground_y;
};

class TRexController : public StateMachine, public AgentInterface {
    using Clock = std::chrono::steady_clock;

public:
    TRexController() {
        set_initial(ready_);
        add_transition("jump", ready_, jumping_);
        add_transition("jump", running_, jumping_);
        add_transition("land", jumping_, running_);
        add_transition("die", running_, dead_);
        add_transition("die", jumping_, dead_);
        add_transition("restart", dead_, running_);
    }

    void init() override {
        StateMachine::init();
        show_runner(false);

        watch("keydown", [this](Event& event) {
            const auto& key_event = event.value();
            if (key_event.value("key", "") != " " || key_event.value("repeat", false)) return;

            const auto state = current().name();
            if (state == "Dead") {
                lives_ = runner::max_lives;
                invincible_until_ = Clock::time_point::min();
                show_runner(false);
                emit(Event("restart"));
                emit(Event("game_restart"));
                emit(Event("game_start"));
            } else if (state == "Ready") {
                emit(Event("game_start"));
                emit(Event("jump"));
            } else if (state == "Running") {
                emit(Event("jump"));
            }
        });

        notice_collisions_with("cactus", [this](Event& event) {
            hit_obstacle("vanish_cactus", event);
        });
        notice_collisions_with("crow", [this](Event& event) {
            hit_obstacle("vanish_crow", event);
        });
        notice_collisions_with("heart", [this](Event& event) {
            if (!playing()) return;
            if (lives_ < runner::max_lives) ++lives_;
            emit(Event("update_lives", {{"lives", lives_}}));
            emit(Event("vanish_heart", event.value()));
        });
        notice_collisions_with("star", [this](Event& event) {
            if (!playing()) return;
            emit(Event("multiply_score"));
            emit(Event("vanish_star", event.value()));
        });
    }

    void update() override {
        StateMachine::update();
        const auto now = Clock::now();
        bool dim = false;
        if (now < invincible_until_) {
            const auto remaining_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                invincible_until_ - now).count();
            dim = (remaining_ms / 100) % 2 != 0;
        }
        if (dim != dim_) show_runner(dim);
    }

private:
    bool playing() {
        const auto state = current().name();
        return state == "Running" || state == "Jumping";
    }

    void hit_obstacle(const char* vanish_event, Event& event) {
        if (!playing()) return;
        const auto now = Clock::now();
        if (now >= invincible_until_) {
            --lives_;
            emit(Event("update_lives", {{"lives", lives_}}));
            if (lives_ == 0) {
                show_runner(false);
                emit(Event("die"));
                emit(Event("game_over"));
                return;
            }
            invincible_until_ = now + std::chrono::seconds(1);
        }
        emit(Event(vanish_event, event.value()));
    }

    void show_runner(bool dim) {
        dim_ = dim;
        decorate(std::string("<svg width='40' height='40' viewBox='0 0 40 40' "
                             "style='transform: translate(-20px, -20px);'>") +
                 (dim ? "<g opacity='0.4'>" : "<g>") +
                 "<rect x='20' y='5' width='15' height='10' fill='#53b56c'/>"
                 "<rect x='22' y='7' width='3' height='3' fill='black'/>"
                 "<rect x='15' y='5' width='10' height='20' fill='#53b56c'/>"
                 "<rect x='10' y='15' width='20' height='15' fill='#53b56c'/>"
                 "<rect x='5' y='20' width='5' height='5' fill='#53b56c'/>"
                 "<rect x='25' y='18' width='6' height='3' fill='#53b56c'/>"
                 "<rect x='12' y='30' width='4' height='10' fill='#53b56c'/>"
                 "<rect x='22' y='30' width='4' height='10' fill='#53b56c'/>" +
                 "</g></svg>");
    }

    Ready ready_;
    Running running_;
    Jumping jumping_;
    Dead dead_;
    int lives_ = runner::max_lives;
    Clock::time_point invincible_until_ = Clock::time_point::min();
    bool dim_ = false;
};

class TRex : public Agent {
public:
    TRex(json spec, World& world) : Agent(spec, world) {
        add_process(controller_);
        prevent_rotation();
    }

private:
    TRexController controller_;
};

DECLARE_INTERFACE(TRex)

#endif
