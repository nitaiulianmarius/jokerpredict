cmake_minimum_required(VERSION 3.21)
project(jokerPredict LANGUAGES CXX)

add_executable(jokerPredict
    src/BacktestRunner.cpp
    src/CommandLineOptions.cpp
    src/ConsoleDrawWriter.cpp
    src/DrawArchiveWriter.cpp
    src/DrawStatisticsPredictor.cpp
    src/HtmlTableReader.cpp
    src/InputDrawReader.cpp
    src/JokerArchiveApplication.cpp
    src/JokerDrawParser.cpp
    src/main.cpp
    src/ParsedUrl.cpp
    src/PredictionEvaluator.cpp
    src/PredictionWriter.cpp
    src/RemoteDrawReader.cpp
    src/WinHttpClient.cpp
    src/WinHttpHandle.cpp)

target_compile_features(jokerPredict PRIVATE cxx_std_20)
target_include_directories(jokerPredict PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/header")
target_compile_definitions(jokerPredict PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
target_link_libraries(jokerPredict PRIVATE winhttp)

if(MSVC)
    target_compile_options(jokerPredict PRIVATE /W4 /permissive-)
else()
    target_compile_options(jokerPredict PRIVATE -Wall -Wextra -Wpedantic)
    target_link_options(jokerPredict PRIVATE -static -static-libstdc++ -static-libgcc)
endif()

set_target_properties(jokerPredict PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
foreach(config Debug Release RelWithDebInfo MinSizeRel)
    string(TOUPPER "${config}" config_upper)
    set_target_properties(jokerPredict PROPERTIES "RUNTIME_OUTPUT_DIRECTORY_${config_upper}" "${CMAKE_BINARY_DIR}/bin")
endforeach()

add_custom_command(TARGET jokerPredict POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/input.txt" "$<TARGET_FILE_DIR:jokerPredict>/input.txt"
    VERBATIM)

install(TARGETS jokerPredict RUNTIME DESTINATION bin)
install(FILES input.txt DESTINATION bin)
