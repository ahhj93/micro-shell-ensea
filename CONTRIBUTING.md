# Contributing
## Commit rules
Commit messages must follow the Conventional Commits specification.

### Recommended format
type(scope)?: short subject

### Rules
- type is required and lowercase.
- scope is optional and describes the affected area (e.g. api, ui, hardware, docs).
- keep the subject short.
- write the message in English.
- a blank line, then an optional body with more details.
- for a breaking change, add ! after the type or the scope.

### Common types
- feat: new feature.
- fix: bug fix.
- docs: documentation only.
- style: formatting, whitespace, no functional change.
- refactor: refactoring with no change in behavior.
- perf: performance improvement.
- test: adding or fixing tests.
- build: change affecting the build or dependencies.
- ci: CI configuration changes.
- chore: miscellaneous tasks, no production change.
- revert: reverts a previous commit.

### Examples
- `feat(ui): add payment button`
- `fix(api): fix amount validation`
- `docs: explain assembly procedure`
- `refactor(hardware): simplify power supply schematic`
- `feat!: change frame format`

### Message body (optional)
Explain the context, the why, and the impact. If needed, add a "BREAKING CHANGE:" section.

```mermaid
flowchart TD
    A[Did you fix a bug?]
    A -- Yes --> B[It's fix]
    A -- No --> C[Did you change functionality or affect UI?]

    C -- Yes --> D[It's feat]
    C -- No --> E[Did you add or change tests?]

    E -- Yes --> F[It's test]
    E -- No --> G[Did you change code style or formatting?]

    G -- Yes --> H[It's style]
    G -- No --> I[Did you make changes to documentation?]

    I -- Yes --> J[It's docs]
    I -- No --> K[Did you change things related to build or deploy operations?]

    K -- Yes --> L[It's build]
    K -- No --> M[Did you change something related to devops, infrastructure or backups?]

    M -- Yes --> N[It's ops]
    M -- No --> O[Did you complete a maintenance task or other non-code task?]

    O -- Yes --> P[It's chore]
    O -- No --> Q[Did you rewrite or restructure code specifically for performance?]

    Q -- Yes --> R[It's perf]
    Q -- No --> S[It's refactor]
```
