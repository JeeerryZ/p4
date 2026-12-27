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
#include <QStringList>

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

// digits, with an optional exponent ("1e5", or "1e" of "1e-5")
bool isNumber(const QString &token)
{
    static const QRegularExpression number{"^[0-9]+([eE][0-9]*)?$"};
    return number.match(token).hasMatch();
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

} // namespace

QString p4ExpressionError(const QString &expr)
{
    const QString allowedSymbols{"+-*/^()., \t\r"};
    QString name;          // the name read most recently
    QChar previous{u'+'};  // the last character that is not a blank

    for (int i = 0; i < expr.size(); ++i) {
        const QChar c{expr[i]};

        if (isNameChar(c)) {
            int end{i + 1};
            while (end < expr.size() && isNameChar(expr[end]))
                ++end;
            name = expr.mid(i, end - i);
            if (!isNameStart(c)) {
                // "2system" must not hide a name behind a number
                if (!isNumber(name))
                    return QString("\"%1\" is not a number").arg(name);
                name.clear();
            }
            previous = expr[end - 1];
            i = end - 1;
            continue;
        }

        if (!allowedSymbols.contains(c))
            return QString("character '%1' is not allowed").arg(c);

        if (c.isSpace())
            continue;

        if (c == u'(') {
            // "(f)(x)" applies f to x just as "f(x)" does
            if (previous == u')')
                return "\")(\" is not allowed, write \")*(\"";
            if (isNameChar(previous) && !name.isEmpty() &&
                !allowedFunctions().contains(name))
                return QString("function \"%1\" is not allowed").arg(name);
        }
        previous = c;
    }
    return {};
}

bool p4IsParameterLabel(const QString &label)
{
    if (label.isEmpty() || !isNameStart(label[0]))
        return false;
    for (const QChar c : label)
        if (!isNameChar(c))
            return false;
    return true;
}
