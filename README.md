# OptiScaler v10 — FixFel & MFGUnlocker (Larp 1.4)

Unlocked **x6 AMD Frame Generation** for **Larp 1.4** without camera-turn artifacts, pre-configured for AMD GPUs (including **RX 5000 / 6000**) with **FSR Anti-Lag 2.0** support.

> **[Download latest release (.zip)](https://github.com/xnake1/Optiscaler-FixFel-and-MFGUnlocker/releases/latest)**

---

## Quick Setup

1. Extract the `.zip` from **[Releases](https://github.com/xnake1/Optiscaler-FixFel-and-MFGUnlocker/releases/latest)** into the game's `/bin` folder.
2. Run `setup_windows.bat` and select **`5 > 1 > 2`**.
3. Open `bin\OptiScaler.ini` and set `XeFGFlipQueue` for your GPU:
   - **RX 5000 / 6000:** `XeFGFlipQueue=off` *(default in this package)*
   - **RX 7000 / 9000:** `XeFGFlipQueue=on`
4. Launch the game, press **`Insert`**, set **3x Max FG** *(recommended; up to 6x supported)*, optionally set an **FPS Limit** (e.g. `120`), and under **Latency → Output** select **FSR Anti-Lag 2.0**, then **Save Settings & Restart**.

---

## Package Contents

- **OptiScaler v10** (`v10.0.0-pre1`)
- **`MFGUnlocker.asi` (`1.7.3`)** — unlocks multi-frame generation multipliers (up to 6x)
- **`FixFel.asi`** — open-source in-memory camera rotation fix by **FelipeAerre** (removes the fast-turn motion vector clamp that causes artifacts)
- **Pre-configured `OptiScaler.ini`:**
  - `FGInput=upscaler`
  - `FGOutput=xefg`
  - `XeFGModel=port`
  - `XeFGFlipQueue=off` *(adjust to `on` on RX 7000 / 9000)*

---

## Repository Structure

```text
.
├── README.md
├── .gitignore
└── src/
    ├── fixfel.c    # Open-source memory patch for FixFel.asi
    └── fixfel.rc   # Windows version/metadata resource
```

---

## Build `FixFel.asi` from Source

`FixFel.asi` is completely open-source (`src/fixfel.c`, ~240 lines of standard C + Win32 API) so anyone can inspect or compile it directly.

### MinGW-w64
```bat
windres src/fixfel.rc -O coff -o fixfel.res
gcc -shared -O2 -s -Wall src/fixfel.c fixfel.res -o FixFel.asi
```

### MSVC (x64 Native Tools Command Prompt)
```bat
rc /fo fixfel.res src/fixfel.rc
cl /LD /O2 src/fixfel.c fixfel.res /Fe:FixFel.asi
```
