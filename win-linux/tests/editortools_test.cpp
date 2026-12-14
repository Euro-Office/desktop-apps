/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <memory>
#include "ceditortools.h"
#include "components/ctabpanel.h"
#include "fakesdk.h"

// CEditorTools::createEditorPanel (src/ceditortools.cpp): the URL it keeps in
// the new panel's tab data. The fake SDK's external scheme is "euro-office".
// Unit test build only (SCOPE unit), as it uses fakesdk.h.

namespace {

std::unique_ptr<CTabPanel> createPanel(const std::wstring& url)
{
    FakeSdk::reset();
    return std::unique_ptr<CTabPanel>(CEditorTools::createEditorPanel(COpenOptions{url}));
}

} // namespace

TEST(EditorToolsCreatePanel, KeepsAPortalUrl)
{
    auto panel = createPanel(L"https://cloud.example.com/doc");

    ASSERT_NE(panel, nullptr);
    EXPECT_EQ(panel->data()->url(), L"https://cloud.example.com/doc");
}

TEST(EditorToolsCreatePanel, DropsAnOpenSchemeUrl)
{
    auto panel = createPanel(L"euro-office://open|https://cloud.example.com/doc");

    ASSERT_NE(panel, nullptr);
    EXPECT_EQ(FakeSdk::calls("CCefView::load"),
              std::vector<std::wstring>{L"euro-office://open|https://cloud.example.com/doc"});
    EXPECT_TRUE(panel->data()->url().empty());
}
