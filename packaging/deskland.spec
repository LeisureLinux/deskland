# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0
#
# The RPM package: the same four binaries and the same system integration as
# the Debian one (packaging/make-deb.sh), for Fedora and openSUSE.
# packaging/make-rpm.sh builds it from a checkout; rpmbuild -ba with a
# tarball in SOURCES also works.

Name:           deskland
Version:        0.0.1
Release:        1%{?dist}
Summary:        RDP server for Linux and Wayland, with headless multi-session

License:        Apache-2.0
URL:            https://github.com/LeisureLinux/deskland
Source0:        %{name}-%{version}.tar.gz

BuildRequires:  meson >= 1.3.0
BuildRequires:  ninja-build
BuildRequires:  gcc-c++
BuildRequires:  pkgconfig
BuildRequires:  systemd-rpm-macros
# toml++ for desklandd's configuration. The meson wrap stands in where a
# distribution has no package, but an RPM build has no network: without this
# the build stops at "Automatic wrap-based subproject downloading is
# disabled", and only in a clean checkout -- a tree that has built locally
# already has the subproject unpacked and hides it.
BuildRequires:  pkgconfig(tomlplusplus)
BuildRequires:  pkgconfig(openssl)
BuildRequires:  pkgconfig(libsystemd)
BuildRequires:  pkgconfig(libei-1.0)
BuildRequires:  pkgconfig(libpipewire-0.3)
BuildRequires:  pkgconfig(gbm)
BuildRequires:  pkgconfig(egl)
BuildRequires:  pkgconfig(libva)
BuildRequires:  pkgconfig(wayland-client)
BuildRequires:  pkgconfig(xkbcommon)
BuildRequires:  wayland-protocols-devel
BuildRequires:  pam-devel
BuildRequires:  krb5-devel

Requires:       pam
Recommends:     xdg-desktop-portal
Recommends:     pipewire

%description
deskland serves the Remote Desktop Protocol on Wayland desktops: NLA, the
Graphics Pipeline with RemoteFX Progressive, ClearCodec and H.264 (VA-API,
NVENC or OpenH264), clipboard, audio, multi-monitor, resizing, and touch.

The desklandd service gives each user their own headless desktop over one
port: GNOME through GDM, or Plasma, sway, labwc and cage through deskland's
own PAM and logind sessions. Users reconnect into the session they left.
Configure it in /etc/deskland/deskland.toml and enrol users with desklandctl.

%prep
%autosetup

%build
# The package ships no tests, and a package build should not reach for a
# Catch2 wrap it may not be allowed to download: run `meson test` from the
# checkout instead (CONTRIBUTING.md). --werror is the build the packages
# are made from, as in packaging/make-deb.sh.
%meson -Dwerror=true -Dtests=disabled
%meson_build

%install
%meson_install
# The state directory desklandd keeps its certificate, its credential store
# and its session table in.
install -d -m 0700 %{buildroot}%{_sharedstatedir}/%{name}
install -d -m 0755 %{buildroot}%{_sysconfdir}/%{name}

%post
%systemd_post desklandd.service
if [ ! -e %{_sysconfdir}/%{name}/deskland.toml ]; then
    cp %{_datadir}/%{name}/deskland.toml %{_sysconfdir}/%{name}/deskland.toml
    chmod 0644 %{_sysconfdir}/%{name}/deskland.toml
fi
# The service is the point of the package: headless multi-user sessions on
# port 3389. Enrol users with desklandctl.
if [ $1 -eq 1 ] && [ -d /run/systemd/system ]; then
    systemctl enable --now desklandd.service >/dev/null 2>&1 || :
fi

%preun
%systemd_preun desklandd.service

%postun
# An upgrade leaves the old daemon running beside the new agents on disk,
# and the two speak the broker protocol to each other, so restart it. The
# sessions and their clients survive that (docs/ROADMAP.md M7): desklandd
# writes its session table, the agents keep their desktops and the network
# processes keep the clients' connections, and the new desklandd picks them
# up again.
%systemd_postun_with_restart desklandd.service
# /etc/deskland/deskland.toml and /var/lib/deskland (the certificate, the
# enrolled users and the session table) stay behind on erase. rpm has no
# purge to ask for them to go, and an administrator's settings and a
# server's identity are not ours to delete on the way out.

%files
%license LICENSE
%doc README.md
# meson installs the reference configuration here, and %%post copies it into
# /etc the first time. The same reasoning as the Debian package: under
# %%config it would change with every release that documents a new key, and
# the administrator's settings and the documentation of the defaults are
# better kept apart. It is not documentation, though -- an install with
# --nodocs would leave it out and %%post would have nothing to copy.
%{_datadir}/%{name}/deskland.toml
%dir %{_datadir}/%{name}
%{_bindir}/deskland-server
%{_bindir}/deskland-agent
%{_bindir}/desklandctl
%{_sbindir}/desklandd
%{_unitdir}/desklandd.service
%config(noreplace) %{_sysconfdir}/pam.d/deskland
%{_datadir}/dbus-1/system.d/org.deskland.Deskland1.conf
%{_datadir}/polkit-1/actions/org.deskland.Deskland1.policy
# One per program that attaches to a running Plasma session, so KWin can
# grant it screen casting: server and agent.
%{_datadir}/applications/org.deskland.*.desktop
%{_libdir}/security/pam_deskland.so
%dir %{_sysconfdir}/%{name}
%attr(0700,root,root) %dir %{_sharedstatedir}/%{name}

%changelog
* Sat Sep 19 2026 Maximilian Kenfenheuer <maximilian.kenfenheuer@ksol.it> - 0.0.1-1
- First package.
