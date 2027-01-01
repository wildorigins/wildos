#!/bin/bash
# What's left, three at a time. An app that fails is tried once more at the end, as some need others first.
cd ~/src/qt612/deb
busy(){ docker ps --no-trunc --format '{{.Command}}' | grep -q "kde1.sh $1\""; }
one(){ p=$1; [ -d out/$p ] && { echo "$p have"; return; }
 [ -d w/$p ] && { mkdir -p w/failed; mv w/$p w/failed/$p-$(date +%s%N); }
 mkdir -p w/$p; nice -n 19 docker run --rm --oom-score-adj 1000 --cpus 4 --cpu-shares 128 --memory 7g --memory-swap 7g -u 0 -e J=4 -e PRIV=1 -e U=$(id -u) -v ~/src/qt612/deb/w/$p:/w -v ~/src/qt612/deb/aptp-$(echo abcdefgh | cut -c$((SLOT+1))):/var/cache/apt/archives -v ~/src/qt612:/q -v ~/src/wt/qt612-upgrade:/src:ro --entrypoint bash qt612-clean /q/deb/kde1.sh $p > log/$p.log 2>&1; echo "$p $? $(date +%H:%M)"; }
export -f one busy
printf '%s\n' quickshell hyprland-qt-support kdeconnect qgnomeplatform qt6ct zeal copyq krfb oxygen lxqt-qtplugin actiona dtk6log gammaray itinerary tokodon labplot gambas3 digikam | xargs --process-slot-var=SLOT -P2 -I{} bash -c 'one {}'
while busy pyqt6 || busy lomiri-ui-toolkit || busy qtcreator || busy pyside6; do sleep 5; done
echo ROUND 2
printf '%s\n' pyqt6 calibre quickshell hyprland-qt-support kdeconnect qgnomeplatform qt6ct zeal copyq krfb oxygen lxqt-qtplugin actiona dtk6log gammaray itinerary tokodon labplot gambas3 digikam lomiri-ui-toolkit qtcreator | xargs --process-slot-var=SLOT -P3 -I{} bash -c 'one {}'
echo POOL DONE
