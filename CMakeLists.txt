cmake_minimum_required(VERSION 4.0)

project(sinibin)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sinibin src/main.cc src/sinibin.cc)
target_include_directories(sinibin PRIVATE include)

add_custom_target(sinibin_gen)

set(SINIBIN_GEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/include")
set(SINIBIN_GEN_DIR "${SINIBIN_GEN_DIR}" PARENT_SCOPE)

file(MAKE_DIRECTORY ${SINIBIN_GEN_DIR})

function(sinibin_add FILE VARNAME)
    set(OUT ${SINIBIN_GEN_DIR}/${VARNAME}.h)
    set(INP ${CMAKE_SOURCE_DIR}/${FILE})

    add_custom_command(
        OUTPUT "${OUT}"
        COMMAND $<TARGET_FILE:sinibin>
            "${CMAKE_SOURCE_DIR}/${FILE}"
            "${VARNAME}"
            "${SINIBIN_GEN_DIR}"
        DEPENDS sinibin "${INP}"
        VERBATIM
    )

    add_custom_target(SiniBinRun_${VARNAME} DEPENDS "${OUT}")

    add_dependencies(sinibin_gen SiniBinRun_${VARNAME})

endfunction()

function(sinibin_add_txt FILE VARNAME)
    set(OUT ${SINIBIN_GEN_DIR}/${VARNAME}.h)
    set(INP ${CMAKE_SOURCE_DIR}/${FILE})

    add_custom_command(
        OUTPUT "${OUT}"
        COMMAND $<TARGET_FILE:sinibin>
            "${CMAKE_SOURCE_DIR}/${FILE}"
            "${VARNAME}"
            "${SINIBIN_GEN_DIR}"
            "plaintext"
        DEPENDS sinibin "${INP}"
        VERBATIM
    )

    add_custom_target(SiniBinRun_${VARNAME} DEPENDS "${OUT}")

    add_dependencies(sinibin_gen SiniBinRun_${VARNAME})

endfunction()

add_library(sinibin_headers INTERFACE)
target_include_directories(sinibin_headers INTERFACE "${SINIBIN_GEN_DIR}")

