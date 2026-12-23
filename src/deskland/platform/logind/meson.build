# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0

# The seat side of a local session (docs/PLAN.md §3.3): logind's view of who
# has the screen at the machine, and the display manager's greeter. Shared by
# the compositor backends — taking a local session over works the same way on
# GNOME and on Plasma. Built on the portal backend's sd-bus wrapper, so it
# needs only that. Linux only.
deskland_platform_logind_dep = dependency('', required: false)
if deskland_platform_portal_dep.found()
  deskland_platform_logind_lib = static_library(
    'deskland-platform-logind',
    'seat.cpp',
    include_directories: deskland_inc,
    dependencies: deskland_platform_portal_dep,
  )

  deskland_platform_logind_dep = declare_dependency(
    link_with: deskland_platform_logind_lib,
    include_directories: deskland_inc,
    dependencies: deskland_platform_portal_dep,
  )
endif
