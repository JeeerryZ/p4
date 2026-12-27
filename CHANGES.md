**Mac users, please re-run weak focus studies made with "Precision" set to a
value other than zero:** in every version up to 7.5.0 the multiprecision
Lyapunov coefficients could be wrong on macOS. Windows gave the right values.

### 7.5.1

* Fixed the wrong multiprecision Lyapunov coefficients on macOS
* The macOS download is now a single universal package,
`P4-macOS-universal.dmg`, for Apple Silicon and Intel Macs

The notes of 7.5.0 follow.

This release also carries everything listed for 7.4.0, which was never
published.

**Please re-run studies of degenerate or semi-hyperbolic points made at a low
Taylor level, and Lyapunov computations on vector fields of degree 11 or more:
both could give wrong results.**

### Wrong results

* Semi-hyperbolic and blow-up points whose first term on the center manifold lay
beyond the Taylor level were classified from a truncated series. Degree 6 to 8
Lienard systems showed the wrong sectors and index. The series is now continued
until that term is exact
* The separatrix test on a center manifold extended the series wrongly
* One direction of a blow-up reused the transformation of another
* Lyapunov coefficients were wrong for vector fields of degree 11 or more
* A parameter file with no "Precision" field kept the value of the file loaded
before it

### Security

* A vector field file from someone else could run operating system commands on
your computer through Maple. Equations, parameters and curves are now limited to
polynomial expressions: x, y, Pi, your parameters and the usual mathematical
functions. A parameter can no longer be named after a function such as `sin`

### Crashes and other fixes

* Files declaring more than 99 parameters, and damaged result files, crashed P4
* Weak focus studies stopped half way when P4 was not installed in
`C:\Program Files\P4`, as with the zip archive
* Window positions saved with a vector field are restored again
* P4 no longer contacts the printer when it starts

---

## Previously unpublished (7.4.0)

### Features

* The eight control panels of the plot window are now stacked vertically in
the side panel instead of sitting in a row of tabs. All eight titles are always
visible, so nothing has to be scrolled into view, and a tall panel such as
Integration Parameters is shown in full
* A Plot menu holds Refresh, Legend and Plot All Separatrices, each with its
own shortcut: Alt+R, Alt+D and Alt+T. Plot All Separatrices, which is often
pressed several times in a row, takes a single keystroke. Isoclines gets Alt+N,
so every panel now has a shortcut

### Fixes

* The limit cycle search could never find a cycle. The "Number of points"
field was ignored, so every orbit was cut off after 2000 steps. A transverse
section lying on the y axis, the natural choice for a Liénard system, ended the
search after a single sample, and points along such a section were ordered
incorrectly
* A single click on the disc while the Limit Cycles panel was open switched
to the Orbits panel, and transverse sections could no longer be selected. The
panel now stays open and the status bar explains that a section is drawn by
pressing at one end and releasing at the other
* Selecting a degenerate singular point in one of the charts at infinity
showed "X= %f" and "Y= %f" literally instead of its coordinates
