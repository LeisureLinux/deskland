#!/bin/sh
# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0
#
# Enrols one user from the environment and starts deskland-server on the
# test desktop. Anything after the image name is passed to deskland-server,
# so the codec and the log level can be chosen:
#
#   podman run ... deskland --gfx-codec avc420 --log-level debug
#
# DESKLAND_USER / DESKLAND_PASSWORD  the one account the image enrols
# DESKLAND_DOMAIN                   pin a domain (empty matches any)
# DESKLAND_PORT                     default 3389
# DESKLAND_ALLOW_TLS_ONLY           any value: also admit clients without
#                                  NLA, which then reach the desktop
#                                  without logging in
set -eu

port=${DESKLAND_PORT:-3389}
user=${DESKLAND_USER:-deskland}
password=${DESKLAND_PASSWORD:-}

if [ -z "$password" ]; then
    # A random one rather than a default everybody knows: the log says what
    # it is, and a client can use it.
    password=$(tr -dc 'A-Za-z0-9' </dev/urandom | head -c 16)
    echo "deskland: no DESKLAND_PASSWORD given; the password for $user is $password"
fi

# No prompting in a container: desklandctl reads the first line of stdin.
printf '%s\n' "$password" |
    desklandctl passwd "$user" ${DESKLAND_DOMAIN:+--domain "$DESKLAND_DOMAIN"} --stdin

set -- --port "$port" ${DESKLAND_ALLOW_TLS_ONLY:+--allow-tls-only} "$@"
# A container has one process and it must be the server, so that a stop
# signal reaches it.
exec deskland-server "$@"
