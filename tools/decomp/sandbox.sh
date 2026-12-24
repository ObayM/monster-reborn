#!/bin/bash
# sandbox.sh DIR CMD..: runs CMD in DIR with everything outside DIR read-only, no network and no other processes in
# sight. The checker calls game functions with made-up arguments, and those can write to files. Needs root.
set -e
D=$(realpath "$1"); shift
exec unshare -m -n -p -f --kill-child --mount-proc bash -c '
    D=$1; shift; set -e
    mount --bind "$D" "$D"
    while read -r _ m _; do
        m=$(printf "%b" "$m"); [ "$m" = "$D" ] || [[ $m == /proc* || $m == /sys* ]] || mount -o remount,bind,ro "$m" 2>/dev/null || [ ! -w "$m" ] || { echo "sandbox: $m stays writable" >&2; exit 1; }
    done < /proc/self/mounts
    ! touch /root/.sandbox-test 2>/dev/null || { echo "sandbox: / is writable" >&2; exit 1; }
    cd "$D"; exec "$@"' sandbox "$D" "$@"
