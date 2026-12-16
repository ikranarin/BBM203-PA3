cmake_minimum_required(VERSION 3.10)
project(ArtifactManager CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(artifact_manager
    main.cpp
    ArtifactManager.cpp
    AVLTree.cpp
    RedBlackTree.cpp
    Artifact.cpp
    Researcher.cpp
)

if(MSVC)
    target_compile_options(artifact_manager PRIVATE /W4)
else()
    target_compile_options(artifact_manager PRIVATE -Wall)
endif()
