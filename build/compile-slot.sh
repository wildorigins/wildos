#!/bin/bash
# Runs one compiler once one of the build's compile slots is free (ccache's
# CCACHE_PREFIX, so only what the cache doesn't have takes one). The slot is a
# lock the compiler keeps open and the kernel lets go of however it ends.
while :; do
    for ((n = 1; n <= WILDOS_COMPILE_SLOTS; n++)); do
        exec 9>"$WILDOS_COMPILE_SLOT_DIR/$n"
        flock -n 9 && exec "$@"
    done
    sleep 0.05
done
