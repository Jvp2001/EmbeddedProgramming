#[=======================================================================[.rst:
ADD_EMBEDDED_LIBRARY
--------------------

Creates and configures a freestanding C++26 static library target with
support for C++ modules and reflection.

.. command:: ADD_EMBEDDED_LIBRARY

  .. code-block:: cmake

    ADD_EMBEDDED_LIBRARY(
      <TARGET_NAME>
      <PROJECT_DEFINITIONS>
      <DEPENDENT_PROJECTS>
      <DEPENDENT_LIBS>
    )

  Discovers public modules (``.ixx``, ``.cppm``) and headers (``.h``,
  ``.hpp``) under ``Public/`` and private sources under ``Private/``,
  registering them via ``FILE_SET`` targets. Configures the target for
  bare-metal/freestanding C++26 execution (``-ffreestanding``,
  ``-fno-exceptions``, ``-fno-rtti``, ``-fno-threadsafe-statics``,
  ``-freflection``, and ``-nostdlib``).

  ``TARGET_NAME``
    Name of the CMake project and resulting ``STATIC`` library target.

  ``PROJECT_DEFINITIONS``
    List of public preprocessor definitions applied via
    ``target_compile_definitions``. Pass ``""`` if none are needed.

  ``DEPENDENT_PROJECTS``
    List of subdirectory paths added via ``add_subdirectory`` prior to
    linking. Pass ``""`` if none are needed.

  ``DEPENDENT_LIBS``
    List of public libraries or targets linked via
    ``target_link_libraries``. Pass ``""`` if none are needed.
#]=======================================================================]
function(ADD_EMBEDDED_LIBRARY TARGET_NAME PROJECT_DEFINITIONS DEPENDENT_PROJECTS DEPENDENT_LIBS)
    project(${TARGET_NAME})
    set(CMAKE_CXX_STANDARD 26)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    # 1. Separate module interfaces (.ixx/.cppm) from headers and implementation files
    file(GLOB_RECURSE CPP_PUBLIC_MODULES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.ixx"
            "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.cppm"
    )
    file(GLOB_RECURSE CPP_PUBLIC_HEADERS CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.hpp"
    )
    file(GLOB_RECURSE CPP_PRIVATE_SOURCES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.ixx"
            "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.h"
            "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.hpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cppm"
            "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.c"
    )

    add_library(${TARGET_NAME} STATIC)

    # 2. Register C++20/26 modules properly using FILE_SET
    if(CPP_PUBLIC_MODULES)
        target_sources(${TARGET_NAME} PUBLIC
                FILE_SET CXX_MODULES
                BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/Public"
                FILES ${CPP_PUBLIC_MODULES}
        )
    endif()

    if(CPP_PUBLIC_HEADERS)
        target_sources(${TARGET_NAME} PUBLIC
                FILE_SET HEADERS
                BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/Public"
                FILES ${CPP_PUBLIC_HEADERS}
        )
    endif()

    if(CPP_PRIVATE_SOURCES)
        target_sources(${TARGET_NAME} PRIVATE ${CPP_PRIVATE_SOURCES})
    endif()

    if(PROJECT_DEFINITIONS)
        target_compile_definitions(${TARGET_NAME} PUBLIC ${PROJECT_DEFINITIONS})
    endif()
     if(CPP_PRIVATE_SOURCES)
        target_sources(${TARGET_NAME} PRIVATE ${CPP_PRIVATE_SOURCES})
    endif()

    if(PROJECT_DEFINITIONS)
        target_compile_definitions(${TARGET_NAME} PUBLIC ${PROJECT_DEFINITIONS})
    endif()
    set(DependsOnESTD 0)
    foreach(DEPENDENT_PROJECT IN LISTS DEPENDENT_PROJECTS)
        if (DEPENDENT_PROJECT STREQUAL "ESTD" )
            set(${DependsOnESTD} 1)
        endif()
        add_subdirectory(${DEPENDENT_PROJECT})
    endforeach()

    if(NOT DependsOnESTD AND NOT TARGET_NAME STREQUAL "ESTD")
        if(NOT TARGET ESTD)
            add_subdirectory(
                    "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/ESTD"
                    "${CMAKE_BINARY_DIR}/ESTD"
            )
        endif()
        list(APPEND DEPENDENT_LIBS "ESTD")
    endif()

    if(DEPENDENT_LIBS)
        target_link_libraries(${TARGET_NAME} PUBLIC ${DEPENDENT_LIBS})
    endif()


    if(DEPENDENT_LIBS)
        target_link_libraries(${TARGET_NAME} PUBLIC ${DEPENDENT_LIBS})
    endif()

    target_compile_options(${TARGET_NAME} PUBLIC
            $<$<COMPILE_LANGUAGE:CXX>:-std=c++26>
            $<$<COMPILE_LANGUAGE:CXX>:-freflection>

            # Bare-metal / Freestanding C++
            -ffreestanding
            $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
            $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
            $<$<COMPILE_LANGUAGE:CXX>:-fno-threadsafe-statics>
    )
    target_link_options(${TARGET_NAME} PUBLIC -nostdlib)
endfunction()
