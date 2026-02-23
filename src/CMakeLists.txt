add_executable(angle main.c)

set_property(TARGET angle PROPERTY C_CLANG_TIDY
    "clang-tidy;-p;${CMAKE_BINARY_DIR}"
)

target_compile_options(angle PRIVATE
    -Wall -Wextra -Wpedantic
    -Wstrict-prototypes
    -Wmissing-prototypes
)

target_link_libraries(angle PRIVATE HackRF::hackrf)