# The Qt Wild OS runs on

`set` names the set of packages every build uses, and `packages` lists what is
in it. `tools/qt-set.sh` makes, checks and fetches sets.

Debian 13 has Qt 6.8. Ours is newer, so Qt itself and every Debian package that
only works with one exact Qt are rebuilt. `recipes` is how that is done.

To change the Qt or rebuild a part of it, for example for a security fix:

1. Make a work folder and copy `recipes` into it as `deb`.
2. Put Qt's sources in `deb/tar`, as `qtbase-v6.12.1.tar` from the release tag
   at github.com/qt, and Debian's packaging in `deb/pk/NAME/debian.tar.xz`. The
   versions used are in `recipes/debian-packaging.txt`.
3. Build the two images: `Dockerfile.qt` as `qt612-deb`, for Qt and the web
   engine, and `Dockerfile.apps` as `qt612-clean`, for everything else.
4. Build the modules with `one.sh`, qt6-base first, then the web engine with
   `web.sh`, then the Debian packages in `order-all.txt` with `kde1.sh`, then
   LibreOffice with `office.sh`. Mount the work folder at `/q`, this repository
   at `/src`, and an empty folder for the package at `/w`. Every finished
   package goes into `deb/repo`, where the next one finds it.
5. Build Qt for Python with `pyside.sh`, as it has to be Qt's own version, and
   `nsight-control` into an empty package, which lets NVIDIA's Nsight stay.
6. `tools/qt-set.sh make WORK/deb/repo`, and commit `set` and `packages`.

A rebuilt package needs a higher version than the published one. `one.sh` takes
it in `R`.

Before a new set is published, try the update on a system that has the Debian
apps in `order-all.txt` installed. None may be removed or held back.

The line in `fix/base.sh` names our own packages that crash on a Qt they were
not built for. It needs the version each one was first built with the new Qt.
