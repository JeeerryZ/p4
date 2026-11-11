These changes were finished in September but this release was never published.
I only noticed today, while investigating another problem, so they reach you
two months late.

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
