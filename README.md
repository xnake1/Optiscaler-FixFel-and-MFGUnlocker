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
4. Launch the game, press **`Insert`**, set **3x Max FG** *(recommended; up to 6x supported)*, optionally set an **FPS Limit** (e.g. `120`), and under **Latency → Output** select **FSR Anti-Lag 2.0**, then **Save Settings & Restart**.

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
5. Launch the game, press **`Insert`**, configure **3x Max FG**, optional **FPS Limit** (`120`), and **Latency → Output: FSR Anti-Lag 2.0**, then **Save Settings & Restart**.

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
