%global majver 1

Name:          lingmo-theme
Version:       1.0.0
Release:       1%{?dist}
Summary:       Lingmo Desktop - Design Token System

License:       GPL-3.0-or-later
URL:           https://lingmo.org
Source0:       %{name}-%{version}.tar.gz

BuildRequires: cmake >= 3.21
BuildRequires: ninja-build
BuildRequires: qt6-qtbase-devel >= 6.5
BuildRequires: qt6-qtdeclarative-devel >= 6.5
BuildRequires: mesa-libGL-devel

%description
Lingmo Theme provides the design token system for the Lingmo Desktop
environment, including color palettes, typography, spacing, corner
radii, shadows, and animation specifications.

%package libs
Summary: Shared library for %{name}

%description libs
Shared library providing the Lingmo Theme design token system.

%package devel
Summary: Development files for %{name}
Requires: %{name}-libs%{?_isa} = %{version}-%{release}
Requires: qt6-qtbase-devel

%description devel
Development headers and CMake integration for Lingmo Theme.

%package qml
Summary: QML module for %{name}
Requires: %{name}-libs%{?_isa} = %{version}-%{release}

%description qml
QML module providing Lingmo Theme integration for QML applications.

%prep
%setup -q

%build
%cmake -G Ninja \
    -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DBUILD_TESTING=OFF
%cmake_build

%install
%cmake_install

%check
# Tests are run in CI

%files libs
%license LICENSE
%{_libdir}/libLingmoTheme.so.%{majver}*

%files devel
%{_includedir}/LingmoTheme/
%{_libdir}/libLingmoTheme.so
%{_libdir}/cmake/LingmoTheme/
%{_bindir}/lingmo-theme-validator
%{_datadir}/LingmoTheme/schemas/

%files qml
%{_libdir}/qt6/qml/LingmoTheme/
%{_datadir}/LingmoTheme/themes/

%changelog
* Wed Jul 08 2026 Lingmo OS Team <team@lingmo.org> - 1.0.0-1
- Initial release
