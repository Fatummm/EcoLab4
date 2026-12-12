#!/bin/bash
qemu-system-aarch64 \
  -M raspi3b \
  -kernel MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/kernel8.img \
  -serial stdio \
  -d guest_errors,unimp -D qemu.log \
  -trace 'enable=bcm2835_mbox*' \
  -display cocoa "$@"
