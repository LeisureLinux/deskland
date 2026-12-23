# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0

# Process glue under apps/: local sockets and desklandd's configuration.
unit_test_sources += files(
  'test_agent.cpp',
  'test_clipboard_relay.cpp',
  'test_consent.cpp',
  'test_daemon_config.cpp',
  'test_input_thread.cpp',
  'test_playback_thread.cpp',
  'test_launcher.cpp',
  'test_metrics.cpp',
  'test_session_store.cpp',
  'test_session_view.cpp',
  'test_registry.cpp',
  'test_seat_takeover.cpp',
  'test_unix_socket.cpp',
)
unit_test_deps += [deskland_app_dep, deskland_daemon_dep, deskland_agent_dep, dependency('threads')]
