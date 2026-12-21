# SPDX-FileCopyrightText: Euro-Office contributors
# Modified by Euro-Office contributors, see MODIFICATIONS.txt

PWD := $(shell pwd)

COMPANY_NAME ?= Euro-Office
PRODUCT_NAME ?= Desktop Editors
PRODUCT_NAME_SHORT ?= $(subst $(empty) $(empty),,$(PRODUCT_NAME))

COMPANY_NAME_LOW = $(shell echo $(COMPANY_NAME) | tr A-Z a-z | tr -s ' ' '-')
PRODUCT_NAME_LOW = $(shell echo $(PRODUCT_NAME_SHORT) | tr A-Z a-z)

PUBLISHER_NAME ?= Euro-Office
PUBLISHER_URL ?= https://github.com/Euro-Office/DesktopEditors
SUPPORT_URL ?= https://github.com/Euro-Office/DesktopEditors/issues
SUPPORT_MAIL ?=
SCHEME_HANDLER ?= oo-office

PRODUCT_VERSION ?= 0.0.0
BUILD_NUMBER ?= 0

BRANDING_DIR ?= .

# Offline help is still ONLYOFFICE-branded and disabled in the editors, so it
# is not packaged by default. WITH_HELP=1 builds the -help packages again.
WITH_HELP ?= 0

PACKAGE_NAME := $(COMPANY_NAME_LOW)-$(PRODUCT_NAME_LOW)
PACKAGE_OPENSOURCE := $(PACKAGE_NAME)
PACKAGE_COMMERCIAL := $(PACKAGE_NAME)-enterprise
PACKAGE_EDITION ?= opensource
ifeq ($(PACKAGE_EDITION), commercial)
PACKAGE_NAME := $(PACKAGE_COMMERCIAL)
endif
PACKAGE_VERSION := $(PRODUCT_VERSION)-$(BUILD_NUMBER)

UNAME_M ?= $(shell uname -m)
ifeq ($(UNAME_M),x86_64)
	RPM_ARCH = x86_64
	DEB_ARCH = amd64
	TAR_ARCH = x86_64
	PLATFORM = linux_64
endif
ifneq ($(filter aarch%,$(UNAME_M)),)
	RPM_ARCH = aarch64
	DEB_ARCH = arm64
	TAR_ARCH = aarch64
	PLATFORM = linux_arm64
endif

RPM_BUILD_DIR = rpm/build
RPM_SUSE_BUILD_DIR = rpm-suse/build

RPM_PACKAGE_DIR = $(RPM_BUILD_DIR)/RPMS/$(RPM_ARCH)
RPM_SUSE_PACKAGE_DIR = $(RPM_SUSE_BUILD_DIR)/RPMS/$(RPM_ARCH)

DEB = deb/$(PACKAGE_NAME)_$(PACKAGE_VERSION)$(DEB_RELEASE_SUFFIX)_$(DEB_ARCH).deb
RPM = $(RPM_PACKAGE_DIR)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)$(RPM_RELEASE_SUFFIX).$(RPM_ARCH).rpm
RPM_SUSE = $(RPM_SUSE_PACKAGE_DIR)/$(PACKAGE_NAME)-$(PACKAGE_VERSION)$(RPM_SUSE_RELEASE_SUFFIX).$(RPM_ARCH).rpm
TAR = tar/$(PACKAGE_NAME)-$(PACKAGE_VERSION)$(TAR_RELEASE_SUFFIX)-$(TAR_ARCH).tar.xz
TAR_HELP = tar/$(PACKAGE_NAME)-help-$(PACKAGE_VERSION)$(TAR_RELEASE_SUFFIX)-any.tar.xz

NEWS_RPM = build/main/usr/share/doc/$(PACKAGE_NAME)/NEWS
CHANGELOG_RPM = build/main/usr/share/doc/$(PACKAGE_NAME)/ChangeLog
CHANGELOG_DEB = deb/build/debian/changelog

DESKTOPEDITORS_PREFIX := $(COMPANY_NAME_LOW)/$(PRODUCT_NAME_LOW)
DESKTOPEDITORS_EXEC := $(PACKAGE_NAME)

