#ifndef CACTUS_H
#define CACTUS_H

#include "moving_item.h"

class Cactus : public enviro::Agent {
public:
    Cactus(enviro::json spec, enviro::World& world) : Agent(spec, world) {
        add_process(controller_);
        prevent_rotation();
    }

private:
    runner::MovingItemController controller_{"cactus"};
};

DECLARE_INTERFACE(Cactus)

#endif
