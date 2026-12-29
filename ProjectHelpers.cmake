set(EMBEDDED_CORTEX "CortexM7" CACHE STRING "Cortex library to use")
set(EMBEDDED_STM32 "STM32H753" CACHE STRING "STM32 library to use")

# Adjust these two to match your folders
set(EMBEDDED_CORTEX_ROOT "${CMAKE_CURRENT_LIST_DIR}/Libraries/Architecture")
set(EMBEDDED_STM32_ROOT "${CMAKE_CURRENT_LIST_DIR}/Libraries/Processors")

# Internal: add Public/ and Private/ files. SCOPE applies to Public/.
function(_embedded_add_sources TARGET_NAME SCOPE)
    set(PUB "${CMAKE_CURRENT_SOURCE_DIR}/Public")
    set(PRIV "${CMAKE_CURRENT_SOURCE_DIR}/Private")

    file(GLOB_RECURSE PUBLIC_MODULES CONFIGURE_DEPENDS "${PUB}/*.ixx" "${PUB}/*.cppm")
    file(GLOB_RECURSE PUBLIC_HEADERS CONFIGURE_DEPENDS "${PUB}/*.h" "${PUB}/*.hpp")
    file(GLOB_RECURSE PRIVATE_MODULES CONFIGURE_DEPENDS "${PRIV}/*.ixx" "${PRIV}/*.cppm")
    file(GLOB_RECURSE PRIVATE_SOURCES CONFIGURE_DEPENDS
            "${PRIV}/*.h" "${PRIV}/*.hpp" "${PRIV}/*.cpp" "${PRIV}/*.cxx" "${PRIV}/*.c")

    if (PUBLIC_MODULES)
        target_sources(${TARGET_NAME} ${SCOPE}
                FILE_SET CXX_MODULES BASE_DIRS "${PUB}" FILES ${PUBLIC_MODULES})
    endif ()
    if (PUBLIC_HEADERS)
        target_sources(${TARGET_NAME} ${SCOPE}
                FILE_SET HEADERS BASE_DIRS "${PUB}" FILES ${PUBLIC_HEADERS})
    endif ()
    if (PRIVATE_MODULES)
        target_sources(${TARGET_NAME} PRIVATE
                FILE_SET private_modules TYPE CXX_MODULES
                BASE_DIRS "${PRIV}" FILES ${PRIVATE_MODULES})
    endif ()
    if (PRIVATE_SOURCES)
        target_sources(${TARGET_NAME} PRIVATE ${PRIVATE_SOURCES})
    endif ()
endfunction()

# Internal: add dependency folders and link them, plus the core libraries.
function(_embedded_link_dependencies TARGET_NAME SCOPE DEPENDENT_PROJECTS DEPENDENT_LIBS)
    # Folder name must match target name, so a shared dependency is added once.
    foreach (DEPENDENT_PROJECT IN LISTS DEPENDENT_PROJECTS)
        get_filename_component(DIR "${DEPENDENT_PROJECT}" ABSOLUTE)
        get_filename_component(NAME "${DIR}" NAME)
        if (NOT TARGET ${NAME})
            add_subdirectory("${DIR}" "${CMAKE_BINARY_DIR}/${NAME}")
        endif ()
    endforeach ()

    # Core libraries, lowest layer first. Each library links the core libraries
    # listed before it, so ESTD links neither and Hardware links only ESTD.
    set(CORE_LIBS ESTD Hardware)
    foreach (CORE_LIB IN LISTS CORE_LIBS)
        if (TARGET_NAME STREQUAL CORE_LIB)
            break()
        endif ()
        if (NOT TARGET ${CORE_LIB})
            add_subdirectory(
                    "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/Libraries/${CORE_LIB}"
                    "${CMAKE_BINARY_DIR}/${CORE_LIB}")
        endif ()
        list(APPEND DEPENDENT_LIBS ${CORE_LIB})
    endforeach ()
    list(REMOVE_DUPLICATES DEPENDENT_LIBS)

    if (DEPENDENT_LIBS)
        target_link_libraries(${TARGET_NAME} ${SCOPE} ${DEPENDENT_LIBS})
    endif ()
endfunction()

# Internal: freestanding C++26, CPU and bare-metal flags.
function(_embedded_set_options TARGET_NAME SCOPE)
    target_compile_options(${TARGET_NAME} ${SCOPE}
            $<$<COMPILE_LANGUAGE:CXX>:-std=c++26>
            $<$<COMPILE_LANGUAGE:CXX>:-freflection>
            $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
            $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
            $<$<COMPILE_LANGUAGE:CXX>:-fno-threadsafe-statics>)

    if (CMAKE_CROSSCOMPILING)
        # e.g. set(EMBEDDED_CPU_FLAGS -mcpu=cortex-m7 -mthumb)
        if (EMBEDDED_CPU_FLAGS)
            target_compile_options(${TARGET_NAME} ${SCOPE} ${EMBEDDED_CPU_FLAGS})
            target_link_options(${TARGET_NAME} ${SCOPE} ${EMBEDDED_CPU_FLAGS})
        endif ()
        target_link_options(${TARGET_NAME} ${SCOPE} -nostdlib)
    endif ()
