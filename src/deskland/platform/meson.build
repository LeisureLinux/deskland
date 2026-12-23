# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0

# Capture and input backends (docs/PLAN.md §3.3): the portable part, with the
# backend interface, the scancode table and the input translator.
deskland_platform_lib = static_library(
  'deskland-platform',
  'input_translator.cpp',
  'keymap.cpp',
  include_directories: deskland_inc,
  dependencies: [deskland_proto_dep, deskland_channels_dep],
  cpp_args: deskland_safe_buffer_args,
)

deskland_platform_dep = declare_dependency(
  link_with: deskland_platform_lib,
  include_directories: deskland_inc,
  dependencies: [deskland_proto_dep, deskland_channels_dep],
)
