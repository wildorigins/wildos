#!/bin/bash
# Inside the packaging image, as root: one.sh <module> [version] builds qt6-<module> and adds it to /q/deb/repo.
set -euo pipefail
m=$1; V=${2:-6.12.1}; R=${R:-0+wildos1}; p=qt6-$m; export DEBIAN_FRONTEND=noninteractive HOME=/q CCACHE_DIR=/q/ccache CCACHE_UMASK=000 PATH=/usr/lib/ccache:$PATH
echo $m > /q-module; for h in dh_install dh_missing; do install -m755 /q/deb/dhwrap.sh /usr/local/bin/$h; done; export PATH=/usr/local/bin:$PATH
w=/w/$p-$V; mkdir -p $w;
tar xf /q/deb/tar/qt$m-v$V.tar -C $w
tar -C /w -cJf /w/${p}_$V.orig.tar.xz -I 'xz -T0 -1' $p-$V 2>/dev/null || tar -C /w -c $p-$V | xz -T0 -1 > /w/${p}_$V.orig.tar.xz
tar -C $w -xf /q/deb/pk/$p/debian.tar.xz; cd $w
# Qt's own fixes that Debian carried on 6.11.2 are part of 6.12.1 (checked one by one).
if [ -f debian/patches/series ]; then grep -vE '^(upstream_|cross|Add-SH|forkfd_|fix_sparc64|llvm|build_path_embedded|disable_non_dfsg)' debian/patches/series > s || true; mv s debian/patches/series; fi
for q in /src/build/patches/$p/*.patch; do [ -f "$q" ] || continue; mkdir -p debian/patches; cp $q debian/patches/; basename $q >> debian/patches/series; done
{ grep -rlE 'private-abi \(= 6\.11\.2\)' debian || true; } | xargs -r sed -i "s/private-abi (= 6\.11\.2)/private-abi (= $V)/"
{ printf '%s (%s-%s) trixie; urgency=medium\n\n  * Qt %s for Wild OS.\n\n -- Wild OS <updates@wildos.io>  %s\n\n' $p $V $R $V "$(date -R)"; cat debian/changelog; } > c; mv c debian/changelog
sed -i -E -e 's/dh_auto_build -- install_docs.*/mkdir -p debian\/tmp\/usr\/share\/qt6\/doc/; s/DESTDIR=\S+ mkdir/mkdir/; s/dh_auto_build -- docs.*/true/' debian/rules
[ -x /q/deb/fix/$m.sh ] && bash /q/deb/fix/$m.sh
echo "APT::Sandbox::User \"root\";" > /etc/apt/apt.conf.d/99root; echo "deb [trusted=yes] file:/q/deb/repo ./" > /etc/apt/sources.list.d/00local.list; [ -f /q/deb/repo/Packages ] || : > /q/deb/repo/Packages
apt-get update -qq; apt-get build-dep -y -qq --no-install-recommends -Pnodoc,nocheck ./ >/dev/null
export DEB_BUILD_OPTIONS="nocheck nodoc parallel=${J:-12}" DPKG_GENSYMBOLS_CHECK_LEVEL=0
dpkg-buildpackage -b -uc -us -Pnodoc,nocheck
mkdir -p /q/deb/out/$p; cp /w/*.deb /q/deb/out/$p/; 
flock /q/deb/repo.lock bash -c "cp /w/*.deb /q/deb/repo/; cd /q/deb/repo && dpkg-scanpackages -m . > P 2>/dev/null && mv P Packages"
chown -R ${U:-1000}:${U:-1000} /q/deb/out/$p /q/deb/repo; echo "$p BUILT"
