cmake_minimum_required(VERSION 3.15)

project(Gpio_Loopback_Test ASM C)

include_directories(../common)

set(REGIONS xip${XIP_NOM} ram)
if(${CONFIG_ARCH} STREQUAL "aarch64")
    set(REGIONS ${REGIONS} uboot)
endif()

foreach(REGION IN ITEMS ${REGIONS})
    if(${REGION} STREQUAL "uboot")
        set(CONFIG_RAM_ADDR ${ELF_LOAD_ADDR})
        set(CONFIG_REGION "ram")
    else()
        set(CONFIG_RAM_ADDR ${RAM_ADDR})
        set(CONFIG_REGION ${REGION})
    endif()

    set(FNAME gpio-loopback-test-${CONFIG_ARCH}-${REGION})

    add_executable(
        ${FNAME}.elf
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

    set_target_properties(${FNAME}.elf
        PROPERTIES LINK_FLAGS "-Wl,-Map=${FNAME}.map -T ${FNAME}.ld")

    add_custom_command(
        TARGET ${FNAME}.elf PRE_BUILD
        COMMAND cp ${PROJECT_SOURCE_DIR}/link.ld.in ${FNAME}.ld
        COMMAND sed -i 's/CONFIG_REGION/${CONFIG_REGION}/g' ${FNAME}.ld
        COMMAND sed -i 's/CONFIG_ARCH/${CONFIG_ARCH}/g' ${FNAME}.ld
        COMMAND sed -i 's/CONFIG_RAM_ADDR/${CONFIG_RAM_ADDR}/g' ${FNAME}.ld
        BYPRODUCTS ${FNAME}.ld ${FNAME}.map)

    add_custom_command(TARGET ${FNAME}.elf POST_BUILD COMMAND ${CMAKE_OBJDUMP}
        -S ${FNAME}.elf > ${FNAME}.dis
        BYPRODUCTS ${FNAME}.dis)

    add_custom_command(TARGET ${FNAME}.elf POST_BUILD COMMAND ${CMAKE_OBJCOPY}
        -O binary ${FNAME}.elf ${FNAME}.bin
        BYPRODUCTS ${FNAME}.bin)

    if(NOT ${REGION} STREQUAL "uboot")
    # Use system objcopy because objcopy from MIPS try to use 64-bit addresses
        add_custom_command(TARGET ${FNAME}.elf POST_BUILD COMMAND objcopy
            -O ihex ${FNAME}.elf ${FNAME}.hex
            BYPRODUCTS ${FNAME}.hex)
    endif()

    install(TARGETS ${FNAME}.elf DESTINATION .)
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${FNAME}.bin DESTINATION .)
endforeach()
