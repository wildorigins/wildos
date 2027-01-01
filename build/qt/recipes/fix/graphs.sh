# New in 6.12: the 2D graphs have a library and a QML module of their own.
printf 'usr/lib/${DEB_HOST_MULTIARCH}/libQt6Graphs2DImpl.so.6\nusr/lib/${DEB_HOST_MULTIARCH}/libQt6Graphs2DImpl.so.6.*\n' >> debian/libqt6graphs6.install
printf 'usr/lib/${DEB_HOST_MULTIARCH}/qt6/qml/QtGraphs2D/*\n' >> debian/qml6-module-qtgraphs.install
