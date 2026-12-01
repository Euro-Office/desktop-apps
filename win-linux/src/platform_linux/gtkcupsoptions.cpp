/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

// GTK before Qt: Qt's "signals" keyword breaks the GTK headers
#include <gtk/gtk.h>
#include "gtkcupsoptions.h"
#include <QPrinter>
#include <QPrintEngine>
#include <cstring>

// Qt's CUPS print engine takes extra job options through this property
// (PPK_CupsOptions in Qt's private qcups_p.h): a QStringList of name/value
// pairs, which it adds to the options of the job it submits.
#define PPK_CupsOptions QPrintEngine::PrintEnginePropertyKey(0xfe00)

static const char CUPS_PREFIX[] = "cups-";

static void collect_cups_option(const gchar *key, const gchar *value, gpointer user_data)
{
    if (!key || !value || !g_str_has_prefix(key, CUPS_PREFIX))
        return;
    // GTK's value for options left as they are
    if (strcmp(value, "gtk-ignore-value") == 0)
        return;
    const gchar *name = key + strlen(CUPS_PREFIX);
    if (*name == '\0')
        return;
    QStringList *options = static_cast<QStringList*>(user_data);
    *options << QString::fromUtf8(name) << QString::fromUtf8(value);
}

QStringList CupsOptionsFromGtkSettings(GtkPrintSettings *settings)
{
    QStringList options;
    if (settings)
        gtk_print_settings_foreach(settings, collect_cups_option, &options);
    return options;
}

void CupsOptionsToGtkSettings(const QStringList &options, GtkPrintSettings *settings)
{
    if (!settings)
        return;
    for (int i = 0; i + 1 < options.size(); i += 2) {
        const QByteArray key = QByteArray(CUPS_PREFIX) + options.at(i).toUtf8();
        gtk_print_settings_set(settings, key.constData(), options.at(i + 1).toUtf8().constData());
    }
}

void ApplyCupsOptions(QPrinter *printer, const QStringList &options)
{
    if (!printer || options.isEmpty() || printer->outputFormat() != QPrinter::NativeFormat)
        return;
    QPrintEngine *engine = printer->printEngine();
    if (!engine)
        return;
    // Keep options Qt or the app set already, override those chosen again
    QStringList merged = engine->property(PPK_CupsOptions).toStringList();
    for (int i = 0; i + 1 < options.size(); i += 2) {
        int found = -1;
        for (int j = 0; j + 1 < merged.size(); j += 2) {
            if (merged.at(j) == options.at(i)) {
                found = j;
                break;
            }
        }
        if (found < 0)
            merged << options.at(i) << options.at(i + 1);
        else
            merged[found + 1] = options.at(i + 1);
    }
    engine->setProperty(PPK_CupsOptions, merged);
}
