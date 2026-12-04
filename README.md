# Xiaomi Pad 5 (nabu) — Linux 4.14.180

Linux kernel source tree for **Xiaomi Pad 5 (nabu)**, adapted for **HyperOS 3 / Android 16**. The repository maintains three kernel configurations with a shared set of Android compatibility and device-specific changes.

## Branches

| Branch | Kernel configuration | Root support |
| --- | --- | --- |
| [`nabu-w-oss`](https://github.com/PerezChilli/android_kernel_xiaomi_nabu/tree/nabu-w-oss) | No-root | Disabled |
| [`nabu-w-oss-bk`](https://github.com/PerezChilli/android_kernel_xiaomi_nabu/tree/nabu-w-oss-bk) | BakaSU | BakaSU v4.2.0-rc3 |
| [`nabu-w-oss-bks`](https://github.com/PerezChilli/android_kernel_xiaomi_nabu/tree/nabu-w-oss-bks) | BakaSU + SUSFS | BakaSU v4.2.0-rc3 and SUSFS v2.3.0 (non-GKI) |
| [`nabu-v-oss`](https://github.com/PerezChilli/android_kernel_xiaomi_nabu/tree/nabu-v-oss) | Base kernel source snapshot | Reference baseline |

**Current branch:** BakaSU + SUSFS 2.3.0 NON-GKI (`nabu-w-oss-bks`)
**Kernel release configuration:** `4.14.180-bpf-os3-bks`

## Kernel changes

- Android 16-oriented **eBPF backport**, including network, socket and cgroup interfaces and supporting kernel dependencies.
- **KGSL / Adreno A640** telemetry and experimental profiling work; hardware-counter accuracy is not yet established for every path.
- Display DSI/ESD interrupt initialization adjustments.
- Battery fuel-gauge cycle-count consistency and power-supply uevent safeguards.
- R26 wired smart charging / 80% charge limit (v3), disabled by default; see [runtime interface and tests](docs/CHARGE-LIMIT.md).
- IPv4 routing race fix adapted from Linux upstream.
- Optional BakaSU and SUSFS integration, selected by branch and Kconfig.

See [technical changes](docs/CHANGES.md) for implementation details. EROFS was already present in the starting `nabu-v-oss` configuration and is **not** claimed as a new addition.

## BakaSU Android manager

For the `nabu-w-oss-bk` and `nabu-w-oss-bks` branches, use the **matching BakaSU Manager v4.2.0-rc3**, **versionCode 35262**, **ARM64 (`arm64-v8a`)**. Expected APK name:

`BakaSU_v4.2.0-rc3_35262-arm64-v8a-release.apk`

This matches the integrated BakaSU kernel revision `7b65bde` (`v4.2.0-rc3-7b65bde-offline`, API/UAPI 6). Do not assume that another BakaSU or generic KernelSU manager is interchangeable. The APK is not bundled; verify its origin and signature. See [manager compatibility](docs/BAKASU-MANAGER.md).

## Building

Use the verified ClangBuiltLinux/LLD **20.1.8** distribution on a case-sensitive Linux filesystem. R26 uses a branch-specific tracked configuration, the required vendor warning policy, and optional ccache. See [complete build and packaging instructions](docs/BUILDING.md), including the exact toolchain archive and SHA-256, Linux dependencies, local and GitHub Actions builds, configuration verification, and Android boot-image packaging.

The [GitHub Actions workflow](.github/workflows/nabu-kernel.yml) builds each main branch and publishes checked kernel artifacts. A successful build alone does not certify device stability.

## Source provenance and credits

The base is the `nabu-v-oss` source snapshot distributed by [sticpaper](https://github.com/sticpaper/sticpaper_kernel_source/tree/nabu-v-oss), **not** a wholesale replacement with an agate kernel. eBPF backport references and the SUSFS 4.14 port were adapted from the [souta-lab agate project](https://github.com/souta-lab/agate-bakasu-susfs), itself building on the [Scaffold47 agate tree](https://github.com/Scaffold47/agate-ksun-susfs). BakaSU and SUSFS retain their respective upstream authorship.

Full source lineage, explicit contributors and roles, and additional upstream fixes are listed in [**Sources, credits and licensing**](docs/SOURCES.md). Independent hosting and nabu-specific integration do not imply original authorship of imported code.

## License and redistribution notice

The Linux kernel source tree is distributed under **GNU GPL-2.0-only** (see [`COPYING`](COPYING)); copyright and license notices of the original authors remain applicable. Kernel-side BakaSU code also contains GPL-2.0 licensing. **SUSFS upstream is marked GPL-3.0**, while this kernel tree uses GPL-2.0-only components. The compatibility of the combined `nabu-w-oss-bks` source/binary distribution has **not** been established, and this repository does not claim a relicensing grant or special exception from SUSFS rights holders.

**Before redistributing combined SUSFS/kernel sources or binaries, independently review license compatibility and obtain any permissions that may be required.** The existence of this public repository or other published ports is not proof of such permission. This notice does not replace or override any upstream license terms.

**No warranty:** these sources and any derived images are provided as-is, without a guarantee of functionality, safety, compatibility or fitness for a particular purpose. This is a source-development repository, not a stable firmware release.

For attribution or copyright concerns, please open a GitHub issue. See [source and license details](docs/SOURCES.md).
