# Agent definitions

Each JSON file defines one Enviro agent type. Keep its controller path in sync with the shared library built from the corresponding source file in [`src/`](../src/). The `name` field is the identifier used by collision handlers. [`config.json`](../config.json) references these definitions when it instantiates the world.
