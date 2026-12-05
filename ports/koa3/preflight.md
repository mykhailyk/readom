# Read-only identity-bound quiesce preflight

`boot/koa3/preflight.c` is a real native caller of the explicit profile gate.
It is a development preflight, not a module loader or hardware executor.
Its requested target is fixed to KOA3; no CLI profile selection exists.

`--check` obtains uname itself and hashes the actual `/sys/firmware/fdt`.
It rechecks uname after reading the FDT. `identity.c` derives the observed
profile only when release, version, machine, FDT size and all32 hash bytes
match `target-lock.h` from the independently audited stage candidate. A
mismatch yields UNKNOWN; there is no KOA2 fallback or manufactured legacy
quiesce observation. The gate receives the derived profile and refuses the
unported KOA3 contract before callbacks. It does not certify active drivers,
watchdog ownership, fresh physical measurements or readiness to jump.

`--check-capture DIR` is a separate offline analysis mode. It reads
`kernel-release.txt`, `kernel-version.txt`, `machine.txt`, `firmware.dtb`
and explicitly reports `scope=captured-offline`. Matching files are not
evidence of a current device. Text is bounded and rejects embedded NUL,
duplicate/newline records or oversized values; FDT size/hash are exact.

Both modes always return2 and report execute_available=0/hardware_validated=0.
Matched captured identity still reaches UNPORTED, not ready. Unsupported
commands including --execute and --profile refuse before sampling. No
module, device node, block write, driver removal, watchdog access or jump
operation exists. The existing physical staging kit is not changed.

Regular inputs are pinned with O_PATH|O_NOFOLLOW before readable open.
O_PATH does not invoke a device's open callback. After checking the inode
is regular, the controller reopens that pinned inode via procfs and verifies
device/inode identity. Checking fstat only after O_RDONLY would be too late
for a character device whose open activates hardware. No capture-device
node is opened for reading; FIFOs and symlinks refuse too. The OS and its
procfs remain trusted; this is not attestation against a malicious kernel.

The outer project's test-koa3-native-preflight.sh builds static ARM/glibc
preflight and host ASan/UBSan identity tests against the exact old stage
target lock.17 actual ARM capture/command cases run through qemu-arm-static,
including wrong identity/hash/size, missing, malformed, symlink, directory,
FIFO and private /dev/null-type character-node inputs. Special files are
created only on the guest's private native temporary filesystem, never the
Mac shared volume. Three system-QEMU cases execute runtime refusal, a
deliberately prepared matching offline capture and --execute refusal.

Next: controller resource/transition ownership and fresh observation sampler
for actual KOA3 stop/restore/watchdog contracts, revalidation at commit, and
independent storage/init and recovery work. Actual KOA3 runtime identity and
all hardware execution remain unvalidated.
