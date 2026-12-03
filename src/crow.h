#ifndef CROW_H
#define CROW_H

#include "moving_item.h"

class CrowController : public runner::MovingItemController {
public:
    CrowController() : MovingItemController("crow", -150, 65, -50, -3000) {}

protected:
    double vertical_speed(double horizontal_speed) override {
        // Start the dive shortly before reaching the runner and level out above the ground.
        if (x() < runner::player_x + 340 && y() < runner::ground_y - 7) {
            return -horizontal_speed * 0.40;
        }
        return 0;
    }
};

class Crow : public enviro::Agent {
public:
    Crow(enviro::json spec, enviro::World& world) : Agent(spec, world) {
        add_process(controller_);
        prevent_rotation();
    }

private:
    CrowController controller_;
};

DECLARE_INTERFACE(Crow)

#endif
