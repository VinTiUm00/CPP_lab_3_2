cmake_minimum_required(VERSION 3.10.0)

set(PATCH_VERSION "1" CACHE INTERNAL "Patch version")
set(PROJECT_VERSION 1.0.${PATCH_VERSION})

project(lab_2_1 VERSION ${PROJECT_VERSION})

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(header)

SET(SRC_FILES
    main.cpp
    src/ip_filter.cpp
)

add_executable(${PROJECT_NAME} ${SRC_FILES})

if (WIN32)
    if (MSVC)
        target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    else()
        target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic -Werror)
    endif()
elseif (UNIX)
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic -Werror)
endif()

if (WIN32)
    install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)
    set(CPACK_GENERATOR ZIP NSIS)
elseif (UNIX)
    install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)
    set(CPACK_GENERATOR DEB)
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "example@example.com")
endif()

set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT example@example.com)

if (WIN32)
    set(CPACK_PACKAGE_FILE_NAME "ip_filter-${PROJECT_VERSION}-Windows")
elseif (UNIX)
    set(CPACK_PACKAGE_FILE_NAME "ip_filter-${PROJECT_VERSION}-Linux")
endif()

include(CPack)

add_subdirectory(gtests)
