#!/bin/bash
# Inside the packaging image, as root: Debian's web engine source built against the new Qt.
set -euo pipefail
export DEBIAN_FRONTEND=noninteractive HOME=/q CCACHE_DIR=/q/ccache-web CCACHE_MAXSIZE=30G CCACHE_UMASK=000 PATH=/usr/local/bin:/usr/lib/ccache:$PATH
echo 'APT::Sandbox::User "root";' > /etc/apt/apt.conf.d/99root; echo "deb [trusted=yes] file:/q/deb/repo ./" > /etc/apt/sources.list.d/00local.list; apt-get update -qq 2>/dev/null
cd /w; [ -d src ] || { dpkg-source --no-check -x /q/deb/src/qt6-webengine_6.140.1+dfsg-2.dsc src
 cd src; sed -i -E 's/^( *lib(avcodec|avformat|avutil)-dev) \(>= 7:8\.0~\)/\1/' debian/control
 { printf 'qt6-webengine (6.140.1+dfsg-2+wildos1) trixie; urgency=medium\n\n  * Rebuilt for Qt 6.12.\n\n -- Wild OS Developers <dev@wildos.io>  %s\n\n' "$(date -R)"; cat debian/changelog; } > c; mv c debian/changelog
 sed -i -e '/dh_auto_build -- docs/d' -e '/dh_auto_build -- install_docs/d' -e '/share\/qt6\/doc -type f/,+1d' debian/rules; cd ..; }
# Debian 13 builds re2 with its own string_view, which the engine no longer uses.
sed -i "s/webengine_system_re2=ON/webengine_system_re2=OFF/" src/debian/rules
sed -i 's/webengine_system_icu=ON/webengine_system_icu=OFF/' src/debian/rules; f=$(grep -l qtwebengine_resources.pak src/debian/*.install); grep -q icudtl $f || echo usr/share/qt6/resources/icudtl.dat >> $f
echo webengine > /q-module; for h in dh_install dh_missing; do install -m755 /q/deb/dhwrap.sh /usr/local/bin/$h; done
cd src; apt-get build-dep -y -qq --no-install-recommends -Pnodoc,nocheck ./ >/dev/null
# The build starts a second ninja of its own that takes every core and ignores the job limit.
[ -e /usr/bin/ninja.real ] || { mv /usr/bin/ninja /usr/bin/ninja.real; printf '#!/bin/sh\nexec /usr/bin/ninja.real -j%s "$@"\n' "${J:-6}" > /usr/bin/ninja; chmod 755 /usr/bin/ninja; }
[ -d /q/deb/out/qt6-pdf ] || bash /q/deb/pdf1.sh
DEB_BUILD_OPTIONS="nocheck nodoc noautodbgsym parallel=${J:-12}" DPKG_GENSYMBOLS_CHECK_LEVEL=0 dpkg-buildpackage -b -nc -uc -us -Pnodoc,nocheck,ccache
mkdir -p /q/deb/out/qt6-webengine; cp /w/*.deb /q/deb/out/qt6-webengine/
flock /q/deb/repo.lock bash -c "cp /w/*.deb /q/deb/repo/; cd /q/deb/repo && dpkg-scanpackages -m . > P 2>/dev/null && mv P Packages"
chown -R ${U:-1000}:${U:-1000} /q/deb/out/qt6-webengine; echo "qt6-webengine BUILT"
