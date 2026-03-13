project('durian_toolkit', 'c', version: '0.1.0', default_options: ['warning_level=2', 'default_library=shared'])

cc = meson.get_compiler('c')
add_project_arguments([
  '-Wall',
  '-Wextra',
  '-pedantic',
  # '-DNDEBUG'
  ],
  language : 'c')

incdir = include_directories('include')

subdir('include')
subdir('src')

source_files = []
source_files += durian_headers
source_files += durian_sources

wayland_client = dependency('wayland-client')
wayland_protocols = dependency('wayland-protocols')
xkbcommon_dep = dependency('xkbcommon')

wayland_mod = import('wayland')

xml = wayland_mod.find_protocol('xdg-shell')
xdg_shell = wayland_mod.scan_xml(xml)

libdurian_toolkit = library(
  'durian',
  source_files,
  xdg_shell,
  include_directories : [incdir],
  dependencies : [wayland_client, wayland_protocols, xkbcommon_dep],
  install : false
)
libdurian_toolkit_dep = declare_dependency(
  link_with : libdurian_toolkit,
  include_directories : incdir,
  )

subdir('test')
