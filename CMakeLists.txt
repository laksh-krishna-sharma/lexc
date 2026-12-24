cmake_minimum_required(VERSION 3.10)
project(MyApp C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Export compile_commands.json (required for clang-tidy linting)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(app main.c)

# Enable strict type checking, extra warnings, and treat warnings as errors
target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic -Werror)
