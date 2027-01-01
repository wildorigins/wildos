sed -i 's/libmd4c-html-dev/libmd4c-html0-dev/' debian/control
# Ours that talk to Wayland through a Qt interface that changed: built for the old Qt they crash.
sed -i '/^Package: libqt6waylandclient6$/,/^$/s/^Breaks: qt6-wayland (<< 6.10.2~),$/&\n        wildos-overlays (<< 0.1.33~),\n        wildos-remote (<< 0.1.35~),\n        wildos-videos (<< 0.1.27~),/' debian/control
grep -q 'wildos-videos (<<' debian/control
