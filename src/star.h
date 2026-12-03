#ifndef STAR_H
#define STAR_H

#include "moving_item.h"

class Star : public enviro::Agent {
public:
    Star(enviro::json spec, enviro::World& world) : Agent(spec, world) {
        add_process(controller_);
        prevent_rotation();
    }

private:
    runner::MovingItemController controller_{"star", -80, runner::ground_y, 260};
};

DECLARE_INTERFACE(Star)

#endif
