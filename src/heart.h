#ifndef HEART_H
#define HEART_H

#include "moving_item.h"

class Heart : public enviro::Agent {
public:
    Heart(enviro::json spec, enviro::World& world) : Agent(spec, world) {
        add_process(controller_);
        prevent_rotation();
    }

private:
    runner::MovingItemController controller_{"heart", -80, runner::ground_y, 420};
};

DECLARE_INTERFACE(Heart)

#endif
