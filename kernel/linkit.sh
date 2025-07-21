#!/bin/sh
KDIR=/home/zhuowei/kernel/oculus-linux-kernel
rm -r orig
mkdir orig
ln -s $KDIR/kernel/kexec.c orig/kexec.c
ln -s $KDIR/kernel/kexec_core.c orig/kexec_core.c
ln -s $KDIR/kernel/kexec_internal.h orig/kexec_internal.h
rm -r arch/arm64/orig
mkdir arch/arm64/orig
ln -s $KDIR/arch/arm64/kernel/machine_kexec.c arch/arm64/orig/machine_kexec.c
ln -s $KDIR/arch/arm64/kernel/relocate_kernel.S arch/arm64/orig/relocate_kernel.S
