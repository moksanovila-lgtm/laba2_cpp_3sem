include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(lr2_tests
    test_tree_index.cpp
    test_person_indexer.cpp
    test_csv_loader.cpp
)
target_link_libraries(lr2_tests PRIVATE
    lr2_core
    GTest::gtest_main
)
include(GoogleTest)
gtest_discover_tests(lr2_tests
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)