endfunction()

#[=======================================================================[.rst:
ADD_EMBEDDED_LIBRARY
--------------------

Creates and configures a freestanding C++26 static library target with
support for C++ modules and reflection.

.. command:: ADD_EMBEDDED_LIBRARY

  .. code-block:: cmake

    ADD_EMBEDDED_LIBRARY(<TARGET_NAME>
      [DEFINITIONS <def>...]
      [PROJECTS <dir>...]
      [LIBS <lib>...]
    )

  Discovers public modules (``.ixx``, ``.cppm``) and headers (``.h``,
  ``.hpp``) under ``Public/`` and private sources under ``Private/``,
  registering them via ``FILE_SET`` targets. Configures the target for
  freestanding C++26 execution (``-ffreestanding``, ``-fno-exceptions``,
  ``-fno-rtti``, ``-fno-threadsafe-statics``, ``-freflection``). When
  cross-compiling (bare metal) it also links with ``-nostdlib``; host
  builds keep the normal C runtime so test executables can link.

  Set ``EMBEDDED_CPU_FLAGS`` (a CMake list) before calling to apply CPU
  flags when compiling and linking. If unset or empty, none are added.

  Scripts under ``Linker/`` are added to the linker search path.
  ``Linker/<TARGET_NAME>.ld``, if present, is used as the linker script.

  ``TARGET_NAME``
    Name of the CMake project and resulting ``STATIC`` library target.

  ``DEFINITIONS``
    Preprocessor definitions.

  ``PROJECTS``
    Subdirectories added before linking.

  ``LIBS``
    Libraries or targets to link.
