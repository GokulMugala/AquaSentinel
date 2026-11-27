# Security Policy

## Scope

AquaSentinel is an educational IoT prototype. It is not a certified flood-warning or life-safety system.

## Reporting a vulnerability

Please do not publish credentials, API keys, or exploitable security details in a public issue. Use GitHub's private vulnerability reporting feature for this repository if it is enabled. Otherwise, contact the repository maintainer through their GitHub profile and request a private reporting channel.

## Credential handling

- Keep local credentials in `secrets.h`; this file is excluded by `.gitignore`.
- Commit only placeholder values in `secrets.example.h`.
- If a Wi-Fi password or ThingSpeak API key is exposed, rotate it immediately.
- Removing a credential from the latest commit does not remove it from Git history.
