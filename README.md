# JerryTron

A free envelope filter plugin inspired by the classic 1970s Mu-Tron III, built for chasing that
liquid, vocal, Jerry-style quack. Works on Mac (Audio Unit + VST3, including GarageBand) and
Windows (VST3).

## Download

Go to [**Releases**](../../releases/latest) and download the file for your computer.

**Mac**
1. Download the `.pkg` file and double-click it.
2. Follow the installer.
3. Quit and reopen GarageBand (or your DAW).
4. In GarageBand, make sure **Settings → Audio/MIDI → Enable Audio Units** is checked.
5. On your guitar track: **Plug-ins → Audio Units → PersonalPlugins → JerryTron**.
   Drag it above Amp Designer so it sits before the amp, like a real pedal.

**Windows**
1. Download the `.zip` file and unzip it.
2. Move the `JerryTron.vst3` folder into `C:\Program Files\Common Files\VST3`.
3. Rescan plug-ins in your DAW (Reaper, Ableton, FL Studio, Cakewalk, etc.).

## Controls

| Control | What it does |
|---|---|
| **Mode** | LP / BP / HP filter type |
| **Peak** | Resonance. Higher = more vocal |
| **Gain** | Sensitivity. How easily your picking opens the filter |
| **Range** | Lo / Hi sweep range |
| **Drive** | Up: harder picking = brighter. Down: harder picking = darker |
| **Output** | Output level. Match it to your bypassed level so your amp's breakup doesn't change |
| **Sweep Width** | How far the filter travels (2–6 octaves) |
| **Attack** | How fast the filter opens on each note. Slower = more audible "wah" |

**Tip:** set your guitar volume where you normally play, then set Gain so the filter
opens fully on your hardest notes and closes as the note rings out.

## Building it yourself
See [BUILDING.md](BUILDING.md).

## License
Free and open source under the GNU AGPLv3. Built with [JUCE](https://juce.com).

*Not affiliated with or endorsed by the makers of the Mu-Tron. "Mu-Tron" is a trademark of
its respective owner and is used here only to describe the sound this plugin is inspired by.*
