# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
cmake_minimum_required(VERSION 3.22)
set(BUILD_VERSION "1.1.8")
set(PICO_BOARD_HEADER_DIRS ${CMAKE_CURRENT_LIST_DIR}/boards)

# Select platform and board before pico_sdk_import.cmake, as in Watara/Gamate.
#set(PICO_PLATFORM "rp2040" CACHE STRING "Chip type")
set(PICO_PLATFORM "rp2350" CACHE STRING "Chip type")
#set(PICO_BOARD "murmulator" CACHE STRING "Board type")
set(PICO_BOARD "murmulator2" CACHE STRING "Board type")
#set(PICO_BOARD "olimex-pico-pc" CACHE STRING "Board type")
#set(PICO_BOARD "waveshare_rp2040_pizero" CACHE STRING "Board type")
#set(PICO_BOARD "waveshare_rp2350_pizero" CACHE STRING "Board type")
if(${PICO_BOARD} MATCHES "waveshare_rp2350_pizero")
    # Waveshare RP2350-PiZero (z0p2): HDMI on GPIO32..39, sound through an
    # I2S module (PCM5102A) on GP10..12, USB keyboard; no AY chip.
    set(HDMI ON CACHE BOOL "Enable HDMI display" FORCE)
    set(I2S ON CACHE BOOL "Enable I2S sound" FORCE)
    set(HWAY OFF CACHE BOOL "Enable hardware AY-3-8910 / PCM DAC output" FORCE)
endif()
include(pico_sdk_import.cmake)

project(wonderswan C CXX ASM)
SET(BUILD_NAME "${PROJECT_NAME}")

option(I2S "Enable I2S sound" ON)
option(I2S_CS4334 "Enable I2S CS4334 sound" OFF)
option(HWAY "Enable hardware AY-3-8910 / PCM DAC output" OFF)
option(VGA "Enable VGA" OFF)
option(TFT "Enable TFT display" OFF)
option(ILI9341 "Enable TFT ILI9341 display" OFF)
option(HDMI "Enable HDMI display" ON)
option(TV "Enable TV composite output" OFF)
option(SOFTTV "Enable TV soft composite output" ON)


set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
#add_compile_options(-flto)
set(CMAKE_C_FLAGS   "${CMAKE_C_FLAGS} -funroll-loops  -ffast-math -feliminate-unused-debug-types -ffunction-sections -fdata-sections -Ofast")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -funroll-loops  -fno-rtti   -ffast-math -feliminate-unused-debug-types -ffunction-sections -fdata-sections -Ofast")

set(OUTPUT_DIR "${CMAKE_SOURCE_DIR}/bin/${CMAKE_BUILD_TYPE}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${OUTPUT_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${OUTPUT_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${OUTPUT_DIR}")
pico_sdk_init()

add_subdirectory(drivers/audio)

add_subdirectory(drivers/psram)

add_subdirectory(drivers/vga-nextgen)
add_subdirectory(drivers/st7789)
add_subdirectory(drivers/hdmi)
add_subdirectory(drivers/tv)
add_subdirectory(drivers/tv-software)

add_subdirectory(drivers/graphics)

# INCLUDE FILES THAT SHOULD BE COMPILED:
file(GLOB_RECURSE SRC "src/*.cpp" "src/*.c")

message(STATUS "Add source files:")
foreach (SRC_FILE IN LISTS SRC)
	message(STATUS "${SRC_FILE}")
endforeach ()
message(STATUS "")

add_executable(${PROJECT_NAME} ${SRC})

if(${PICO_PLATFORM} MATCHES "rp2040")
	pico_define_boot_stage2(slower_boot2 ${PICO_DEFAULT_BOOT_STAGE2_FILE})
	target_compile_definitions(slower_boot2 PRIVATE PICO_FLASH_SPI_CLKDIV=4)
	pico_set_boot_stage2(${PROJECT_NAME} slower_boot2)
	if(${PICO_BOARD} MATCHES "murmulator2")
		SET(BUILD_NAME "m2p1-${PROJECT_NAME}")
	elseif(${PICO_BOARD} MATCHES "olimex-pico-pc")
		SET(BUILD_NAME "PCp1-${PROJECT_NAME}")
	elseif(${PICO_BOARD} MATCHES "waveshare_rp2040_pizero")
		SET(BUILD_NAME "z0p1-${PROJECT_NAME}")
	else()
		SET(BUILD_NAME "m1p1-${PROJECT_NAME}")
	endif()
