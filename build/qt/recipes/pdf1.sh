#!/bin/bash
# Inside the web engine's build: makes the PDF packages first, as Files needs them and
# the rest takes hours. What it compiles is kept, so the full build does not repeat it.
set -euo pipefail
cd /w/src; O=$(ls -d obj-*); P="libqt6pdf6 libqt6pdfquick6 libqt6pdfwidgets6 qml6-module-qtquick-pdf qt6-image-formats-plugin-pdf qt6-pdf-dev qt6-pdf-private-dev"
export DEB_BUILD_OPTIONS="nocheck nodoc noautodbgsym" DPKG_GENSYMBOLS_CHECK_LEVEL=0
ninja -C $O src/pdf/all src/pdfquick/all src/pdfwidgets/all
T=/tmp/pdf; cp -a debian $T.debian; mkdir -p $T/src; cp -a debian $T/src/
for d in pdf pdfquick pdfwidgets; do DESTDIR=$T/src/debian/tmp cmake -P $O/src/$d/cmake_install.cmake >/dev/null; done
cd $T/src; o=(); for p in $P; do o+=(-p$p); done
for h in dh_install dh_strip dh_makeshlibs dh_shlibdeps dh_installdeb dh_gencontrol dh_md5sums dh_builddeb; do x=(); [ $h = dh_shlibdeps ] && x=(-- --ignore-missing-info); r=/usr/bin/$h; $r "${o[@]}" "${x[@]}"; done
mkdir -p /q/deb/out/qt6-pdf; cp $T/*.deb /q/deb/out/qt6-pdf/
flock /q/deb/repo.lock bash -c "cp /q/deb/out/qt6-pdf/*.deb /q/deb/repo/; cd /q/deb/repo && dpkg-scanpackages -m . > P 2>/dev/null && mv P Packages"
chown -R ${U:-1000}:${U:-1000} /q/deb/out/qt6-pdf; echo "qt6-pdf BUILT"
