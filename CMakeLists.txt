cmake_minimum_required(VERSION 3.20)


include("${CMAKE_SOURCE_DIR}/config.cmake")


set(TARGET_NAME tbaricault_${NAME})


list(PREPEND CMAKE_PREFIX_PATH "${CMAKE_INSTALL_PREFIX}")


project(${TARGET_NAME}
    VERSION "${VERSION}"
    LANGUAGES CXX
)


include(GNUInstallDirs)


if(SRC)

    list(TRANSFORM SRC REPLACE "^(.+)$" "src/\\1.cpp")

    add_library(${TARGET_NAME}
        ${SRC}
    )


    target_include_directories(${TARGET_NAME}
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )


    target_compile_features(${TARGET_NAME}
        PUBLIC
            cxx_std_23
    )


    target_compile_options(${TARGET_NAME}
        PRIVATE
            -Wall
            -Werror
            -Wextra
    )

else()

    add_library(${TARGET_NAME} INTERFACE)


    target_include_directories(${TARGET_NAME}
        INTERFACE
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )


    target_compile_features(${TARGET_NAME}
        INTERFACE
            cxx_std_23
    )

endif()


set_target_properties(${TARGET_NAME}
    PROPERTIES
        OUTPUT_NAME "${TARGET_NAME}"
        EXPORT_NAME ${NAME}
)


foreach(PACKAGE ${PACKAGES})
    find_package(${PACKAGE} REQUIRED)
endforeach()

get_target_property(
    UTF8CPP_INCLUDES
    utf8cpp::utf8cpp
    INTERFACE_INCLUDE_DIRECTORIES
)

message(STATUS "utf8cpp includes: ${UTF8CPP_INCLUDES}")


if(SRC)

    target_link_libraries(${TARGET_NAME}
        PUBLIC
            ${TARGETS}
    )

else()

    target_link_libraries(${TARGET_NAME}
        INTERFACE
            ${TARGETS}
    )

endif()


add_library(tbaricault::${NAME} ALIAS ${TARGET_NAME})


install(
    DIRECTORY include/
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/tbaricault"
)

install(
    TARGETS ${TARGET_NAME}
    EXPORT ${TARGET_NAME}-targets
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)

install(
    EXPORT ${TARGET_NAME}-targets
    FILE ${TARGET_NAME}-targets.cmake
    NAMESPACE tbaricault::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${TARGET_NAME}"
)


include(CMakePackageConfigHelpers)

set(DEPENDENCIES "${PACKAGES}")

configure_package_config_file(
    cmake/config.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}Config.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${TARGET_NAME}"
)

install(
    FILES "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}Config.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${TARGET_NAME}"
)


write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}ConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMajorVersion
)

install(
    FILES "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}ConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${TARGET_NAME}"
)
