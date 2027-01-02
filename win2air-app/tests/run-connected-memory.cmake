cmake_minimum_required(VERSION 3.25)
include("${CMAKE_CURRENT_LIST_DIR}/../scripts/msbuild.cmake")
execute_process(COMMAND "${CMAKE_COMMAND}" "-DCONFIGURATION=${CONFIGURATION}"
  -P "${APP_ROOT}/scripts/build-app.cmake"
  TIMEOUT 900 COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${MSBUILD}" "${APP_ROOT}/tests/Win2Air.ConnectedMemory.Tests.vcxproj" ${MSBUILD_OPTIONS}
  TIMEOUT 300 COMMAND_ERROR_IS_FATAL ANY)
set(REPORT "${APP_ROOT}/out/connected-memory-${CONFIGURATION}.json")
file(REMOVE "${REPORT}")
execute_process(COMMAND "${APP_ROOT}/out/bin/${CONFIGURATION}/Win2Air.ConnectedMemory.Tests.exe" "${REPORT}"
  TIMEOUT 300 COMMAND_ERROR_IS_FATAL ANY)
file(READ "${REPORT}" RESULT)
string(JSON STATUS GET "${RESULT}" status)
if(NOT STATUS STREQUAL "passed")
  message(FATAL_ERROR "Connected memory test failed: ${RESULT}")
endif()
message(STATUS "Connected capture, metrics and page switching regression passed: ${REPORT}")