else()
	# The flash setup of pico-386: the bootrom finds a working read mode
	# (no embedded boot2), main() sets QE and quad XIP, the flash keeps the
	# boot timing at any clk_sys.
	add_subdirectory(drivers/flash-config)
	target_link_libraries(${PROJECT_NAME} PRIVATE flash-config)
	target_compile_definitions(${PROJECT_NAME} PRIVATE PICO_EMBED_XIP_SETUP=0)
	if(${PICO_BOARD} MATCHES "murmulator2")
		SET(BUILD_NAME "m2p2-${PROJECT_NAME}")
	elseif(${PICO_BOARD} MATCHES "olimex-pico-pc")
		SET(BUILD_NAME "PCp2-${PROJECT_NAME}")
	elseif(${PICO_BOARD} MATCHES "waveshare_rp2350_pizero")
		SET(BUILD_NAME "z0p2-${PROJECT_NAME}")
	else()
		SET(BUILD_NAME "m1p2-${PROJECT_NAME}")
	endif()
endif()

if(${PICO_BOARD} MATCHES "waveshare_rp.*_pizero")
	pico_set_program_name(${PROJECT_NAME} "Wonderswan emulator by xrip for RP-PiZero")
elseif(${PICO_BOARD} MATCHES "olimex-pico-pc")
	pico_set_program_name(${PROJECT_NAME} "Wonderswan emulator by xrip for Olimex RP2040-PICO-PC")
elseif(${PICO_BOARD} MATCHES "murmulator2")
	pico_set_program_name(${PROJECT_NAME} "Wonderswan emulator by xrip for MURMULATOR 2.0")
else()
	pico_set_program_name(${PROJECT_NAME} "Wonderswan emulator by xrip for MURMULATOR 1.x")
endif()
pico_set_program_version(${PROJECT_NAME} ${BUILD_VERSION})

#include_directories()
include_directories(${PROJECT_NAME} PRIVATE src src/oswan)

