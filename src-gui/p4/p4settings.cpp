/*  This file is part of P4
 *
 *  Copyright (C) 1996-2017  J.C. Artés, P. De Maesschalck, F. Dumortier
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

#include "p4settings.h"

#include "file_paths.h"
#include "file_vf.h"
#include "main.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSettings>
#include <QStandardPaths>

static QString s_Settings_mathmanipulator;
static QString s_Settings_sumtablepath;
static QString s_Settings_temppath;
static QString s_Settings_mapleexe;
static bool s_Settings_changed;

// -----------------------------------------------------------------------
//                      EXTRACTMAPLESCRIPTS
// -----------------------------------------------------------------------
//
// Copies the embedded Maple .m files (from the Qt resource ::/maple/) to
// AppLocalDataLocation/maple/ so that the cmaple process can read them
// from real filesystem paths.  Re-extracts whenever the app version changes.

void extractMapleScripts()
{
    const QString targetDir =
        QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)
        + "/maple";

    QDir().mkpath(targetDir);

    // Use a hidden stamp file to skip extraction when already up to date.
    const QString stampPath = targetDir + "/.p4version";
    {
        QFile stamp(stampPath);
        if (stamp.open(QIODevice::ReadOnly)) {
            if (QString::fromLatin1(stamp.readAll()).trimmed() == g_p4Version)
                return;
        }
    }

    // Extract every file listed under the :/maple/ resource prefix.
    const QDir resourceDir(":/maple");
    for (const QString &name : resourceDir.entryList(QDir::Files)) {
        const QString dest = targetDir + "/" + name;
        QFile::remove(dest);
        QFile::copy(":/maple/" + name, dest);
        // Qt copies resources as read-only; make them writable.
        QFile::setPermissions(
            dest,
            QFile::ReadOwner | QFile::WriteOwner |
            QFile::ReadGroup  | QFile::ReadOther);
    }

    // Write new stamp.
    QFile stamp(stampPath);
    if (stamp.open(QIODevice::WriteOnly))
        stamp.write(g_p4Version.toLatin1());
}

// -----------------------------------------------------------------------
//                      PATH ACCESSORS
// -----------------------------------------------------------------------

QString getP4MaplePath(void)
{
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)
           + "/maple";
}

// The sub-executables (lyapunov, separatrice, lyapunov_mpf) must sit next
// to the p4 executable.  On macOS this is inside the .app bundle's MacOS/
// directory; on Windows it's the same folder as p4.exe.
QString getP4BinPath(void)
{
    return QApplication::applicationDirPath();
}

// -----------------------------------------------------------------------
//                      SETTINGS GETTERS / SETTERS
// -----------------------------------------------------------------------

QString getP4TempPath(void)     { return s_Settings_temppath; }
QString getP4SumTablePath(void) { return s_Settings_sumtablepath; }
QString getMapleExe(void)       { return s_Settings_mapleexe; }

void setP4TempPath(QString s)
{
    if (s_Settings_temppath != s) {
        s_Settings_temppath = s;
        s_Settings_changed = true;
    }
}

void setP4SumTablePath(QString s)
{
    if (s_Settings_sumtablepath != s) {
        s_Settings_sumtablepath = s;
        s_Settings_changed = true;
    }
}

void setMapleExe(QString s)
{
    if (s_Settings_mapleexe != s) {
        s_Settings_mapleexe = s;
        s_Settings_changed = true;
    }
}

QString getMathManipulator(void) { return s_Settings_mathmanipulator; }

int getMathPackage(void)
{
    return PACKAGE_MAPLE;
}

// -----------------------------------------------------------------------
//                      READ / SAVE SETTINGS
// -----------------------------------------------------------------------

// A stored Maple path is usable when it still points at something.  The
// setting keeps the quoting used on the command line, so strip that first; a
// bare command name is resolved through PATH at start-up and cannot be
// checked here, so it is accepted.
static bool storedMapleExeIsUsable(const QString &setting)
{
    QString path{setting.trimmed()};
    if (path.length() >= 2 && path.startsWith('"') && path.endsWith('"'))
        path = path.mid(1, path.length() - 2);
    if (path.isEmpty())
        return false;

    QFileInfo fi{path};
    if (fi.fileName() == path)
        return true;
    return fi.exists() && fi.isFile();
}

bool readP4Settings(void)
{
    QSettings *p4settings = new QSettings();

    s_Settings_changed = false;

    // Settings survive a version upgrade.  They used to be thrown away
    // whenever the stored /Version differed from the running one, which
    // discarded a Maple path the user had typed in by hand and made every new
    // release ask for it again -- and re-detection frequently fails, so the
    // answer was not even a good one.  Keep whatever is still usable and fill
    // in only what is missing or stale.
    QString storedVersion   = p4settings->value("/Version").toString();
    s_Settings_sumtablepath = p4settings->value("/SumtablePath").toString();
    s_Settings_temppath     = p4settings->value("/TempPath").toString();
    s_Settings_mapleexe     = p4settings->value("/MapleExe").toString();
    s_Settings_mathmanipulator = getDefaultMathManipulator();

    delete p4settings;
    p4settings = nullptr;

    // New version: the stored stamp has to be rewritten on exit.
    if (storedVersion != g_p4Version)
        s_Settings_changed = true;

    // The sumtables directory travels with the program, so a path left over
    // from an older install location has to be refreshed.
    if (s_Settings_sumtablepath.isEmpty() ||
        !QDir(s_Settings_sumtablepath).exists()) {
        s_Settings_sumtablepath = getDefaultP4SumTablePath();
        s_Settings_changed = true;
    }

    if (s_Settings_temppath.isEmpty() || !QDir(s_Settings_temppath).exists()) {
        s_Settings_temppath = getDefaultP4TempPath();
        s_Settings_changed = true;
    }

    if (storedMapleExeIsUsable(s_Settings_mapleexe))
        return true;

    // Nothing usable stored: fall back to detection and let the caller run the
    // first-run flow so the user can confirm what was found.
    s_Settings_mapleexe = getDefaultMapleInstallation();
    s_Settings_changed = true;
    return false;
}

void saveP4Settings(void)
{
    if (!s_Settings_changed)
        return;

    QSettings *p4settings = new QSettings();
    p4settings->setValue("/Version",      g_p4Version);
    p4settings->setValue("/BuildDate",    g_p4VersionDate);
    p4settings->setValue("/SumtablePath", getP4SumTablePath());
    p4settings->setValue("/TempPath",     getP4TempPath());
    p4settings->setValue("/MapleExe",     getMapleExe());
#ifndef Q_OS_WIN
    p4settings->setValue("/Math", getMathManipulator());
#endif
    delete p4settings;
}
