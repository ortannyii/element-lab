cmake_minimum_required(VERSION 3.21)
project(ElementLab VERSION 1.0 LANGUAGES CXX)
enable_language(RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Widgets Multimedia)

qt_standard_project_setup()

qt_add_executable(ElementLab WIN32
    src/main.cpp
    src/core/Element.h
    src/core/Element.cpp
    src/core/Simulation.h
    src/core/Simulation.cpp
    src/core/Behaviors.h
    src/core/Behaviors.cpp
    src/core/Level.h
    src/core/Level.cpp
    src/app/LevelRepository.h
    src/app/LevelRepository.cpp
    src/app/ProfileStore.h
    src/app/ProfileStore.cpp
    src/app/SceneCodec.h
    src/app/SceneCodec.cpp
    src/app/ScenePresets.h
    src/app/ScenePresets.cpp
    src/app/SoundPlayer.h
    src/app/SoundPlayer.cpp
    src/ui/Theme.h
    src/ui/Theme.cpp
    src/ui/GameWidgets.h
    src/ui/GameWidgets.cpp
    src/ui/IconButton.h
    src/ui/IconButton.cpp
    src/ui/NavTabs.h
    src/ui/NavTabs.cpp
    src/ui/CanvasWidget.h
    src/ui/CanvasWidget.cpp
    src/ui/ElementBar.h
    src/ui/ElementBar.cpp
    src/ui/InfoPanel.h
    src/ui/InfoPanel.cpp
    src/ui/ControlBar.h
    src/ui/ControlBar.cpp
    src/ui/SandboxPage.h
    src/ui/SandboxPage.cpp
    src/ui/MissionsPage.h
    src/ui/MissionsPage.cpp
    src/ui/MissionPlayPage.h
    src/ui/MissionPlayPage.cpp
    src/ui/CodexPage.h
    src/ui/CodexPage.cpp
    src/ui/ResultDialog.h
    src/ui/ResultDialog.cpp
    src/ui/StarRating.h
    src/ui/StarRating.cpp
    src/ui/Toast.h
    src/ui/Toast.cpp
    src/ui/ShortcutsDialog.h
    src/ui/ShortcutsDialog.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    resources/app.rc
)

target_include_directories(ElementLab PRIVATE src resources)
target_link_libraries(ElementLab PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Multimedia)

qt_add_resources(ElementLab "elementlab_resources"
    PREFIX "/"
    BASE "resources"
    FILES
        resources/levels.json
        resources/icons/app.ico
        resources/icons/logo.png
        resources/images/background.png
        resources/icons/elements/sand.png
        resources/icons/elements/soil.png
        resources/icons/elements/ash.png
        resources/icons/elements/seed.png
        resources/icons/elements/water.png
        resources/icons/elements/oil.png
        resources/icons/elements/acid.png
        resources/icons/elements/lava.png
        resources/icons/elements/steam.png
        resources/icons/elements/smoke.png
        resources/icons/elements/fire.png
        resources/icons/elements/wood.png
        resources/icons/elements/stone.png
        resources/icons/elements/ice.png
        resources/icons/elements/glass.png
        resources/icons/elements/tnt.png
        resources/icons/elements/plant.png
        resources/icons/elements/eraser.png
        resources/fonts/PingFangSC-Medium.otf
        resources/fonts/PingFangSC-Semibold.otf
        resources/fonts/STHUPO.TTF
        resources/fonts/bahnschrift.ttf
        resources/sounds/select.wav
        resources/sounds/discover.wav
        resources/sounds/success.wav
        resources/sounds/explosion.wav
        resources/sounds/warn.wav
)

add_executable(ElementLabTests
    tests/core_tests.cpp
    src/core/Element.cpp
    src/core/Simulation.cpp
    src/core/Behaviors.cpp
    src/core/Level.cpp
    src/app/LevelRepository.cpp
    src/app/SceneCodec.cpp
)
target_include_directories(ElementLabTests PRIVATE src)
target_link_libraries(ElementLabTests PRIVATE Qt6::Core Qt6::Gui)
qt_add_resources(ElementLabTests "elementlab_test_resources" PREFIX "/" BASE "resources" FILES resources/levels.json)
