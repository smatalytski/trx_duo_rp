linux_dir=tmp/linux-6.6
linux_ver=6.6.32-xilinx

modules_dir=alpine-modloop/lib/modules/$linux_ver
mkdir -p $modules_dir/kernel

find $linux_dir -name \*.ko -printf '%P\0' | tar --directory=$linux_dir --owner=0 --group=0 --null --files-from=- -zcf - | tar -zxf - --directory=$modules_dir/kernel
cp $linux_dir/modules.order $linux_dir/modules.builtin $linux_dir/modules.builtin.modinfo $modules_dir/
/usr/sbin/depmod -a -b alpine-modloop $linux_ver
mksquashfs alpine-modloop/lib modloop -b 1048576 -comp xz -Xdict-size 100%

rm -rf alpine-modloop
