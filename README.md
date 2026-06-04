# SilverMiniBrowser

A minimal Web browser built with MFC + CHtmlView, written for a C++ GUI programming course.

Implements:
- URL bar
- Forward / Back
- Home
- Persistent history (max 100 entries, LRU, saved to `history.txt` next to the exe)

## Build

1. Open `SilverMiniBrowser.slnx` in Visual Studio 2022
2. Set configuration to `Debug | x64` or `Release | x64`
3. `F7` to build, `F5` to run

Requires Visual Studio 2022 with the **"Desktop development with C++"** workload (includes MFC).

## Notes

`CHtmlView` uses the Trident engine (last updated 2013). Use simple / static pages for testing:

- `https://example.com`
- `https://www.iana.org`

Modern sites like bing.com will trigger script error dialogs — that's a Trident limitation, not a bug.

## Architecture

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for project structure, key files, and MFC patterns used.

See also:
- [docs/PROGRESS.md](docs/PROGRESS.md) — development log
- [docs/ISSUES.md](docs/ISSUES.md) — pitfalls encountered
- [docs/DECISIONS.md](docs/DECISIONS.md) — design decisions

## License

MIT — see [LICENSE](LICENSE).
