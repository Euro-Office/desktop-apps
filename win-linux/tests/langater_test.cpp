/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <QJsonObject>
#include <QTranslator>
#include "clangater.h"

// Interface languages: the list the settings page offers and the
// translations compiled into the app's resources.

TEST(LangaterLanguages, OffersCroatian)
{
    const QJsonObject langs = CLangater::availableLangsToJson();
    ASSERT_TRUE(langs.contains("hr-HR"));
    EXPECT_EQ(langs["hr-HR"].toObject()["name"].toString(), "Hrvatska");
    EXPECT_EQ(langs["hr-HR"].toObject()["enname"].toString(), "Croatian");
    EXPECT_EQ(CLangater::getLangName("hr-HR"), "Hrvatska");
}

TEST(LangaterLanguages, CroatianTranslationIsCompiledIn)
{
    QTranslator translator;
    ASSERT_TRUE(translator.load(":/i18n/hr-HR.qm"));
    EXPECT_EQ(translator.translate("CMenu", "Close saved"), QString::fromUtf8("Zatvori spremljeno"));
    EXPECT_EQ(translator.translate("CFileDialogWrapper", "VSDX File"), QString::fromUtf8("Visio crtež"));
}
