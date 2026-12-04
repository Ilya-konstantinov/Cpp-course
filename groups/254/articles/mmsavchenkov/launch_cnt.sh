set -eu

cd "$HOME/Documents/container"
exec unshare \
  --net --uts --kill-child \
  --ipc --mount --pid --fork \
  --user --map-root-user \
  /usr/bin/sh -eu -c '
    rootfs="$PWD"

    mount --make-rprivate /
    mount --bind "$rootfs" "$rootfs"
    cd "$rootfs"

    mkdir -p proc
    mount -t proc proc "$rootfs/proc"

    mkdir .old_root
    pivot_root . .old_root
    cd /
    /busybox umount -l /.old_root
    /busybox rmdir /.old_root

    export PATH=/usr/bin:/bin
    exec setpriv \
      --bounding-set=-all \
      --inh-caps=-all \
      --ambient-caps=-all \
      --no-new-privs \
      /busybox sh
  '
