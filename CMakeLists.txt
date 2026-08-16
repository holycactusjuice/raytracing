cmake_minimum_required ( VERSION 3.1.0...4.0.0 )

project ( RTWeekend LANGUAGES CXX )

set ( CMAKE_CXX_STANDARD          11 )
set ( CMAKE_CXX_STANDARD_REQUIRED ON )
set ( CMAKE_CXX_EXTENSIONS        OFF )

set ( SOURCE_ONE_WEEKEND
    src/InOneWeekend/main.cc
)

# include_directories(src)

add_executable(inOneWeekend      ${EXTERNAL} ${SOURCE_ONE_WEEKEND})