/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtk/gtk.h>
#include <gtest/gtest.h>
#include <QPrinter>
#include <QPrintEngine>
#include "../src/platform_linux/gtkcupsoptions.h"

// Driver options chosen in the GTK print dialog (src/platform_linux/gtkcupsoptions.h)

namespace {

struct Settings
{
    Settings() : s(gtk_print_settings_new()) {}
    ~Settings() { g_object_unref(s); }
    GtkPrintSettings *s;
};

} // namespace

TEST(GtkCupsOptions, TakesDriverOptionsOnly)
{
    Settings settings;
    gtk_print_settings_set(settings.s, "cups-MediaType", "Glossy");
    gtk_print_settings_set(settings.s, "cups-InputSlot", "Tray2");
    gtk_print_settings_set(settings.s, "cups-Resolution", "600dpi");
    // GTK's own settings and options left as they are
    gtk_print_settings_set(settings.s, GTK_PRINT_SETTINGS_MEDIA_TYPE, "photographic-glossy");
    gtk_print_settings_set(settings.s, "cups-OutputBin", "gtk-ignore-value");
    gtk_print_settings_set(settings.s, "cups-", "x");

    QStringList options = CupsOptionsFromGtkSettings(settings.s);
    ASSERT_EQ(options.size(), 6);
    QMap<QString, QString> map;
    for (int i = 0; i < options.size(); i += 2)
        map.insert(options[i], options[i + 1]);
    EXPECT_EQ(map.value("MediaType"), "Glossy");
    EXPECT_EQ(map.value("InputSlot"), "Tray2");
    EXPECT_EQ(map.value("Resolution"), "600dpi");
}

TEST(GtkCupsOptions, NoSettingsNoOptions)
{
    EXPECT_TRUE(CupsOptionsFromGtkSettings(nullptr).isEmpty());
    Settings settings;
    EXPECT_TRUE(CupsOptionsFromGtkSettings(settings.s).isEmpty());
}

TEST(GtkCupsOptions, RoundTripsThroughSettings)
{
    Settings settings;
    const QStringList options = {"MediaType", "Glossy", "InputSlot", "Tray2"};
    CupsOptionsToGtkSettings(options, settings.s);
    EXPECT_STREQ(gtk_print_settings_get(settings.s, "cups-MediaType"), "Glossy");
    EXPECT_STREQ(gtk_print_settings_get(settings.s, "cups-InputSlot"), "Tray2");
    QStringList back = CupsOptionsFromGtkSettings(settings.s);
    EXPECT_EQ(back.size(), 4);
    EXPECT_TRUE(back.contains("Glossy"));
}

TEST(GtkCupsOptions, LeavesPdfOutputAlone)
{
    QPrinter printer;
    printer.setOutputFormat(QPrinter::PdfFormat);
    ApplyCupsOptions(&printer, {"MediaType", "Glossy"});
    EXPECT_FALSE(printer.printEngine()->property(QPrintEngine::PrintEnginePropertyKey(0xfe00)).isValid());
}