# Common (the pico-launcher submodule) owns the shared FATFS, SD, keyboard,
# gamepad and USB drivers and the file browser.  The emulator keeps its own
# renderer, audio, clocks and cartridge loader.
if (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/launcher/src/resident_keyboard.h")
	message(FATAL_ERROR "Initialize/update the pico-launcher submodule (git submodule update --init launcher)")
endif()
# LAUNCHER_FOLLOW_MAIN (ON): configure checks out the current pico-launcher
# main in launcher/; OFF: the commit recorded here (releases, edits in launcher/).
include("${CMAKE_CURRENT_SOURCE_DIR}/launcher/cmake/LauncherFollowMain.cmake" OPTIONAL
        RESULT_VARIABLE launcher_follow_main)
if (launcher_follow_main) # an older launcher revision has no such module
	ch_launcher_follow_main("${CMAKE_CURRENT_SOURCE_DIR}/launcher")
endif()
add_subdirectory(launcher EXCLUDE_FROM_ALL)
string(REGEX MATCH "^[^-]+" launcher_profile "${BUILD_NAME}")
ch_launcher_add_common(wonderswan_common PROFILE "${launcher_profile}" HID ON)
target_link_libraries(${PROJECT_NAME} PRIVATE wonderswan_common)
if (PICO_PLATFORM MATCHES "^rp2350(-arm-s)?$")
	ch_launcher_add_application_abi(${PROJECT_NAME} EMBED_RESIDENT)
	set(ws_embed_resident ON)
else()
	ch_launcher_add_application_abi(${PROJECT_NAME})
endif()

IF(TFT)
	target_link_libraries(${PROJECT_NAME} PRIVATE st7789)
	target_compile_definitions(${PROJECT_NAME} PRIVATE TFT)
	SET(BUILD_NAME "${BUILD_NAME}-TFT")
	IF(ILI9341)
		SET(BUILD_NAME "${BUILD_NAME}-ILI9341")
		set(launcher_video TFT-ILI9341)
		target_compile_definitions(${PROJECT_NAME} PRIVATE ILI9341)
	ELSE()
		SET(BUILD_NAME "${BUILD_NAME}-ST7789")
		set(launcher_video TFT-ST7789)
	ENDIF()
ELSEIF(HDMI)
	target_link_libraries(${PROJECT_NAME} PRIVATE hdmi)
	target_compile_definitions(${PROJECT_NAME} PRIVATE HDMI)
	SET(BUILD_NAME "${BUILD_NAME}-HDMI")
	set(launcher_video HDMI)
ELSEIF(TV)
	target_compile_definitions(${PROJECT_NAME} PRIVATE TV)
	target_link_libraries(${PROJECT_NAME} PRIVATE tv)
	SET(BUILD_NAME "${BUILD_NAME}-TV")
	set(launcher_video TV)
ELSEIF(SOFTTV)
	target_compile_definitions(${PROJECT_NAME} PRIVATE SOFTTV)
	target_link_libraries(${PROJECT_NAME} PRIVATE tv-software)
	SET(BUILD_NAME "${BUILD_NAME}-TV-SOFT")
	set(launcher_video TV-SOFT)
ELSE()

	target_compile_definitions(${PROJECT_NAME} PRIVATE VGA)
	target_link_libraries(${PROJECT_NAME} PRIVATE vga-nextgen)
	SET(BUILD_NAME "${BUILD_NAME}-VGA")
	set(launcher_video VGA)
ENDIF()

IF(HWAY)
	target_compile_definitions(${PROJECT_NAME} PRIVATE HWAY)
	SET(BUILD_NAME "${BUILD_NAME}-AY-3-8910")
ELSEIF(NOT I2S)
	target_compile_definitions(${PROJECT_NAME} PRIVATE AUDIO_PWM)
	SET(BUILD_NAME "${BUILD_NAME}-PWM")
ELSEIF(I2S_CS4334)
	target_compile_definitions(${PROJECT_NAME} PRIVATE I2S_CS4334)
	SET(BUILD_NAME "${BUILD_NAME}-I2S-CS4334")
ELSE()
	SET(BUILD_NAME "${BUILD_NAME}-I2S")
ENDIF()

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "${BUILD_NAME}-${BUILD_VERSION}")

target_link_libraries(${PROJECT_NAME} PRIVATE
		graphics
		audio

		psram

		pico_runtime
        pico_stdlib
        pico_multicore
        pico_flash
        hardware_dma
        hardware_pio
        hardware_i2c
        hardware_interp
        hardware_timer
        hardware_clocks
        hardware_pwm
        hardware_flash

		tinyusb_board
)
target_compile_definitions(${PROJECT_NAME} PRIVATE
        WS_CLOCK_BOARD="${PICO_BOARD}"
		PSRAM
		PSRAM_SPINLOCK=1
		PSRAM_ASYNC=1
)


target_link_options(${PROJECT_NAME} PRIVATE -Xlinker --print-memory-usage --data-sections --function-sections)
# The built-in LED shows the SD card and flash erase/program work
# (src/activity_led.c); XIP reads do not touch it.
target_link_options(${PROJECT_NAME} PRIVATE
	-Wl,--wrap=disk_initialize -Wl,--wrap=disk_read -Wl,--wrap=disk_write -Wl,--wrap=disk_ioctl
	-Wl,--wrap=flash_range_erase -Wl,--wrap=flash_range_program)
#add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
#		COMMAND arm-none-eabi-size --format=berkeley "../bin/Debug/${BUILD_NAME}.elf")

pico_enable_stdio_uart(${PROJECT_NAME} 0)
pico_enable_stdio_usb(${PROJECT_NAME} 0)
# The normal P2 UF2 contains a board/video-matched, independently linked
# Resident.  2 MiB is the minimum flash capacity for the packed image.
if (ws_embed_resident)
	ch_launcher_add_resident(wonderswan_resident INSTALLABLE
		PROFILE "${launcher_profile}" VIDEO "${launcher_video}" HID ON FLASH_KIB 2048)
	ch_launcher_embed_resident(${PROJECT_NAME} wonderswan_resident)
endif()
pico_add_extra_outputs(${PROJECT_NAME})



