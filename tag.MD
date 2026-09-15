# P4 7.3.2

*September 2026*

A repair release for the **Curves** and **Isoclines** panels. Plotting an
algebraic curve could be interrupted in a way that left nothing drawn and no
useful explanation, and deleting a curve leaked everything it had allocated.

---

## Fixed

### Plotting a curve could destroy itself

A curve is not computed in one go. P4 runs the symbolic manipulator **five
times**, once for each chart of the compactification — the finite plane and
the four charts covering infinity — and assembles the result.

While that sequence was running the panel offered no sign of activity: `Plot`
was greyed out and `Evaluate` was the only button still live. Pressing it
started a new preparation, and the first thing that did was destroy the
process object belonging to the run still in progress. Destroying a running
process sends it an unconditional kill, so the symbolic manipulator was
terminated in the middle of a chart. The sequence never completed, so the
curve was never drawn, and the log recorded it as an abnormal termination —
which made it look as though the symbolic manipulator itself had failed.

`Evaluate` is now held down for the duration of the sequence and released when
it ends. Taking a process down, wherever it happens, now shuts it down in an
orderly way instead of destroying it where it stands.

### Nothing appeared until the very end

The assembled curve was drawn only after all five charts had been computed.
On a curve of any size that is several seconds during which the window is
completely unchanged — long enough to conclude that the program has stopped
responding.

Each chart is now drawn as soon as its points have been read, so the curve
builds up in front of you, and the status bar says which chart is being
computed:

```
Computing curve: chart 3 of 5...
```

### "Cannot read curve"

`Plot` became available the instant `Evaluate` was pressed, before the
symbolic manipulator had written anything. Pressing it quickly enough gave
*"Cannot read curve. Please check the input field!"*, which points at the
entered formula even though the formula was fine. `Plot` now waits until the
curve has genuinely been prepared.

### Deleting a curve leaked it

Each curve keeps the polynomial in all five charts plus the full list of
plotted points. **Delete Last Curve** and **Delete All Curves** dropped the
curve from the list without releasing any of that, so it stayed in memory
until the program was closed. The same applied to isoclines. Both are now
released properly.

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
