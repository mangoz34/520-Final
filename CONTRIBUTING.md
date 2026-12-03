# Contributing

Create a branch from `main`. Use focused commits and describe the tested gameplay behavior in the pull request. Build the plugins and run the [smoke test](README.md#development) before opening a PR.

Use `type(scope): short imperative summary` for new commits. The scope can be omitted when the entire repository is affected.

| Type | Example |
| --- | --- |
| `fix` | `fix(game): reset the score and item pool on restart` |
| `refactor` | `refactor(agents): share pooled movement logic` |
| `docs` | `docs: document Docker setup and controls` |
| `test` | `test(game): cover the round lifecycle` |
| `build` | `build: track C++ header dependencies` |
| `ci` | `ci: build Enviro plugins in the course image` |
