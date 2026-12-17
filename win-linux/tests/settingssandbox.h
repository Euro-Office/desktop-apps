/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#ifndef SETTINGSSANDBOX_H
#define SETTINGSSANDBOX_H

#include <QSettings>
#include <QTemporaryDir>
#include "defines.h"

// Points the app's QSettings (GET_REGISTRY_USER and GET_REGISTRY_SYSTEM) at
// empty files in a temporary directory, a new one on every call, so a test
// sees no settings but its own. On Windows the native format is the
// registry, which setPath() does not redirect: skip such tests there.
inline void sandboxSettings()
{
    static QTemporaryDir root;
    static int count = 0;
    const QString dir = root.path() + "/" + QString::number(++count);
    QSettings::setPath(QSettings::NativeFormat, QSettings::UserScope, dir + "/user");
    QSettings::setPath(QSettings::NativeFormat, QSettings::SystemScope, dir + "/system");
}

inline void setSetting(QSettings::Scope scope, const QString& key, const QVariant& value)
{
    QSettings(QSettings::NativeFormat, scope, REG_GROUP_KEY, REG_APP_NAME).setValue(key, value);
}

inline QVariant setting(QSettings::Scope scope, const QString& key)
{
    QSettings settings(QSettings::NativeFormat, scope, REG_GROUP_KEY, REG_APP_NAME);
    settings.setFallbacksEnabled(false);
    return settings.value(key);
}

#endif // SETTINGSSANDBOX_H
