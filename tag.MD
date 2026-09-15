# P4 7.3.1

*September 2026*

A follow-up to 7.3.0 that acts on feedback from long-time users. Two of the
four fixes below are things that made P4 harder to live with after an upgrade
rather than outright bugs, which is why they had gone unreported for so long.

---

## Changed

### The plot window's most-used commands are one click again

Refresh, Legend and Plot All Separatrices were inside a `Plot` menu, so every
single use cost two clicks -- open the menu, pick the item. Plot All
Separatrices is often pressed several times in a row while a portrait is being
built up, which made this the most irritating part of the new layout.

All three now sit directly on the menu bar, next to File, Edit and Panels, and
each responds to a single click or to `Alt+R`, `Alt+D` and `Alt+T`.

| | |
|---|---|
| Refresh | `Alt+R` |
| Legend | `Alt+D` |
| Plot All Separatrices | `Alt+T` |

### The control tabs are ordered by how often they are used

The side panel is not wide enough to show all eight tabs at once, so the order
decides which ones you have to hunt for. It was grouped by theme; it is now
grouped by how often each one is actually needed:

**Orbits · Separatrices · Int. Params · Limit Cycles · GCF · View · Isoclines · Curves**

Integration Parameters moves from next-to-last to third. It is the panel you
reach for whenever a system is stiff or the integration misbehaves, which is
exactly when you do not want to be looking for it. The Panels menu lists them
in the same order.

---

## Fixed

### P4 ignored the directory it was started in

Putting the directory that holds your vector-field files in the **Start in**
field of a Windows shortcut had no effect: P4 replaced it at startup and
looked in your Documents folder instead, which on a managed machine is
redirected into OneDrive.

This was introduced in 7.2.0, as part of a fix for macOS, where an application
launched from Finder starts in a directory it is not allowed to write to. P4
now checks whether the directory it inherited can actually be written to and
only replaces it when it cannot, so a deliberate **Start in** is respected.

### Settings were thrown away on every upgrade

Installing a new version discarded the stored settings, including the path to
Maple -- so P4 asked for it again after each release, and the automatic search
usually could not find it. Settings are now kept as long as they still point
at something that exists, and only what is missing or stale is filled in.

This was made worse by a second problem: 64-bit Maple records its program
directory in the registry under `EXEPATH64`, and P4 only ever read `EXEPATH`.
Automatic detection therefore failed on essentially every current
installation. Both values are now read.

### Batch mode could hang

`p4 -x`, which evaluates a vector field and exits, hung forever on the first
run after an upgrade: it was waiting for someone to dismiss a first-run dialog
that batch mode never puts on screen. It also hung whenever Maple could not be
started at all. It now reports the problem on standard error and exits with a
non-zero status.

---

## Unchanged, deliberately

The **Accuracy** and **Precision** parameters have not been touched. They do
different things -- Accuracy is the threshold below which a number counts as
zero, Precision is the number of digits every computation carries -- but the
names do not make that clear, and settling on better ones means agreeing with
the terminology used in the book. That change is being discussed and will come
separately.

The vector-field file format is untouched, as always: same fields, same order.
Files written by any earlier version load unchanged.

---

## Downloads

| Platform | File |
|---|---|
| Windows (installer) | `P4-windows-x86_64-setup.exe` |
| Windows (plain archive) | `P4-windows-x86_64.zip` |
| macOS (Apple Silicon) | `P4-macOS-arm64.dmg` |

Maple is required at run time and is not included. Intel Macs are not built
automatically; build from source with `./install_mac.sh`.
