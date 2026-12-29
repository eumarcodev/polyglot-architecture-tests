# Rules for coding agents

- Features are vertical slices: `domain`, `application`, `infrastructure`.
- `domain-is-pure`: domain depends on nothing outward, and on no I/O or framework library.
- `features-are-isolated`: a feature never imports another feature. Communicate through `shared` messages; `shared` (`events` in `cpp-events`) never depends on a feature.
- `legacy-only-through-adapter`: only the named adapter may touch `legacy`.
- In `cpp-events`, `events-are-plain-data`: events are data only, and features only publish and subscribe.

Run `./verify.sh` before you say a change is done.

Never edit an architecture rule, its configuration, an allow-list or `legacy-baseline.txt` to make a check pass. Remove a
baseline line only after you removed the violation it names. If a rule looks wrong, stop and ask.
