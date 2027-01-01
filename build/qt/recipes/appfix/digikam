# Qt's other headers no longer bring QElapsedTimer along.
grep -rlw QElapsedTimer --include=*.cpp --include=*.h --include=*.cc . | while read -r f; do grep -q 'include *<\(QtCore/\)\?QElapsedTimer>' "$f" || sed -i '0,/^#include/s//#include <QElapsedTimer>\n&/' "$f"; done
