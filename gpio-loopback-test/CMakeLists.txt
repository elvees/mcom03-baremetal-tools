cmake_minimum_required(VERSION 3.15)

project(Gpio_Loopback_Test ASM C)


if(NOT DEFINED CONFIG_ARCH)
    message(FATAL_ERROR "CONFIG_ARCH is not set!")
endif()

set(CONFIG_RAM_ADDR ${RAM_ADDR})

function(build_and_install target_name additional_compile_defs text_region)
    set(ld_script "${CMAKE_CURRENT_BINARY_DIR}/${target_name}.ld")
    set(map_file  "${CMAKE_CURRENT_BINARY_DIR}/${target_name}.map")
    set(dis_file  "${CMAKE_CURRENT_BINARY_DIR}/${target_name}.dis")
    set(bin_file  "${CMAKE_CURRENT_BINARY_DIR}/${target_name}.bin")

    file(READ "${PROJECT_SOURCE_DIR}/link.ld.in" LD_CONTENT)
    string(REPLACE "CONFIG_REGION" "${text_region}" LD_CONTENT "${LD_CONTENT}")
    string(REPLACE "CONFIG_ARCH" "${CONFIG_ARCH}" LD_CONTENT "${LD_CONTENT}")
    string(REPLACE "CONFIG_RAM_ADDR" "${CONFIG_RAM_ADDR}" LD_CONTENT "${LD_CONTENT}")
    file(WRITE "${ld_script}" "${LD_CONTENT}")

    add_executable(${target_name}
        ../common/start-${CONFIG_ARCH}.S
        main.c
        test_gpio_loopback.c
        test_smarc_r3_0_0_smarccb_r3_3_0.c
        test_q7_r3_3_0_q7cb_r3_3_0.c
        board_config.c
        rpi_gpio.c
        rpi_gpio_bindings.c
        i2c_gpio_expander.c
        tap.c
        ../common/uart.c
        ../common/delay.c
        ../common/i2c.c
        ../common/mfbsp.c
    )

    target_include_directories(${target_name} PRIVATE ../common)

    if(additional_compile_defs)
        target_compile_definitions(${target_name} PRIVATE ${additional_compile_defs})
    endif()

    target_link_options(${target_name} PRIVATE
        "-Wl,-Map=${map_file}"
        "-T${ld_script}"
    )
    set_target_properties(${target_name} PROPERTIES
        SUFFIX ".elf"
        LINK_DEPENDS "${ld_script}"
        ADDITIONAL_CLEAN_FILES "${map_file};${dis_file};${bin_file};${ld_script}"
    )

    add_custom_command(TARGET ${target_name} POST_BUILD
        COMMAND ${CMAKE_OBJDUMP} -S $<TARGET_FILE:${target_name}> > "${dis_file}"
        COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${target_name}> "${bin_file}"
        BYPRODUCTS "${dis_file}" "${bin_file}"
        COMMENT "Generating disassembly and binary for ${target_name}"
    )

    install(TARGETS ${target_name} DESTINATION .)
    install(FILES
        "${bin_file}"
        ${PROJECT_SOURCE_DIR}/gpio-loopback-test-run.mdb
        DESTINATION .
    )
endfunction()

if(CONFIG_ARCH STREQUAL "mips")
    build_and_install(gpio-loopback-test-jtag "" ram)
endif()
