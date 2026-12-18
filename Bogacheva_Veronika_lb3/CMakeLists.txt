cmake_minimum_required(VERSION 3.16)
project(RobotGameSFML VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 

set(SOURCES
    main/main_sfml.cpp
    field/cell.cpp
    field/factory.cpp
    field/field.cpp
    game/game_model.cpp
    game/game_controller.cpp
    level/level_generator.cpp
    level/endless_level_generator.cpp
    level/fixed_level_generator.cpp
    render/sfml_renderer.cpp
    robot/robot.cpp
    robot/ability/attack_around.cpp
    robot/ability/long_range_shot.cpp
    robot/ability/teleport.cpp
    robot/ability/heal.cpp
    robot/statuses/slow.cpp
    robot/statuses/overload.cpp
    robot/statuses/burn.cpp
    robot/statuses/shield.cpp
    input/input_handler.cpp
    save/save_manager.cpp
    game/console_messenger.cpp
    game/console_menu.cpp
    render/visual_style_config.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE

    ${CMAKE_CURRENT_SOURCE_DIR}/field
    ${CMAKE_CURRENT_SOURCE_DIR}/main
    ${CMAKE_CURRENT_SOURCE_DIR}/game
    ${CMAKE_CURRENT_SOURCE_DIR}/level
    ${CMAKE_CURRENT_SOURCE_DIR}/render
    ${CMAKE_CURRENT_SOURCE_DIR}/robot
    ${CMAKE_CURRENT_SOURCE_DIR}/robot/ability
    ${CMAKE_CURRENT_SOURCE_DIR}/robot/statuses
    ${CMAKE_CURRENT_SOURCE_DIR}/input
    ${CMAKE_CURRENT_SOURCE_DIR}/save
)

target_include_directories(${PROJECT_NAME} PRIVATE "C:/SFML/include")
target_link_directories(${PROJECT_NAME} PRIVATE "C:/SFML/lib")

target_link_libraries(${PROJECT_NAME} PRIVATE
    $<$<CONFIG:Debug>:sfml-graphics-d>
    $<$<CONFIG:Release>:sfml-graphics>
    $<$<CONFIG:Debug>:sfml-window-d>
    $<$<CONFIG:Release>:sfml-window>
    $<$<CONFIG:Debug>:sfml-system-d>
    $<$<CONFIG:Release>:sfml-system>
    $<$<CONFIG:Debug>:sfml-main-d>
    $<$<CONFIG:Release>:sfml-main>
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/levels.txt"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/levels.txt"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/controls.txt"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/controls.txt"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/visual_test.txt"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/visual_test.txt"
)