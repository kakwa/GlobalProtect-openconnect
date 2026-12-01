#!/bin/bash -e

./scripts/build.sh

sudo ./cmakew --install build
# The install writes its manifest into the build tree as root; give it back, so
# later builds and ./scripts/check-install.sh can write it.
sudo chown "$(id -u):$(id -g)" build/install_manifest.txt

sudo systemctl enable gpservice.service
sudo systemctl daemon-reload
sudo systemctl restart gpservice.service

# Apply the NetworkManager configuration that leaves the Tunnel interface alone.
if systemctl is-active --quiet NetworkManager; then
    sudo systemctl reload NetworkManager
fi

echo -e "\nSuccess. You can launch the GlobalProtect VPN client from the application dashboard.\n"