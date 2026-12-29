# polyglot-architecture-tests

Architecture tests stop AI coding agents (and people) from quietly breaking a design, and they keep a legacy migration
moving in one direction. This repository shows the same ideas in .NET, Rust, C++, Python and TypeScript. All code is
invented and kept small on purpose.

## The design

A tiny orders system in vertical slices. The features `orders` and `billing` each have `domain`, `application` and
`infrastructure`. `shared` holds only the messages that let one feature talk to another. `legacy` stands for old code.

| Rule | Meaning |
| --- | --- |
| `domain-is-pure` | Domain does not depend on application, infrastructure, legacy, I/O or framework libraries. |
| `features-are-isolated` | A feature never imports another feature. It uses `shared`, and `shared` never depends on a feature. |
| `legacy-only-through-adapter` | Only one named adapter touches `legacy`. |

These rules do not forbid `application` from using `infrastructure` inside one feature. Rust and C++ get part of that
from the build (cargo rejects the cycle, CMake does not link it), but no architecture check states it.

| Folder | Tool |
| --- | --- |
| [dotnet](dotnet) | NetArchTest.Rules with xUnit v3, plus a ratchet for legacy violations |
| [rust](rust) | Crate boundaries, checked with `cargo_metadata` |
| [cpp](cpp) | CMake targets and an `#include` scan run by CTest |
| [cpp-events](cpp-events) | A migration to an event-driven design, checked the same way |
| [python](python) | import-linter contracts run by pytest |
| [typescript](typescript) | `eslint-plugin-boundaries`, which also rejects files outside the declared folders |

## Run it

Needs .NET SDK 11.0.101, Rust with cargo, CMake 3.28 or newer with Ninja and g++ 13, uv, Node.js with npm, and Bash.

```bash
./verify.sh            # everything
./rust/verify.sh       # one language
```

The root script runs the six languages at the same time and prints their logs and one table at the end. For each
language it runs the untouched project, then applies every overlay in `violations/` to a temporary copy. The copy has to
build, and the architecture check has to fail with the expected rule in its output and without the names of the other
rules. TypeScript also rejects parse errors, unrelated lint rules and unexpected unknown files, and Python rejects a
missing `__init__.py` next to a broken contract. Other output of a failing check is not inspected. The one exception is
`events-are-plain-data`, which the compiler catches: there the build has to fail with the rule name, and only that
message is checked, not other compiler errors. Each `verify.sh` lists its cases, so a missing or forgotten `violations/`
folder fails the run.

## The ratchet (.NET)

Legacy code is rarely clean on day one. [legacy-baseline.txt](dotnet/tests/Shop.Tests/legacy-baseline.txt) lists the
types that still break `legacy-only-through-adapter`. The test fails on a violation that is not listed, and on a listed
type that no longer violates, so the list can only shrink. The test cannot stop someone from editing the list: that is
what code review and [AGENTS.md](AGENTS.md) are for.

## Rust: what the compiler already does

A crate cannot use a dependency its `Cargo.toml` does not declare, and cargo rejects dependency cycles, so domain can
never depend on the application crate that uses it. A domain crate is any crate in `features/<feature>/domain`. What the compiler does not stop is someone adding a line to
`Cargo.toml`. The test reads the declared dependencies and rejects that line. The adapter is its own crate
(`orders-legacy-adapter`) so that the permission to use `legacy` is not shared with other code.

## C++: what CMake does and does not do

All targets share `src/` as include root, so including a header from a forbidden layer compiles. Linking does not
protect the rules either: a forbidden call to a legacy function links when another target in the same executable already
brings `legacy` in. The `#include` scan is what enforces the rules; `PRIVATE`/`PUBLIC` links document the intent and
control propagation.

The scan resolves `"..."` includes against the folder of the including file and then `src/`, and `<...>` includes
against `src/` only. It reads C and C++ source and header extensions only, and any other file under `src/` fails the
check.

## The event-driven example

[cpp-events](cpp-events) is a teaching example about a fictional vehicle onboard computer. It is not real or
safety-certified code. `legacy/` shows modules calling each other through global state. The new features only publish
and subscribe to events, and one adapter turns legacy readings into events. Its rules are `features-are-isolated`,
`legacy-only-through-adapter` and `events-are-plain-data`.

The last one is a `static_assert` in [event_bus.hpp](cpp-events/src/events/event_bus.hpp): publishing or subscribing to
a type that is not a trivially copyable, standard-layout aggregate does not compile. The include scan also keeps
`events.hpp` to `<cstdint>`.

## What each tool cannot see

| Tool | Blind spot |
| --- | --- |
| NetArchTest | `const` values from a forbidden namespace are copied into the caller at compile time, so no dependency is left to find. `domain-is-pure` is a deny-list: a library that is not listed passes. |
| Rust dependency graph | Dev-dependencies are ignored. `std::fs` or `std::net` in a domain crate. Legacy items re-exported by the adapter (`pub use legacy::...`). |
| C++ include scan | A declaration written by hand instead of an include, or an include target produced by a macro. |
| C++ plain-data check | A pointer member is still trivially copyable and passes. An event type that is never published or subscribed is not checked. |
| import-linter | `importlib.import_module` with a string, and built-ins such as `open()`. `domain-is-pure` is a deny-list, and `legacy-only-through-adapter` covers only `features` and `shared`. |
| eslint-plugin-boundaries | A computed dynamic import such as ``import(`../legacy/${name}`)`` is silently skipped. One import that breaks two rules reports only one (the last matching policy). Only `.ts`, `.mts`, `.cts` and `.tsx` are covered. Without the TypeScript resolver, extensionless imports are silently ignored and the lint passes. |

## License

[MIT](LICENSE)
