/*  This file is part of P4
 *
 *  Copyright (C) 1996-2026  J.C. Artés, P. De Maesschalck, F. Dumortier,
 *                           C. Herssens, J. Llibre, O. Saleta, J. Torregrosa
 *
 *  P4 is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU Lesser General Public License as published
 *  by the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include <QStringList>

// Text typed by the user, or read from a .inp file, is pasted into a Maple
// script, and Maple can run operating system commands.  Only what a polynomial
// expression needs is let through.

// Returns an empty string if `expr` is safe to paste, otherwise the reason.
// `parameters` are the only names accepted besides x, y and constants.
QString p4ExpressionError(const QString &expr,
                          const QStringList &parameters = {});

// True if `label` can be used as the name of a parameter.
bool p4IsParameterLabel(const QString &label);
