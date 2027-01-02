cmake_minimum_required(VERSION 3.25)
get_filename_component(APP_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
if(NOT DEFINED CONFIGURATION)
  set(CONFIGURATION Debug)
endif()
if(NOT CONFIGURATION MATCHES "^(Debug|Release)$")
  message(FATAL_ERROR "CONFIGURATION must be Debug or Release.")
endif()
execute_process(
  COMMAND tasklist /FI "IMAGENAME eq Win2Air.exe" /NH
  OUTPUT_VARIABLE running
  COMMAND_ERROR_IS_FATAL ANY)
if(running MATCHES "Win2Air.exe")
  message(FATAL_ERROR "Exit Win2Air before capturing store screenshots.")
endif()
execute_process(
  COMMAND "${CMAKE_COMMAND}" -DCONFIGURATION=${CONFIGURATION}
          -P "${CMAKE_CURRENT_LIST_DIR}/build-app.cmake"
  COMMAND_ERROR_IS_FATAL ANY)
set(app "${APP_ROOT}/out/bin/${CONFIGURATION}/Win2Air.exe")
set(tests "${APP_ROOT}/out/tests/${CONFIGURATION}/Win2Air.Tests.exe")
set(output "${APP_ROOT}/out/store-screenshots")
if(EXISTS "${output}")
  file(REMOVE_RECURSE "${output}")
endif()
execute_process(
  COMMAND "${tests}" --store-screenshots "${app}" "${output}"
  TIMEOUT 180 COMMAND_ERROR_IS_FATAL ANY)
foreach(name zh-CN-playback zh-CN-statistics zh-CN-settings en-US-playback
             en-US-statistics en-US-settings)
  message(STATUS "${output}/${name}.png")
endforeach()
