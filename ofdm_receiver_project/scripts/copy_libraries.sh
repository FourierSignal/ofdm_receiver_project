#!/bin/bash

# ----------------------------------------
# CONFIGURATION SECTION
# ----------------------------------------

# Root disk path
DISK_PATH="/media/linux1/600GB_EXT4"

# Source libraries base path (where libraries were built)
LIB_SRC_COMPILE_DIR="1_ZYNQ_IMPLEMENTATION_OFDM_Reciever/1_port_from_gnuRadio/Libraries_building_from_src"

# Destination project base path
DEST_PROJ="1_ZYNQ_IMPLEMENTATION_OFDM_Reciever/2_dev_from_scratch/ofdm_receiver_project_cpp_template"

# Destination root inside project
DEST_PROJ_ROOT="${DISK_PATH}/${DEST_PROJ}/ofdm_receiver_project/libraries"

# ----------------------------------------
# Library source files (relative to LIB_SRC_COMPILE_DIR)
# ----------------------------------------
KISSFFT_SRC="${DISK_PATH}/${LIB_SRC_COMPILE_DIR}/Kiss_FFT/kissfft/build_static/libkissfft-float.a"
LIQUIDDSP_SRC="${DISK_PATH}/${LIB_SRC_COMPILE_DIR}/liquid-dsp/liquid-dsp-1.6.0/libliquid.so"
LIBIIO_SRC="${DISK_PATH}/${LIB_SRC_COMPILE_DIR}/libiio/build/libiio.so"

# ----------------------------------------
# Destination folders — relative to DEST_PROJ_ROOT
# ----------------------------------------
KISSFFT_DEST="${DEST_PROJ_ROOT}/kissfft"
LIQUIDDSP_DEST="${DEST_PROJ_ROOT}/liquid-dsp"
LIBIIO_DEST="${DEST_PROJ_ROOT}/libiio"

# ----------------------------------------
# FUNCTION TO COPY FILES
# ----------------------------------------
copy_library() {
    local src=$1
    local dest=$2

    if [ ! -f "$src" ]; then
        echo "Source file does not exist: $src"
        return 1
    fi

    mkdir -p "$dest"
    cp -v "$src" "$dest/"
    if [ $? -eq 0 ]; then
        echo "Copied $src → $dest"
    else
        echo "Failed to copy $src"
    fi
}

# ----------------------------------------
# MAIN EXECUTION
# ----------------------------------------
echo "Starting library copy process..."
echo "Disk path: $DISK_PATH"
echo "Library source compile dir: $LIB_SRC_COMPILE_DIR"
echo "Destination project root: $DEST_PROJ_ROOT"
echo "KISSFFT_SRC : $KISSFFT_SRC"
echo "KISSFFT_SRC : $KISSFFT_DEST"






copy_library "$KISSFFT_SRC" "$KISSFFT_DEST"

#exit 1

copy_library "$LIQUIDDSP_SRC" "$LIQUIDDSP_DEST"
copy_library "$LIBIIO_SRC" "$LIBIIO_DEST"

echo ""
echo "Library copy process completed."
