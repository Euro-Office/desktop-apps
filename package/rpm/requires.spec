# SPDX-FileCopyrightText: Euro-Office contributors
# Modified by Euro-Office contributors, see MODIFICATIONS.txt

%if "%{_package_edition}" == "full"
Requires: curl, libX11, xdg-utils, dejavu-sans-fonts, dejavu-sans-mono-fonts, dejavu-serif-fonts, liberation-mono-fonts, liberation-sans-fonts, liberation-serif-fonts
%else
Requires: curl, libX11, libXScrnSaver, atk, gtk3, libstdc++ >= 4.8.0, boost-filesystem, xcb-util-renderutil, xcb-util-image, xcb-util-wm, libxcb, xcb-util-keysyms, xcb-util-cursor, xdg-utils, libxkbcommon-x11, libnotify, libatomic, libglvnd-opengl, nss, libSM, dejavu-sans-fonts, dejavu-sans-mono-fonts, dejavu-serif-fonts, liberation-mono-fonts, liberation-narrow-fonts, liberation-sans-fonts, liberation-serif-fonts
# The GStreamer media plugin needs libgstplay (GStreamer 1.20+), which el8 lacks
Recommends: gstreamer1-plugins-bad-free-libs
%endif
