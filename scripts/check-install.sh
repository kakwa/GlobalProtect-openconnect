#!/bin/bash -e
# Install an existing build (see ./scripts/build.sh) into a temporary directory
# and check the configuration files it installs, so a broken gp.conf, vpnc-script
# hook or NetworkManager drop-in fails CI instead of a user's VPN.

cd "$(dirname "$0")/.."

destdir=$(mktemp -d)
trap 'rm -rf "$destdir"' EXIT

DESTDIR="$destdir" ./cmakew --install build >/dev/null

fail() {
    echo "check-install: $*" >&2
    exit 1
}

gp_conf="$destdir/etc/gpservice/gp.conf"
[ -f "$gp_conf" ] || fail "gp.conf not installed"
[ "$(grep -c '^\[\*\]$' "$gp_conf")" -eq 1 ] || fail "gp.conf must have exactly one [*] section"
grep -q '^openconnect-args=.*--interface=gpd0' "$gp_conf" || fail "gp.conf must start the Tunnel on gpd0"

for reason in connect disconnect; do
    hook="$destdir/etc/vpnc/$reason.d/gpservice-resolved"
    [ -f "$hook" ] || fail "vpnc-script hook not installed in $reason.d"
    sh -n "$hook" || fail "vpnc-script hook in $reason.d is not valid sh"
done

nm_conf="$destdir/usr/lib/NetworkManager/conf.d/90-gpservice.conf"
[ -f "$nm_conf" ] || fail "NetworkManager drop-in not installed"
grep -q '^match-device=interface-name:gpd0$' "$nm_conf" || fail "NetworkManager drop-in must match gpd0"
# A [keyfile] unmanaged-devices line would replace the distribution's list.
! grep -q '^[[:space:]]*unmanaged-devices' "$nm_conf" || fail "NetworkManager drop-in must not set keyfile.unmanaged-devices"

echo "check-install: OK"
