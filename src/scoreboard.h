#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include <chrono>
#include <string>

#include "enviro.h"
#include "game_rules.h"

using namespace enviro;

class ScoreController : public Process, public AgentInterface {
    using Clock = std::chrono::steady_clock;

public:
    void init() override {
        watch("game_start", [this](Event&) {
            playing_ = true;
            start_time_ = Clock::now();
            score_ = 0;
            next_threshold_ = runner::difficulty_step;
            dark_ = false;
            update_theme();
            show_score(0);
        });
        watch("game_over", [this](Event&) {
            if (!playing_) return;
            playing_ = false;
            show_score(elapsed_seconds());
        });
        watch("multiply_score", [this](Event&) {
            if (playing_) score_ *= 1.1;
        });
    }

    void start() override { show_score(0); }
    void stop() override {}

    void update() override {
        if (!playing_) return;

        score_ += 1.0;
        while (score_ >= next_threshold_) {
            next_threshold_ += runner::difficulty_step;
            dark_ = !dark_;
            emit(Event("speed_up"));
        }
        update_theme();
        show_score(elapsed_seconds());
    }

private:
    int elapsed_seconds() const {
        return std::chrono::duration_cast<std::chrono::seconds>(Clock::now() - start_time_).count();
    }

    void show_score(int seconds) {
        label("Time: " + std::to_string(seconds) + "s   |   Score: " +
              std::to_string(static_cast<int>(score_)), -85, -30);
    }

    void update_theme() {
        decorate(dark_
            ? "<style>body { background-color: #ddd; transition: background-color 1s ease; }</style>"
            : "<style>body { background-color: white; transition: background-color 1s ease; }</style>");
    }

    Clock::time_point start_time_;
    double score_ = 0;
    int next_threshold_ = runner::difficulty_step;
    bool playing_ = false;
    bool dark_ = false;
};

class ScoreBoard : public Agent {
public:
    ScoreBoard(json spec, World& world) : Agent(spec, world) {
        add_process(controller_);
        prevent_rotation();
    }

private:
    ScoreController controller_;
};

DECLARE_INTERFACE(ScoreBoard)

#endif
