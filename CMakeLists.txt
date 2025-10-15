cmake_minimum_required(VERSION 4.0)
project(Timber)

set(CMAKE_CXX_STANDARD 20)

# Incluir FetchContent para descargar SFML automáticamente
include(FetchContent)

# Descargar SFML desde GitHub
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.1  # Versión de SFML
)

# Hacer disponible SFML
FetchContent_MakeAvailable(SFML)

add_executable(Timber main.cpp)

# Vincular las bibliotecas de SFML
target_link_libraries(Timber sfml-system sfml-window sfml-graphics sfml-audio sfml-network)

# Copiar las DLLs de SFML al directorio de salida en Windows automáticamente
if(WIN32)
    add_custom_command(
            TARGET Timber
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:sfml-system>
            $<TARGET_FILE:sfml-window>
            $<TARGET_FILE:sfml-graphics>
            $<TARGET_FILE:sfml-audio>
            $<TARGET_FILE:sfml-network>
            $<TARGET_FILE_DIR:Timber>
            COMMENT "Copiando DLLs de SFML al directorio de salida"
    )

    # Copiar OpenAL DLL para audio
    add_custom_command(
            TARGET Timber
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${SFML_SOURCE_DIR}/extlibs/bin/$<IF:$<EQUAL:${CMAKE_SIZEOF_VOID_P},8>,x64,x86>/openal32.dll
            $<TARGET_FILE_DIR:Timber>
            COMMENT "Copiando OpenAL DLL"
    )

    # Copiar carpeta src al directorio de salida
    add_custom_command(
            TARGET Timber
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/src
            $<TARGET_FILE_DIR:Timber>/src
            COMMENT "Copiando carpeta src al directorio de salida"
    )
endif()