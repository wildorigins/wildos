#!/bin/sh
# The texts of a phone linked to one PC, on another PC: two containers on one
# network with the real daemon in each, and a fake phone on the first. What
# is checked is in texts-pcs.py.
#   tests/texts-pcs.sh <build dir>
set -u
BUILD=$(cd "$1" && pwd)
TESTS=$(cd "$(dirname "$0")" && pwd)
NAME=${NAME:-wt}
IMAGE=${IMAGE:-wildos-builder}
cleanup() {
    docker rm -f $NAME-a $NAME-b >/dev/null 2>&1
    docker network rm $NAME-net >/dev/null 2>&1
    docker volume rm $NAME-run >/dev/null 2>&1
}
trap cleanup EXIT
cleanup
docker network create --internal --subnet 172.31.78.0/24 $NAME-net >/dev/null
docker volume create $NAME-run >/dev/null
n=10
for pc in a b; do
    docker run -d --cpus 2 --memory 1g --oom-score-adj 1000 --name $NAME-$pc --hostname pc-$pc --network $NAME-net --ip 172.31.78.$n \
        -v "$BUILD":/b:ro -v "$TESTS":/t:ro -v $NAME-run:/run/test "$IMAGE" sleep 600 >/dev/null
    n=$((n + 1))
    docker exec $NAME-$pc dbus-daemon --session --fork --address=unix:path=/run/test/$pc
done
docker exec $NAME-b python3 /t/texts-pcs.py keep b &
docker exec $NAME-a timeout 200 python3 /t/texts-pcs.py
