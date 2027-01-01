add_library(GameTraffic SHARED
    GameTrafficExport.cpp
    AIRoot.cpp
    RoadNetwork.cpp
    TrafficConfig.cpp
    TrafficIntersectionController.cpp
    TrafficLightModels.cpp
    TrafficVehicle.cpp
    NativeTrafficAudio.cpp
    PoliceVehicle.cpp
    PoliceDriver.cpp
    PoliceController.cpp
    TrafficViolations.cpp
    TrafficViolationZones.cpp
    Pedestrian.cpp
    AIBubble.cpp
    ODEPhysics.cpp
    GameTraffic.def
)

target_compile_definitions(GameTraffic PRIVATE GAMETRAFFIC_EXPORTS)
target_compile_options(GameTraffic PRIVATE /fp:strict /arch:SSE2)
target_include_directories(GameTraffic PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(GameTraffic PRIVATE
    kernel32
    user32
    shlwapi
)
