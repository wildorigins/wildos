#!/bin/bash
# Qt 6.10 stopped handing out its private parts unless a project asks by name. Packages
# written before that get them asked for here.
[ -n "${NOPRIV:-}" ] && inc= || inc=-DCMAKE_PROJECT_INCLUDE=/q/deb/priv.cmake
for a in "$@"; do case $a in -DCMAKE_INSTALL_PREFIX=*) exec /usr/bin/cmake "$@" $inc -DWayland_DATADIR=/usr/share/wayland -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache;; esac; done
exec /usr/bin/cmake "$@"
