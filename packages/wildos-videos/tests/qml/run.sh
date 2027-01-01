#!/bin/sh
# Runs the trim bar's and crop frame's tests off screen. Needs qmltestrunner
# and wildos-ui; further arguments go to qmltestrunner, such as -import <dir>.
set -e
here=$(cd "$(dirname "$0")" && pwd)
module=$(mktemp -d)/WildOS/Videos
mkdir -p "$module"
cp "$here"/../../qml/TrimBar.qml "$here"/../../qml/CropFrame.qml "$here"/../../qml/VideosStyle.qml "$module/"
printf 'module WildOS.Videos\nsingleton VideosStyle 1.0 VideosStyle.qml\nTrimBar 1.0 TrimBar.qml\nCropFrame 1.0 CropFrame.qml\n' > "$module/qmldir"
export QT_QPA_PLATFORM=offscreen QT_QUICK_BACKEND=software
exec "${QMLTESTRUNNER:-qmltestrunner}" -import "${module%/WildOS/Videos}" -input "$here" "$@"
