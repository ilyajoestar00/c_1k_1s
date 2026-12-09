project("BinaryWeather")

add_executable(${PROJECT_NAME} BinaryWeather/src/main.c)
target_include_directories(${PROJECT_NAME} PRIVATE BinaryWeather/include)
target_link_libraries(${PROJECT_NAME} ${COMMON_DEPS})