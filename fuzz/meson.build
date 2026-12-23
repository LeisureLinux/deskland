# SPDX-FileCopyrightText: 2026 Maximilian Kenfenheuer
# SPDX-License-Identifier: Apache-2.0

# Every parser of network input gets a target here (CONTRIBUTING.md): the
# source is fuzz_<name>.cpp and the seeds live in corpus/<name>/.
fuzz_targets = {
  'audin': deskland_channels_dep,
  'autodetect': deskland_server_dep,
  'avc420': deskland_codec_dep,
  'ber': deskland_base_dep,
  'broker': deskland_server_dep,
  'clear': deskland_codec_dep,
  'cliprdr': [deskland_channels_dep, deskland_codec_dep],
  'per': deskland_base_dep,
  'credssp': deskland_auth_dep,
  'disp': deskland_server_dep,
  'drdynvc': deskland_channels_dep,
  'ntlm': deskland_auth_dep,
  'mcs_gcc': deskland_proto_dep,
  'input': deskland_proto_dep,
  'planar': deskland_codec_dep,
  'pointer': deskland_proto_dep,
  'privsep': deskland_server_dep,
  'progressive': deskland_codec_dep,
  'rdpecam': deskland_server_dep,
  'rdpei': deskland_channels_dep,
  'rdpgfx': deskland_channels_dep,
  'rdpsnd': deskland_channels_dep,
  'save_session_info': deskland_proto_dep,
  'server': deskland_server_dep,
  'share': deskland_proto_dep,
  'svc': deskland_channels_dep,
  'x224': deskland_proto_dep,
  'zgfx': deskland_codec_dep,
}

foreach name, dep : fuzz_targets
  if get_option('fuzzing')
    executable(
      'fuzz-' + name,
      'fuzz_' + name + '.cpp',
      dependencies: dep,
      link_args: '-fsanitize=fuzzer',
    )
  else
    # Without libFuzzer, replay the seed corpus so every build exercises the
    # targets (and sanitizer builds check them).
    replay = executable(
      'fuzz-' + name,
      'fuzz_' + name + '.cpp',
      'standalone_main.cpp',
      dependencies: dep,
    )
    test('corpus-' + name, replay, args: [meson.current_source_dir() / 'corpus' / name], suite: 'fuzz-corpus')
  endif
endforeach
