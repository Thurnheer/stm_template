function(generate_elf project_name)


if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")

    # generate elf
	add_custom_command(TARGET ${project_name} POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy ${project_name} ${project_name}.elf)

    # print size of binary
    add_custom_command(TARGET ${project_name} POST_BUILD COMMAND arm-none-eabi-size ${project_name}.elf)
	
    # generate intel hex and binary file
    add_custom_command(TARGET ${project_name} POST_BUILD
        COMMAND arm-none-eabi-objcopy -O ihex ${project_name} ${project_name}.hex
    )

    # calculate and add crc to end of hex file (TODO set start and end adress through linker script)
    if(${CMAKE_SYSTEM_PROCESSOR} MATCHES XMC4X00)
        add_custom_command(TARGET ${project_name} POST_BUILD
            COMMAND srec_cat ${project_name}.hex -intel -Byte_swap 4 -crop 0x0C020000 0x0C1BFFFC -fill 0x00 0x0C020000 0x0C1BFFFC -Bit_Reverse -crc32_little_endian 0x0C1BFFFC -xmodem -bit-reverse -xor 0xFF -Byte_swap 4 -o ${project_name}_temp.hex -intel
            COMMAND srec_cat ${project_name}.hex -intel -fill 0x00 0x0C020000 0x0C1BFFFC -exclude 0x0C1BFFFC 0x0C1C0000 -crop 0x0C020000 0x0C1C0000 -o ${project_name}_ex.hex -intel
            COMMAND srec_cat ${project_name}_temp.hex -intel -crop 0x0C1BFFFC 0x0C1C0000 -o ${project_name}_only.hex -intel
            COMMAND srec_cat ${project_name}_ex.hex -intel ${project_name}_only.hex -intel -o ${project_name}_crc.hex -intel
            COMMAND arm-none-eabi-objcopy --input-target=ihex --output-target=binary ${project_name}_crc.hex ${project_name}_crc.bin
            )
    elseif(${CMAKE_SYSTEM_PROCESSOR} MATCHES STM32)
        add_custom_command(TARGET ${project_name} POST_BUILD
            COMMAND srec_cat ${project_name}.hex -intel -Byte_swap 4 -crop 0x8008000 0x080DFFFC -fill 0xFF 0x8008000 0x080DFFFC -Bit_reverse 4 -crc32_big_endian 0x080DFFFC -Bit_reverse 4 -xor 0xFF -Byte_swap 4 -o ${project_name}_temp.hex -intel
            COMMAND srec_cat ${project_name}.hex -intel -fill 0xFF 0x8008000 0x080DFFFC -exclude 0x080DFFFF 0x080E0000 -crop 0x8008000 0x080E0000 -o ${project_name}_ex.hex -intel
            COMMAND srec_cat ${project_name}_temp.hex -intel -crop 0x080DFFFC 0x080E0000 -o ${project_name}_only.hex -intel
            COMMAND srec_cat ${project_name}_ex.hex -intel ${project_name}_only.hex -intel -o ${project_name}_crc.hex -intel
            )
    endif()

endif()

endfunction()

