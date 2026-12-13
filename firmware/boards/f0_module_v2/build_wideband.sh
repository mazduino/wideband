#!/bin/bash

set -eo pipefail

# first build the bootloader
cd bootloader
./build_bootloader.sh

# back out to the root
cd ../../..

BOARD=f0_module_v2

# PUMP_GAIN=50 builds the variant for OEM LSU4.9 sensors: half the LSU4.9/ADV pump PID gain
PUMP_GAIN=${PUMP_GAIN:-100}
case ${PUMP_GAIN} in
    100) GAIN_DEFS=""; SUFFIX="" ;;
    50) GAIN_DEFS="-DPUMP_GAIN_HALF"; SUFFIX="_gain50" ;;
    *) echo "PUMP_GAIN must be 100 or 50"; exit 1 ;;
esac
DELIVER_DIR=deliver/${BOARD}${SUFFIX}

# delete the elf to force a re-link (it might not pick up the bootloader otherwise)
rm -rf build/

mkdir -p ${DELIVER_DIR}
rm -rf ${DELIVER_DIR}/*

# build app firmware!
make -j12 BOARD=${BOARD} UDEFS="${GAIN_DEFS}"


# Copy the bin without the bootloader (the image consumed by rusEfi has no bootloader on it)
dd if=build/wideband.bin of=build/wideband_noboot_no_pad.bin skip=6144 bs=1

# extend the image out to full size (32k (flash) - 6k (bootloader) - 1k (config) - 4 (crc) = 25k - 4 = 0x63FC)
arm-none-eabi-objcopy -I binary -O binary --gap-fill 0xFF --pad-to 0x63FC build/wideband_noboot_no_pad.bin build/wideband_fullsize_nocrc.bin

# compute the crc and write that to a file (in binary)
crc32 build/wideband_fullsize_nocrc.bin | xxd -r -p - > build/wideband_crc.bin
[ $? -eq 0 ] || { echo "crc32 computation failed"; exit 1; }

# Now glue the image and CRC together
cat build/wideband_fullsize_nocrc.bin build/wideband_crc.bin > build/wideband_image.bin

# For good measure build a complete bin that includes the bootloader
cat boards/${BOARD}/bootloader/build/wideband_bootloader.padded.bin build/wideband_image.bin > ${DELIVER_DIR}/wideband_image_with_bl.bin

# Convert to a header file, and tack "static const " on the front of it
xxd -i build/wideband_image.bin \
    | cat <(echo -n "static const ") - \
    > ${DELIVER_DIR}/wideband_image.h

# Build date
echo "" >> ${DELIVER_DIR}/wideband_image.h
echo "const char build_wideband_date[] = __DATE__;" | arm-none-eabi-gcc -E - | grep "wideband" >> ${DELIVER_DIR}/wideband_image.h
echo "const char build_wideband_time[] = __TIME__;" | arm-none-eabi-gcc -E - | grep "wideband" >> ${DELIVER_DIR}/wideband_image.h
echo "" >> ${DELIVER_DIR}/wideband_image.h

# for_rusefi/ holds the stock f0_module image that rusEFI flashes over CAN: leave it alone
