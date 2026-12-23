# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0

# The session loop lives in a library so the end-to-end test can drive it.
app_sources = files(
  'deskland-server/clipboard_relay.cpp',
  'deskland-server/desktop.cpp',
  'deskland-server/desktop_session.cpp',
  'deskland-server/input_thread.cpp',
  'deskland-server/nla.cpp',
  'deskland-server/playback_thread.cpp',
  'deskland-server/privsep_process.cpp',
  'deskland-server/sandbox.cpp',
  'deskland-server/session.cpp',
  'deskland-server/session_audio.cpp',
  'deskland-server/session_camera.cpp',
  'deskland-server/transport.cpp',
  'deskland-server/unix_socket.cpp',
)
app_deps = [deskland_server_dep, deskland_auth_dep, deskland_platform_dep]
app_args = []
# Session audio through the user's PipeWire.
if deskland_pipewire_audio_dep.found()
  app_deps += deskland_pipewire_audio_dep
  app_args += '-DDESKLAND_HAVE_PIPEWIRE_AUDIO=1'
endif
# Sharing the running desktop (--share) needs the portal backend.
if deskland_platform_portal_dep.found()
  app_sources += files('deskland-server/portal_desktop.cpp')
  app_deps += deskland_platform_portal_dep
  app_args += '-DDESKLAND_HAVE_PORTAL=1'
endif
# Headless desktops for multi-session (headless.hpp): the dispatcher, the
# test pattern desktop, and one backend per compositor family. A backend is
# built when its file is there, its option allows it and its dependencies
# are found; the missing ones get stub factories (headless_unavailable.cpp)
# that fail with Errc::unsupported.
fs = import('fs')
app_sources += files('deskland-server/headless.cpp', 'deskland-server/test_desktop.cpp')
# Each backend's platform library (src/deskland/platform/<name>/) defines its
# dependency object; where it does not exist, the backend is not built.
not_found_dep = dependency('', required: false)
headless_backends = [
  # name, define, dependencies it needs
  ['gnome', 'DESKLAND_HAVE_GNOME_HEADLESS', [get_variable('deskland_platform_mutter_dep', not_found_dep)]],
  ['plasma', 'DESKLAND_HAVE_PLASMA_HEADLESS', [get_variable('deskland_platform_kwin_dep', not_found_dep)]],
  ['wlroots', 'DESKLAND_HAVE_WLROOTS_HEADLESS', [get_variable('deskland_platform_wlroots_dep', not_found_dep)]],
]
headless_built = {}
headless_missing = false
foreach backend : headless_backends
  name = backend[0]
  source = 'deskland-server' / name + '_headless.cpp'
  deps_found = true
  foreach dep : backend[2]
    deps_found = deps_found and dep.found()
  endforeach
  opt = get_option('headless-' + name)
  if fs.is_file(source) and opt.allowed() and deps_found
    app_sources += files(source)
    app_deps += backend[2]
    app_args += '-D' + backend[1] + '=1'
    headless_built += {name: true}
  else
    if opt.enabled()
      error('-Dheadless-@0@=enabled, but @1@ or its dependencies are missing'.format(name, source))
    endif
    headless_built += {name: false}
    headless_missing = true
  endif
endforeach
if headless_missing
  app_sources += files('deskland-server/headless_unavailable.cpp')
endif
summary(headless_built, section: 'Headless desktops', bool_yn: true)
if deskland_platform_kwin_dep.found()
  app_sources += files('deskland-server/plasma_headless.cpp')
  app_deps += deskland_platform_kwin_dep
  app_args += '-DDESKLAND_HAVE_KWIN=1'
endif
if deskland_platform_kwin_dep.found()
  # Lets KWin grant screen casting to the installed programs that attach to a
  # running Plasma session. One entry each: KWin matches the executable path.
  foreach program : ['deskland-server', 'deskland-agent']
    configure_file(
      input: meson.project_source_root() / 'data' / 'org.deskland.server.desktop.in',
      output: 'org.deskland.@0@.desktop'.format(program.split('-')[1]),
      configuration: {
        'BINDIR': get_option('prefix') / get_option('bindir'),
        'PROGRAM': program,
      },
      install: true,
      install_dir: get_option('datadir') / 'applications',
    )
  endforeach
endif

deskland_app_lib = static_library(
  'deskland-app',
  app_sources,
  dependencies: app_deps,
  cpp_args: app_args,
)

deskland_app_dep = declare_dependency(
  link_with: deskland_app_lib,
  include_directories: include_directories('deskland-server'),
  compile_args: app_args,
  dependencies: app_deps,
)

# sd-bus for logind, GDM, the users' service managers and the takeover
# prompt (org.freedesktop.Notifications); optional and Linux only.
libsystemd_dep = dependency('libsystemd', required: false, include_type: 'system')

# deskland-agent, the per-user session process of desklandd (docs/ROADMAP.md
# M7); its logic is a library for the tests.
agent_deps = [deskland_app_dep, dependency('threads')]
agent_args = []
if libsystemd_dep.found()
  agent_deps += libsystemd_dep
  agent_args += '-DDESKLAND_HAVE_LIBSYSTEMD=1'
