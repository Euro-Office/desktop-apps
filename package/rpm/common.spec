Name: %{_package_name}
Version: %{_product_version}
Release: %{_build_number}
Summary: Desktop editors for text docs, spreadsheets, presentations, PDFs, and PDF forms.
License: AGPL-3.0-only AND CC-BY-SA-4.0
Group: Applications/Office
URL: %{_publisher_url}
Vendor: %{_publisher_name}
Packager: %{_publisher_name}%{?_support_mail: <%{_support_mail}>}
AutoReq: no
AutoProv: no
Provides: %{_package_opensource}
%if "%{_package_edition}" == "commercial"
Conflicts: %{_package_opensource}
Obsoletes: %{_package_opensource}
%else
Conflicts: %{_package_commercial}
Obsoletes: %{_package_commercial}
%endif
%if "%{_with_help}" == "1"
Suggests: %{_package_opensource}-help
%endif

%description
Open-source office suite pack that comprises all the tools you need to
work offline with documents, spreadsheets, presentations, PDFs, and PDF forms.

%if "%{_with_help}" == "1"
%package help
Summary: Offline help for %{_company_name} %{_product_name}
BuildArch: noarch
Requires: %{_package_opensource}
Enhances: %{_package_opensource}

%description help
This package contains offline help files.
%endif

%prep
rm -rf "%{buildroot}"

%build

%install
BUILD_DIR=../../../build
BIN_DIR=%{buildroot}%{_bindir}
DATA_DIR=%{buildroot}%{_datadir}
OPT_DIR=%{buildroot}/opt

mkdir -p %{buildroot}
cp -rt %{buildroot}/ $BUILD_DIR/main/*
echo "package = rpm" > $OPT_DIR/%{_desktopeditors_prefix}/converter/package.config
# Qt's prebuilt arm64 FFmpeg wants libbz2 by its Debian name, rpm distros call
# it libbz2.so.1. The launcher has this directory in LD_LIBRARY_PATH.
ln -s /usr/lib64/libbz2.so.1 $OPT_DIR/%{_desktopeditors_prefix}/libbz2.so.1.0

%if "%{_company_name}" == "euro-office"
ln -srf $BIN_DIR/%{_desktopeditors_exec} $BIN_DIR/desktopeditors
%else
ETC_DIR=%{buildroot}%{_sysconfdir}
mkdir -p $ETC_DIR/%{_package_name}
%endif
%if "%{_with_help}" == "1"
cp -rt %{buildroot}/ $BUILD_DIR/help/*
%endif

%clean
rm -rf "%{buildroot}"

%files
%attr(-, root, root) /opt/*
%attr(-, root, root) %{_datadir}/applications/*
%attr(-, root, root) %{_datadir}/doc/*
%attr(-, root, root) %{_datadir}/icons/*
%attr(-, root, root) %{_datadir}/licenses/*
%attr(755, root, root) %{_bindir}/%{_desktopeditors_exec}
%if "%{_with_help}" == "1"
%exclude /opt/%{_desktopeditors_prefix}/editors/web-apps/apps/*/main/resources/help
%endif
%if "%{_company_name}" == "euro-office"
%attr(-, root, root) %{_bindir}/desktopeditors
%else
#%attr(755, root, root) %{_bindir}/%{_imageviewer_exec}
#%attr(755, root, root) %{_bindir}/%{_videoplayer_exec}
%attr(755, root, root) %{_bindir}/%{_package_name}
%attr(777, root, root) %{_sysconfdir}/%{_package_name}
%endif

%if "%{_with_help}" == "1"
%files help
%defattr(-, root, root, -)
/opt/%{_desktopeditors_prefix}/editors/web-apps/apps/*/main/resources/help
%endif

%postun
rm -f /usr/share/mime/packages/onlyoffice-docxf.xml
rm -f /usr/share/mime/packages/onlyoffice-oform.xml

%changelog

%include ../build/main/usr/share/doc/%{_package_name}/ChangeLog
