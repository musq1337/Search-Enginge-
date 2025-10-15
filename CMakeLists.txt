cmake_minimum_required(VERSION 3.22)
project(search_engine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Добавляем подключение nlohmann/json
include(FetchContent)

# Подключение библиотеки nlohmann/json
FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.2/json.tar.xz
)
FetchContent_MakeAvailable(json)

# Подключение Google Test
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/609281088cfefc76f9d0ce82e1ff6c30cc3591e5.zip
)

# Для MinGW
set(gtest_disable_pthreads on)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Включаем директории с заголовочными файлами
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})

# Исходные файлы
set(SOURCE_FILES
    src/main.cpp
    src/ConverterJSON.cpp
    src/InvertedIndex.cpp
    src/SearchServer.cpp
)

# Тестовые файлы
set(TEST_FILES
    tests/test_main.cpp
)

# Создаем исполняемый файл
add_executable(search_engine ${SOURCE_FILES})

# Создаем исполняемый файл для тестов
add_executable(search_engine_tests ${TEST_FILES} 
    src/ConverterJSON.cpp
    src/InvertedIndex.cpp
    src/SearchServer.cpp
)

# Линкуем библиотеки
target_link_libraries(search_engine PRIVATE nlohmann_json::nlohmann_json)
target_link_libraries(search_engine_tests PRIVATE nlohmann_json::nlohmann_json gtest_main)

# Включаем тестирование
enable_testing()
include(GoogleTest)
gtest_discover_tests(search_engine_tests)
