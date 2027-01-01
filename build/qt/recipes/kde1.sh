#!/bin/bash
# Inside the packaging image, as root: rebuilds one Debian source against the new Qt.
set -euo pipefail
p=$1; export DEBIAN_FRONTEND=noninteractive LC_ALL=C.UTF-8 HOME=/q CCACHE_DIR=/q/ccache CCACHE_UMASK=000 PATH=/usr/local/bin:/usr/lib/ccache:$PATH
install -m755 /q/deb/cmakewrap.sh /usr/local/bin/cmake
echo 'APT::Sandbox::User "root";' > /etc/apt/apt.conf.d/99root
echo "deb [trusted=yes] file:/q/deb/repo ./" > /etc/apt/sources.list.d/00local.list
grep -rq deb-src /etc/apt/sources.list.d || echo "deb-src http://deb.debian.org/debian trixie main" > /etc/apt/sources.list.d/src.list
echo "deb-src http://deb.debian.org/debian-security trixie-security main" > /etc/apt/sources.list.d/srcsec.list
rm -f /etc/apt/apt.conf.d/docker-clean; echo "APT::Keep-Downloaded-Packages \"true\";" > /etc/apt/apt.conf.d/98keep; apt-get update -qq 2>/dev/null
# These two are only in Debian's backports.
case $p in quickshell|hyprland-qt-support) printf 'deb http://deb.debian.org/debian trixie-backports main\ndeb-src http://deb.debian.org/debian trixie-backports main\n' > /etc/apt/sources.list.d/bpo.list; apt-get update -qq 2>/dev/null ;; esac
mkdir -p /w; cd /w; [ -d "$(ls -d $p-*/ 2>/dev/null | head -1)" ] || apt-get source -qq $p >/dev/null
cd "$(ls -d /w/*/ | head -1)"
d=/src/build/patches/$p; [ -d $d ] || d=/src/build/patches/${p#kf6-}; n=1
[ -d /q/deb/extra/$p ] && d=/q/deb/extra/$p
if [ ! -e debian/.ours ]; then
 v=$(dpkg-parsechangelog -S Version); s="+qt612"
 if [ -d $d ]; then s="+wildos$(grep -m1 "^$(basename $d) " /q/deb/counts.txt | cut -d' ' -f2 || echo 1)+qt612"; mkdir -p debian/patches; for q in $d/*.patch; do if grep -q "^+++ b/debian/" $q; then patch -p1 < $q; continue; fi; cp $q debian/patches/; basename $q >> debian/patches/series; done; fi
 { printf '%s (%s%s) trixie; urgency=medium\n\n  * Rebuilt for Qt 6.12.\n\n -- Wild OS Developers <dev@wildos.io>  %s\n\n' $p "$v" "$s" "$(date -R)"; cat debian/changelog; } > c; mv c debian/changelog; touch debian/.ours
fi
if [ -f /q/deb/appfix/$p ] && [ ! -e debian/.fixed ]; then . /q/deb/appfix/$p; touch debian/.fixed; fi
apt-get build-dep -y -qq --no-install-recommends -Pnodoc,nocheck ./ >/dev/null
# The packing step looks for the QML modules a package uses, which nocheck leaves out.
q=$(sed -n '/^Build-Depends/,/^\(Standards\|Rules\|Vcs\|Homepage\|$\)/p' debian/control | grep -oE '\bqml6-module-[a-z0-9-]+' | sort -u || true)
[ -z "$q" ] || apt-get install -y -qq --no-install-recommends $q >/dev/null
dpkg-query -W -f '${source:Package} ${Package} ${Version}\n' | grep -E '^qt6-' | grep -vE ' 6\.(12\.1|140)' && { echo "$p would mix old and new Qt"; exit 9; }
# Qt 6.12 kept the names of its list functions but changed how they are called. A library that
# shows them would swap copies with a program built on the other Qt, so it keeps to its own.
case $p in appstream|accounts-qml-module|kcolorpicker|qxmpp|libquotient|adwaita-qt) export DEB_LDFLAGS_APPEND=-Wl,-Bsymbolic-functions ;; esac
# From 6.10 Qt shows its private headers only to builds that name them. Debian's apps don't yet.
if [ -n "${PRIV:-}" ]; then
 f=; for h in /usr/include/x86_64-linux-gnu/qt6/Qt*/6.12.1; do [ -d "$h" ] || continue; m=$(basename $(dirname $h)); f="$f -isystem $h -isystem $h/$m"; done
 export DEB_CXXFLAGS_APPEND="${DEB_CXXFLAGS_APPEND:-}$f"
fi
DEB_BUILD_OPTIONS="nocheck nodoc parallel=${J:-8}" DPKG_GENSYMBOLS_CHECK_LEVEL=0 dpkg-buildpackage -b -uc -us -Pnodoc,nocheck
mkdir -p /q/deb/out/$p; cp /w/*.deb /q/deb/out/$p/; rm -f /q/deb/out/$p/*dbgsym*
flock /q/deb/repo.lock bash -c "cp /q/deb/out/$p/*.deb /q/deb/repo/; cd /q/deb/repo && dpkg-scanpackages -m . > P 2>/dev/null && mv P Packages"
chown -R ${U:-1000}:${U:-1000} /q/deb/out/$p; echo "$p BUILT"
