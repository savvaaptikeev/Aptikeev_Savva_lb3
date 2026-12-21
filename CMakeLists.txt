cmake_minimum_required(VERSION 3.28)
project(myGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
include_directories(include/core)
include_directories(include/entities)
include_directories(include/abilities)
include_directories(include/commands)
include_directories(include/ui)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")

add_executable(myGame main.cpp ${SOURCES}
        src/abilities/RangedStrikeAbility.cpp
        src/commands/RangedStrikeCommand.cpp
        include/abilities/AreaDamageAbility.h
        src/abilities/AreaDamageAbility.cpp
        include/commands/HealCommand.h
        src/commands/HealCommand.cpp
        include/statuses/Status.h
        include/statuses/SlowingStatus.h
        src/statuses/SlowingStatus.cpp
        include/statuses/BurningStatus.h
        src/statuses/BurningStatus.cpp
        src/statuses/OverloadStatus.cpp
        include/statuses/ShieldStatus.h
        src/statuses/ShieldStatus.cpp
)

add_custom_target(copyGameData
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/levels" "$<TARGET_FILE_DIR:myGame>/levels"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_CURRENT_SOURCE_DIR}/controls.txt" "$<TARGET_FILE_DIR:myGame>/controls.txt"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_CURRENT_SOURCE_DIR}/visual.txt" "$<TARGET_FILE_DIR:myGame>/visual.txt"
        VERBATIM)
add_dependencies(myGame copyGameData)
