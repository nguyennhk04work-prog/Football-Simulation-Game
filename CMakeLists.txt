cmake_minimum_required(VERSION 3.20)
project(FootballSimulationCore LANGUAGES CXX)

find_package(Boost 1.74 REQUIRED)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(football_sim_core
    Source/FootballSimCore/src/PlayerMotion.cpp
    Source/FootballSimCore/src/BallMotion.cpp
    Source/FootballSimCore/src/Collision.cpp
    Source/FootballSimCore/src/AcceleratedCapsuleCCD.cpp
    Source/FootballSimCore/src/CertifiedCapsuleCCD.cpp
    Source/FootballSimCore/src/CertifiedPlaneCCD.cpp
    Source/FootballSimCore/src/CollisionResponse.cpp
    Source/FootballSimCore/src/BallPlayerContact.cpp
    Source/FootballSimCore/src/BallInteraction.cpp
    Source/FootballSimCore/src/BallFootAction.cpp
    Source/FootballSimCore/src/WorldStep.cpp
    Source/FootballSimCore/src/MatchRuntime.cpp
    Source/FootballSimCore/src/BallPossession.cpp
    Source/FootballSimCore/src/BallDribble.cpp
    Source/FootballSimCore/src/BallPassing.cpp
    Source/FootballSimCore/src/BallShooting.cpp
    Source/FootballSimCore/src/BallTackle.cpp
    Source/FootballSimCore/src/BallInterception.cpp
    Source/FootballSimCore/src/Goalkeeper.cpp
    Source/FootballSimCore/src/TacticalAI.cpp
    Source/FootballSimCore/src/MatchController.cpp
    Source/FootballSimCore/src/PlayerInput.cpp
    Source/FootballSimCore/src/GameplayLoop.cpp
    Source/FootballSimCore/src/MatchEvents.cpp
)
target_include_directories(football_sim_core PUBLIC
    Source/FootballSimCore/include
    ${Boost_INCLUDE_DIRS}
)
# Certified interval/CCD arithmetic requires strict IEEE floating-point behavior.
target_compile_options(football_sim_core PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)

enable_testing()
# Certified CCD and interval regression targets imported from PR #20.
add_executable(certified_collision_response_tests
    Tests/FootballSimCore/CertifiedCollisionResponseTests.cpp
)
target_link_libraries(certified_collision_response_tests PRIVATE football_sim_core)
target_compile_options(certified_collision_response_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME certified_collision_response_tests COMMAND certified_collision_response_tests)

add_executable(certified_plane_ccd_tests
    Tests/FootballSimCore/CertifiedPlaneCCDTests.cpp
)
target_link_libraries(certified_plane_ccd_tests PRIVATE football_sim_core)
target_compile_options(certified_plane_ccd_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME certified_plane_ccd_tests COMMAND certified_plane_ccd_tests)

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

add_executable(interval_kinematics_tests
    Tests/FootballSimCore/IntervalKinematicsTests.cpp
)
target_link_libraries(interval_kinematics_tests PRIVATE football_sim_core)
target_compile_options(interval_kinematics_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_kinematics_tests COMMAND interval_kinematics_tests)

add_executable(interval_authoritative_body_state_tests
    Tests/FootballSimCore/IntervalAuthoritativeBodyStateTests.cpp
)
target_link_libraries(interval_authoritative_body_state_tests PRIVATE football_sim_core)
target_compile_options(interval_authoritative_body_state_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_authoritative_body_state_tests
    COMMAND interval_authoritative_body_state_tests)

add_executable(interval_authoritative_collision_transition_tests
    Tests/FootballSimCore/IntervalAuthoritativeCollisionTransitionTests.cpp
)
target_link_libraries(interval_authoritative_collision_transition_tests PRIVATE football_sim_core)
target_compile_options(interval_authoritative_collision_transition_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_authoritative_collision_transition_tests
    COMMAND interval_authoritative_collision_transition_tests)

add_executable(interval_authoritative_world_state_tests
    Tests/FootballSimCore/IntervalAuthoritativeWorldStateTests.cpp
)
target_link_libraries(interval_authoritative_world_state_tests PRIVATE football_sim_core)
target_compile_options(interval_authoritative_world_state_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_authoritative_world_state_tests
    COMMAND interval_authoritative_world_state_tests)

# Independent exact-rational oracle for interval arithmetic.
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

add_executable(world_step_tests
    Tests/FootballSimCore/WorldStepTests.cpp
)
target_link_libraries(world_step_tests PRIVATE football_sim_core)
target_compile_options(world_step_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME world_step_tests COMMAND world_step_tests)

