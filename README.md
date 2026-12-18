# Need for Speed: Carbon for Linux x86_64 (`carbon-linux`)

An unofficial native **Linux x86_64** static-recompilation port of the original Xbox version of *Need for Speed: Carbon*, forked from [Chizuui/Carbon-Android](https://github.com/Chizuui/Carbon-Android) and enhanced with **SpeedBreaker-style true Hor+/Vert+ widescreen** and native square-pixel Vulkan rendering.

The Xbox x86 executable (`default.xbe`) is statically recompiled ahead-of-time to native C++ with [XboxXBE-Recomp](https://github.com/TGP482/XboxXBE-Recomp) and linked against a native Linux **Vulkan + SDL3** host. No emulator runs at runtime.

> [!IMPORTANT]
> **No game assets, disc images, or recompiled game code are included in this repository.** You must provide your own legally acquired copy of the original Xbox version of *Need for Speed: Carbon* (`default.xbe` SHA-1 `c9c6f930c33909217a56894e8a51664404fd85b6` and its `NFS` data files / `.iso`).
>
> *Need for Speed* is a trademark of Electronic Arts Inc. This is an unofficial fan project, not affiliated with or endorsed by Electronic Arts or Microsoft.

---

## Linux Desktop Features

- **Native Linux x86_64 Vulkan + SDL3 Port**: Runs natively on Wayland / X11 with Clang + LLD, verified at **60 FPS (1920×1080)** on Intel UHD Graphics 620 (ThinkPad T480).
- **Actual Hor+/Vert+ Widescreen & Native Square-Pixel Vulkan Targets**:
  - Inspired by [SpeedBreakerProject/speedbreaker-carbon](https://github.com/SpeedBreakerProject/speedbreaker-carbon): dynamic Hor+/Vert+ 3D projection scaling, proper Frontend/HUD aspect scaling, and square-pixel offscreen Vulkan render targets (preventing stretched geometry, OOM target churn, and blurry HUDs on 16:9 / ultrawide monitors).
- **In-Game `F10` Settings Panel (Dear ImGui)**:
  - Render resolution scaling (20%–200%), V-Sync, FPS cap & counter, anisotropic filtering, FXAA / SSAA 2x, HDR/screen filters, LOW/MID/HIGH presets, world-only brightness (50%–200%), light flares, and language selection.
- **Desktop Controls**:
  - Any SDL3-supported gamepad with rumble, plus full keyboard rebinding.
- **Lutris & Desktop Integration**: Ready for direct launching from Lutris or your Linux desktop menu.

---

## Building on Linux (Arch / CachyOS)

1. Install dependencies:
   ```bash
   sudo pacman -S --needed clang lld cmake ninja sdl3 vulkan-headers vulkan-icd-loader glslang python
   ```
2. Place your legally dumped Xbox *Need for Speed: Carbon* `.iso` (or extracted `default.xbe` + `NFS/` folder) in `iso/` or `assets/`.
3. Build `XboxXBE-Recomp`, recompile `default.xbe` into `generated/carbon`, and build the Linux Vulkan executable with CMake + Ninja (`-j8`).

---

## Credits & Acknowledgments

- **[Chizuui/Carbon-Android](https://github.com/Chizuui/Carbon-Android)** by **Chizuui**: the original *Need for Speed: Carbon* recompilation port, game hooks, Vulkan fixes, and cheats.
- **[XboxXBE-Recomp](https://github.com/TGP482/XboxXBE-Recomp)** by **TGP482**: the Xbox x86 static recompiler and portable runtime (Xbox kernel, XDK libraries, Direct3D 8).
- **[MostWanted-Android](https://github.com/RanggaCasper/MostWanted-Android)**, **[Black-Android](https://github.com/RanggaCasper/Black-Android)**, and **[ShaolinMonks-Android](https://github.com/RanggaCasper/ShaolinMonks-Android)** by **RanggaCasper**: the upstream Vulkan renderer, DirectSound, settings panel, and host foundation.
- **[SpeedBreakerProject/speedbreaker-carbon](https://github.com/SpeedBreakerProject/speedbreaker-carbon)**: reference architecture for true Hor+/Vert+ widescreen projection and Frontend/HUD aspect scaling.
- **[Katon17/nfsmw-linux](https://github.com/Katon17/nfsmw-linux)**: Linux x86_64 Xbox recompilation host build reference.
- **Zukiru**: HDR screen filter.
- **[bagasromadon](https://github.com/bagasromadon)**: Button design.
- **[SDL3](https://github.com/libsdl-org/SDL)**, **[glslang](https://github.com/KhronosGroup/glslang)**, **[toml++](https://github.com/marzer/tomlplusplus)**, and **[Dear ImGui](https://github.com/ocornut/imgui)**.
- **[xemu](https://github.com/xemu-project/xemu)** and **[Cxbx-Reloaded](https://github.com/Cxbx-Reloaded/Cxbx-Reloaded)**: Xbox hardware and API behavior references used by XboxXBE-Recomp.
- **sanixmon** ([`sanixmon/carbon-linux`](https://github.com/sanixmon/carbon-linux)): Linux x86_64 native port & CMake build, SpeedBreaker-style Hor+/Vert+ widescreen & square-pixel Vulkan render target integration (fixing non-4:3 depth-promotion OOM), and Lutris integration (developed with AI assistance).

---

## License

See [LICENSE](LICENSE).
