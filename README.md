# OptiScaler v10 — FixFel & MFGUnlocker (Larp 1.4)

Unlocked **x6 AMD Frame Generation** for **Larp 1.4** without camera-turn artifacts, pre-configured for AMD GPUs (including **RX 5000 / 6000**) with **FSR Anti-Lag 2.0** support.

> **[Download All-in-One Release (.zip)](https://github.com/xnake1/Optiscaler-FixFel-and-MFGUnlocker/releases/latest)** — or build everything yourself from official upstream repos below.

---

## Option 1: Quick Setup (Pre-configured Release)

1. Extract the `.zip` from **[Releases](https://github.com/xnake1/Optiscaler-FixFel-and-MFGUnlocker/releases/latest)** into the game's `/bin` folder.
2. Run `setup_windows.bat` and select **`5 > 1 > 2`**.
3. Open `bin\OptiScaler.ini` and set `XeFGFlipQueue` under `[XeFG]` for your GPU:
   - **RX 5000 / 6000:** `XeFGFlipQueue=off` *(default in this package)*
   - **RX 7000 / 9000:** `XeFGFlipQueue=on`
4. Launch the game, make sure Frame Generation is **OFF** inside Larp's `F10` menu (keep Upscaling **ON**), then press **`Insert`** to set **3x Max FG** *(recommended; up to 6x supported)*, optionally set an **FPS Limit** (e.g. `120`), and under **Latency → Output** select **FSR Anti-Lag 2.0**, then **Save Settings & Restart**.

---

## Option 2: Manual Setup (From Official Sources Only)

If you prefer not to download pre-packaged binaries, you can assemble everything yourself:

1. **OptiScaler:** Download OptiScaler v10 from the official repo:
   - **[optiscaler/OptiScaler](https://github.com/optiscaler/OptiScaler)**
   - Extract into `/bin` and run `setup_windows.bat` → **`5 > 1 > 2`**.
2. **MFGUnlocker (`1.7.3`):** Download from the official repo:
   - **[dashdogy/MFG-Unlocker](https://github.com/dashdogy/MFG-Unlocker)**
   - Place `MFGUnlocker.asi` inside `/bin/OptiScaler/plugins/`.
3. **FixFel (`FixFel.asi`):** Compile `src/fixfel.c` + `src/fixfel.rc` from this repo (build commands below) and place `FixFel.asi` inside `/bin/OptiScaler/plugins/`.
4. **Edit `bin\OptiScaler.ini`:** Find the **`[XeFG]`** section (for example, right below `ForceBorderless=auto`) and add:
   ```ini
   [XeFG]
   XeFGModel=port
   XeFGFlipQueue=off
   ```
   - Set **`XeFGFlipQueue=off`** on **RX 5000 / 6000** GPUs.
   - Set **`XeFGFlipQueue=on`** on **RX 7000 / 9000** GPUs.
5. Launch the game, make sure Frame Generation is **OFF** inside Larp's `F10` menu (keep Upscaling **ON**), then press **`Insert`** to configure **3x Max FG**, optional **FPS Limit** (`120`), and **Latency → Output: FSR Anti-Lag 2.0**, then **Save Settings & Restart**.

---

## Driver Notes & Troubleshooting

- **Turn OFF in-game Frame Gen (`F10` menu):** Keep Frame Generation disabled inside Larp's own `F10` menu (with Upscaling enabled) so only OptiScaler's Frame Gen (`Insert`) runs.

- **AMD Adrenalin version:** Updating to **AMD Adrenalin 26.10.1 or newer** is recommended — and required on **RX 7000 / RX 9000** GPUs when using `XeFGFlipQueue=on` (per [MFGUnlocker's XeMFG docs](https://github.com/dashdogy/MFG-Unlocker/blob/v1.7.3/docs/xemfg.md)).
- **Crashing with `XeFGFlipQueue=on` (e.g. RX 9000):** Make sure you are on **Adrenalin 26.10.1+**, set `ForceBorderless=true` in `OptiScaler.ini`, or switch back to `XeFGFlipQueue=off`.
- **Still seeing camera-turn ghosting?** Press **`Insert` → `ASI`** (or check `OptiScaler\plugins\FixFel.log`) to verify **`FixFel.asi`** loaded cleanly, and stick to **3x Max FG** if using `XeFGFlipQueue=off`.
- **NVIDIA RTX GPUs (untested, experimental):** In `setup_windows.bat`, choose **`5 > 2` (Nvidia)** instead of `5 > 1 > 2`, keep `XeFGFlipQueue=off`, and set **Latency → Output** to **`Reflex`** (or `Auto`) instead of Anti-Lag 2.0.

---

## Credits & Upstream Projects

- **OptiScaler:** [https://github.com/optiscaler/OptiScaler](https://github.com/optiscaler/OptiScaler)
- **MFG Unlocker (`1.7.3`)** by *dashdogy*: [https://github.com/dashdogy/MFG-Unlocker](https://github.com/dashdogy/MFG-Unlocker)
- **`FixFel.asi`** by *FelipeAerre*: open-source in-memory camera rotation fix (`src/fixfel.c`)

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

`FixFel.asi` is ~240 lines of standard C + Win32 API (`src/fixfel.c`), so anyone can audit and compile it directly.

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
