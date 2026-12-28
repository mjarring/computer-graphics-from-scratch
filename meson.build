# Setup project
project('graphics', 'cpp', default_options : ['cpp_std=c++17', 'warning_level=everything', 'werror=true'])

# Disable C++98 compatibility warnings
cpp = meson.get_compiler('cpp')
no_cpp98_args = cpp.get_supported_arguments([
  '-Wno-c++98-compat',
  '-Wno-c++98-compat-pedantic',
])

add_project_arguments(no_cpp98_args, language : 'cpp')

# Disable padding warnings
no_padding_args = cpp.get_supported_arguments([
  '-Wno-padded'
])
add_project_arguments(no_padding_args, language : 'cpp')

# Disable unused function warnings
#no_unused_function = cpp.get_supported_arguments([
#  '-Wno-unused-function'
#])
#add_project_arguments(no_unused_function, language: 'cpp')

# Dependencies
sdl3 = dependency('sdl3')

# Executables
executable('raytracer', 'src/raytrace_main.cpp', dependencies : sdl3)
executable('rasterizer', 'src/rasterizer_main.cpp', dependencies : sdl3)
