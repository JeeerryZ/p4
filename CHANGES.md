### Changes

* Refresh, Legend and Plot All Separatrices sit directly on the plot window's
menu bar instead of inside a Plot menu, so each is one click (Alt+R, Alt+D,
Alt+T). Plot All Separatrices in particular is often used several times in a
row, which used to cost two clicks every time
* Control tabs reordered by how often they are needed: Orbits, Separatrices,
Int. Params, Limit Cycles, GCF, View, Isoclines, Curves. Integration
Parameters was next to last and is wanted whenever a system is stiff
* The Panels menu follows the same order

### Fixes

* P4 ignored the directory it was started in and looked for files in the
user's Documents folder instead, so the "Start in" field of a Windows
shortcut had no effect. It now keeps the directory it was launched from and
only falls back when that directory cannot be written to
* Settings were discarded on every upgrade, which threw away the path to
Maple and asked for it again after each new release. They are now kept as
long as they still point at something
* Maple was not detected on 64-bit installations: the installer records its
location under EXEPATH64 and P4 only read EXEPATH
* p4 -x hung forever on the first run of a new version, waiting on a
first-run dialog that batch mode never shows, and again whenever Maple could
not be started. It now reports the problem and exits non-zero
