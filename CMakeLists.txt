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
    Source/FootballSimCore/src/CertifiedCollision.cpp
    Source/FootballSimCore/src/CertifiedContactGeometry.cpp
    Source/FootballSimCore/src/CollisionResponse.cpp
    Source/FootballSimCore/src/ContactManifold.cpp
    Source/FootballSimCore/src/BallPlayerContact.cpp
    Source/FootballSimCore/src/BallInteraction.cpp
    Source/FootballSimCore/src/BallFootAction.cpp
    Source/FootballSimCore/src/WorldStep.cpp
    Source/FootballSimCore/src/ScenarioFixture.cpp
    Source/FootballSimCore/src/AnalyticContactOracle.cpp
    Source/FootballSimCore/src/FootballScenarioFixtures.cpp
)
target_include_directories(football_sim_core PUBLIC
    Source/FootballSimCore/include
)
target_compile_options(football_sim_core PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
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


add_executable(interval_tests
    Tests/FootballSimCore/IntervalTests.cpp
)
target_link_libraries(interval_tests PRIVATE football_sim_core)
target_compile_options(interval_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_tests COMMAND interval_tests)


add_executable(certified_collision_tests
    Tests/FootballSimCore/CertifiedCollisionTests.cpp
)
target_link_libraries(certified_collision_tests PRIVATE football_sim_core)
target_compile_options(certified_collision_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME certified_collision_tests COMMAND certified_collision_tests)

add_executable(world_step_tests
    Tests/FootballSimCore/WorldStepTests.cpp
)
target_link_libraries(world_step_tests PRIVATE football_sim_core)
target_compile_options(world_step_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME world_step_tests COMMAND world_step_tests)

add_executable(contact_manifold_tests
    Tests/FootballSimCore/ContactManifoldTests.cpp
)
target_link_libraries(contact_manifold_tests PRIVATE football_sim_core)
target_compile_options(contact_manifold_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME contact_manifold_tests COMMAND contact_manifold_tests)


add_executable(certified_contact_geometry_tests
    Tests/FootballSimCore/CertifiedContactGeometryTests.cpp
)
target_link_libraries(certified_contact_geometry_tests PRIVATE football_sim_core)
target_compile_options(certified_contact_geometry_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME certified_contact_geometry_tests COMMAND certified_contact_geometry_tests)


add_executable(scenario_fixture_tests
    Tests/FootballSimCore/ScenarioFixtureTests.cpp
)
target_link_libraries(scenario_fixture_tests PRIVATE football_sim_core)
target_compile_options(scenario_fixture_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME scenario_fixture_tests COMMAND scenario_fixture_tests)


add_executable(analytic_contact_oracle_tests
    Tests/FootballSimCore/AnalyticContactOracleTests.cpp
)
target_link_libraries(analytic_contact_oracle_tests PRIVATE football_sim_core)
target_compile_options(analytic_contact_oracle_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME analytic_contact_oracle_tests COMMAND analytic_contact_oracle_tests)

add_executable(football_scenario_fixtures_tests
    Tests/FootballSimCore/FootballScenarioFixturesTests.cpp
)
target_link_libraries(football_scenario_fixtures_tests PRIVATE football_sim_core)
target_compile_options(football_scenario_fixtures_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_scenario_fixtures_tests COMMAND football_scenario_fixtures_tests)


add_executable(football_scenario_world_step_tests
    Tests/FootballSimCore/FootballScenarioWorldStepTests.cpp
)
target_link_libraries(football_scenario_world_step_tests PRIVATE football_sim_core)
target_compile_options(football_scenario_world_step_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_scenario_world_step_tests COMMAND football_scenario_world_step_tests)
