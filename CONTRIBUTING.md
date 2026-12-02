# Contributing

Thanks for helping improve Connect 4. Contributions to the rules, AI, terminal
interface, save files, statistics, tests, and documentation are welcome.

## Before you start

- Check existing issues and pull requests before starting substantial work.
- For a large change or a change to game behavior, open an issue first to agree
  on the expected behavior.
- Keep changes focused. Avoid committing generated binaries, object files,
  save files, or leaderboard data.
- Follow the [Code of Conduct](CODE_OF_CONDUCT.md).

## Build and test

Use C17 and compile with warnings enabled. Run these commands from the
repository root in PowerShell:

```powershell
gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude src\game.c src\stats.c src\module3.c src\saveload.c src\rules.c src\terminal.c -o connect4.exe

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests\test_canonical_state.c src\module3.c src\rules.c src\terminal.c -o test-rules.exe
.\test-rules.exe

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests\test_saveload.c src\saveload.c src\module3.c src\rules.c src\terminal.c -o test-saveload.exe
.\test-saveload.exe

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests\test_stats.c src\stats.c src\saveload.c src\rules.c -o test-stats.exe
.\test-stats.exe

gcc -std=c17 -Wall -Wextra -Werror -pedantic -Iinclude tests\test_terminal_input.c src\terminal.c src\rules.c -o test-terminal-input.exe
.\test-terminal-input.exe
```

The GitHub Actions release workflow builds the game and runs these tests on
Linux, macOS, and Windows when a version tag is pushed. It does not run on
ordinary branch pushes, so run the relevant commands locally before opening a
pull request. Power-ups are selected in the game menu; they are not a
compile-time option.

## Code and test guidelines

- Keep the rules engine in `src/rules.c` authoritative for legal moves,
  state validation, wins, draws, and state transitions. UI and AI code should
  use the rules API rather than duplicate board rules.
- Keep game state and move types consistent with the shared definitions in
  `include/header.h`.
- Add focused tests for new behavior and for bugs fixed, including boundary
  cases where applicable. Run the existing test suites as well.
- Preserve the current C style and use clear names. Keep compiler warnings
  resolved rather than suppressing them without a specific reason.
- If changing save-file or leaderboard formats, update the format version or
  compatibility handling and add tests for old, malformed, and valid data.
- Update the README when build steps, gameplay, or user-facing behavior change.

## Contribute with a fork

Outside contributors should work from a fork rather than pushing branches
directly to this repository:

1. Click **Fork** on the
   [Connect4 GitHub page](https://github.com/Asher-1971/Connect4).
2. Clone your fork. Replace `<your-username>` with your GitHub username:

   ```bash
   git clone https://github.com/<your-username>/Connect4.git
   cd Connect4
   git remote add upstream https://github.com/Asher-1971/Connect4.git
   ```

3. Start a branch from the latest upstream `main`:

   ```bash
   git fetch upstream
   git switch main
   git merge --ff-only upstream/main
   git switch -c feature/short-description
   ```

4. Make a focused change, run the relevant build and tests from the
   [Build and test](#build-and-test) section, then check
   `git diff --check`. Do not include generated binaries, object files, save
   files, or leaderboard data.
5. Commit and push your branch to your fork:

   ```bash
   git add <files-you-changed>
   git commit -m "Describe your change"
   git push -u origin feature/short-description
   ```

6. Open a pull request from your fork's branch into
   `Asher-1971/Connect4:main`. Explain why the change is useful, summarize
   what changed, and list the commands/tests you ran. Include screenshots or
   example output for visible UI changes when useful.
7. Address review feedback by pushing additional commits to the same branch.

If your fork becomes out of date before the PR is merged, update your local
branch from upstream and push the update to your fork:

```bash
git fetch upstream
git switch feature/short-description
git merge upstream/main
git push
```

Do not push a release tag as part of routine development. Releases are created
by pushing a version tag (for example, `v1.2.0`) after the intended changes
have been merged into `main`.
