cmake_minimum_required(VERSION 3.11 )
project(greenLight)

set(${PROJECT_NAME} greenLight)
set(CMAKE_BUILD_TYPE "Debug")
set(set(CMAKE_CXX_STANDARD 17)
        set(CMAKE_CXX_FLAGS "-std=c++11"))


add_executable(
        ${PROJECT_NAME}
        src/Test.cpp
        src/General/General.cpp
        src/HikCamera/HikCamera.cpp
        src/Image/Image.cpp
        src/Detection/GreenLight.cpp
        src/Port/CRC_Check.cpp
        src/Port/Port.cpp
        src/Port/serialport.cpp
)

#opencv
find_package(OpenCV REQUIRED)
target_include_directories(${PROJECT_NAME} PUBLIC ${OpenCV_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${OpenCV_LIBRARIES})

# HikCamera
target_include_directories(${PROJECT_NAME} PUBLIC ${MVCAM_SDK_PATH}/include )
target_include_directories(${PROJECT_NAME} PUBLIC /opt/MVS/include/)
target_link_libraries(${PROJECT_NAME} PRIVATE /opt/MVS/lib/64/libMvCameraControl.so )
target_link_libraries(${PROJECT_NAME} PRIVATE ${LD_LIBRARY_PATH} )

#yaml-cpp
find_package(yaml-cpp REQUIRED)
target_link_libraries(${PROJECT_NAME} PUBLIC  /usr/local/lib/libyaml-cpp.so)

#eigen3
include_directories(/usr/include/eigen3)


# 在Linux系统下，多线程模块并非自动链接的，需要额外链接。
if(CMAKE_SYSTEM_NAME MATCHES "Linux")
    find_package(Threads)
    target_link_libraries(${PROJECT_NAME} PUBLIC ${CMAKE_THREAD_LIBS_INIT})
endif()

#其他
target_link_libraries(${PROJECT_NAME} PUBLIC dl pthread m)