# P4 7.4.0

*November 2026*

> **A late release.** Everything below was finished in September, a few days
> after 7.3.2, but this release was never published. I only noticed today,
> while investigating another problem, so these fixes reach you two months
> late. Sorry for the delay.

The **Limit Cycles** search works again, and the plot window's controls have
been reorganised so that every panel and every plot command can be reached
without hunting for it.

---

## Fixed

### The limit cycle search could never find anything

Three independent defects were each enough on their own to stop **Limit
Cycles** from ever reporting a cycle.

- **"Number of points" was ignored.** Whatever value was entered, every orbit
  was cut off after 2000 integration steps. On a system whose return map needs
  more than that, the orbit never got back to the transverse section, so no
  cycle could be detected, and raising the value did not help. A degree-5
  Liénard system needs about 32000 steps. The field is now used.
- **A vertical section ended the search immediately.** A rounding error put a
  tiny horizontal step into a section lying exactly on the y axis. That pushed
  the search past the end of the section on its first step, so it stopped after
  one sample without any message.
- **Points along the section were ordered incorrectly.** The points were sorted
  by their x coordinate first. On a vertical section every point has almost the
  same x, so the ordering was effectively random. They are now ordered by their
  position along the section, which works the same at any orientation.

The y axis is the natural transverse section of a Liénard system, which is why
this went unnoticed for so long.

### A stray click disabled section selection

While the Limit Cycles panel is open, dragging across the disc selects a
transverse section. A single click cannot define a section, so it was handed
to the Orbits panel instead. Switching to Orbits closed Limit Cycles, and from
then on a drag no longer selected anything until you went back to the panel
yourself. A click now leaves the panel open, and the status bar explains the
gesture: press at one end of the section and release at the other.

### Coordinates shown as "%f"

Selecting a degenerate singular point in one of the charts at infinity
(U1, V1, U2, V2) showed `X= %f` and `Y= %f` in the Separatrices panel
instead of the actual coordinates.

---

## Changed

### Stacked control panels

The eight control panels of the plot window sat in a row of tabs that never fit
in a side panel narrow enough to leave room for the portrait, so they collapsed
into two small scroll arrows. The panels are now stacked vertically: all eight
titles are always visible, one panel is open at a time, and a tall panel such
as **Integration Parameters** is shown in full instead of being cut off part
way down. The titles are no longer abbreviated.

### A Plot menu with shortcuts

**Refresh**, **Legend** and **Plot All Separatrices** live in a **Plot** menu,
each with its own shortcut:

| Command | Shortcut |
|---|---|
| Refresh | `Alt+R` |
| Legend | `Alt+D` |
| Plot All Separatrices | `Alt+T` |

Plot All Separatrices is often pressed several times in a row, and now takes a
single keystroke. Isoclines was the only panel without a shortcut and now has
`Alt+N`, so all eight panels can be opened from the keyboard.

---

## Downloads

| Platform | File |
|---|---|
| Windows (installer) | `P4-windows-x86_64-setup.exe` |
| Windows (plain archive) | `P4-windows-x86_64.zip` |
| macOS (Apple Silicon) | `P4-macOS-arm64.dmg` |

The symbolic manipulator (Maple) is required at run time and is not included.
Intel Macs are not built automatically; build from source with
`./install_mac.sh`.
