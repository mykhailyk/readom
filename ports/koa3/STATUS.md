# KOA3 Android 8.1 feasibility

Target confirmed by USB on 2026-11-28: Oasis 3, firmware 5.18.2.1.1.
User selected Android 8 or higher. This branch preserves the KOA2 research
as a reference. Local KOA3 product/configuration and separate Android8.1
system/ramdisk candidates have since been built in the outer project; no
Android boot or installation on KOA3 has been established.

The new [explicit quiesce profile gate](quiesce-gate.md) rejects the unported
KOA3 contract before callbacks; it does not implement or enable hardware
execution. Existing stage-only candidates and KOA2/PW3 behavior are retained.

The existing KOA2 handoff profile contains board/firmware-specific addresses
and device-tree assumptions. Those values require independent measurement
on KOA3 before any handoff module is built or loaded for that device.

The published KOA2 route audit identifies absent compile-time Android security
features in that device's stock kernel. This is evidence about KOA2, not a
measurement of KOA3. Confirm the actual KOA3 kernel config after authorized
root access before choosing a container route. An Android 8.1 container
requires an independent Binder/security/userspace compatibility audit.

The full-kernel route is blocked upstream by the absent 4.1 EPDC implementation.
The KOA3 source archive must be checked separately before applying the same
conclusion to it. Voltage control functions must be implemented and verified
against this panel's data before display tests. No replacement kernel or
panel-control code has been deployed.

References: ../koa2/route-decision.md, ../koa2/android41-audit.md,
../koa2/epdc-source-gap.md, docs/design/porting-to-other-models.en.md.
