cmake_minimum_required(VERSION 3.25)
get_filename_component(APP_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
if(NOT DEFINED CONFIGURATION)
  set(CONFIGURATION Debug)
endif()
if(NOT CONFIGURATION MATCHES "^(Debug|Release)$")
  message(FATAL_ERROR "CONFIGURATION must be Debug or Release.")
endif()

find_program(VSWHERE vswhere.exe PATHS "$ENV{ProgramFiles\(x86\)}/Microsoft Visual Studio/Installer" REQUIRED NO_CACHE)
execute_process(COMMAND "${VSWHERE}" -latest -products * -version "[18.0,19.0)"
  -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
  OUTPUT_VARIABLE VS_ROOT OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
if(NOT VS_ROOT)
  message(FATAL_ERROR "Install Visual Studio 2026 with the C++ desktop workload.")
endif()
file(TO_CMAKE_PATH "${VS_ROOT}" VS_ROOT)
set(MSBUILD "${VS_ROOT}/MSBuild/Current/Bin/MSBuild.exe")
set(MSBUILD_OPTIONS /nologo /m /v:minimal /p:Platform=x64 "/p:Configuration=${CONFIGURATION}")
