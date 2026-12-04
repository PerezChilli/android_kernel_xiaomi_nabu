# Reproducible kernel build (R26)

## Toolchain and host

Use Linux on a case-sensitive filesystem, preferably Ubuntu 24.04 x86_64 (the successful R26 GitHub Actions environment). Install the following dependencies:

```sh
sudo apt-get update
sudo apt-get install -y --no-install-recommends git python3 bc bison flex build-essential libssl-dev libelf-dev libncurses-dev dwarves gcc-aarch64-linux-gnu gcc-arm-linux-gnueabi cpio rsync xz-utils libtinfo6 ccache curl
mkdir -p "$HOME/nabu-toolchain"
cd "$HOME/nabu-toolchain"
curl --proto '=https' -fL --retry 3 -o llvm-20.1.8-x86_64.tar.xz https://cdn.kernel.org/pub/tools/llvm/files/llvm-20.1.8-x86_64.tar.xz
printf '%s  %s\n' '107e13529d11710bb8d8dc5005aea42f286c7cb23099d72d0e993bbab1bf6400' llvm-20.1.8-x86_64.tar.xz | sha256sum -c -
mkdir -p llvm20
tar -xJf llvm-20.1.8-x86_64.tar.xz -C llvm20 --strip-components=1
export LLVM_BIN="$HOME/nabu-toolchain/llvm20/bin"
"$LLVM_BIN/clang" --version
"$LLVM_BIN/ld.lld" --version
```

Use the ClangBuiltLinux distribution, not the general-purpose LLVM GitHub binary bundle. The archive is 128957520 bytes; the pinned SHA-256 above is the digest observed for the successful R26 build, not a separately authenticated upstream signature. Both tools must identify themselves as ClangBuiltLinux 20.1.8. The recovery script supplies `KCFLAGS=-Wno-error=unused-but-set-variable` by default, preserving the diagnostic while preventing legacy vendor code from breaking the build. It does not disable global -Werror or change drivers to silence warnings. Override KCFLAGS only deliberately.

## Compile

```sh
git clone https://github.com/PerezChilli/android_kernel_xiaomi_nabu.git
cd android_kernel_xiaomi_nabu
git switch nabu-w-oss-bks # or nabu-w-oss / nabu-w-oss-bk
export USE_CCACHE=1 # optional, default 0
export CCACHE_COMPILERCHECK=content
export KBUILD_BUILD_VERSION=26
# Optional fixed UTC build timestamp for repeatable build metadata:
# export KBUILD_BUILD_TIMESTAMP='Thu Dec 3 19:09:00 UTC 2026'
bash recovery/scripts/build-recovery.sh
profile="$(cat recovery/BUILD_PROFILE)"
out="../out-nabu-$profile"
cmp "$out/.config" recovery/profile-reference.config
ls -lh "$out/arch/arm64/boot/"{Image,Image.gz-dtb}
sha256sum "$out/arch/arm64/boot/"{Image,Image.gz-dtb}
```

The script uses the tracked configuration, generates firmware from Intel HEX and asm-generic wrappers, and writes the olddefconfig diff. It preserves the branch's root features. The default build number is in recovery/BUILD_METADATA.env. CI uses that same value; increment it for a future full three-variant kit. Build output is out of tree. Do not copy a generic defconfig or use a case-insensitive macOS checkout. When investigating failures inspect the full first compiler/linker error, not the trailing make Error 2. Compare toolchain, flags and config with this procedure. Some vendor version queries can print nonfatal git-directory diagnostics in an out-of-tree build; investigate rather than hiding actual errors.

## GitHub Actions

The same workflow runs independently on pushes to nabu-w-oss, nabu-w-oss-bk and nabu-w-oss-bks, or manually on a selected branch. It validates the profile and exact config, ARM64 header, release/banner, charge-limit strings, and expected root configuration. LLVM archive and ccache are cached; ccache keys are isolated by profile and config and are saved after failures as well. A newer push supersedes older runs on the same branch only. Download the matching kernel artifact; SHA256SUMS covers the raw Image, Image.gz-dtb, config and build metadata. Check the commit SHA. CI does not contain a firmware ramdisk or publish a flashable boot image by itself.

## Android boot image packaging

The verified R24 boot images use header v3, a 128 MiB partition-sized image, an uncompressed ARM64 Image (not Image.gz-dtb), and the identical TWRP 4 Mod ramdisk (SHA-256 f4c452ae2856f4ea7d9cce78d12f256f9172f68dfce3470ac3c3d0253bc79271). Use a verified matching boot donor; preserve all header fields except kernel_size if it changes, the full original ramdisk and alignment, and the partition size. Do not append the separately packaged DTB to the raw Image. Check for AVB/footer/signature constraints before repacking; never copy an old invalid signature as proof of authenticity. Compare the raw Image to the artifact, verify the extracted ramdisk hash and all header fields, and retain the original boot as rollback. On-device boot and functional validation remain required.
