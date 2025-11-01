cmake_minimum_required(VERSION 3.8)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain file")
  else()
    message(FATAL_ERROR "Please define VITASDK to point to your SDK path!")
  endif()
endif()

project(packagepatcher)
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

set(VITA_APP_NAME "★PackagePatcher")
set(VITA_TITLEID  "MIAKIPKG0")

set(VITA_VERSION  "01.02")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")

set(VITA_MKSFOEX_FLAGS "${VITA_MKSFOEX_FLAGS}")
set(VITA_MAKE_FSELF_FLAGS "${VITA_MAKE_FSELF_FLAGS} -a 0x280000000000002E")


add_subdirectory(kern)

include_directories(
	kern
)

link_directories(
  ${CMAKE_CURRENT_BINARY_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}/kern
)

add_executable(${PROJECT_NAME}
	app/io.c
	app/main.c
	app/ui.c
	app/modules.c
	app/utils.c
	app/ctrl.c
)

add_dependencies(packagepatcher kplugin-stubs)
add_dependencies(packagepatcher kplugin.skprx-self)

target_link_libraries(${PROJECT_NAME}
	real_pkg_installer_helper_stub
	taihen_stub
	SceLibKernel_stub
	SceIofilemgr_stub
	SceAppMgr_stub
	SceCtrl_stub
	SceDisplay_stub
	SceVshBridge_stub
	SceShellSvc_stub
	ScePower_stub
	SceRegistryMgr_stub
	vita2d
	SceGxm_stub
	SceSysmodule_stub
	ScePgf_stub
	SceCommonDialog_stub
	SceTouch_stub
	m
	SceNpManager_stub
	SceNpCommon_stub_weak
	SceSblPostSsMgr_stub
)

vita_create_self(eboot.bin ${PROJECT_NAME} UNSAFE)


vita_create_vpk(${PROJECT_NAME}.vpk ${VITA_TITLEID} eboot.bin
  VERSION ${VITA_VERSION}
  NAME ${VITA_APP_NAME}

  FILE ${CMAKE_CURRENT_BINARY_DIR}/kern/kplugin.skprx kplugin.skprx
  FILE app/kernel.skprx kernel.skprx
  FILE app/user.suprx user.suprx
  FILE app/eboot_patched.bin eboot_patched.bin
  FILE app/res/sce_sys/icon0.png sce_sys/icon0.png
  FILE app/res/sce_sys/pic0.png sce_sys/pic0.png
  FILE app/res/sce_sys/livearea/contents/bg.png sce_sys/livearea/contents/bg.png
  FILE app/res/sce_sys/livearea/contents/template.xml sce_sys/livearea/contents/template.xml
  
  FILE app/res/menuoverlay.png res/menuoverlay.png
  FILE app/res/background.png res/background.png
  FILE app/res/bgm.ogg res/bgm.ogg  
)
