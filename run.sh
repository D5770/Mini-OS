#!/bin/bash
# PARA FINALIZAR UNA SECCIÓN PONGO LAS INICIALES DEL NOMBRE Y UNA F, EJEMPLO ZONA DE DRIVERS - ZDDF

set -e

# Asegura que el script siempre se ejecute desde la raíz del proyecto (/home/user/codes/Mini-OS)
cd "$(dirname "$0")"

mkdir -p build

# Asegúrate de tener compilada la herramienta host de Limine (solo hace falta una vez)
if [ ! -f bootloader/Limine-11.x-binary/limine ]; then
    make -C bootloader/Limine-11.x-binary
fi

# COMPILAR / ENSAMBLAR
    # ZONA KERNEL
gcc -m64 -ffreestanding -fno-stack-protector -fno-pic -mno-80387 -mno-mmx -mno-sse -mno-sse2 -masm=intel -mcmodel=kernel -mno-red-zone -Ibootloader -Ikernel_64 -c kernel_64/kernel64.c -o build/kernel64.o
gcc -m64 -ffreestanding -fno-stack-protector -fno-pic -mno-80387 -mno-mmx -mno-sse -mno-sse2 -masm=intel -mcmodel=kernel -mno-red-zone -Ibootloader -Ikernel_64 -c kernel_64/modulos/k_modulo_com3.c -o build/k_modulo_com3.o
gcc -m64 -ffreestanding -fno-stack-protector -fno-pic -mno-80387 -mno-mmx -mno-sse -mno-sse2 -masm=intel -mcmodel=kernel -mno-red-zone -Ibootloader -Ikernel_64 -c kernel_64/modulos/k_modulo_consola.c -o build/k_modulo_consola.o
    # ZKF

# =====================

    # ZONA DE DRIVERS
        # KEYBOARD
nasm -f elf64 drivers_64/keyboard/key_driver.asm -o build/key_driver_asm.o
gcc -m64 -ffreestanding -fno-stack-protector -fno-pic -mno-80387 -mno-mmx -mno-sse -mno-sse2 -masm=intel -mcmodel=kernel -mno-red-zone -Ibootloader -c drivers_64/keyboard/key_driver.c -o build/key_driver.o
        # KF

        # EYES_SERIAL (DESECHABLE / RESPALDO)
nasm -f elf64 drivers_64/eyes_serial/eyes.asm -o build/eyes.o
        # ESF

        # PANTALLA
gcc -m64 -ffreestanding -fno-stack-protector -fno-pic -mno-80387 -mno-mmx -mno-sse -mno-sse2 -masm=intel -mcmodel=kernel -mno-red-zone -Ibootloader -c drivers_64/pantalla/window.c -o build/window.o
        # PF

    # ZDDF

# CEF

# ====================================

# UNIR Y EMPAQUETAR PARA UEFI (LIMINE)
ld -m elf_x86_64 -nostdlib -static -z max-page-size=0x1000 -T linker.ld \
   build/kernel64.o build/k_modulo_com3.o build/k_modulo_consola.o build/key_driver.o build/key_driver_asm.o build/eyes.o build/window.o -o build/kernel64.elf

# Preparar estructura de la ISO
rm -rf build/iso_root
mkdir -p build/iso_root/boot/limine build/iso_root/EFI/BOOT

cp build/kernel64.elf build/iso_root/boot/
cp limine.conf \
   bootloader/Limine-11.x-binary/limine-bios.sys \
   bootloader/Limine-11.x-binary/limine-bios-cd.bin \
   bootloader/Limine-11.x-binary/limine-uefi-cd.bin \
   build/iso_root/boot/limine/
cp bootloader/Limine-11.x-binary/BOOTX64.EFI build/iso_root/EFI/BOOT/

# Crear ISO híbrida (UEFI + BIOS)
xorriso -as mkisofs -R -r -J -b boot/limine/limine-bios-cd.bin \
    -no-emul-boot -boot-load-size 4 -boot-info-table -hfsplus \
    -apm-block-size 2048 --efi-boot boot/limine/limine-uefi-cd.bin \
    -efi-boot-part --efi-boot-image --protective-msdos-label \
    build/iso_root -o build/hellos64.iso

./bootloader/Limine-11.x-binary/limine bios-install build/hellos64.iso

# Arrancar en QEMU con UEFI (OVMF)
qemu-system-x86_64 -bios /usr/share/ovmf/OVMF.fd -cdrom build/hellos64.iso -m 256M -serial stdio
