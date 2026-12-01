/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#ifndef GTKCUPSOPTIONS_H
#define GTKCUPSOPTIONS_H

#include <QStringList>

typedef struct _GtkPrintSettings GtkPrintSettings;
class QPrinter;

// Printer options chosen in the GTK print dialog that QPrinter has no setter
// for: paper type, paper source, resolution and other driver (PPD/IPP)
// options. GTK keeps them in the print settings as "cups-<option>" entries.

// The options as name/value pairs: {name1, value1, name2, value2, ...}
QStringList CupsOptionsFromGtkSettings(GtkPrintSettings *settings);

// Puts the options back into print settings, to preselect them in the dialog
void CupsOptionsToGtkSettings(const QStringList &options, GtkPrintSettings *settings);

// Hands the options to Qt's CUPS print engine, which sends them with the job.
// Does nothing when the printer prints to a file.
void ApplyCupsOptions(QPrinter *printer, const QStringList &options);

#endif // GTKCUPSOPTIONS_H
