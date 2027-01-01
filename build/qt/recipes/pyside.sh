#!/bin/bash
# Inside the packaging image, as root: Qt for Python has to be the same version as Qt.
set -euo pipefail
V=6.12.1; R=${R:-0+wildos1}; export DEBIAN_FRONTEND=noninteractive LC_ALL=C.UTF-8 HOME=/q CCACHE_DIR=/q/ccache CCACHE_UMASK=000 PATH=/usr/lib/ccache:$PATH
echo 'APT::Sandbox::User "root";' > /etc/apt/apt.conf.d/99root; echo "deb [trusted=yes] file:/q/deb/repo ./" > /etc/apt/sources.list.d/00local.list; apt-get update -qq 2>/dev/null
s=/w/pyside6-$V
if [ ! -d $s ]; then
 mkdir $s; tar xf /q/deb/tar/pyside6-v$V.tar -C $s --strip-components=1; tar -C $s -xJf /q/deb/pk/pyside6/debian.tar.xz; cd $s
 for f in debian/*-6.11.*; do mv $f ${f/-6.11./-6.12.}; done
 grep -rl '6\.11' debian --include='*' | grep -v changelog | xargs sed -i 's/6\.11/6.12/g'
 # dpkg-source leaves Debian's patches out here, and without them the install looks in the wrong folder.
 for p in $(grep -v '^#' debian/patches/series); do patch -p1 --no-backup-if-mismatch < debian/patches/$p; done; : > debian/patches/series
 # 6.12 puts the headers in one include folder, and has two modules Debian's packaging doesn't know yet.
 sed -i 's#install/PySide6/include/#install/include/PySide6/#' debian/libpyside6-dev.install; sed -i 's#install/shiboken6/include/#install/include/shiboken6/#' debian/libshiboken6-dev.install
 sed 's/QtQml\b/QtQmlFeatures/g' debian/python3-pyside6.qtqml.install > c; cat c >> debian/python3-pyside6.qtqml.install
 sed 's/QtQuickControls2\b/QtLabsStyleKit/g' debian/python3-pyside6.qtquickcontrols2.install > c; cat c >> debian/python3-pyside6.qtquickcontrols2.install
 # Copies of Debian's own FFmpeg libraries, which the system already has.
 printf '\nusr/lib/python3*/dist-packages/PySide6/Qt/lib/libav*\nusr/lib/python3*/dist-packages/PySide6/Qt/lib/libsw*\n' >> debian/not-installed
 grep -q deb_system sources/shiboken6/cmake/ShibokenHelpers.cmake
 { printf 'pyside6 (%s-%s) trixie; urgency=medium\n\n  * Qt for Python %s for Wild OS.\n\n -- Wild OS Developers <dev@wildos.io>  %s\n\n' $V $R $V "$(date -R)"; cat debian/changelog; } > c; mv c debian/changelog
fi
cd $s; [ -n "${NC:-}" ] || tar -C /w --exclude=debian -cf - pyside6-$V | xz -T0 -0 > /w/pyside6_$V.orig.tar.xz
apt-get build-dep -y -qq --no-install-recommends -Pnodoc,nocheck ./ >/dev/null
DEB_BUILD_OPTIONS="nocheck nodoc noautodbgsym parallel=${J:-5}" DEB_BUILD_PROFILES="nodoc nocheck" DPKG_GENSYMBOLS_CHECK_LEVEL=0 dpkg-buildpackage ${NC:-} -b -uc -us -Pnodoc,nocheck
mkdir -p /q/deb/out/pyside6; cp /w/*.deb /q/deb/out/pyside6/
flock /q/deb/repo.lock bash -c "cp /q/deb/out/pyside6/*.deb /q/deb/repo/; cd /q/deb/repo && dpkg-scanpackages -m . > P 2>/dev/null && mv P Packages"
chown -R ${U:-1000}:${U:-1000} /q/deb/out/pyside6; echo "pyside6 BUILT"
