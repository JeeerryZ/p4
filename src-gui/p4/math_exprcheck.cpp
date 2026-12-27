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

#include "math_exprcheck.h"

#include <QRegularExpression>

namespace
{

bool isNameStart(QChar c)
{
    return (c >= u'a' && c <= u'z') || (c >= u'A' && c <= u'Z') || c == u'_';
}

bool isNameChar(QChar c)
{
    return isNameStart(c) || (c >= u'0' && c <= u'9');
}

// The only names that may be followed by "(".
const QStringList &allowedFunctions()
{
    static const QStringList names{
        "sqrt",    "surd",    "root",    "exp",     "ln",      "log",
        "log10",   "abs",     "signum",  "sin",     "cos",     "tan",
        "cot",     "sec",     "csc",     "arcsin",  "arccos",  "arctan",
        "sinh",    "cosh",    "tanh",    "arcsinh", "arccosh", "arctanh",
        "evalf",   "RootOf"};
    return names;
}

// names that stand for themselves: the variables and Maple's constants
const QStringList &allowedSymbolNames()
{
    static const QStringList names{"x",     "y",       "Pi", "gamma",
                                   "I",     "Catalan", "_Z"};
    return names;
}

} // namespace

QString p4ExpressionError(const QString &expr, const QStringList &parameters)
{
    static const QRegularExpression number{
        "([0-9]+(\\.[0-9]*)?|\\.[0-9]+)([eE][+-]?[0-9]+)?"};
    const QString allowedSymbols{"+-*/^()., \t\r"};
    QChar previous{u'+'}; // the last character that is not a blank

    for (int i = 0; i < expr.size(); ++i) {
        const QChar c{expr[i]};

        if (isNameStart(c)) {
            int end{i + 1};
            while (end < expr.size() && isNameChar(expr[end]))
                ++end;
            const QString name{expr.mid(i, end - i)};
            int next{end};
            while (next < expr.size() && expr[next].isSpace())
                ++next;
            if (next < expr.size() && expr[next] == u'(') {
                if (!allowedFunctions().contains(name))
                    return QString("function \"%1\" is not allowed").arg(name);
            } else if (!allowedSymbolNames().contains(name) &&
                       !parameters.contains(name)) {
                // any other name could be a command, reached through a
                // parameter that is given a function's name
                return QString("\"%1\" is neither x, y nor a parameter")
                    .arg(name);
            }
            previous = expr[end - 1];
            i = end - 1;
            continue;
        }

        const auto match =
            number.match(expr, i, QRegularExpression::NormalMatch,
                         QRegularExpression::AnchorAtOffsetMatchOption);
        if (match.hasMatch()) {
            const int end{static_cast<int>(match.capturedEnd())};
            // "2system" must not hide a name behind a number
            if (end < expr.size() && isNameChar(expr[end]))
                return QString("\"%1\" is not a number")
                    .arg(expr.mid(i, end - i + 1));
            previous = expr[end - 1];
            i = end - 1;
            continue;
        }

        if (!allowedSymbols.contains(c))
            return QString("character '%1' is not allowed").arg(c);

        if (c.isSpace())
            continue;

        // "(f)(x)" applies f to x just as "f(x)" does
        if (c == u'(' && previous == u')')
            return "\")(\" is not allowed, write \")*(\"";
        previous = c;
    }
    return {};
}

bool p4IsParameterLabel(const QString &label)
{
    if (label.isEmpty() || !isNameStart(label[0]) ||
        allowedFunctions().contains(label))
        return false;
    for (const QChar c : label)
        if (!isNameChar(c))
            return false;
    return true;
}
