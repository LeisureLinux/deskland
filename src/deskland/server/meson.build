# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0

# Server session engine (docs/PLAN.md §3.1): the sans-IO connection state
# machine, frame encoding and the synthetic test backend.
deskland_server_lib = static_library(
  'deskland-server',
  'audio_input.cpp',
  'audio_playback.cpp',
  'autodetect.cpp',
  'broker.cpp',
  'camera.cpp',
  'clipboard_bridge.cpp',
  'clipboard_files.cpp',
  'compositor.cpp',
  'connection.cpp',
  'cursor_encoder.cpp',
  'display_control.cpp',
  'display_layout.cpp',
  'dynamic_channels.cpp',
  'frame_encoder.cpp',
  'frame_scheduler.cpp',
  'graphics_pipeline.cpp',
  'latency.cpp',
  'loopback_clipboard.cpp',
  'preauth.cpp',
  'privsep.cpp',
  'quality_controller.cpp',
  'scroll_detector.cpp',
  'test_pattern.cpp',
  'touch_input.cpp',
  include_directories: deskland_inc,
  dependencies: [deskland_proto_dep, deskland_codec_dep, deskland_channels_dep, deskland_video_dep, deskland_audio_dep],
  cpp_args: deskland_safe_buffer_args,
)

deskland_server_dep = declare_dependency(
  link_with: deskland_server_lib,
  include_directories: deskland_inc,
  dependencies: [deskland_proto_dep, deskland_codec_dep, deskland_channels_dep, deskland_video_dep, deskland_audio_dep],
)
