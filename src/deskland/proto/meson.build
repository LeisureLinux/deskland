# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0

# Sans-IO PDU codecs for both roles (docs/PLAN.md §3.1).
deskland_proto_lib = static_library(
  'deskland-proto',
  'autodetect.cpp',
  'bitmap.cpp',
  'capabilities.cpp',
  'client_info.cpp',
  'fastpath.cpp',
  'framing.cpp',
  'gcc.cpp',
  'input.cpp',
  'license.cpp',
  'mcs.cpp',
  'pointer.cpp',
  'save_session_info.cpp',
  'security.cpp',
  'share.cpp',
  'x224.cpp',
  include_directories: deskland_inc,
  dependencies: deskland_base_dep,
  cpp_args: deskland_safe_buffer_args,
)

deskland_proto_dep = declare_dependency(
  link_with: deskland_proto_lib,
  include_directories: deskland_inc,
  dependencies: deskland_base_dep,
)
