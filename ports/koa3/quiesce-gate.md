# Explicit quiesce profile gate

`boot/koa3/quiesce-gate.{c,h}` adds an opt-in wrapper around the existing
KOA2 verifier/transaction engine. Existing KOA2 functions, PW3 native-PM,
stage ABI and frozen KOA3 staging candidates are unchanged.

The requested and independently observed identities must agree. Unknown,
foreign and PW3 identities refuse with `KOA2_IDENTITY`; PW3 must use its
separate path. KOA3 always returns `KOA3_Q_UNPORTED`, including when passed
a perfect or missing KOA2 state. No flag supplies the missing KOA3 contract.
Only explicit KOA2 delegation can run the existing legacy verifier/table.

A rejected attempt clears stale outcome fields and invokes no run/undo
callback. Callback pointers and their context remain untouched. A legacy
runtime refusal uses the existing reverse rollback and irreversible boundary.

This API does not discover a board or attest caller-supplied state. Its
`observed` identity needs an independently pinned binding in a future
controller; it must not come from the requested profile or CLI option.
Legacy observations are snapshots with the original verifier's limitations.
This is not a complete handoff controller, fresh hardware sampler or hardware
quiesce implementation. The current staging module has no execute ioctl and
does not call this new wrapper. No device operation is enabled by adding it.

Host tests exercise explicit/foreign/unported profiles, stale outcome reset,
unchanged callbacks, legacy delegation and rollback under ASan/UBSan.
The outer project's `scripts/test-koa3-quiesce-gate.sh` also boots the current
vexpress QEMU kernel with two online CPUs and a writable private tmpfs.
Three refusals use deliberately synthetic perfect legacy observations with
armed CPU/tmpfs callbacks. All callbacks remain uncalled, CPU1 stays online,
the tmpfs stays writable, and no irreversible step is entered. These are
negative gate tests, not successful quiesce or physical hardware evidence.

The [native preflight](preflight.md) now derives observed identity from pinned
uname/FDT evidence instead of a caller CLI profile. It remains read-only and
refuses; it does not supply the missing hardware observation/operation contract.

Next: bind fresh observations to the actual KOA3 controller,
inventory measured device/remove/restore/watchdog contracts, and implement
only supported reversible operations. Keep KOA3 refusal until the complete
required contract and evidence exist. Independent storage/init and recovery
work remains available while missing physical facts block individual gates.