endif
# agent.cpp calls platform::logind::user_session_locked() (seat takeover), so
# it needs the logind library too -- not only the daemon. Without this the
# link fails with an undefined reference whenever the portal backend is
# unavailable and logind_dep resolves to the empty placeholder.
if deskland_platform_logind_dep.found()
  agent_deps += deskland_platform_logind_dep
endif
deskland_agent_lib = static_library(
  'deskland-agent',
  'deskland-agent/agent.cpp',
  'deskland-agent/prompt.cpp',
  'deskland-agent/unlock.cpp',
  dependencies: agent_deps,
  cpp_args: agent_args,
)
deskland_agent_dep = declare_dependency(
  link_with: deskland_agent_lib,
  include_directories: include_directories('deskland-agent'),
  compile_args: agent_args,
  dependencies: agent_deps,
)
deskland_agent_exe = executable(
  'deskland-agent',
  'deskland-agent/main.cpp',
  dependencies: deskland_agent_dep,
  install: true,
)

deskland_server_exe = executable(
  'deskland-server',
  'deskland-server/main.cpp',
  dependencies: [deskland_app_dep, dependency('threads')],
  install: true,
)

# desklandd, the multi-session daemon (docs/ROADMAP.md M7). So far only its
# configuration; the executable follows in S1. toml++ is header-only; the
# wrap stands in where the distribution has no package.
tomlplusplus_dep = dependency(
  'tomlplusplus',
  version: '>= 3.3',
  allow_fallback: true,
  include_type: 'system',
  # The wrap's deprecated boolean compile_library has no default and so is
  # true, which builds a shared library (with our -Werror, which its code
  # does not survive under Clang 17 and later). Header-only is all we need.
  default_options: ['build_lib=false', 'compile_library=false', 'werror=false'],
)
# sd-login and sd-bus (above) for logind, GDM and the users' service
# managers, and libpam for deskland's own login sessions: both optional,
# Linux only.
daemon_deps = [tomlplusplus_dep, deskland_app_dep, dependency('threads')]
daemon_args = []
if libsystemd_dep.found()
  daemon_deps += libsystemd_dep
  daemon_args += '-DDESKLAND_HAVE_LIBSYSTEMD=1'
endif
pam_dep = cxx.find_library(
  'pam',
  required: get_option('pam').require(host_machine.system() == 'linux', error_message: 'PAM sessions are Linux-only'),
  has_headers: ['security/pam_appl.h'],
)
if pam_dep.found()
  daemon_deps += pam_dep
  daemon_args += '-DDESKLAND_HAVE_PAM=1'
endif
# The seat and the display manager's greeter: desklandd switches the seat to a
# login screen on behalf of an agent, which as the session's own user is
# refused it (broker::SeatGreeter).
if deskland_platform_logind_dep.found()
  daemon_deps += deskland_platform_logind_dep
  daemon_args += '-DDESKLAND_HAVE_LOGIND_SEAT=1'
endif
deskland_daemon_lib = static_library(
  'deskland-daemon',
  'desklandd/config.cpp',
  'desklandd/consent.cpp',
  'desklandd/daemon.cpp',
  'desklandd/enrol.cpp',
  'desklandd/launcher.cpp',
  'desklandd/logind.cpp',
  'desklandd/metrics.cpp',
  'desklandd/registry.cpp',
  'desklandd/session_store.cpp',
  'desklandd/session_view.cpp',
  'desklandd/seat_takeover.cpp',
  dependencies: daemon_deps,
  cpp_args: daemon_args,
)
deskland_daemon_dep = declare_dependency(
  link_with: deskland_daemon_lib,
  include_directories: include_directories('desklandd'),
  dependencies: daemon_deps,
)
# The PAM module the display manager's account stack asks through, so that
# a client holding a session is asked before somebody at the machine takes
# it back ([policy] seat_takeover). Installed beside the other PAM modules;
# nothing uses it until it is named in a PAM service.
if pam_dep.found() and libsystemd_dep.found()
  shared_module(
    'pam_deskland',
    'deskland-pam/pam_deskland.c',
    name_prefix: '',
    dependencies: [pam_dep, libsystemd_dep],
    install: true,
    install_dir: get_option('libdir') / 'security',
  )
endif

desklandd_exe = executable(
  'desklandd',
  'desklandd/main.cpp',
  dependencies: deskland_daemon_dep,
  cpp_args: '-DDESKLAND_AGENT_PATH="@0@"'.format(get_option('prefix') / get_option('bindir') / 'deskland-agent'),
  install: true,
  install_dir: get_option('sbindir'),
)
summary({'libsystemd (logind, GDM)': libsystemd_dep.found(), 'PAM sessions': pam_dep.found()},
  section: 'desklandd', bool_yn: true)

# desklandctl passwd without a user name enrols the caller through desklandd's
# D-Bus API, where libsystemd's sd-bus is there.
desklandctl_deps = [deskland_auth_dep]
desklandctl_args = []
if libsystemd_dep.found()
  desklandctl_deps += libsystemd_dep
  desklandctl_args += '-DDESKLAND_HAVE_LIBSYSTEMD=1'
endif
executable(
  'desklandctl',
  'desklandctl/main.cpp',
  dependencies: desklandctl_deps,
  cpp_args: desklandctl_args,
  install: true,
)
