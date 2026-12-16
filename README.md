# OptiScaler v10 — FixFel & MFGUnlocker (Larp 1.4)

Unlocked **AMD Frame Generation** (up to x6) for **Larp 1.4** without camera-turn artifacts, pre-configured for **low input lag** with **FSR Anti-Lag 2.0** support.

> **[Download All-in-One Release (.zip)](https://github.com/xnake1/Optiscaler-FixFel-and-MFGUnlocker/releases/latest)** — or build everything yourself from official upstream repos below.

---

## Option 1: Quick Setup (Pre-configured Release)

1. Extract the `.zip` from **[Releases](https://github.com/xnake1/Optiscaler-FixFel-and-MFGUnlocker/releases/latest)** into the game's `/bin` folder.
2. Run `setup_windows.bat` and select **`5 > 1 > 2`**.
3. `bin\OptiScaler.ini` comes pre-configured for **lowest input lag** (`FTInput=2` + `XeFGFlipQueue=on`). Optionally switch profiles in `OptiScaler.ini` depending on what you prefer:
   - **Lowest Input Lag *(default in v2, recommended 2x–3x FG)*:**
     `FTInput=2` *(under `[FrameGen]`)* and `XeFGFlipQueue=on` *(under `[XeFG]`)*
   - **Smooth `4x–6x` FG on mouse / RX 9000 stability fallback:**
     `FTInput=auto` *(under `[FrameGen]`)* and `XeFGFlipQueue=off` *(under `[XeFG]`)*
4. Launch the game, make sure Frame Generation is **OFF** inside Larp's `F10` menu (keep Upscaling **ON**), then press **`Insert`** to set **2x–3x FG** *(recommended maximum for best mouse responsiveness; higher multipliers depend on your base FPS and add latency)*, leave **FPS Limit** at `auto`, and under **Latency → Output** select **FSR Anti-Lag 2.0**, then **Save Settings & Restart**.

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
4. **Edit `bin\OptiScaler.ini`:**
   Under **`[FrameGen]`**, set:
   ```ini
   FTInput=2
   ```
   Under **`[XeFG]`** (for example, right below `ForceBorderless=auto`), add:
   ```ini
   XeFGModel=port
   XeFGFlipQueue=on
   ```
   - Use **`FTInput=2` + `XeFGFlipQueue=on`** *(recommended with **2x–3x FG**)* for the lowest mouse/input latency.
   - Switch to **`FTInput=auto` + `XeFGFlipQueue=off`** if you want smoother **`4x–6x` FG** camera pacing on mouse (slightly more latency), or if **`XeFGFlipQueue=on`** crashes on your GPU.
5. Launch the game, make sure Frame Generation is **OFF** inside Larp's `F10` menu (keep Upscaling **ON**), then press **`Insert`** to configure **2x–3x FG**, leave **FPS Limit** at `auto`, and set **Latency → Output: FSR Anti-Lag 2.0**, then **Save Settings & Restart**.

---

## Driver Notes & Troubleshooting

- **Turn OFF in-game Frame Gen (`F10` menu):** Keep Frame Generation disabled inside Larp's own `F10` menu (with Upscaling enabled) so only OptiScaler's Frame Gen (`Insert`) runs.

- **AMD Adrenalin version:** Updating to **AMD Adrenalin 26.10.1 or newer** is recommended — it is used by MFGUnlocker for **driver flip metering on RX 7000 / RX 9000** (especially RX 9000 at 2x; RX 6000 and higher multipliers use MFGUnlocker's software flip queue, per [MFGUnlocker's XeMFG docs](https://github.com/dashdogy/MFG-Unlocker/blob/v1.7.3/docs/xemfg.md)).
- **Crashing with `XeFGFlipQueue=on` (e.g. RX 9000):** Make sure you are on **Adrenalin 26.10.1+**, set `ForceBorderless=true` in `OptiScaler.ini`, or switch to `XeFGFlipQueue=off` + `FTInput=auto`.
- **Mouse choppiness at `4x–6x`?** With `XeFGFlipQueue=on` + `FTInput=2`, stick to **2x–3x FG** when playing with a **mouse** *(the game reads mouse input once per real engine frame, so interpolating 4–5 frames in between makes camera turns look uneven; controllers don't suffer from this)*. If you want smooth **4x–6x** on mouse, switch to **`XeFGFlipQueue=off` + `FTInput=auto`**.
- **Camera hitching above ~45 base FPS?** Keep **`FramerateLimit=auto`** in `OptiScaler.ini` — forcing an FPS cap in OptiScaler can trigger camera-pacing hitches with `XeFG`.
- **Still seeing camera-turn ghosting?** Press **`Insert` → `ASI`** (or check `OptiScaler\plugins\FixFel.log`) to verify **`FixFel.asi`** loaded cleanly, and make sure in-game FG (`F10`) is OFF.
- **NVIDIA RTX GPUs (unsupported / unconfirmed):** Tested on AMD only. If you want to try on RTX, choose **`5 > 2` (Nvidia)** in `setup_windows.bat`, change **`XeFGFlipQueue=off`** (and **`FTInput=auto`** if needed), and set **Latency → Output** to **`Reflex`** (or `Auto`). *(Note: an RTX 2080 user reported FG ran, but camera-turn ghosting remained.)*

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
