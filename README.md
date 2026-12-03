# Enviro T-Rex Runner

A single-player browser runner built with C++17, [Enviro](https://github.com/klavinslab/enviro), and [Elma](https://github.com/klavinslab/elma). Jump over cacti, time your movement around diving crows, and collect hearts and stars as the track speeds up.

![The T-Rex in mid-jump with three lives and a cactus on the track](docs/gameplay.png)

## Quick start

Install Docker and run these commands from a terminal. The Enviro v1.61 image targets Linux x86-64. Docker Desktop on Apple Silicon can run it using amd64 emulation.

```bash
git clone https://github.com/mangoz34/520-Final.git
cd 520-Final
docker run --rm -it --platform linux/amd64 \
  --publish 127.0.0.1:80:80 --publish 127.0.0.1:8765:8765 \
  --mount "type=bind,source=$PWD,target=/source" --workdir /source \
  klavins/enviro:v1.61 bash
```

Inside the container, build the agents and start the browser client and game server.

```bash
make -j2
esm start
enviro
```

Open [http://localhost/](http://localhost/) and focus the page. Both ports must be available. The v1.61 client expects the page on port 80 and the game server on port 8765. Leave `enviro` running while you play.

## How to play

| Input or item | Behavior |
| --- | --- |
| Space on the start screen | Start the run and jump |
| Space during a run | Jump while grounded |
| Space after game over | Start a fresh run with three lives and a reset score |
| Cactus or crow | Lose one life, followed by one second of invincibility |
| Heart | Restore one life, up to three |
| Star | Multiply the current score by 1.1 |

The first obstacle is a cactus. When an item clears, the director chooses the next one with 40% cactus, 25% crow, 25% star, and 10% heart probabilities. Every 500 points, the moving items speed up and the background alternates between white and gray. At zero lives, the HUD freezes the final time and score.

## Project layout

| Path | Purpose |
| --- | --- |
| [`config.json`](config.json) | World settings, agent placement, and boundaries |
| [`defs/`](defs/) | Agent shapes, collision names, and controller library paths |
| [`src/trex.h`](src/trex.h) | Runner state machine, collisions, and lives |
| [`src/game_manager.h`](src/game_manager.h) | Weighted spawning and round lifecycle |
| [`src/moving_item.h`](src/moving_item.h) | Movement and reuse for obstacles and collectibles |
| [`src/scoreboard.h`](src/scoreboard.h) and [`src/health_display.h`](src/health_display.h) | Score, difficulty, and health display processes |
| [`lib/`](lib/) | Shared libraries produced by `make` |

The runner keeps its pixel artwork separate from its physics hitbox. Obstacles and pickups are instantiated once and parked offscreen between spawns. On restart, the runner resets the pooled actors before it emits the event that starts the next round.

## Development

Run `make clean && make -j2` inside the container for a clean build. With a fresh server on the start screen, the smoke test below exercises the Enviro API and the agent plugins. Run it from the host with Python 3.

```bash
python3 tests/smoke.py
```

See the [contribution guide](CONTRIBUTING.md) for commit conventions. The project uses the [MIT License](LICENSE). The original project credits Google Gemini as a development reference.
