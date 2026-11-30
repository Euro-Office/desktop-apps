/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#ifndef ASSOCARGS_H
#define ASSOCARGS_H

#include <QPair>
#include <QString>
#include <QStringList>
#include <QVector>

// The --assoc command of projicons, which setup runs to make the app the
// default for the file types the user chose:
//
//   projicons --assoc ".docx:App.Docx;.pdf:App.Pdf;" [--no-default-apps]
//
// --no-default-apps: setup offers the Default apps settings itself, so
// projicons must not open them for protected types. Free of Windows APIs so
// it can be tested on any platform.
struct AssocArgs
{
    bool isAssoc = false;          // --assoc given
    bool openDefaultApps = true;   // no --no-default-apps
    QVector<QPair<QString, QString>> pairs; // extension, ProgId
};

inline AssocArgs ParseAssocArgs(const QStringList &args)
{
    AssocArgs result;
    const int assocIndex = args.indexOf("--assoc");
    if (assocIndex < 0)
        return result;

    result.isAssoc = true;
    result.openDefaultApps = !args.contains("--no-default-apps");

    const int listIndex = assocIndex + 1;
    if (listIndex >= args.size())
        return result;

    // "<ext>:<ProgId>" entries separated by ';', entries without ':' skipped
    for (const QString &entry : args.at(listIndex).split(';')) {
        const int colon = entry.indexOf(':');
        if (colon >= 0)
            result.pairs.append({entry.left(colon), entry.mid(colon + 1)});
    }
    return result;
}

#endif // ASSOCARGS_H
