# Build the library alone so test and camera targets cannot raise its standard.
add_test(NAME cmake.source_cxx14
    COMMAND "${CMAKE_CTEST_COMMAND}" --build-and-test
        "${PROJECT_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/source-cxx14/$<CONFIG>"
        --build-generator "${CMAKE_GENERATOR}"
        --build-generator-platform "${CMAKE_GENERATOR_PLATFORM}"
        --build-generator-toolset "${CMAKE_GENERATOR_TOOLSET}"
        --build-target xege --build-noclean -C "$<CONFIG>"
        --build-options
            "-DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}"
            "-DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}"
            "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
            "-DCMAKE_OSX_ARCHITECTURES=${CMAKE_OSX_ARCHITECTURES}"
            "-DCMAKE_OSX_DEPLOYMENT_TARGET=${CMAKE_OSX_DEPLOYMENT_TARGET}"
            "-DCMAKE_BUILD_TYPE=$<CONFIG>"
            -DEGE_BUILD_DEMO=OFF -DEGE_BUILD_TEST=OFF -DEGE_BUILD_TEMP=OFF
            -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_ENABLE_CPP17=OFF
            -DCMAKE_CXX_STANDARD=14 -DCMAKE_CXX_STANDARD_REQUIRED=ON -DCMAKE_CXX_EXTENSIONS=OFF
            -DCMAKE_OBJCXX_STANDARD=14 -DCMAKE_OBJCXX_STANDARD_REQUIRED=ON -DCMAKE_OBJCXX_EXTENSIONS=OFF)
set_tests_properties(cmake.source_cxx14 PROPERTIES LABELS "cmake;headless" TIMEOUT 300)
