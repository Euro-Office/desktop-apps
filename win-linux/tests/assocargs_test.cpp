/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include "../extras/projicons/src/assocargs.h"

// The --assoc command line of projicons (extras/projicons/src/assocargs.h),
// as setup (package/inno/_code.iss) runs it.

namespace {

QPair<QString, QString> Pair(const char *ext, const char *progId)
{
    return {QString(ext), QString(progId)};
}

} // namespace

TEST(AssocArgs, OtherCommandsAreNotAssoc)
{
    EXPECT_FALSE(ParseAssocArgs({}).isAssoc);
    EXPECT_FALSE(ParseAssocArgs({"--create-jump-list"}).isAssoc);
}

TEST(AssocArgs, ParsesExtensionsAndProgIds)
{
    const AssocArgs args = ParseAssocArgs({"--assoc", ".docx:App.Docx;.pdf:App.Pdf;"});
    EXPECT_TRUE(args.isAssoc);
    EXPECT_TRUE(args.openDefaultApps);
    ASSERT_EQ(args.pairs.size(), 2);
    EXPECT_EQ(args.pairs[0], Pair(".docx", "App.Docx"));
    EXPECT_EQ(args.pairs[1], Pair(".pdf", "App.Pdf"));
}

TEST(AssocArgs, TrailingSeparatorIsOptional)
{
    EXPECT_EQ(ParseAssocArgs({"--assoc", ".docx:App.Docx"}).pairs,
              ParseAssocArgs({"--assoc", ".docx:App.Docx;"}).pairs);
}

// Setup passes --no-default-apps after the list: it offers the Default apps
// settings itself, so projicons must not open them too.
TEST(AssocArgs, NoDefaultAppsAfterList)
{
    const AssocArgs args = ParseAssocArgs({"--assoc", ".docx:App.Docx", "--no-default-apps"});
    EXPECT_FALSE(args.openDefaultApps);
    ASSERT_EQ(args.pairs.size(), 1);
    EXPECT_EQ(args.pairs[0], Pair(".docx", "App.Docx"));
}

// The list follows --assoc wherever it is, not only as the first argument
TEST(AssocArgs, NoDefaultAppsBeforeAssoc)
{
    const AssocArgs args = ParseAssocArgs({"--no-default-apps", "--assoc", ".xlsx:App.Xlsx"});
    EXPECT_FALSE(args.openDefaultApps);
    ASSERT_EQ(args.pairs.size(), 1);
    EXPECT_EQ(args.pairs[0], Pair(".xlsx", "App.Xlsx"));
}

TEST(AssocArgs, MissingOrEmptyListGivesNoPairs)
{
    EXPECT_TRUE(ParseAssocArgs({"--assoc"}).pairs.isEmpty());
    EXPECT_TRUE(ParseAssocArgs({"--assoc", ""}).pairs.isEmpty());
    EXPECT_TRUE(ParseAssocArgs({"--assoc", "--no-default-apps"}).pairs.isEmpty());
}

TEST(AssocArgs, EntriesWithoutColonAreSkipped)
{
    const AssocArgs args = ParseAssocArgs({"--assoc", "junk;;.odt:App.Odt"});
    ASSERT_EQ(args.pairs.size(), 1);
    EXPECT_EQ(args.pairs[0], Pair(".odt", "App.Odt"));
}

// URL schemes are associated the same way; only the first ':' separates
TEST(AssocArgs, ProgIdKeepsFurtherColons)
{
    const AssocArgs args = ParseAssocArgs({"--assoc", "oo-office:App.Url:Handler"});
    ASSERT_EQ(args.pairs.size(), 1);
    EXPECT_EQ(args.pairs[0], Pair("oo-office", "App.Url:Handler"));
}
