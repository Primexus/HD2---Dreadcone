cmake_minimum_required(VERSION 3.25)
project(dreadcone C)

include("D:/Games/HellForge/app/sdk/cmake/HellForgeMod.cmake")

hellforge_add_mod(dreadcone src/dreadcone.c)

if(HELLFORGE_INSTALL)
    get_filename_component(MOD_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
    add_custom_command(TARGET dreadcone POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/dev-spawner.json"
            "${HELLFORGE_INSTALL}/mods/${MOD_FOLDER}/dev-spawner.json"
        COMMENT "Copying Dev Spawner enemy registration")
endif()
