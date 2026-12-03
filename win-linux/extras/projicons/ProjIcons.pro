# SPDX-FileCopyrightText: Euro-Office contributors
# Modified by Euro-Office contributors, see MODIFICATIONS.txt


DESTDIR = $$PWD
include(common.pri)

DEFINES += APP_ICON_PATH=\"./res/icons/desktopeditors.ico\"
DEFINES += APP_USER_MODEL_ID=\\\"EuroOffice.Documents.5\\\"
DEFINES += COPYRIGHT_YEAR=$${CURRENT_YEAR}
