#ifndef MOVING_ITEM_H
#define MOVING_ITEM_H

#include <string>

#include "enviro.h"
#include "game_rules.h"

namespace runner {

class MovingItemController : public elma::Process, public enviro::AgentInterface {
public:
    MovingItemController(const char* name, double start_speed = -80,
                         double spawn_y = ground_y, double park_y = ground_y,
                         double launch_force = -2500)
        : name_(name), start_speed_(start_speed), spawn_y_(spawn_y),
          park_y_(park_y), launch_force_(launch_force), speed_(start_speed) {}

    void init() override {
        watch("game_over", [this](elma::Event&) {
            stopped_ = true;
            frozen_x_ = x();
            frozen_y_ = y();
        });
        watch("game_restart", [this](elma::Event&) {
            stopped_ = false;
            active_ = false;
            boost_ = false;
            speed_ = start_speed_;
            teleport(pool_x, park_y_, 0);
        });
        watch("deploy_" + name_, [this](elma::Event&) {
            if (stopped_ || active_) return;
            active_ = true;
            boost_ = true;
            teleport(spawn_x, spawn_y_, 0);
        });
        watch("vanish_" + name_, [this](elma::Event& event) {
            if (active_ && event.value().at("id") == id()) clear();
        });
        watch("speed_up", [this](elma::Event&) {
            speed_ -= speed_increment;
        });
    }

    void start() override {}
    void stop() override {}

    void update() override {
        if (stopped_) {
            teleport(frozen_x_, frozen_y_, 0);
            return;
        }
        if (!active_) {
            if (x() != pool_x) teleport(pool_x, park_y_, 0);
            return;
        }
        if (x() < exit_x) {
            clear();
            return;
        }

        omni_track_velocity(speed_, vertical_speed(speed_));
        if (boost_) {
            omni_apply_force(launch_force_, 0);
            boost_ = false;
        }
    }

protected:
    virtual double vertical_speed(double) { return 0; }

private:
    void clear() {
        active_ = false;
        emit(elma::Event("item_cleared"));
    }

    const std::string name_;
    const double start_speed_;
    const double spawn_y_;
    const double park_y_;
    const double launch_force_;
    double speed_;
    double frozen_x_ = pool_x;
    double frozen_y_ = ground_y;
    bool active_ = false;
    bool stopped_ = false;
    bool boost_ = false;
};

}

#endif
