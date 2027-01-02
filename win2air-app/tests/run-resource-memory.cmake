cmake_minimum_required(VERSION 3.25)
include("${CMAKE_CURRENT_LIST_DIR}/../scripts/msbuild.cmake")
set(RUNTIME_ROOT "${APP_ROOT}/out/bin/${CONFIGURATION}")
if(NOT EXISTS "${RUNTIME_ROOT}/resources.pri" OR
   NOT EXISTS "${APP_ROOT}/out/obj/Win2Air/${CONFIGURATION}/Generated Files/winrt/Microsoft.Windows.ApplicationModel.Resources.h")
  message(FATAL_ERROR "Build the App first to prepare its resource runtime and WinRT headers.")
endif()
execute_process(COMMAND "${MSBUILD}" "${APP_ROOT}/tests/Win2Air.Resources.Tests.vcxproj" ${MSBUILD_OPTIONS}
  COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${APP_ROOT}/out/tests/${CONFIGURATION}/Win2Air.Resources.Tests.exe" "${RUNTIME_ROOT}"
  TIMEOUT 180 COMMAND_ERROR_IS_FATAL ANY)
