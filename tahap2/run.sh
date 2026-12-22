
#!/bin/sh
qemu-system-x86_64 -m 512M -kernel ~/buildroot-2026.02/output/images/bzImage -hda ~/buildroot-2026.02/output/images/rootfs.ext2 -append "root=/dev/sda console=ttyS0" -nographic
