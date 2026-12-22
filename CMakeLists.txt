cmake_minimum_required(VERSION 3.28.3)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
project(vc-pkg-example)
find_package(cpr CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(cryptopp CONFIG REQUIRED)
find_package(Boost CONFIG REQUIRED)
find_package(Boost CONFIG REQUIRED COMPONENTS statechart)
find_path(BEXT_DI_INCLUDE_DIRS "boost/di.hpp")
add_executable(app src/app.cpp)
target_include_directories(app PRIVATE ${BEXT_DI_INCLUDE_DIRS})
target_link_libraries(app PRIVATE 
    cpr::cpr 
    nlohmann_json::nlohmann_json 
    cryptopp::cryptopp 
    Boost::headers
    Boost::statechart
)