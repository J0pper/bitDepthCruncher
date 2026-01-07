project(
  'bitDepthCruncher',
  'c',
  default_options: [
    'default_library=static',
    'buildtype=debug',
    'warning_level=3',
    'optimization=0',
  ]
)

cc = meson.get_compiler('c')

math_dep = cc.find_library('m', static: true, required: true)
math_dep = cc.find_library('m', static: true, required: true)

subdir('src')

executable('main', sources, dependencies: [math_dep], include_directories: include_directories('include'))
