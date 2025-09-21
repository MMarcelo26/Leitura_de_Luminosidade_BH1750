# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(Leitura_de_Luminosidade C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Adicionei o subdiretório 'lib' para que o CMake processe os arquivos dentro dele.
# Isso também cria uma sub-biblioteca interna 'bh1750_lib' que podemos linkar.
# add_subdirectory(lib)

# Add executable. Default name is the project name, version 0.1

add_executable(Leitura_de_Luminosidade
             Leitura_de_Luminosidade.c
             )

pico_set_program_name(Leitura_de_Luminosidade "Leitura_de_Luminosidade")
pico_set_program_version(Leitura_de_Luminosidade "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(Leitura_de_Luminosidade 0)
pico_enable_stdio_usb(Leitura_de_Luminosidade 1)

# Add the standard library to the build
target_link_libraries(Leitura_de_Luminosidade
        pico_stdlib)

# Adicione a pasta 'lib' como um diretório de inclusão.
# Isso permite que o compilador encontre o arquivo 'bh1750.h'.
target_include_directories(Leitura_de_Luminosidade PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/lib
)

# Adicione a biblioteca bh1750.c à compilação.
# A forma mais simples é adicioná-la diretamente à lista de arquivos do executável.
target_sources(Leitura_de_Luminosidade PRIVATE
    lib/bh1750.c
)

# Add any user requested libraries
target_link_libraries(Leitura_de_Luminosidade 
        hardware_i2c
        hardware_pwm
)

pico_add_extra_outputs(Leitura_de_Luminosidade)