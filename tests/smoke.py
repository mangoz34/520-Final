"""Exercise an idle Enviro instance started from this checkout."""

import argparse
import json
import re
import time
from urllib.error import URLError
from urllib.request import ProxyHandler, Request, build_opener


class Runner:
    def __init__(self, url):
        self.url = url.rstrip("/")
        self.http = build_opener(ProxyHandler({}))

    def request(self, path, payload=None):
        body = None if payload is None else json.dumps(payload).encode()
        request = Request(self.url + path, data=body)
        with self.http.open(request, timeout=2) as response:
            return json.load(response)

    def space(self, *, repeat=False):
        self.request("/event", {
            "type": "keydown", "key": " ", "repeat": repeat, "client_id": "smoke",
        })

    def state(self):
        return {
            agent["specification"]["definition"]["name"]: agent
            for agent in self.request("/state/smoke")["agents"]
        }

    def wait(self, description, predicate, timeout=5):
        deadline = time.monotonic() + timeout
        last = None
        while time.monotonic() < deadline:
            try:
                last = self.state()
            except (URLError, ConnectionError, TimeoutError):
                time.sleep(0.1)
                continue
            if predicate(last):
                return last
            time.sleep(0.03)
        details = (
            {name: (agent["label"]["text"], agent["position"]) for name, agent in last.items()}
            if last else "no state received"
        )
        raise AssertionError(f"Timed out waiting for {description}: {details}")


def health(state):
    return state["health_display"]["label"]["text"]


def score(state):
    summary = state["scoreboard"]["label"]["text"]
    match = re.search(r"Score: (\d+)", summary)
    return int(match.group(1)) if match else -1


def position(state, agent):
    return state[agent]["position"]


def smoke(game, startup_timeout):
    game.wait("start prompt", lambda s: "SPACE TO START" in health(s), startup_timeout)
    game.space(repeat=True)
    if "SPACE TO START" not in health(game.state()):
        raise AssertionError("A repeat key event started the idle game")

    game.space()
    game.wait("three lives and first jump", lambda s: health(s).endswith("3") and position(s, "TRex")["y"] < 85)
    game.wait("first cactus deployment", lambda s: position(s, "cactus")["x"] < 500)
    game.wait("score advancing", lambda s: score(s) >= 2)
    game.wait("first cactus damage", lambda s: health(s).endswith("2"))
    game.wait("runner grounded after the first jump", lambda s: position(s, "TRex")["y"] >= 107)

    game.space()
    game.wait("second jump after landing", lambda s: position(s, "TRex")["y"] < 85)
    print("Start, jump, landing, and cactus damage passed", flush=True)

    finished = game.wait("game over", lambda s: "GAME OVER" in health(s), timeout=45)
    time.sleep(0.25)
    if score(finished) <= 0 or score(game.state()) != score(finished):
        raise AssertionError("The final score did not freeze on game over")
    game.space(repeat=True)
    if "GAME OVER" not in health(game.state()):
        raise AssertionError("A repeat key event restarted the finished game")

    game.space()
    restarted = game.wait(
        "one-key restart and first cactus",
        lambda s: health(s).endswith("3") and position(s, "cactus")["x"] < 500
        and 0 < score(s) < score(finished),
    )
    game.wait(
        "score advancing after restart",
        lambda s: score(s) > score(restarted) and health(s).endswith("3"),
    )
    print("Game over, frozen score, and one-key restart passed", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--url", default="http://127.0.0.1:8765")
    parser.add_argument("--startup-timeout", type=float, default=30)
    args = parser.parse_args()
    smoke(Runner(args.url), args.startup_timeout)
