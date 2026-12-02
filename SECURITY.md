# Security Policy

## Supported versions

Security fixes are made for the latest tagged release. Earlier releases are
not maintained; upgrade to the latest release before reporting an issue when
possible.

| Version | Supported |
| --- | --- |
| Latest tagged release | Yes |
| Earlier releases | No |
| `main` (unreleased) | Fixes may be developed here; use a tagged release for a supported build |

## Reporting a vulnerability

Please do not report suspected vulnerabilities in public issues, discussions,
or pull requests.

Use GitHub's private vulnerability reporting for this repository:

**[Report a vulnerability privately](https://github.com/Asher-1971/Connect4/security/advisories/new)**

If GitHub does not offer the private reporting form, contact the maintainer
through [@Asher-1971](https://github.com/Asher-1971) and request a private
reporting channel. Do not include vulnerability details in a public message.

When reporting, include as much of the following as you safely can:

- The affected release, commit, or branch
- Your operating system, compiler, and relevant build options
- A description of the potential security impact
- Minimal steps to reproduce the issue, preferably using a local copy
- Any relevant logs or test case, with private data removed

Do not access, modify, or disrupt data or systems that are not yours while
investigating. Avoid destructive testing and stop if a test could affect
another person or a shared service.

## Response and disclosure

The maintainers aim to acknowledge reports within 7 calendar days and provide
an update within 14 calendar days. Investigation and fix timelines depend on
the severity and complexity of the issue; these targets are not a service-level
guarantee.

Please allow time for investigation and a coordinated fix before publicly
disclosing a vulnerability. The maintainers will work with the reporter on
appropriate disclosure timing and will credit reporters in release notes when
they wish to be credited.

## Scope

This policy covers security issues in the Connect 4 source code and release
process, including the rules engine, AI, terminal input, save/load and
leaderboard file handling, and GitHub Actions workflow.

Gameplay strategy, ordinary bugs without a security impact, and issues in
third-party software outside this repository are not security vulnerabilities
for this project. If a third-party issue affects Connect 4, report its impact
on this project privately.
