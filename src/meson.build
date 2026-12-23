# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0

# Libraries follow docs/PLAN.md §3.1.
subdir('deskland/base')
subdir('deskland/proto')
subdir('deskland/channels')
subdir('deskland/codec')
subdir('deskland/video')
subdir('deskland/audio')
subdir('deskland/auth')
subdir('deskland/platform')
subdir('deskland/server')
subdir('deskland/platform/portal')
# Shared by the compositor backends: the seat and the display manager.
subdir('deskland/platform/logind')
# wlroots first: its generated Wayland protocol code is shared with KWin,
# which speaks some of the same protocols.
subdir('deskland/platform/wlroots')
subdir('deskland/platform/kwin')
subdir('deskland/platform/mutter')
