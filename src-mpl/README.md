<!--
    This file is part of P4 

    Copyright (C) 1996-2017  J.C. Artés, P. De Maesschalck, F. Dumortier, 
                            C. Herssens, J. Llibre, O. Saleta, J. Torregrosa 

    P4 is free software: you can redistribute it and/or modify 
    it under the terms of the GNU Lesser General Public License as published 
    by the Free Software Foundation, either version 3 of the License, or 
    (at your option) any later version. 

    This program is distributed in the hope that it will be useful, 
    but WITHOUT ANY WARRANTY; without even the implied warranty of 
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the 
    GNU Lesser General Public License for more details. 

    You should have received a copy of the GNU Lesser General Public License 
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
-->

# P4 (Polynomial Planar Phase Portraits) [src-mpl]

## Description

P4 is a software that is able to draw the planar phase portrait for any polynomial differential system on the Poincaré or Poincaré-Lyapunov compactified planes.

## Files

* **src-mpl**: Maple scripts that drive the computations of P4 (finding singular points, algebraic computation of Lyapunov constants, blow-ups, etc.).

## Contributors

- J.C. Artés (Universitat Autònoma de Barcelona)
- P. De Maesschalck (Hasselt University)
- F. Dumortier (Hasselt University)
- C. Herssens (Hasselt University)
- J. Llibre (Universitat Autònoma de Barcelona)
- O. Saleta (Universitat Autònoma de Barcelona)
- J. Torregrosa (Universitat Autònoma de Barcelona)

## p4fix.mpl

The committed `.m` files were built with an old Maple. Rebuilding them with a
recent one writes a format older releases cannot read, so corrected procedures
(`center_manifold`, `center_manifold_blow_up`, `blowing_up2`) are shipped as
text in `p4fix.mpl`, read right after `p4.m`. The `.tex` files stay the source:
change them, run `mplstrip -x -head` and copy the procedures over. If the `.m`
files are ever rebuilt, `p4fix.mpl` can go.
