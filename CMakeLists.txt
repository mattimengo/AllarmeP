cmake_minimum_required(VERSION 3.15)

project(Allarme LANGUAGES CXX)

set(SOURCES
    main.cpp
)

add_executable(Allarme ${SOURCES})

set_property(TARGET Allarme PROPERTY CXX_STANDARD 17)
set_property(TARGET Allarme PROPERTY CXX_STANDARD_REQUIRED ON)

# Linka la libreria WindowsApp.lib per WinRT (solo Windows)
if(WIN32)
    target_link_libraries(Allarme PRIVATE WindowsApp.lib)
endif()

target_include_directories(Allarme PRIVATE ${CMAKE_SOURCE_DIR}/include)

if(WIN32)
    target_link_libraries(Allarme PRIVATE
        "${CMAKE_SOURCE_DIR}/library/sfml-graphics.lib"
        "${CMAKE_SOURCE_DIR}/library/sfml-audio.lib"
        "${CMAKE_SOURCE_DIR}/library/sfml-window.lib"
        "${CMAKE_SOURCE_DIR}/library/sfml-system.lib"
        "${CMAKE_SOURCE_DIR}/library/sfml-network.lib"
    )
elseif(APPLE)
    find_package(SFML REQUIRED COMPONENTS graphics audio window system network)
    target_link_libraries(Allarme PRIVATE SFML::graphics SFML::audio SFML::window SFML::system SFML::network)
elseif(UNIX)
    find_package(SFML REQUIRED COMPONENTS graphics audio window system network)
    target_link_libraries(Allarme PRIVATE sfml-graphics sfml-audio sfml-window sfml-system sfml-network)
endif()

if(WIN32)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/x64/Release)
elseif(APPLE)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/macos/Release)
elseif(UNIX)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/linux/Release)
endif()

file(MAKE_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

add_custom_command(TARGET Allarme POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:Allarme>/assets
)

add_custom_command(TARGET Allarme POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/font
    $<TARGET_FILE_DIR:Allarme>/font
)

if(WIN32)
    foreach(dll IN ITEMS sfml-window-2.dll sfml-audio-2.dll sfml-graphics-2.dll sfml-network-2.dll sfml-system-2.dll)
        add_custom_command(TARGET Allarme POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            ${CMAKE_SOURCE_DIR}/${dll}
            $<TARGET_FILE_DIR:Allarme>/${dll}
        )
    endforeach()
endif()

message(STATUS "Sistema operativo rilevato: ${CMAKE_SYSTEM_NAME}")
message(STATUS "Percorso delle librerie SFML: ${CMAKE_SOURCE_DIR}/library")
message(STATUS "Directory di output: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
