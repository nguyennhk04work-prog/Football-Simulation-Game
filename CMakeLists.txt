cmake_minimum_required(VERSION 3.20)
project(FootballSimulationCore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(football_sim_core
    Source/FootballSimCore/src/PlayerMotion.cpp
    Source/FootballSimCore/src/PerceptionMemory.cpp
    Source/FootballSimCore/src/PerceptionSensor.cpp
    Source/FootballSimCore/src/DifficultyProfile.cpp
    Source/FootballSimCore/src/EntityPredictor.cpp
    Source/FootballSimCore/src/FootballDecision.cpp
    Source/FootballSimCore/src/FootballCommandAdapter.cpp
    Source/FootballSimCore/src/OnBallDecision.cpp
    Source/FootballSimCore/src/TeamCoordination.cpp
    Source/FootballSimCore/src/BallMotion.cpp
    Source/FootballSimCore/src/Collision.cpp
    Source/FootballSimCore/src/AcceleratedCapsuleCCD.cpp
    Source/FootballSimCore/src/CollisionResponse.cpp
    Source/FootballSimCore/src/BallPlayerContact.cpp
    Source/FootballSimCore/src/BallInteraction.cpp
    Source/FootballSimCore/src/BallPossession.cpp
    Source/FootballSimCore/src/MatchRuntime.cpp
    Source/FootballSimCore/src/MatchRuntimeTickDriver.cpp
    Source/FootballSimCore/src/MatchRuntimeFrameDriver.cpp
    Source/FootballSimCore/src/BallFootAction.cpp
    Source/FootballSimCore/src/WorldStep.cpp
    Source/FootballSimCore/src/MatchCore.cpp
    Source/FootballSimCore/src/Goal.cpp
    Source/FootballSimCore/src/PresentationSnapshot.cpp
    Source/FootballSimCore/src/PresentationSnapshotJson.cpp
    Source/FootballSimCore/src/EngineAdapterContract.cpp
    Source/FootballSimCore/src/EnginePresentationAdapter.cpp
    Source/FootballSimCore/src/MatchSessionPause.cpp
    Source/FootballSimCore/src/TacticalCommand.cpp
    Source/FootballSimCore/src/ReplayPlaybackController.cpp
    Source/FootballSimCore/src/SettingsRegistry.cpp
    Source/FootballSimCore/src/TacticalDecisionAdapter.cpp
)
target_include_directories(football_sim_core PUBLIC
    Source/FootballSimCore/include
)
target_compile_options(football_sim_core PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)

enable_testing()
add_executable(perception_sensor_tests
    Tests/FootballSimCore/PerceptionSensorTests.cpp
)
target_link_libraries(perception_sensor_tests PRIVATE football_sim_core)
target_compile_options(perception_sensor_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME perception_sensor_tests COMMAND perception_sensor_tests)

add_executable(perception_memory_tests
    Tests/FootballSimCore/PerceptionMemoryTests.cpp
)
target_link_libraries(perception_memory_tests PRIVATE football_sim_core)
target_compile_options(perception_memory_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME perception_memory_tests COMMAND perception_memory_tests)

add_executable(difficulty_profile_tests
    Tests/FootballSimCore/DifficultyProfileTests.cpp
)
target_link_libraries(difficulty_profile_tests PRIVATE football_sim_core)
target_compile_options(difficulty_profile_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME difficulty_profile_tests COMMAND difficulty_profile_tests)

add_executable(football_decision_tests
    Tests/FootballSimCore/FootballDecisionTests.cpp
)
target_link_libraries(football_decision_tests PRIVATE football_sim_core)
target_compile_options(football_decision_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)

add_executable(football_ai_pipeline_integration_tests
    Tests/FootballSimCore/FootballAiPipelineIntegrationTests.cpp
)
target_link_libraries(football_ai_pipeline_integration_tests PRIVATE football_sim_core)
target_compile_options(football_ai_pipeline_integration_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_ai_pipeline_integration_tests COMMAND football_ai_pipeline_integration_tests)
add_test(NAME football_decision_tests COMMAND football_decision_tests)




add_executable(team_coordination_tests
    Tests/FootballSimCore/TeamCoordinationTests.cpp
)
target_link_libraries(team_coordination_tests PRIVATE football_sim_core)
target_compile_options(team_coordination_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME team_coordination_tests COMMAND team_coordination_tests)

add_executable(on_ball_decision_tests
    Tests/FootballSimCore/OnBallDecisionTests.cpp
)
target_link_libraries(on_ball_decision_tests PRIVATE football_sim_core)
target_compile_options(on_ball_decision_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME on_ball_decision_tests COMMAND on_ball_decision_tests)

add_executable(football_command_adapter_tests
    Tests/FootballSimCore/FootballCommandAdapterTests.cpp
)
target_link_libraries(football_command_adapter_tests PRIVATE football_sim_core)
target_compile_options(football_command_adapter_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_command_adapter_tests COMMAND football_command_adapter_tests)

add_executable(entity_predictor_tests
    Tests/FootballSimCore/EntityPredictorTests.cpp
)
target_link_libraries(entity_predictor_tests PRIVATE football_sim_core)
target_compile_options(entity_predictor_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME entity_predictor_tests COMMAND entity_predictor_tests)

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

add_executable(ball_surface_config_tests
    Tests/FootballSimCore/BallSurfaceConfigTests.cpp
)
target_link_libraries(ball_surface_config_tests PRIVATE football_sim_core)
target_compile_options(ball_surface_config_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME ball_surface_config_tests COMMAND ball_surface_config_tests)
add_executable(match_core_tests
    Tests/FootballSimCore/MatchCoreTests.cpp
)
target_link_libraries(match_core_tests PRIVATE football_sim_core)
target_compile_options(match_core_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_core_tests COMMAND match_core_tests)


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
if(DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET)
    target_include_directories(exact_dyadic_tests PRIVATE
        "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/include"
    )
endif()
target_compile_options(exact_dyadic_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME exact_dyadic_tests COMMAND exact_dyadic_tests)

add_executable(binary64_encoder_tests
    Tests/FootballSimCore/Binary64EncoderTests.cpp
)
target_link_libraries(binary64_encoder_tests PRIVATE football_sim_core)
if(DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET)
    target_include_directories(binary64_encoder_tests PRIVATE
        "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/include"
    )
endif()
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


add_executable(match_runtime_tests
    Tests/FootballSimCore/MatchRuntimeTests.cpp
)
target_link_libraries(match_runtime_tests PRIVATE football_sim_core)
target_compile_options(match_runtime_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_runtime_tests COMMAND match_runtime_tests)

add_executable(presentation_snapshot_tests
    Tests/FootballSimCore/PresentationSnapshotTests.cpp
)
target_link_libraries(presentation_snapshot_tests PRIVATE football_sim_core)
target_compile_options(presentation_snapshot_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME presentation_snapshot_tests COMMAND presentation_snapshot_tests)

add_executable(presentation_snapshot_json_tests
    Tests/FootballSimCore/PresentationSnapshotJsonTests.cpp
)
target_link_libraries(presentation_snapshot_json_tests PRIVATE football_sim_core)
target_compile_options(presentation_snapshot_json_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME presentation_snapshot_json_tests COMMAND presentation_snapshot_json_tests)

add_executable(match_viewer_demo
    tools/match_viewer/MatchViewerDemo.cpp
)
target_link_libraries(match_viewer_demo PRIVATE football_sim_core)
target_compile_options(match_viewer_demo PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_viewer_demo_full_roster_smoke
    COMMAND match_viewer_demo ${CMAKE_CURRENT_BINARY_DIR}/match_viewer_demo.json)
set_tests_properties(match_viewer_demo_full_roster_smoke PROPERTIES
    PASS_REGULAR_EXPRESSION "full-roster 22-player MatchRuntime host frames"
    TIMEOUT 30
)

# Observer-limited AI -> command adapter -> authoritative MatchRuntime viewer fixture.
add_executable(match_ai_viewer_demo
    tools/match_viewer/MatchAiViewerDemo.cpp
)
target_link_libraries(match_ai_viewer_demo PRIVATE football_sim_core)
target_compile_options(match_ai_viewer_demo PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_ai_viewer_demo_smoke
    COMMAND match_ai_viewer_demo ${CMAKE_CURRENT_BINARY_DIR}/match_ai_viewer_demo.json)
set_tests_properties(match_ai_viewer_demo_smoke PROPERTIES
    PASS_REGULAR_EXPRESSION "verified contacts=[1-9][0-9]*"
    TIMEOUT 30
)

option(FOOTBALLSIM_BUILD_BENCHMARKS "Build diagnostic Simulation Core benchmarks" OFF)
if(FOOTBALLSIM_BUILD_BENCHMARKS)
    add_executable(match_runtime_benchmark
        Benchmarks/FootballSimCore/MatchRuntimeBenchmark.cpp
    )
    target_link_libraries(match_runtime_benchmark PRIVATE football_sim_core)
    target_compile_options(match_runtime_benchmark PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
        $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
    )

    add_executable(layered_simulation_benchmark
        Benchmarks/FootballSimCore/LayeredSimulationBenchmark.cpp
    )
    target_link_libraries(layered_simulation_benchmark PRIVATE football_sim_core)
    target_compile_options(layered_simulation_benchmark PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
        $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
    )

    add_executable(match_runtime_workload_corpus
        Benchmarks/FootballSimCore/MatchRuntimeWorkloadCorpus.cpp
    )
    target_link_libraries(match_runtime_workload_corpus PRIVATE football_sim_core)
    target_compile_options(match_runtime_workload_corpus PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
        $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
    )
endif()

add_executable(goal_detection_tests
    Tests/FootballSimCore/GoalTests.cpp
)
target_link_libraries(goal_detection_tests PRIVATE football_sim_core)
target_compile_options(goal_detection_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME goal_detection_tests COMMAND goal_detection_tests)

add_executable(tactical_command_tests
    Tests/FootballSimCore/TacticalCommandTests.cpp
)
target_link_libraries(tactical_command_tests PRIVATE football_sim_core)
target_compile_options(tactical_command_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME tactical_command_tests COMMAND tactical_command_tests)

add_executable(match_session_pause_tests
    Tests/FootballSimCore/MatchSessionPauseTests.cpp
)
target_link_libraries(match_session_pause_tests PRIVATE football_sim_core)
target_compile_options(match_session_pause_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_session_pause_tests COMMAND match_session_pause_tests)

add_executable(engine_adapter_contract_tests
    Tests/FootballSimCore/EngineAdapterContractTests.cpp
)
target_link_libraries(engine_adapter_contract_tests PRIVATE football_sim_core)
target_compile_options(engine_adapter_contract_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME engine_adapter_contract_tests COMMAND engine_adapter_contract_tests)

add_executable(match_runtime_tick_driver_tests
    Tests/FootballSimCore/MatchRuntimeTickDriverTests.cpp
)
target_link_libraries(match_runtime_tick_driver_tests PRIVATE football_sim_core)
target_compile_options(match_runtime_tick_driver_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_runtime_tick_driver_tests COMMAND match_runtime_tick_driver_tests)

add_executable(engine_presentation_adapter_tests
    Tests/FootballSimCore/EnginePresentationAdapterTests.cpp
)
target_link_libraries(engine_presentation_adapter_tests PRIVATE football_sim_core)
target_compile_options(engine_presentation_adapter_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME engine_presentation_adapter_tests COMMAND engine_presentation_adapter_tests)

add_executable(match_runtime_frame_driver_tests
    Tests/FootballSimCore/MatchRuntimeFrameDriverTests.cpp
)
target_link_libraries(match_runtime_frame_driver_tests PRIVATE football_sim_core)
target_compile_options(match_runtime_frame_driver_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_runtime_frame_driver_tests COMMAND match_runtime_frame_driver_tests)

add_executable(match_replay_integration_tests
    Tests/FootballSimCore/MatchReplayIntegrationTests.cpp
)
target_link_libraries(match_replay_integration_tests PRIVATE football_sim_core)
target_compile_options(match_replay_integration_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_replay_integration_tests COMMAND match_replay_integration_tests)

add_executable(football_ai_22_agent_integration_tests
    Tests/FootballSimCore/FootballAi22AgentIntegrationTests.cpp
)
target_link_libraries(football_ai_22_agent_integration_tests PRIVATE football_sim_core)
target_compile_options(football_ai_22_agent_integration_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_ai_22_agent_integration_tests
    COMMAND football_ai_22_agent_integration_tests)

add_executable(football_ai_22_agent_scan_occlusion_tests
    Tests/FootballSimCore/FootballAi22AgentScanOcclusionTests.cpp
)
target_link_libraries(football_ai_22_agent_scan_occlusion_tests PRIVATE football_sim_core)
target_compile_options(football_ai_22_agent_scan_occlusion_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_ai_22_agent_scan_occlusion_tests
    COMMAND football_ai_22_agent_scan_occlusion_tests)

add_executable(match_runtime_sustained_contact_replay_tests
    Tests/FootballSimCore/MatchRuntimeSustainedContactReplayTests.cpp
)
target_link_libraries(match_runtime_sustained_contact_replay_tests PRIVATE football_sim_core)
target_compile_options(match_runtime_sustained_contact_replay_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME match_runtime_sustained_contact_replay_tests
    COMMAND match_runtime_sustained_contact_replay_tests)
add_executable(football_ai_multi_phase_observation_scenario_tests
    Tests/FootballSimCore/FootballAiMultiPhaseObservationScenarioTests.cpp
)
target_link_libraries(football_ai_multi_phase_observation_scenario_tests PRIVATE football_sim_core)
target_compile_options(football_ai_multi_phase_observation_scenario_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_ai_multi_phase_observation_scenario_tests
    COMMAND football_ai_multi_phase_observation_scenario_tests)

add_executable(football_ai_22_agent_human_control_integration_tests
    Tests/FootballSimCore/FootballAi22AgentHumanControlIntegrationTests.cpp
)
target_link_libraries(football_ai_22_agent_human_control_integration_tests PRIVATE football_sim_core)
target_compile_options(football_ai_22_agent_human_control_integration_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_ai_22_agent_human_control_integration_tests
    COMMAND football_ai_22_agent_human_control_integration_tests)


# Replay playback transport remains independent of live-match pause.
add_executable(replay_playback_controller_tests
    Tests/FootballSimCore/ReplayPlaybackControllerTests.cpp
)
target_link_libraries(replay_playback_controller_tests PRIVATE football_sim_core)
target_compile_options(replay_playback_controller_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME replay_playback_controller_tests COMMAND replay_playback_controller_tests)

# Settings are staged and applied per scope; persistence remains a separate layer.
add_executable(settings_registry_tests
    Tests/FootballSimCore/SettingsRegistryTests.cpp
)
target_link_libraries(settings_registry_tests PRIVATE football_sim_core)
target_compile_options(settings_registry_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME settings_registry_tests COMMAND settings_registry_tests)

# Sequential multi-phase perception/decision coverage for all 22 agents.

add_executable(football_ai_22_agent_sequential_phase_tests
    Tests/FootballSimCore/FootballAi22AgentSequentialPhaseTests.cpp
)
target_link_libraries(football_ai_22_agent_sequential_phase_tests PRIVATE football_sim_core)
target_compile_options(football_ai_22_agent_sequential_phase_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME football_ai_22_agent_sequential_phase_tests
    COMMAND football_ai_22_agent_sequential_phase_tests)


# Resolved tactical intents select only existing legal AI candidates.
add_executable(tactical_decision_adapter_tests
    Tests/FootballSimCore/TacticalDecisionAdapterTests.cpp
)
target_link_libraries(tactical_decision_adapter_tests PRIVATE football_sim_core)
target_compile_options(tactical_decision_adapter_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME tactical_decision_adapter_tests COMMAND tactical_decision_adapter_tests)

# Resolved tactical candidate -> command adapter -> authoritative fixed-step runtime.
add_executable(tactical_command_runtime_integration_tests
    Tests/FootballSimCore/TacticalCommandRuntimeIntegrationTests.cpp
)
target_link_libraries(tactical_command_runtime_integration_tests PRIVATE football_sim_core)
target_compile_options(tactical_command_runtime_integration_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)
add_test(NAME tactical_command_runtime_integration_tests
    COMMAND tactical_command_runtime_integration_tests)