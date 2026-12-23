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
    Source/FootballSimCore/src/CertifiedPlaneCCD.cpp
    Source/FootballSimCore/src/CertifiedCapsuleCCD.cpp
    Source/FootballSimCore/src/CollisionResponse.cpp
    Source/FootballSimCore/src/BallPlayerContact.cpp
    Source/FootballSimCore/src/BallInteraction.cpp
    Source/FootballSimCore/src/BallFootAction.cpp
    Source/FootballSimCore/src/WorldStep.cpp
)
target_include_directories(football_sim_core PUBLIC
    Source/FootballSimCore/include
)
# DOC-093 interval/CCD arithmetic requires strict IEEE floating-point compilation.
target_compile_options(football_sim_core PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)

enable_testing()

# DOC-093 Phase 6: interval-certified collision response primitives.
add_executable(certified_collision_response_tests
    Tests/FootballSimCore/CertifiedCollisionResponseTests.cpp
)
target_link_libraries(certified_collision_response_tests PRIVATE football_sim_core)
target_compile_options(certified_collision_response_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME certified_collision_response_tests COMMAND certified_collision_response_tests)

# DOC-093 Phase 3: conservative root isolation and adversarial regression coverage.
add_executable(certified_plane_ccd_tests
    Tests/FootballSimCore/CertifiedPlaneCCDTests.cpp
)
target_link_libraries(certified_plane_ccd_tests PRIVATE football_sim_core)
target_compile_options(certified_plane_ccd_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME certified_plane_ccd_tests COMMAND certified_plane_ccd_tests)

# DOC-093 Phase 5: conservative accelerated sphere-capsule interval query.
add_executable(certified_capsule_ccd_tests
    Tests/FootballSimCore/CertifiedCapsuleCCDTests.cpp
)
target_link_libraries(certified_capsule_ccd_tests PRIVATE football_sim_core)
target_compile_options(certified_capsule_ccd_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME certified_capsule_ccd_tests COMMAND certified_capsule_ccd_tests)

add_executable(interval_root_isolation_tests
    Tests/FootballSimCore/IntervalRootIsolationTests.cpp
)
target_link_libraries(interval_root_isolation_tests PRIVATE football_sim_core)
target_compile_options(interval_root_isolation_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_root_isolation_tests COMMAND interval_root_isolation_tests)

add_executable(interval_polynomial_tests
    Tests/FootballSimCore/IntervalPolynomialTests.cpp
)
target_link_libraries(interval_polynomial_tests PRIVATE football_sim_core)
target_compile_options(interval_polynomial_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_polynomial_tests COMMAND interval_polynomial_tests)

add_executable(interval_arithmetic_tests
    Tests/FootballSimCore/IntervalArithmeticTests.cpp
)
target_link_libraries(interval_arithmetic_tests PRIVATE football_sim_core)
target_compile_options(interval_arithmetic_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_arithmetic_tests COMMAND interval_arithmetic_tests)

# Independent exact-rational oracle. Python's Fraction is standard-library only;
# it checks the exact represented binary inputs without reusing interval math.
find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_executable(interval_arithmetic_oracle_dump
        Tests/FootballSimCore/IntervalArithmeticOracleDump.cpp
    )
    target_link_libraries(interval_arithmetic_oracle_dump PRIVATE football_sim_core)
    target_compile_options(interval_arithmetic_oracle_dump PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
        $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
    )
    add_test(NAME interval_arithmetic_oracle_tests
        COMMAND ${Python3_EXECUTABLE}
                ${CMAKE_CURRENT_SOURCE_DIR}/Tests/FootballSimCore/IntervalArithmeticOracle.py
                $<TARGET_FILE:interval_arithmetic_oracle_dump>
    )
    set_tests_properties(interval_arithmetic_oracle_tests PROPERTIES SKIP_RETURN_CODE 77)
else()
    message(STATUS "Python3 not found: exact-rational interval oracle test is skipped")
endif()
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

add_executable(interval_kinematics_tests
    Tests/FootballSimCore/IntervalKinematicsTests.cpp
)
target_link_libraries(interval_kinematics_tests PRIVATE football_sim_core)
target_compile_options(interval_kinematics_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_kinematics_tests COMMAND interval_kinematics_tests)

add_executable(world_step_tests
    Tests/FootballSimCore/WorldStepTests.cpp
)
target_link_libraries(world_step_tests PRIVATE football_sim_core)
target_compile_options(world_step_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME world_step_tests COMMAND world_step_tests)