add_executable(binary64_decode_tests
    Tests/FootballSimCore/Binary64Tests.cpp
)
target_link_libraries(binary64_decode_tests PRIVATE football_sim_core)
target_compile_options(binary64_decode_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME binary64_decode_tests COMMAND binary64_decode_tests)

add_executable(exact_dyadic_tests
    Tests/FootballSimCore/ExactDyadicTests.cpp
)
target_link_libraries(exact_dyadic_tests PRIVATE football_sim_core)
target_compile_options(exact_dyadic_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME exact_dyadic_tests COMMAND exact_dyadic_tests)

add_executable(binary64_encoder_tests
    Tests/FootballSimCore/Binary64EncoderTests.cpp
)
target_link_libraries(binary64_encoder_tests PRIVATE football_sim_core)
target_compile_options(binary64_encoder_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME binary64_encoder_tests COMMAND binary64_encoder_tests)

add_executable(ball_possession_tests
    Tests/FootballSimCore/BallPossessionTests.cpp
)
target_link_libraries(ball_possession_tests PRIVATE football_sim_core)
target_compile_options(ball_possession_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_possession_tests COMMAND ball_possession_tests)

add_executable(ball_dribbling_tests
    Tests/FootballSimCore/BallDribbleTests.cpp
)
target_link_libraries(ball_dribbling_tests PRIVATE football_sim_core)
target_compile_options(ball_dribbling_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_dribbling_tests COMMAND ball_dribbling_tests)

add_executable(ball_passing_tests
    Tests/FootballSimCore/BallPassingTests.cpp
)
target_link_libraries(ball_passing_tests PRIVATE football_sim_core)
target_compile_options(ball_passing_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_passing_tests COMMAND ball_passing_tests)

add_executable(ball_shooting_tests
    Tests/FootballSimCore/BallShootingTests.cpp
)
target_link_libraries(ball_shooting_tests PRIVATE football_sim_core)
target_compile_options(ball_shooting_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_shooting_tests COMMAND ball_shooting_tests)

add_executable(ball_tackle_tests
    Tests/FootballSimCore/BallTackleTests.cpp
)
target_link_libraries(ball_tackle_tests PRIVATE football_sim_core)
target_compile_options(ball_tackle_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_tackle_tests COMMAND ball_tackle_tests)

add_executable(ball_interception_tests
    Tests/FootballSimCore/BallInterceptionTests.cpp
)
target_link_libraries(ball_interception_tests PRIVATE football_sim_core)
target_compile_options(ball_interception_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_interception_tests COMMAND ball_interception_tests)

add_executable(match_runtime_tests
    Tests/FootballSimCore/MatchRuntimeTests.cpp
)
target_link_libraries(match_runtime_tests PRIVATE football_sim_core)
target_compile_options(match_runtime_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_runtime_tests COMMAND match_runtime_tests)

add_executable(goalkeeper_tests Tests/FootballSimCore/GoalkeeperTests.cpp)
target_link_libraries(goalkeeper_tests PRIVATE football_sim_core)
target_compile_options(goalkeeper_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME goalkeeper_tests COMMAND goalkeeper_tests)

add_executable(tactical_ai_tests Tests/FootballSimCore/TacticalAITests.cpp)
target_link_libraries(tactical_ai_tests PRIVATE football_sim_core)
target_compile_options(tactical_ai_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME tactical_ai_tests COMMAND tactical_ai_tests)

add_executable(match_controller_tests Tests/FootballSimCore/MatchControllerTests.cpp)
target_link_libraries(match_controller_tests PRIVATE football_sim_core)
target_compile_options(match_controller_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_controller_tests COMMAND match_controller_tests)

add_executable(player_input_tests Tests/FootballSimCore/PlayerInputTests.cpp)
target_link_libraries(player_input_tests PRIVATE football_sim_core)
target_compile_options(player_input_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME player_input_tests COMMAND player_input_tests)


add_executable(gameplay_loop_tests Tests/FootballSimCore/GameplayLoopTests.cpp)
target_link_libraries(gameplay_loop_tests PRIVATE football_sim_core)
target_compile_options(gameplay_loop_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME gameplay_loop_tests COMMAND gameplay_loop_tests)

add_executable(match_event_tests Tests/FootballSimCore/MatchEventTests.cpp)
target_link_libraries(match_event_tests PRIVATE football_sim_core)
target_compile_options(match_event_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_event_tests COMMAND match_event_tests)

