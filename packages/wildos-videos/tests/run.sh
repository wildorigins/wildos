#!/bin/sh
# Builds the copy tool in tests/cut.cpp and checks real copies of videos made
# here: length, size, the first frame, sound, and that nothing is left behind.
# Needs g++, qt6-base-dev, qt6-declarative-dev and ffmpeg. With CUT set to a
# built tool it only runs the checks.
set -e
here=$(cd "$(dirname "$0")" && pwd)
work=$(mktemp -d)
cd "$work"
if [ -z "$CUT" ]; then
    flags="$(pkg-config --cflags Qt6Core Qt6Qml) -std=c++20 -fPIC -DQT_NO_KEYWORDS -I$here/../src"
    /usr/lib/qt6/libexec/moc $(pkg-config --cflags-only-I Qt6Core Qt6Qml) "$here/../src/cutter.h" -o moc_cutter.cpp
    g++ $flags "$here/../src/cutter.cpp" moc_cutter.cpp "$here/cut.cpp" -o cut $(pkg-config --libs Qt6Core Qt6Qml)
    CUT=$work/cut
fi
failed=0
# is WHAT GOT WANTED WITHIN
is() {
    if awk -v g="$2" -v w="$3" -v t="$4" 'BEGIN { d = g - w; exit !(g != "" && (d < 0 ? -d : d) <= t) }'; then
        echo "ok   $1: $2"
    else
        echo "FAIL $1: $2, not $3"
        failed=1
    fi
}
# What is saved from: FILE START END DURATION X Y W H.
copy() {
    saved=$("$CUT" "$@" 2>/dev/null | sed -n 's/^SAVED //p')
}
stream() {
    ffprobe -v error -select_streams "$1" -show_entries "$2" -of default=nk=1:nw=1 "$saved" | head -1
}
# The brightness of the first frame, which tells its number: each frame of the
# test video is two steps brighter than the one before, over and over.
first() {
    ffmpeg -v error -i "$saved" -frames:v 1 -vf scale=1:1,format=gray -f rawvideo - | od -An -tu1 | tr -d ' \n'
}

# 12 seconds at 25 frames a second with a key frame each 2 seconds.
ffmpeg -v error -f lavfi -i "color=black:s=320x180:r=25:d=12,format=yuv420p,geq=lum='16+2*mod(N,100)':cb=128:cr=128" \
    -f lavfi -i "sine=440:d=12" -c:v libx264 -crf 10 -g 50 -keyint_min 50 -sc_threshold 0 -c:a aac -shortest "It's 5 \"o'clock\".mp4"
name="It's 5 \"o'clock\".mp4"

copy "$work/$name" 0 5 12 0 0 1 1
is "end only, length" "$(stream v:0 stream=duration)" 5 0.12
is "end only, first frame" "$(first)" 0 2

copy "$work/$name" 4 9 12 0 0 1 1
key=$(first)
is "start on a key frame, length" "$(stream v:0 stream=duration)" 5 0.12
copy "$work/$name" 4 9 12 0 0 0.5 1
is "start on a key frame, same first frame as an exact copy" "$key" "$(first)" 1

copy "$work/$name" 3.2 6.4 12 0 0 1 1
is "start between key frames, length" "$(stream v:0 stream=duration)" 3.2 0.05
is "start between key frames, sound" "$(stream a:0 stream=duration)" 3.2 0.08

copy "$work/$name" 0 12 12 0.25 0.1 0.5 0.777
is "crop, width" "$(stream v:0 stream=width)" 160 0
is "crop, height" "$(stream v:0 stream=height)" 140 2
is "crop, length" "$(stream v:0 stream=duration)" 12 0.05

ffmpeg -v error -display_rotation 90 -i "$name" -c copy phone.mp4
copy "$work/phone.mp4" 0 12 12 0 0 1 0.5
is "turned phone video, width" "$(stream v:0 stream=width)" 180 0
is "turned phone video, height" "$(stream v:0 stream=height)" 160 0

before=$(ls -A | wc -l)
"$CUT" "$work/$name" 1 11 12 0 0 0.5 0.5 60 >/dev/null 2>&1 || true
is "cancelled, files left behind" "$(($(ls -A | wc -l) - before))" 0 0
printf 'not a video' > broken.mp4
copy "$work/broken.mp4" 0 1 2 0 0 1 1
[ -z "$saved" ] && echo "ok   broken file: nothing saved" || { echo "FAIL broken file"; failed=1; }
exit $failed
