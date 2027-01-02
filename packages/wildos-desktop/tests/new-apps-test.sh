#!/bin/sh
# Checks that files/new-apps gives a PC each new app once, against a made-up
# apt and dpkg.

set -eu

here=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

cat > "$tmp/dpkg-query" <<EOF
#!/bin/sh
for last; do :; done
grep -qx "\$last" "$tmp/installed" && printf installed
EOF
cat > "$tmp/apt-get" <<EOF
#!/bin/sh
for last; do :; done
[ -e "$tmp/offline" ] && exit 100
case " \$* " in
    *" -s "*) echo "Remv \$last [1]"; [ ! -e "$tmp/needed" ] || echo "Remv other [1]"; exit ;;
    *" -d "*) [ ! -e "$tmp/slow" ] || exec sleep 20; exit ;;
    *" remove "*) echo "-\$last" >> "$tmp/asked"; sed -i "/^\$last\$/d" "$tmp/installed"; exit ;;
esac
echo "\$last" >> "$tmp/asked"
echo "\$last" >> "$tmp/installed"
EOF
chmod +x "$tmp/dpkg-query" "$tmp/apt-get"
export PATH="$tmp:$PATH" WILDOS_AT_RESTART="$tmp/at-restart" WILDOS_REPLACED_APPS="$tmp/state/replaced" WILDOS_NEW_APPS_LIST="$tmp/list" WILDOS_NEW_APPS_GIVEN="$tmp/state/given" WILDOS_DPKG_LOGS="$tmp/dpkg.log $tmp/none"
printf '# a comment\none\ntwo\n' > "$tmp/list"

fresh() {
    : > "$tmp/installed"; : > "$tmp/asked"; : > "$tmp/dpkg.log"
    rm -rf "$tmp/state" "$tmp/offline" "$tmp/needed" "$tmp/slow"
}
expect() {
    got=$(paste -sd' ' "$tmp/asked")
    [ "$got" = "$2" ] || { echo "new-apps: $1: asked for '$got', not '$2'" >&2; exit 1; }
}

fresh; sh "$here/../files/new-apps"; expect "an update" "one two"
sh "$here/../files/new-apps"; expect "a second run" "one two"
: > "$tmp/installed"; sh "$here/../files/new-apps"; expect "removed afterwards" "one two"
echo three >> "$tmp/list"; sh "$here/../files/new-apps"; expect "a later app" "one two three"
printf 'one\ntwo\n' > "$tmp/list"

fresh; sh "$here/../files/new-apps" --mark; sh "$here/../files/new-apps"; expect "a new installation" ""
fresh; echo one > "$tmp/installed"; sh "$here/../files/new-apps"; expect "one from the Store" "two"
fresh; echo '2026-12-28 10:00:00 remove two:amd64 0.1.1 <none>' > "$tmp/dpkg.log"
sh "$here/../files/new-apps"; expect "removed before" "one"

fresh; touch "$tmp/offline"
if sh "$here/../files/new-apps"; then echo "new-apps: offline counted as done" >&2; exit 1; fi
mv "$tmp/offline" "$tmp/online"; sh "$here/../files/new-apps"; expect "back online" "one two"
printf 'one\ntwo old\n' > "$tmp/list"
fresh; echo old > "$tmp/installed"; sh "$here/../files/new-apps"; expect "one that takes over" "one two -old"
echo old >> "$tmp/installed"; sh "$here/../files/new-apps"; expect "the old one put back" "one two -old"
fresh; printf 'old\ntwo\n' > "$tmp/installed"; sh "$here/../files/new-apps"; expect "the new one already here" "one -old"
fresh; echo old > "$tmp/installed"; touch "$tmp/needed"; sh "$here/../files/new-apps"; expect "something else needs the old one" "one two"
fresh; echo old > "$tmp/installed"; echo '2026-12-28 10:00:00 remove two:amd64 0.1.1 <none>' > "$tmp/dpkg.log"
sh "$here/../files/new-apps"; expect "the new one not wanted" "one"
fresh; printf 'one\ntwo\n' > "$tmp/installed"; sh "$here/../files/new-apps" --mark; echo old >> "$tmp/installed"
sh "$here/../files/new-apps"; expect "the old one added to a new installation" ""
printf 'one\ntwo\n' > "$tmp/list"
fresh; touch "$tmp/slow"; began=$(date +%s)
sh "$here/../files/new-apps" & job=$!
sleep 1; kill -CONT "$job"
if wait "$job"; then echo "new-apps: shut down half way counted as done" >&2; exit 1; fi
[ $(($(date +%s) - began)) -lt 10 ] || { echo "new-apps: a shutdown waited for a download" >&2; exit 1; }
expect "shut down while downloading" ""
rm "$tmp/slow"; sh "$here/../files/new-apps"; expect "the next start" "one two"
printf 'one\ntwo\n' > "$tmp/list"
printf '#!/bin/sh\n[ "$1 $2" = "replaces one" ]\n' > "$tmp/at-restart"; chmod +x "$tmp/at-restart"
fresh; sh "$here/../files/new-apps"; expect "one that would replace the running Qt" "two"
printf '#!/bin/sh\nexit 1\n' > "$tmp/at-restart"; sh "$here/../files/new-apps"; expect "after the restart" "two one"
echo "new-apps: ok"
