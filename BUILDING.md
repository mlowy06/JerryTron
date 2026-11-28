# Building from source (Mac)

## Controls (same as the original pedal)
- **Mode** — LP / BP / HP filter type
- **Peak** — resonance (0–10). Higher = more vocal "quack"
- **Gain** — envelope sensitivity (0–10). How far your picking opens the sweep
- **Range** — Lo / Hi sweep range
- **Drive** — Up (harder pick = brighter) / Down (harder pick = darker)
- **Output** — level (dB). Use it to match the bypassed level so your amp breakup doesn't change
- **Sweep Width** (extra) — how many octaves the filter travels (2–6, default 4.5)
- **Attack** (extra) — how fast the filter opens on each pick (2–120 ms, default 25). Slower = more audible "wah"

## One-time setup
1. Install **Xcode** from the App Store, open it once, and let it install its components.
2. Install **CMake**, using either:
   - Homebrew: `brew install cmake`, or
   - the macOS download from cmake.org. Drag CMake.app to Applications, then run in Terminal:
     `sudo "/Applications/CMake.app/Contents/bin/cmake-gui" --install`

## Build
Unzip this folder somewhere, e.g. your home folder, then in Terminal:

```
cd ~/Downloads/JerryTron
cmake -B build -G Xcode
cmake --build build --config Release
```

The first run downloads JUCE (needs internet) and takes a few minutes.
When it finishes, the plugin is installed automatically to:
`~/Library/Audio/Plug-Ins/Components/JerryTron.component`

Optional check that macOS accepts it:
```
auval -v aufx Jrtn Pplg
```
It should end with "AU VALIDATION SUCCEEDED".

## Use in GarageBand
1. Quit and reopen GarageBand.
2. If it doesn't show up: GarageBand → Settings → Audio/MIDI → make sure **Enable Audio Units** is checked.
3. On your guitar track: Plug-ins → click an empty slot → **Audio Units → PersonalPlugins → JerryTron**.
4. Drag it **above Amp Designer** so it comes before the amp, like a pedal.
5. Click its power button to switch it on and off.

## If something goes wrong
- "Code signature" error from auval or GarageBand not loading it:
  `codesign --force --deep -s - ~/Library/Audio/Plug-Ins/Components/"JerryTron.component"`
- After rebuilding, quit and reopen GarageBand so it picks up the new version.
- To edit the code in Xcode instead of the Terminal: open `build/JerryTron.xcodeproj`, choose the
  `JerryTron_AU` scheme, and build.

## Files
- `Source/JerryTronDSP.h` — the filter itself (envelope follower, opto-style response, resonant filter)
- `Source/PluginProcessor.*` — the plugin wrapper and parameters
- `test/dsp_test.cpp` — offline sanity test of the DSP
