#!/bin/bash

set -e

echo "================================"
echo "    LCD DOOM Setup Script"
echo "================================"

echo -e "\n[1/5] Updating package lists..."
sudo apt-get update

echo -e "\n[2/5] Installing system dependencies..."
sudo apt-get install -y build-essential libopencv-dev python3-venv python3-pip xvfb chocolate-doom wget xdotool

echo -e "\n[3/5] Setting up Python virtual environment (myenv)..."
if [ ! -d "myenv" ]; then
    python3 -m venv myenv
    echo "Virtual environment created."
else
    echo "Virtual environment already exists. Skipping creation."
fi

source myenv/bin/activate
echo "Installing Python packages..."
pip install --upgrade pip
pip install mss opencv-python numpy pyserial
deactivate

echo -e "\n[4/5] Checking for doom1.wad..."
if [ ! -f "doom1.wad" ]; then
    echo "doom1.wad not found! Downloading the Shareware version..."
    wget -q --show-progress -O doom1.wad https://distro.ibiblio.org/slitaz/tinycd/games/doom/doom1.wad
else
    echo "doom1.wad found."
fi

echo -e "\n[5/5] Compiling the C++ LCD Simulator..."
make clean || true 
make

echo -e "\nSetting executable permissions for run_pipeline.sh..."
chmod +x run_pipeline.sh

echo "Setup Complete! You are ready to play"
echo "To launch the simulator, run: ./run_pipeline.sh"