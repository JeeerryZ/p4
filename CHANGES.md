### Fixes

* Plotting a curve could be destroyed half way through. A curve is computed by
five separate runs of the symbolic manipulator, one per chart, and pressing
Evaluate while that was still going deleted the running process, which killed
it outright. Evaluate is now held down until the whole sequence has finished
* The curve appeared only once all five charts had been computed, so for
several seconds nothing happened and the window looked stuck. Each chart is
now drawn as soon as it is ready, and the status bar reports the progress
* Plot could be pressed before the curve had been prepared, which failed with
"Cannot read curve". It now stays disabled until the curve is genuinely ready
* Deleting a curve or an isocline released none of its memory. Every
polynomial and every plotted point of a deleted curve was kept for the rest of
the session
