cmake_minimum_required(VERSION 3.20)

project(otl_test C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(OTL_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

# Link compile_commands.json into the repo root so clangd finds it
# (also for otl_tui.h, which lives outside test/)
file(CREATE_LINK
  ${CMAKE_BINARY_DIR}/compile_commands.json
  ${OTL_ROOT}/compile_commands.json
  SYMBOLIC
)

# Test-side helpers (terminal IO for the interface callbacks)
add_library(otl_test_common STATIC
  ${CMAKE_CURRENT_SOURCE_DIR}/common/common.c
)
target_include_directories(otl_test_common PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/common
)

# otl_tui.h
add_executable(tui
  ${CMAKE_CURRENT_SOURCE_DIR}/tui.c
)
target_include_directories(tui PRIVATE ${OTL_ROOT})
target_link_libraries(tui PRIVATE otl_test_common)
target_compile_options(tui PRIVATE -Wall -Wextra)
