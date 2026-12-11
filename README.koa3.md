# Readom KOA3: Android 8.1 device tree for the Kindle Oasis 3

This branch adds a Kindle Oasis 3 (KOA3) device tree, `device/amazon/koa3`, to
[Readom](https://github.com/hbyxabc/readom) (Android 8.1 for the Kindle Paperwhite 3), on top of the
Kindle Oasis 2 port by [Keith-Bao](https://github.com/Keith-Bao/readom) (`port/koa2`).

It is the AOSP base used by [Lystok](https://github.com/mykhailyk/lystok), which runs this Android in
a container on the **stock** Kindle Oasis 3 kernel (firmware 5.18.2.1.1). Lystok's container edits
are applied on top of this tree in an overlay; see Lystok's README.

- Device tree, ramdisk tooling and tests for KOA3: the Lystok project, with work done by an AI
  coding agent (commits by "Codex").
- License: Apache-2.0, as Readom (see `LICENSE`, `LICENSES/`). Third-party material keeps its own
  license (`THIRD_PARTY.md`).
- Not affiliated with, endorsed or sponsored by Amazon. "Kindle" is a trademark of Amazon.com, Inc.
  or its affiliates.
