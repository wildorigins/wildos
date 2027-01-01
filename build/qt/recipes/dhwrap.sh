#!/bin/bash
n=$(basename $0)
[ $n = dh_install ] && [ ! -e debian/.listed ] && { python3 /q/deb/fixlist.py $(cat /q-module) | tee /q/deb/log/$(cat /q-module).lists; touch debian/.listed; }
[ $n = dh_missing ] && set -- "$@" --list-missing
exec /usr/bin/$n "$@"