#]=======================================================================]
function(ADD_EMBEDDED_LIBRARY TARGET_NAME)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "" "" "DEFINITIONS;PROJECTS;LIBS")
    if (ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "${TARGET_NAME}: unknown arguments: ${ARG_UNPARSED_ARGUMENTS}")
    endif ()

    project(${TARGET_NAME})
    set(CMAKE_CXX_STANDARD 26)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    add_library(${TARGET_NAME} STATIC)
    _embedded_add_sources(${TARGET_NAME} PUBLIC)

    if (ARG_DEFINITIONS)
        target_compile_definitions(${TARGET_NAME} PUBLIC ${ARG_DEFINITIONS})
    endif ()

    _embedded_link_dependencies(${TARGET_NAME} PUBLIC "${ARG_PROJECTS}" "${ARG_LIBS}")
    _embedded_set_options(${TARGET_NAME} PUBLIC)

    # Linker/ is searchable by INCLUDE. Linker/<TARGET_NAME>.ld is the default
    # entry script, unless the application supplies its own.
    set(LINKER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Linker")
    file(GLOB_RECURSE LINKER_SCRIPTS CONFIGURE_DEPENDS "${LINKER_DIR}/*.ld")

    if (CMAKE_CROSSCOMPILING AND LINKER_SCRIPTS)
        target_link_options(${TARGET_NAME} PUBLIC "-L${LINKER_DIR}")
        set_property(TARGET ${TARGET_NAME} APPEND PROPERTY
                INTERFACE_LINK_DEPENDS ${LINKER_SCRIPTS})

        set(ENTRY_SCRIPT "${LINKER_DIR}/${TARGET_NAME}.ld")
        if (EXISTS "${ENTRY_SCRIPT}")
            # TARGET_PROPERTY is read from the target being linked.
            # A link item, so it lands after every -L option.
            target_link_libraries(${TARGET_NAME} PUBLIC
                    "$<$<NOT:$<BOOL:$<TARGET_PROPERTY:EMBEDDED_LINKER_SCRIPT>>>:-T${ENTRY_SCRIPT}>")
        endif ()
    endif ()
endfunction()

#[=======================================================================[.rst:
ADD_EMBEDDED_APPLICATION
------------------------

.. code-block:: cmake

  ADD_EMBEDDED_APPLICATION(<TARGET_NAME>
    [DEFINITIONS <def>...] [PROJECTS <dir>...] [LIBS <lib>...]
    [LINKER_SCRIPT <file>] [BOOTLOADER]
  )

Creates an executable from ``Public/`` and ``Private/``, with the same
arguments and flags as ``ADD_EMBEDDED_LIBRARY``. Also links the libraries
named by ``EMBEDDED_CORTEX`` and ``EMBEDDED_STM32``.

The linker script is the first of: ``LINKER_SCRIPT``,
``EMBEDDED_LINKER_SCRIPT``, ``Linker/<TARGET_NAME>.ld``, then the script
provided by a linked library.

``BOOTLOADER`` uses ``<name>_Bootloader.ld``, from the same folder as the
script chosen above.
#]=======================================================================]
function(ADD_EMBEDDED_APPLICATION TARGET_NAME)
    cmake_parse_arguments(PARSE_ARGV 1 ARG "BOOTLOADER" "LINKER_SCRIPT" "DEFINITIONS;PROJECTS;LIBS")
    if (ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "${TARGET_NAME}: unknown arguments: ${ARG_UNPARSED_ARGUMENTS}")
    endif ()

    project(${TARGET_NAME})
    set(CMAKE_CXX_STANDARD 26)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    add_executable(${TARGET_NAME})
    _embedded_add_sources(${TARGET_NAME} PRIVATE)

    if (ARG_DEFINITIONS)
        target_compile_definitions(${TARGET_NAME} PRIVATE ${ARG_DEFINITIONS})
    endif ()

    # Every application gets the selected Cortex and STM32 libraries.
    # STM32H753 lives in Processors/STM32/H753.
    if (NOT EMBEDDED_STM32 MATCHES "^STM32(.+)$")
        message(FATAL_ERROR "EMBEDDED_STM32 must look like STM32H753")
    endif ()
    set(STM32_DIR "${EMBEDDED_STM32_ROOT}/STM32/${CMAKE_MATCH_1}")
    set(CORTEX_DIR "${EMBEDDED_CORTEX_ROOT}/${EMBEDDED_CORTEX}")

    # Cortex first, because the STM32 library builds on it.
    # Checked by target name, as the folder name can differ.
    if (NOT TARGET ${EMBEDDED_CORTEX})
        add_subdirectory("${CORTEX_DIR}" "${CMAKE_BINARY_DIR}/${EMBEDDED_CORTEX}")
    endif ()
    if (NOT TARGET ${EMBEDDED_STM32})
        add_subdirectory("${STM32_DIR}" "${CMAKE_BINARY_DIR}/${EMBEDDED_STM32}")
    endif ()
    list(PREPEND ARG_LIBS ${EMBEDDED_STM32} ${EMBEDDED_CORTEX})

    _embedded_link_dependencies(${TARGET_NAME} PRIVATE "${ARG_PROJECTS}" "${ARG_LIBS}")
    _embedded_set_options(${TARGET_NAME} PRIVATE)

    if (NOT CMAKE_CROSSCOMPILING)
        return()
    endif ()

    set_target_properties(${TARGET_NAME} PROPERTIES SUFFIX ".elf")

    set(LINKER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Linker")
    if (ARG_LINKER_SCRIPT)
        set(SCRIPT "${ARG_LINKER_SCRIPT}")
        # A bare file name means a file in Linker/
        get_filename_component(SCRIPT_DIR "${SCRIPT}" DIRECTORY)
        if (SCRIPT_DIR STREQUAL "")
            set(SCRIPT "Linker/${SCRIPT}")
        endif ()
        get_filename_component(SCRIPT "${SCRIPT}" ABSOLUTE)
    elseif (EMBEDDED_LINKER_SCRIPT)
        get_filename_component(SCRIPT "${EMBEDDED_LINKER_SCRIPT}" ABSOLUTE)
    elseif (EXISTS "${LINKER_DIR}/${TARGET_NAME}.ld")
        set(SCRIPT "${LINKER_DIR}/${TARGET_NAME}.ld")
    else ()
        set(SCRIPT "${STM32_DIR}/Linker/${EMBEDDED_STM32}.ld")
    endif ()

    if (ARG_BOOTLOADER)
        get_filename_component(SCRIPT_DIR "${SCRIPT}" DIRECTORY)
        get_filename_component(SCRIPT_NAME "${SCRIPT}" NAME_WLE)
        set(SCRIPT "${SCRIPT_DIR}/${SCRIPT_NAME}_Bootloader.ld")
    endif ()

    if (NOT EXISTS "${SCRIPT}")
        message(FATAL_ERROR "${TARGET_NAME}: linker script not found: ${SCRIPT}")
    endif ()

    # Setting this property turns off the libraries' own -T
    set_property(TARGET ${TARGET_NAME} PROPERTY EMBEDDED_LINKER_SCRIPT "${SCRIPT}")
    if (EXISTS "${LINKER_DIR}")
        target_link_options(${TARGET_NAME} PRIVATE "-L${LINKER_DIR}")
    endif ()
    target_link_libraries(${TARGET_NAME} PRIVATE "-T${SCRIPT}")

    file(GLOB_RECURSE LINKER_SCRIPTS CONFIGURE_DEPENDS "${LINKER_DIR}/*.ld")
    set_property(TARGET ${TARGET_NAME} APPEND PROPERTY LINK_DEPENDS "${SCRIPT}" ${LINKER_SCRIPTS})
endfunction()