add_executable(playable_scenario_tests Tests/FootballSimCore/PlayableScenarioTests.cpp)
target_link_libraries(playable_scenario_tests PRIVATE football_sim_core)
target_compile_options(playable_scenario_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME playable_scenario_tests COMMAND playable_scenario_tests)

add_executable(interval_authoritative_ccd_tests
    Tests/FootballSimCore/IntervalAuthoritativeCCDTests.cpp
)
target_link_libraries(interval_authoritative_ccd_tests PRIVATE football_sim_core)
target_compile_options(interval_authoritative_ccd_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME interval_authoritative_ccd_tests COMMAND interval_authoritative_ccd_tests)

add_executable(interval_contact_event_scheduler_tests
    Tests/FootballSimCore/IntervalContactEventSchedulerTests.cpp
)
target_link_libraries(interval_contact_event_scheduler_tests PRIVATE football_sim_core)
target_compile_options(interval_contact_event_scheduler_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_contact_event_scheduler_tests
    COMMAND interval_contact_event_scheduler_tests)

add_executable(interval_sphere_capsule_polynomial_tests
    Tests/FootballSimCore/IntervalSphereCapsulePolynomialTests.cpp
)
target_link_libraries(interval_sphere_capsule_polynomial_tests PRIVATE football_sim_core)
target_compile_options(interval_sphere_capsule_polynomial_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_sphere_capsule_polynomial_tests
    COMMAND interval_sphere_capsule_polynomial_tests)

add_executable(interval_world_time_accounting_tests
    Tests/FootballSimCore/IntervalWorldTimeAccountingTests.cpp
)
target_link_libraries(interval_world_time_accounting_tests PRIVATE football_sim_core)
target_compile_options(interval_world_time_accounting_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_world_time_accounting_tests
    COMMAND interval_world_time_accounting_tests)

add_executable(interval_sphere_capsule_candidate_adapter_tests
    Tests/FootballSimCore/IntervalSphereCapsuleCandidateAdapterTests.cpp
)
target_link_libraries(interval_sphere_capsule_candidate_adapter_tests PRIVATE football_sim_core)
target_compile_options(interval_sphere_capsule_candidate_adapter_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_sphere_capsule_candidate_adapter_tests
    COMMAND interval_sphere_capsule_candidate_adapter_tests)

add_executable(interval_candidate_aggregation_tests
    Tests/FootballSimCore/IntervalCandidateAggregationTests.cpp
)
target_link_libraries(interval_candidate_aggregation_tests PRIVATE football_sim_core)
target_compile_options(interval_candidate_aggregation_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_candidate_aggregation_tests
    COMMAND interval_candidate_aggregation_tests)

add_executable(interval_world_contact_transaction_tests
    Tests/FootballSimCore/IntervalWorldContactTransactionTests.cpp
)
target_link_libraries(interval_world_contact_transaction_tests PRIVATE football_sim_core)
target_compile_options(interval_world_contact_transaction_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_world_contact_transaction_tests
    COMMAND interval_world_contact_transaction_tests)

add_executable(interval_world_state_advance_tests
    Tests/FootballSimCore/IntervalWorldStateAdvanceTests.cpp
)
target_link_libraries(interval_world_state_advance_tests PRIVATE football_sim_core)
target_compile_options(interval_world_state_advance_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_world_state_advance_tests
    COMMAND interval_world_state_advance_tests)

add_executable(interval_sphere_plane_candidate_adapter_tests
    Tests/FootballSimCore/IntervalSpherePlaneCandidateAdapterTests.cpp
)
target_link_libraries(interval_sphere_plane_candidate_adapter_tests PRIVATE football_sim_core)
target_compile_options(interval_sphere_plane_candidate_adapter_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_sphere_plane_candidate_adapter_tests
    COMMAND interval_sphere_plane_candidate_adapter_tests)


add_executable(interval_authoritative_worldstep_tests
    Tests/FootballSimCore/IntervalAuthoritativeWorldStepTests.cpp
)
target_link_libraries(interval_authoritative_worldstep_tests PRIVATE football_sim_core)
target_compile_options(interval_authoritative_worldstep_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_authoritative_worldstep_tests
    COMMAND interval_authoritative_worldstep_tests)

add_executable(interval_static_plane_contact_transaction_tests
    Tests/FootballSimCore/IntervalStaticPlaneContactTransactionTests.cpp
)
target_link_libraries(interval_static_plane_contact_transaction_tests PRIVATE football_sim_core)
target_compile_options(interval_static_plane_contact_transaction_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror;-fno-fast-math;-ffp-contract=off>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/fp:strict>
)
add_test(NAME interval_static_plane_contact_transaction_tests
    COMMAND interval_static_plane_contact_transaction_tests)
