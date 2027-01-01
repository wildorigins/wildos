#!/bin/bash
# Our Office (LibreOffice with our patches) against the new Qt, as build.sh makes it.
set -euo pipefail
v=4:26.8.3.1-0+deb13u1; s=+wildos24+qt612; profiles="nocheck nodoc noinsttest"
export DEBIAN_FRONTEND=noninteractive LC_ALL=C.UTF-8 HOME=/work PATH=/usr/lib/ccache:$PATH CCACHE_DIR=/ccache/libreoffice CCACHE_BASEDIR=/work CCACHE_MAXSIZE=40G CCACHE_COMPILERCHECK=content
echo 'APT::Sandbox::User "root";' > /etc/apt/apt.conf.d/99root; echo "deb [trusted=yes] file:/q/deb/repo ./" > /etc/apt/sources.list.d/00local.list
printf 'deb-src http://deb.debian.org/debian trixie main\ndeb-src http://deb.debian.org/debian-security trixie-security main\n' > /etc/apt/sources.list.d/src.list
apt-get update -qq 2>/dev/null; apt-get install -y -qq --no-install-recommends ccache dpkg-dev devscripts >/dev/null
apt-get build-dep -y -qq -P "${profiles// /,}" "libreoffice=$v" >/dev/null
dpkg-query -W -f '${source:Package} ${Package} ${Version}\n' | grep -E '^qt6-' | grep -vE ' 6\.(12\.1|140)' && { echo "office would mix old and new Qt"; exit 9; }
mkdir -p /work/lo-src; cd /work/lo-src
if ! ls -d libreoffice-*/debian/.ours >/dev/null 2>&1; then
    apt-get source -qq "libreoffice=$v" >/dev/null; cd libreoffice-*/
    for p in /src/build/patches/libreoffice/*.patch; do cp "$p" debian/patches/; basename "$p" >> debian/patches/series; done
    { printf 'libreoffice (%s%s) trixie; urgency=medium\n\n  * Rebuilt for Qt 6.12.\n\n -- Wild OS Developers <dev@wildos.io>  %s\n\n' "$v" "$s" "$(date -R)"; cat debian/changelog; } > c; mv c debian/changelog; touch debian/.ours
else cd libreoffice-*/; fi
ccache -z >/dev/null
DEB_BUILD_PROFILES="$profiles" DEB_BUILD_OPTIONS="nocheck nodoc noautodbgsym parallel=$J" dpkg-buildpackage -us -uc -B -R'debian/rules BUILD_NOGUI_PACKAGES=n'
ccache -s | head -8
mkdir -p /q/deb/out/libreoffice; cp /work/lo-src/*.deb /q/deb/out/libreoffice/
flock /q/deb/repo.lock bash -c "cp /work/lo-src/*.deb /q/deb/repo/; cd /q/deb/repo && dpkg-scanpackages -m . > P 2>/dev/null && mv P Packages"
chown -R $U:$U /q/deb/out/libreoffice; echo "libreoffice BUILT"
