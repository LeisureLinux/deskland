#!/bin/sh
# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0
#
# Builds the Debian/Ubuntu package from a meson build directory: desklandd
# with its systemd service for headless multi-user sessions, deskland-server,
# deskland-agent and desklandctl.
#
#   sh packaging/make-deb.sh [BUILD_DIR] [OUTPUT_DIR]
#
# Needs dpkg-dev. The build directory is configured (or reconfigured) for
# /usr with /etc, so the package lands where Debian expects it.
set -eu

build=${1:-build-deb}
out=${2:-.}
source_dir=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
maintainer=${DEB_MAINTAINER:-'Maximilian Kenfenheuer <maximilian.kenfenheuer@ksol.it>'}

if [ -f "$build/build.ninja" ]; then
    meson configure "$build" --prefix=/usr --sysconfdir=/etc --buildtype=release >/dev/null
else
    meson setup "$build" "$source_dir" --prefix=/usr --sysconfdir=/etc --buildtype=release -Dwerror=true >/dev/null
fi
meson compile -C "$build"

version=$(meson introspect --projectinfo "$build" |
    python3 -c 'import json,sys; print(json.load(sys.stdin)["version"])')
# A snapshot build (ci/snapshot-version.sh) comes after the version it
# builds on and before the next: 0.0.1+r53.gcdaa096.
version=$version${DESKLAND_SNAPSHOT:++$DESKLAND_SNAPSHOT}
revision=${DEB_REVISION:-1}
arch=$(dpkg --print-architecture)
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT INT TERM

DESTDIR="$stage" meson install -C "$build" --quiet
# The daemon reads /etc/deskland/deskland.toml. meson installs the reference
# with every key and its default at usr/share/deskland/deskland.toml, and
# postinst copies it into /etc the first time: as a conffile it would change
# with every release that documents a new key, and dpkg then stops to ask --
# which on a non-interactive upgrade fails the whole package and leaves it
# unconfigured, with the new binaries in place and postinst never run.

# Only deskland's own files: a build with tests also installs Catch2's
# headers, library and pkg-config files from the subproject.
keep="usr/bin/deskland-agent usr/bin/deskland-server usr/bin/desklandctl usr/sbin/desklandd"
find "$stage/usr" -type f | while read -r file; do
    path=${file#"$stage/"}
    case " $keep " in
    *" $path "*) continue ;;
    esac
    case $path in
    usr/lib/systemd/* | usr/share/dbus-1/* | usr/share/polkit-1/* | usr/share/deskland/*) continue ;;
    # The PAM module that asks a client before somebody at the machine
    # takes the session back; it does nothing until a PAM service names it
    # (packaging/pam/).
    */security/pam_deskland.so) continue ;;
    # KWin reads these to grant screen casting when attaching to Plasma.
    usr/share/applications/org.deskland.*) continue ;;
    esac
    rm -f "$file"
done
find "$stage/usr" -type d -empty -delete

mkdir -p "$stage/DEBIAN"
# Dependencies from the libraries the binaries really link.
mkdir -p "$stage/debian"
printf 'Source: deskland\nMaintainer: %s\n' "$maintainer" > "$stage/debian/control"
binaries=$(find "$stage/usr" -type f -perm -u+x -exec sh -c 'file -b "$1" | grep -q ELF' _ {} \; -print)
depends=$(cd "$stage" && dpkg-shlibdeps -O --ignore-missing-info $binaries 2>/dev/null |
    sed -n 's/^shlibs:Depends=//p')
rm -rf "$stage/debian"
[ -n "$depends" ] || depends='libc6'

# /etc/deskland/deskland.toml is deliberately not here; see above.
find "$stage/etc" -type f | sed "s|^$stage||" > "$stage/DEBIAN/conffiles"
size=$(du -ks "$stage" | cut -f1)

cat > "$stage/DEBIAN/control" <<EOF
Package: deskland
Version: $version-$revision
Architecture: $arch
Maintainer: $maintainer
Section: net
Priority: optional
Homepage: https://github.com/mKenfenheuer/deskland
Installed-Size: $size
Depends: $depends
Recommends: xdg-desktop-portal, pipewire
Description: RDP server for Linux and Wayland, with headless multi-session
 deskland serves the Remote Desktop Protocol on Wayland desktops: NLA, the
 Graphics Pipeline with RemoteFX Progressive, ClearCodec and H.264 (VA-API,
 NVENC or OpenH264), clipboard, audio, multi-monitor, resizing, and touch.
 .
 The desklandd service gives each user their own headless desktop over one
 port: GNOME through GDM, or Plasma, sway, labwc and cage through deskland's
 own PAM and logind sessions. Users reconnect into the session they left.
 Configure it in /etc/deskland/deskland.toml and enrol users with desklandctl.
EOF

cat > "$stage/DEBIAN/postinst" <<'EOF'
#!/bin/sh
set -e
if [ "$1" = configure ]; then
    mkdir -p /var/lib/deskland
    chmod 0700 /var/lib/deskland
    # The administrator's file, created once and never touched again. The
    # reference with every key and its default stays in
    # /usr/share/deskland/deskland.toml.
    if [ ! -e /etc/deskland/deskland.toml ]; then
        mkdir -p /etc/deskland
        cp /usr/share/deskland/deskland.toml /etc/deskland/deskland.toml
        chmod 0644 /etc/deskland/deskland.toml
    fi
    if [ -d /run/systemd/system ]; then
        systemctl daemon-reload || true
        # The service is the point of the package: headless multi-user
        # sessions on port 3389. Enrol users with desklandctl.
        systemctl enable --now desklandd.service || true
        # An upgrade leaves the old daemon running beside the new agents on
        # disk, and the two speak the broker protocol to each other: restart
        # it so that both ends are this version. The sessions and their
        # clients survive it (docs/ROADMAP.md M7): desklandd writes its
        # session table, the agents keep their desktops and the network
        # processes keep the clients' connections, and the new desklandd
        # picks them up again.
        systemctl try-restart desklandd.service || true
    fi
fi
EOF

cat > "$stage/DEBIAN/prerm" <<'EOF'
#!/bin/sh
set -e
if [ "$1" = remove ] && [ -d /run/systemd/system ]; then
    systemctl stop desklandd.service || true
    systemctl disable desklandd.service || true
fi
EOF

cat > "$stage/DEBIAN/postrm" <<'EOF'
#!/bin/sh
set -e
[ ! -d /run/systemd/system ] || systemctl daemon-reload || true
# The certificate, the credential store and the sessions' state, and the
# configuration postinst created (dpkg does not track it as a conffile, so
# nothing else would remove it).
if [ "$1" = purge ]; then
    rm -rf /var/lib/deskland
    rm -f /etc/deskland/deskland.toml
    rmdir /etc/deskland 2>/dev/null || true
fi
EOF

chmod 0755 "$stage/DEBIAN/postinst" "$stage/DEBIAN/prerm" "$stage/DEBIAN/postrm"
mkdir -p "$out"
package="$out/deskland_${version}-${revision}_${arch}.deb"
dpkg-deb --root-owner-group --build "$stage" "$package" >/dev/null
echo "$package"
