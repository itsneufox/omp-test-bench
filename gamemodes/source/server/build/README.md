# Build Info Module

Publishes which build is running as server query rules, visible in the server browser's rules list:

| Rule | Example | Local builds |
|------|---------|--------------|
| `build` | `build-8` | `dev` |
| `commit` | `366ec2d` | `local` |
| `built` | `2026-12-01 22:27 UTC` | `unknown` |

The values come from `build_info.inc`, which `.github/package.sh` generates for release builds. Also printed at startup as `[BUILD] ...`.

## API

- `Build_GetTag(output[], size)`, `Build_GetCommit(output[], size)`, `Build_GetDate(output[], size)`
- `Build_PublishRules()`: adds or updates the three rules (called on `OnGameModeInit`).
