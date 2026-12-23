# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0

deskland_base_lib = static_library(
  'deskland-base',
  'ber.cpp',
  'error.cpp',
  'hexdump.cpp',
  'log.cpp',
  'per.cpp',
  'text.cpp',
  include_directories: deskland_inc,
  cpp_args: deskland_safe_buffer_args,
)

deskland_base_dep = declare_dependency(
  link_with: deskland_base_lib,
  include_directories: deskland_inc,
)