BIN_FILES += build/main/usr/bin/$(DESKTOPEDITORS_EXEC)
DESKTOP_FILES += build/main/usr/share/applications/$(DESKTOPEDITORS_EXEC).desktop
LINUX_DEPS += $(BIN_FILES)
LINUX_DEPS += $(DESKTOP_FILES)
LINUX_DEPS += $(CHANGELOG_RPM)
LINUX_DEPS += $(patsubst $(BRANDING_DIR)/common/linux/icons-eo/%.png, \
	build/main/usr/share/icons/hicolor/%/apps/$(DESKTOPEDITORS_EXEC).png, \
	$(wildcard $(BRANDING_DIR)/common/linux/icons-eo/*.png))
LINUX_DEPS += build/main/usr/share/licenses/$(PACKAGE_NAME)/LICENSE
LINUX_DEPS += build/main/usr/share/licenses/$(PACKAGE_NAME)/3DPARTYLICENSE
LINUX_DEPS += build/main/usr/share/licenses/$(PACKAGE_NAME)/LICENSE-CC.txt
LINUX_DEPS += build/main/usr/share/licenses/$(PACKAGE_NAME)/NOTICE
LINUX_DEPS += build/main/usr/share/licenses/$(PACKAGE_NAME)/MODIFICATIONS.txt

DEB_DEPS += $(CHANGELOG_DEB)
DEB_DEPS += deb/build/debian/compat
DEB_DEPS += deb/build/debian/control
DEB_DEPS += deb/build/debian/copyright
DEB_DEPS += deb/build/debian/postrm
DEB_DEPS += deb/build/debian/rules
DEB_DEPS += deb/build/debian/source/format
DEB_DEPS += deb/build/debian/$(PACKAGE_NAME).dirs
DEB_DEPS += deb/build/debian/$(PACKAGE_NAME).install
DEB_DEPS += deb/build/debian/$(PACKAGE_NAME).links
ifeq ($(WITH_HELP), 1)
DEB_DEPS += deb/build/debian/$(PACKAGE_NAME)-help.install
endif
DEB_DEPS += deb/build/package.config

SOURCE_DIR := /build/package/out/$(PLATFORM)/$(COMPANY_NAME_LOW)

M4_PARAMS += -D M4_COMPANY_NAME='$(COMPANY_NAME)'
M4_PARAMS += -D M4_COMPANY_NAME_LOW='$(COMPANY_NAME_LOW)'
M4_PARAMS += -D M4_PRODUCT_NAME='$(PRODUCT_NAME)'
M4_PARAMS += -D M4_PUBLISHER_NAME='$(PUBLISHER_NAME)'
M4_PARAMS += -D M4_PUBLISHER_URL='$(PUBLISHER_URL)'
M4_PARAMS += -D M4_SUPPORT_MAIL='$(SUPPORT_MAIL)'
M4_PARAMS += -D M4_SUPPORT_URL='$(SUPPORT_URL)'
M4_PARAMS += -D M4_PACKAGE_NAME='$(PACKAGE_NAME)'
M4_PARAMS += -D M4_PACKAGE_OPENSOURCE='$(PACKAGE_OPENSOURCE)'
M4_PARAMS += -D M4_PACKAGE_COMMERCIAL='$(PACKAGE_COMMERCIAL)'
M4_PARAMS += -D M4_PACKAGE_EDITION='$(PACKAGE_EDITION)'
M4_PARAMS += -D M4_DESKTOPEDITORS_PREFIX='$(DESKTOPEDITORS_PREFIX)'
M4_PARAMS += -D M4_DESKTOPEDITORS_EXEC='$(DESKTOPEDITORS_EXEC)'
M4_PARAMS += -D M4_SCHEME_HANDLER='$(SCHEME_HANDLER)'
M4_PARAMS += -D M4_DEB_ARCH='$(DEB_ARCH)'
M4_PARAMS += -D M4_WITH_HELP='$(WITH_HELP)'
CURRENT_YEAR := $(shell date +"%Y")
M4_PARAMS += -D M4_CURRENT_YEAR=$(CURRENT_YEAR)
M4_PARAMS += -D M4_CONTRIBUTORS_YEARS=2025-$(CURRENT_YEAR)

M4_DEB_PARAMS = $(M4_PARAMS)
M4_DEB_PARAMS += -D M4_PACKAGE_VERSION='$(PACKAGE_VERSION)$(DEB_RELEASE_SUFFIX)'

XZ_OPT ?= -9 -T$(shell nproc)
RPMBUILD_BINARY_PAYLOAD ?= w9T$(shell nproc).xzdio

RPM_PARAMS += --define '_company_name $(COMPANY_NAME)'
RPM_PARAMS += --define '_product_name $(PRODUCT_NAME)'
RPM_PARAMS += --define '_publisher_name $(PUBLISHER_NAME)'
RPM_PARAMS += --define '_publisher_url $(PUBLISHER_URL)'
ifneq ($(SUPPORT_MAIL),)
RPM_PARAMS += --define '_support_mail $(SUPPORT_MAIL)'
endif
RPM_PARAMS += --define '_package_name $(PACKAGE_NAME)'
RPM_PARAMS += --define '_package_opensource $(PACKAGE_OPENSOURCE)'
RPM_PARAMS += --define '_package_commercial $(PACKAGE_COMMERCIAL)'
RPM_PARAMS += --define '_package_edition $(PACKAGE_EDITION)'
RPM_PARAMS += --define '_product_version $(PRODUCT_VERSION)'
RPM_PARAMS += --define '_desktopeditors_prefix $(DESKTOPEDITORS_PREFIX)'
RPM_PARAMS += --define '_desktopeditors_exec $(DESKTOPEDITORS_EXEC)'
RPM_PARAMS += --define '_scheme_handler $(SCHEME_HANDLER)'
RPM_PARAMS += --define '_with_help $(WITH_HELP)'
RPM_PARAMS += --define '_binary_payload $(RPMBUILD_BINARY_PAYLOAD)'
ifeq ($(shell rpm --eval %_arch):$(RPM_ARCH),x86_64:aarch64)
	RPM_PARAMS += --define '__strip /usr/bin/aarch64-linux-gnu-strip'
endif

CHANGES_DIR := $(BRANDING_DIR)/common/changelog
CHANGES_HTML := changes.html
CHANGES_VERSIONS := $(shell echo $(PRODUCT_VERSION); { ls -1 $(CHANGES_DIR) \
	| grep -E '^[0-9]+' | grep -v $(PRODUCT_VERSION) | sort -Vur; })

HELP_GLOB := opt/$(DESKTOPEDITORS_PREFIX)/editors/web-apps/apps/*/main/resources/help

-include $(BRANDING_DIR)/branding.mk

all : deb rpm rpm-suse tar
deb : $(DEB)
rpm : $(RPM)
rpm-suse : $(RPM_SUSE)
tar : $(TAR)
ifeq ($(WITH_HELP), 1)
tar : $(TAR_HELP)
endif

clean :
	rm -rf \
		build \
		deb*/build \
		deb*/*.buildinfo \
		deb*/*.changes \
		deb*/*.ddeb \
		deb*/*.deb \
		rpm*/build \
		rpm*/$(PACKAGE_NAME).spec \
		tar \
		$(CHANGES_DIR)/*/changes_??? \
		$(CHANGES_DIR)/*/news_???

build : $(LINUX_DEPS)
	mkdir -p $@/main/opt/$(DESKTOPEDITORS_PREFIX)
	cp -rft $@/main/opt/$(DESKTOPEDITORS_PREFIX) $(SOURCE_DIR)/desktopeditors/*
	chmod 755 $@/main/opt/$(DESKTOPEDITORS_PREFIX)/DesktopEditors
	chmod -R u+rwX,go+rX,go-w $@/main/opt/$(DESKTOPEDITORS_PREFIX)
	install -m 644 -D $(SOURCE_DIR)/desktopeditors/LICENSES.chromium.html $@/main/usr/share/licenses/$(PACKAGE_NAME)/LICENSES.chromium.html

ifeq ($(PACKAGE_EDITION), commercial)
	cp -f $(BRANDING_DIR)/common/license/$(PACKAGE_EDITION)/LICENSE.txt \
		$@/main/opt/$(DESKTOPEDITORS_PREFIX)/EULA.txt
endif

ifeq ($(WITH_HELP), 1)
	cd $@; \
	for path in main/$(HELP_GLOB); do \
		path_new=$$(echo $$path | sed 's|^main/|help/|'); \
		mkdir -p $$path_new; \
		mv -fT $$path $$path_new; \
	done
else
	rm -rf $@/main/$(HELP_GLOB)
endif

ifdef MEDIAVIEWER_PREFIX
	mkdir -p $@/main/opt/$(MEDIAVIEWER_PREFIX)
	cp -rft $@/main/opt/$(MEDIAVIEWER_PREFIX) $(SOURCE_DIR)/mediaviewer/*
	chmod 755 $@/main/opt/$(MEDIAVIEWER_PREFIX)/ImageViewer
	chmod 755 $@/main/opt/$(MEDIAVIEWER_PREFIX)/VideoPlayer
endif

$(RPM) : build rpm/$(PACKAGE_NAME).spec
	cd rpm && rpmbuild -bb \
		--define "_topdir $(PWD)/$(RPM_BUILD_DIR)" \
		--define "_build_number $(BUILD_NUMBER)$(RPM_RELEASE_SUFFIX)" \
		--define "_package_arch $(RPM_ARCH)" \
		--target $(RPM_ARCH) \
		$(RPM_PARAMS) \
		$(PACKAGE_NAME).spec

build/main/usr/share/icons/hicolor/%/apps/$(DESKTOPEDITORS_EXEC).png : $(BRANDING_DIR)/common/linux/icons-eo/%.png
	install -m 644 -D $< $@

LICENSE_FILE = $(BRANDING_DIR)/common/license/$(PACKAGE_EDITION)/LICENSE.txt
CC_LICENSE_FILE = common/license/opensource/LICENSE-CC.txt
build/main/usr/share/licenses/$(PACKAGE_NAME)/LICENSE : $(LICENSE_FILE)
build/main/usr/share/licenses/$(PACKAGE_NAME)/LICENSE-CC.txt : $(CC_LICENSE_FILE)

# Records of the repos whose code the desktop bundle ships, in the
# DesktopEditors checkout layout (SOURCE_ROOT is the superrepo root).
SOURCE_ROOT ?= ../..
MODIFICATIONS_PARTS ?= $(foreach repo,core sdkjs web-apps sdkjs-forms desktop-sdk desktop-apps,$(SOURCE_ROOT)/$(repo)/MODIFICATIONS.txt) $(SOURCE_ROOT)/MODIFICATIONS.txt
# NOTICES_DIR: the licence files, NOTICE and MODIFICATIONS.txt for the
# Windows and macOS payload.
NOTICES_DIR ?= build/notices
NOTICE_DIRS = build/main/usr/share/licenses/$(PACKAGE_NAME) $(NOTICES_DIR)

notices : $(addprefix $(NOTICES_DIR)/,LICENSE LICENSE-CC.txt 3DPARTYLICENSE NOTICE MODIFICATIONS.txt)

$(NOTICES_DIR)/LICENSE : $(LICENSE_FILE)
$(NOTICES_DIR)/LICENSE-CC.txt : $(CC_LICENSE_FILE)
$(NOTICES_DIR)/LICENSE $(NOTICES_DIR)/LICENSE-CC.txt :
	mkdir -p $(@D) && cp $< $@

# The desktop list, then core's list and the licence texts it ships.
$(addsuffix /3DPARTYLICENSE,$(NOTICE_DIRS)) : $(BRANDING_DIR)/common/license/3dparty/3DPARTYLICENSE $(SOURCE_ROOT)/core/3DPARTY.md $(SOURCE_ROOT)/core/LICENSES
	mkdir -p $(@D) && { cat $<; for f in $(SOURCE_ROOT)/core/3DPARTY.md $(SOURCE_ROOT)/core/LICENSES/*; do \
		printf '\n\n%s\n\n' "$${f#$(SOURCE_ROOT)/}" && cat "$$f" || exit 1; done; } > $@.tmp && mv $@.tmp $@

# The CEF build core pins, e.g. 156.0.15+gcf671c0+chromium-156.0.8078.80
CEF_PIN_FILE = $(SOURCE_ROOT)/core/Common/3dParty/cef/nc-build.py
CEF_VERSION = $(shell sed -n 's/^cef_version = "\(.*+chromium-.*\)"$$/\1/p' $(CEF_PIN_FILE))
# The Qt and FFmpeg versions core pins and builds from source for Linux and
# Windows, e.g. 6.12.0 and 9.0.1 (macOS doesn't use Qt)
QT_PIN_FILE = $(SOURCE_ROOT)/core/Common/3dParty/qt/nc-build.py
QT_VERSION = $(shell sed -n 's/^qt_version = "\([0-9][0-9.]*\)"$$/\1/p' $(QT_PIN_FILE))
FFMPEG_VERSION = $(shell sed -n 's/^ffmpeg_version = "\([0-9][0-9.]*\)"$$/\1/p' $(QT_PIN_FILE))
# The commits of this build, product repo first, e.g.
# "DesktopEditors=<sha> core=<sha> ...". Without them NOTICE names the org.
SOURCE_COMMITS = $(subst =, ,$(BUILD_COMMITS))
$(addsuffix /NOTICE,$(NOTICE_DIRS)) : NOTICE.m4 $(CEF_PIN_FILE) $(QT_PIN_FILE)
	test -n '$(CEF_VERSION)' || { echo 'no cef_version in $(CEF_PIN_FILE)' >&2; exit 1; }
	test -n '$(QT_VERSION)' || { echo 'no qt_version in $(QT_PIN_FILE)' >&2; exit 1; }
	test -n '$(FFMPEG_VERSION)' || { echo 'no ffmpeg_version in $(QT_PIN_FILE)' >&2; exit 1; }
	mkdir -p $(@D) && m4 $(M4_PARAMS) \
		-D M4_QT_VERSION='$(QT_VERSION)' \
		-D M4_FFMPEG_VERSION='$(FFMPEG_VERSION)' \
		-D M4_CEF_VERSION='$(firstword $(subst +chromium-, ,$(CEF_VERSION)))' \
		-D M4_CHROMIUM_VERSION='$(lastword $(subst +chromium-, ,$(CEF_VERSION)))' \
		-D M4_PACKAGE_VERSION='$(PACKAGE_VERSION)' \
		-D M4_SOURCE_REPO='$(word 1,$(SOURCE_COMMITS))' \
		-D M4_SOURCE_COMMIT='$(word 2,$(SOURCE_COMMITS))' \
		-D M4_COMPONENT_COMMITS="$$(printf '%s %s\n' $(wordlist 3,$(words $(SOURCE_COMMITS)),$(SOURCE_COMMITS)))" \
		$< > $@

$(addsuffix /MODIFICATIONS.txt,$(NOTICE_DIRS)) : combine-modifications.sh $(MODIFICATIONS_PARTS)
	mkdir -p $(@D) && ./combine-modifications.sh $(MODIFICATIONS_PARTS) > $@.tmp && mv $@.tmp $@

build/main/usr/share/licenses/% :
	install -m 644 -D $< $@

deb/build/debian/% : deb/template/%
	mkdir -pv $(@D) && cp -fv $< $@

deb/build/debian/copyright : deb/template/copyright.m4 $(LICENSE_FILE) $(CC_LICENSE_FILE)
	mkdir -pv $(@D) && m4 $(M4_DEB_PARAMS) $< > $@
	awk -v MAIN_LICENSE="$(LICENSE_FILE)" -v CC_LICENSE="$(CC_LICENSE_FILE)" '\
		/^License: CC-BY-SA-4.0$$/ { print; while ((getline l < CC_LICENSE)   > 0) print (l == "" ? " ." : " " l); next }\
		/^License: AGPL-3.0-only$$/ { print; while ((getline l < MAIN_LICENSE) > 0) print (l == "" ? " ." : " " l); next }\
		                           { print }' $@ > $@.tmp && mv $@.tmp $@

deb/build/debian/% : deb/template/%.m4
	mkdir -pv $(@D) && m4 $(M4_DEB_PARAMS) $< > $@

$(CHANGELOG_DEB) :
	mkdir -pv $(@D)
	for v in $(CHANGES_VERSIONS); do \
		if [ -f $(CHANGES_DIR)/$$v/$(CHANGES_HTML) ]; then \
			date=$$(sed -n $(CHANGES_DIR)/$$v/$(CHANGES_HTML) \
				-e 's/{{DATE}}/'$$(date -I)'/' \
				-e 's/.*<span class="releasedate"> - \(.*\)<\/span>.*/\1/p' \
				| date -R -f -); \
		else \
			date=$$(date -R); \
		fi; \
		echo "VERSION: $$v; DATE: $$date"; \
		mkdir -pv $(CHANGES_DIR)/$$v; \
		if [ -f $(CHANGES_DIR)/$$v/$(CHANGES_HTML) ]; then \
			sed $(CHANGES_DIR)/$$v/$(CHANGES_HTML) \
				-e '/DOCTYPE/,/div class/d' \
				-e '/div class/,/html/d' \
				-e '/<h1>/d' \
				-e '/<ul>/d' \
				-e '/<\/ul>/d' \
				-e 's/<\/li>//g' \
				-e 's/<\/h4>/:/g' \
				-e 's/<\/h2>/ ]/g' \
				-e 's/<code>//g' \
				-e 's/<\/code>//g' \
				-e 's/ \{,\}<li>/    - /g' \
				-e 's/ \{,\}<h4>/  * /g' \
				-e 's/ \{,\}<h2>/\n  [ /g' \
				-e '/^$$/d' \
				| sed '1{/^$$/d}' \
				> $(CHANGES_DIR)/$$v/changes_deb; \
		else \
			echo "  * $(PRODUCT_VERSION)" > $(CHANGES_DIR)/$$v/changes_deb; \
		fi; \
		if [ $$v = $(PRODUCT_VERSION) ]; then \
			m4 $(M4_DEB_PARAMS) -D M4_DATE="$$date" \
				deb/template/changelog.m4 \
				| sed '2r '$(CHANGES_DIR)/$$v/changes_deb >> $@; \
		else \
			m4 $(M4_DEB_PARAMS) -D M4_PACKAGE_VERSION=$$v -D M4_DATE="$$date" \
				deb/template/changelog.m4 \
				| sed '2r '$(CHANGES_DIR)/$$v/changes_deb >> $@; \
		fi; \
	done

$(NEWS_RPM) :
	mkdir -pv $(@D)
	for v in $(CHANGES_VERSIONS); do \
		if [ -f $(CHANGES_DIR)/$$v/$(CHANGES_HTML) ]; then \
			date=$$(sed -n $(CHANGES_DIR)/$$v/$(CHANGES_HTML) \
				-e 's/{{DATE}}/'$$(date -I)'/' \
				-e 's/.*<span class="releasedate"> - \(.*\)<\/span>.*/\1/p' \
				| date -I -f -); \
		else \
			date=$$(date -I); \
		fi; \
		echo "VERSION: $$v; DATE: $$date"; \
		mkdir -pv $(CHANGES_DIR)/$$v; \
		if [ -f $(CHANGES_DIR)/$$v/$(CHANGES_HTML) ]; then \
			sed $(CHANGES_DIR)/$$v/$(CHANGES_HTML) \
				-e '/DOCTYPE/,/div class/d' \
				-e '/div class/,/html/d' \
				-e 's/<\/li>//g' \
				-e 's/<\/h4>/:/g' \
				-e 's/<\/h2>//g' \
				-e 's/<code>//g' \
				-e 's/<\/code>//g' \
				-e 's/ \{,\}<li>/  - /g' \
				-e 's/ \{,\}<h4>/- /g' \
				-e 's/ \{,\}<h2>//g' \
				-e '/<ul>/d' \
				-e '/<\/ul>/d' \
				-e '/<h1>/d' \
				-e '/^$$/d' \
				> $(CHANGES_DIR)/$$v/news_rpm; \
		else \
			echo "$(PRODUCT_VERSION)" > $(CHANGES_DIR)/$$v/news_rpm; \
		fi; \
		m4 $(M4_PARAMS) -D M4_VERSION=$$v -D M4_DATE_SHORT="$$date" \
			common/linux/NEWS.m4 \
			| sed '2r '$(CHANGES_DIR)/$$v/news_rpm >> $@; \
	done

$(CHANGELOG_RPM) : $(NEWS_RPM)
	mkdir -pv $(@D)
	for v in $(CHANGES_VERSIONS); do \
		if [ -f $(CHANGES_DIR)/$$v/$(CHANGES_HTML) ]; then \
			date=$$(sed -n $(CHANGES_DIR)/$$v/$(CHANGES_HTML) \
				-e 's/{{DATE}}/'$$(date -I)'/' \
				-e 's/.*<span class="releasedate"> - \(.*\)<\/span>.*/\1/p' \
				| date +'%a %b %d %Y' -f -); \
		else \
			date=$$(date +'%a %b %d %Y'); \
		fi; \
		echo "VERSION: $$v; DATE: $$date"; \
		sed $(CHANGES_DIR)/$$v/news_rpm \
			-e 's/^    - /      - /' \
			-e 's/^  - /    - /' \
			-e 's/^- /  - /' \
			-e 's/^[^ *]/- &/' \
			> $(CHANGES_DIR)/$$v/changes_rpm; \
		m4 $(M4_PARAMS) -D M4_VERSION=$$v -D M4_DATE="$$date" \
			common/linux/ChangeLog.m4 \
			| sed '1r '$(CHANGES_DIR)/$$v/changes_rpm >> $@; \
	done

deb/build/debian/$(PACKAGE_NAME).% : deb/template/package.%.m4
	mkdir -pv $(@D) && m4 $(M4_DEB_PARAMS) $< > $@

deb/build/debian/$(PACKAGE_NAME)-help.% : deb/template/package-help.%.m4
	mkdir -pv $(@D) && m4 $(M4_DEB_PARAMS) $< > $@

deb/build/package.config :
	mkdir -p $(@D) && echo "package = deb" > $@

$(DEB) : build $(DEB_DEPS)
	+cd deb/build && dpkg-buildpackage -b -uc -us -a$(DEB_ARCH)

$(RPM_SUSE) : build rpm-suse/$(PACKAGE_NAME).spec
	cd rpm-suse && rpmbuild -bb \
		--define "_topdir $(PWD)/$(RPM_SUSE_BUILD_DIR)" \
		--define "_build_number $(BUILD_NUMBER)$(RPM_SUSE_RELEASE_SUFFIX)" \
		--define "_package_arch $(RPM_ARCH)" \
		--target $(RPM_ARCH) \
		$(RPM_PARAMS) \
		$(PACKAGE_NAME).spec

$(TAR) : build
	mkdir -p tar
	XZ_OPT="$(XZ_OPT)" tar --create --xz \
		--owner=root --group=root \
		--directory=build/main --file=$@ \
		$(patsubst build/main/%,%,$(wildcard build/main/*))

$(TAR_HELP) : build
	mkdir -p tar
	XZ_OPT="$(XZ_OPT)" tar --create --xz \
		--owner=root --group=root \
		--directory=build/help --file=$@ \
		$(patsubst build/help/%,%,$(wildcard build/help/*))

build/main/usr/bin/$(DESKTOPEDITORS_EXEC) : common/linux/desktopeditors.sh.m4
build/main/usr/share/applications/$(DESKTOPEDITORS_EXEC).desktop : common/linux/desktopeditors.desktop.m4

$(BIN_FILES) :
	mkdir -p $(@D) && m4 -I "$(BRANDING_DIR)/common/linux" $(M4_PARAMS) $< > $@
	chmod 755 $@

$(DESKTOP_FILES) :
	mkdir -p $(@D) && m4 -I "$(BRANDING_DIR)/common/linux" $(M4_PARAMS) $< > $@

% : %.m4
	m4 $(M4_PARAMS)	$< > $@

%/$(PACKAGE_NAME).spec : %/package.spec 
	cp $< $@

.PHONY : all clean deb rpm rpm-suse tar notices
