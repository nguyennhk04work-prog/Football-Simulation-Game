cmake_minimum_required(VERSION 3.20)
project(FootballSimulationCore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(football_sim_core
    Source/FootballSimCore/src/PlayerMotion.cpp
    Source/FootballSimCore/src/BallMotion.cpp
    Source/FootballSimCore/src/Collision.cpp
    Source/FootballSimCore/src/AcceleratedCapsuleCCD.cpp
    Source/FootballSimCore/src/CollisionResponse.cpp
    Source/FootballSimCore/src/BallPlayerContact.cpp
    Source/FootballSimCore/src/BallInteraction.cpp
    Source/FootballSimCore/src/BallFootAction.cpp
    Source/FootballSimCore/src/WorldStep.cpp
    Source/FootballSimCore/src/MatchCore.cpp
    Source/FootballSimCore/src/MatchSimulation.cpp
    Source/FootballSimCore/src/PlayerPerception.cpp
    Source/FootballSimCore/src/PlayerDecision.cpp
    Source/FootballSimCore/src/BallPossession.cpp
    Source/FootballSimCore/src/PassSelection.cpp
    Source/FootballSimCore/src/ShootingSelection.cpp
)
target_include_directories(football_sim_core PUBLIC
    Source/FootballSimCore/include
)
target_compile_options(football_sim_core PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)

enable_testing()
add_executable(football_sim_core_tests
    Tests/FootballSimCore/PlayerMotionTests.cpp
)
target_link_libraries(football_sim_core_tests PRIVATE football_sim_core)
target_compile_options(football_sim_core_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_sim_core_tests COMMAND football_sim_core_tests)

add_executable(ball_motion_tests
    Tests/FootballSimCore/BallMotionTests.cpp
)
target_link_libraries(ball_motion_tests PRIVATE football_sim_core)
target_compile_options(ball_motion_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_motion_tests COMMAND ball_motion_tests)

add_executable(collision_tests
    Tests/FootballSimCore/CollisionTests.cpp
)
target_link_libraries(collision_tests PRIVATE football_sim_core)
target_compile_options(collision_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME collision_tests COMMAND collision_tests)

add_executable(ball_player_contact_tests
    Tests/FootballSimCore/BallPlayerContactTests.cpp
)
target_link_libraries(ball_player_contact_tests PRIVATE football_sim_core)
target_compile_options(ball_player_contact_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_player_contact_tests COMMAND ball_player_contact_tests)

add_executable(ball_interaction_tests
    Tests/FootballSimCore/BallInteractionTests.cpp
)
target_link_libraries(ball_interaction_tests PRIVATE football_sim_core)
target_compile_options(ball_interaction_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_interaction_tests COMMAND ball_interaction_tests)

add_executable(ball_foot_action_tests
    Tests/FootballSimCore/BallFootActionTests.cpp
)
target_link_libraries(ball_foot_action_tests PRIVATE football_sim_core)
target_compile_options(ball_foot_action_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_foot_action_tests COMMAND ball_foot_action_tests)

add_executable(world_step_tests
    Tests/FootballSimCore/WorldStepTests.cpp
)
target_link_libraries(world_step_tests PRIVATE football_sim_core)
target_compile_options(world_step_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME world_step_tests COMMAND world_step_tests)

add_executable(match_core_tests
    Tests/FootballSimCore/MatchCoreTests.cpp
)
target_link_libraries(match_core_tests PRIVATE football_sim_core)
target_compile_options(match_core_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_core_tests COMMAND match_core_tests)

add_executable(match_simulation_tests
    Tests/FootballSimCore/MatchSimulationTests.cpp
)
target_link_libraries(match_simulation_tests PRIVATE football_sim_core)
target_compile_options(match_simulation_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_simulation_tests COMMAND match_simulation_tests)
add_executable(player_perception_tests
    Tests/FootballSimCore/PlayerPerceptionTests.cpp
)
target_link_libraries(player_perception_tests PRIVATE football_sim_core)
target_compile_options(player_perception_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME player_perception_tests COMMAND player_perception_tests)

add_executable(player_decision_tests
    Tests/FootballSimCore/PlayerDecisionTests.cpp
)
target_link_libraries(player_decision_tests PRIVATE football_sim_core)
target_compile_options(player_decision_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME player_decision_tests COMMAND player_decision_tests)

add_executable(ball_possession_tests
    Tests/FootballSimCore/BallPossessionTests.cpp
)
target_link_libraries(ball_possession_tests PRIVATE football_sim_core)
target_compile_options(ball_possession_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_possession_tests COMMAND ball_possession_tests)

add_executable(pass_selection_tests
    Tests/FootballSimCore/PassSelectionTests.cpp
)
target_link_libraries(pass_selection_tests PRIVATE football_sim_core)
target_compile_options(pass_selection_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME pass_selection_tests COMMAND pass_selection_tests)

add_executable(match_pass_execution_tests
    Tests/FootballSimCore/MatchPassExecutionTests.cpp
)
target_link_libraries(match_pass_execution_tests PRIVATE football_sim_core)
target_compile_options(match_pass_execution_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_pass_execution_tests COMMAND match_pass_execution_tests)

add_executable(shooting_selection_tests
    Tests/FootballSimCore/ShootingSelectionTests.cpp
)
target_link_libraries(shooting_selection_tests PRIVATE football_sim_core)
target_compile_options(shooting_selection_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME shooting_selection_tests COMMAND shooting_selection_tests)

add_executable(match_shooting_execution_tests
    Tests/FootballSimCore/MatchShootingExecutionTests.cpp
)
target_link_libraries(match_shooting_execution_tests PRIVATE football_sim_core)
target_compile_options(match_shooting_execution_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_shooting_execution_tests COMMAND match_shooting_execution_tests)

add_executable(match_ball_control_trapping_tests
    Tests/FootballSimCore/MatchBallControlTrappingTests.cpp
)
target_link_libraries(match_ball_control_trapping_tests PRIVATE football_sim_core)
target_compile_options(match_ball_control_trapping_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_ball_control_trapping_tests COMMAND match_ball_control_trapping_tests)
