cmake_minimum_required(VERSION 3.25)
project(dreadcone C)

include("D:/Games/HellForge/app/sdk/cmake/HellForgeMod.cmake")

hellforge_add_mod(dreadcone src/dreadcone.c)

if(HELLFORGE_INSTALL)
    get_filename_component(MOD_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
    set_property(TARGET dreadcone APPEND PROPERTY LINK_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/hellforge-mod.json"
        "${CMAKE_CURRENT_SOURCE_DIR}/dev-spawner.json"
        "${CMAKE_CURRENT_SOURCE_DIR}/hellforge-data.json"
        "${CMAKE_CURRENT_SOURCE_DIR}/model/cylinder.obj")
    set(MOD_STAGE_COMMANDS
        COMMAND "${CMAKE_COMMAND}" -E rm -rf
            "${HELLFORGE_INSTALL}/mods/${MOD_FOLDER}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory
            "${HELLFORGE_INSTALL}/mods/${MOD_FOLDER}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/hellforge-mod.json"
            "$<TARGET_FILE:dreadcone>"
            "${HELLFORGE_INSTALL}/mods/${MOD_FOLDER}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/dev-spawner.json"
            "${HELLFORGE_INSTALL}/mods/${MOD_FOLDER}/dev-spawner.json"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/hellforge-data.json"
            "${HELLFORGE_INSTALL}/mods/${MOD_FOLDER}/hellforge-data.json"
        COMMAND "${CMAKE_COMMAND}" -E make_directory
            "${HELLFORGE_INSTALL}/mods/${MOD_FOLDER}/model"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/model/cylinder.obj"
            "${HELLFORGE_INSTALL}/mods/${MOD_FOLDER}/model/cylinder.obj")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/data")
        list(APPEND MOD_STAGE_COMMANDS
            COMMAND "${CMAKE_COMMAND}" -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/data"
                "${HELLFORGE_INSTALL}/mods/${MOD_FOLDER}/data")
    endif()
    add_custom_target(stage_dreadcone ALL
        ${MOD_STAGE_COMMANDS}
        DEPENDS dreadcone
        COMMENT "Replacing and staging the Dreadcone mod")
endif()
