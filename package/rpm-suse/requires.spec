# SPDX-FileCopyrightText: Euro-Office contributors
# Modified by Euro-Office contributors, see MODIFICATIONS.txt

%if "%{_package_edition}" == "full"
Requires: curl, libX11-6, xdg-utils, dejavu-fonts, liberation-fonts
%else
Requires: curl, libX11-6, libatk-1_0-0, libgtk-3-0, libstdc++6, xdg-utils, libxcb-util1, libxcb-cursor0, libxkbcommon-x11-0, dejavu-fonts, liberation-fonts
%endif
