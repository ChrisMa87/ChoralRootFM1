#!/usr/bin/env bash
# One-command WSL2 (Ubuntu) build & local web-installer script for ChoralRoot 0.46-OP1
set -euo pipefail
cd "$(dirname "$0")"

echo "=== [1/4] Checking Python & build dependencies ==="
if ! command -v python3 >/dev/null 2>&1 || ! command -v gcc >/dev/null 2>&1; then
    echo "Installing python3, pip, build-essential, libfribidi-dev, libraqm-dev..."
    sudo apt-get update
    sudo apt-get install -y python3 python3-pip python3-venv build-essential curl unzip libfribidi-dev libraqm-dev
fi

if ! python3 -c "import PIL, fontTools" >/dev/null 2>&1; then
    echo "Installing Pillow & fontTools into .wsl-venv..."
    python3 -m venv .wsl-venv
    .wsl-venv/bin/pip install --upgrade pip
    .wsl-venv/bin/pip install Pillow==11.1.0 fonttools==4.66.1
    export PYTHON="$PWD/.wsl-venv/bin/python3"
else
    export PYTHON="$(command -v python3)"
fi

echo "=== [2/4] Checking JieLi AC791N toolchain ==="
if [ ! -x "$HOME/.jieli/toolchain/pi32v2/bin/clang" ]; then
    echo "Downloading JieLi Linux toolchain..."
    sh tools/get_toolchain.sh
fi

echo "=== [3/4] Building ChoralRoot 0.46-OP1 firmware (.fwsc) ==="
./build.sh

echo ""
echo "SUCCESS! Firmware built at: $PWD/build/choralroot.fwsc"
echo ""
echo "=== [4/4] Preparing local Web Installer (http://localhost:8000/webapp/installer/) ==="
"$PYTHON" web/make_site.py build/choralroot.fwsc dev build/site
echo "Open in Chrome or Edge: http://localhost:8000/webapp/installer/"
echo "Connect your M-VAVE FM-1 via USB-C data cable, back up first, then click Install!"
"$PYTHON" -m http.server 8000 --directory build/site
