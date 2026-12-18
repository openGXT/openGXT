function(add_opengxt_module moduleName)
    cmake_parse_arguments(PARSE_ARGV 1 module "" "" "DEPENDS")

    set(targetName "OpenGXT.${moduleName}")
    set(otherPlatforms Windows Linux macOS)
    list(REMOVE_ITEM otherPlatforms "${OPENGXT_PLATFORM}")
    list(JOIN otherPlatforms "|" otherPlatforms)
    list(TRANSFORM module_DEPENDS PREPEND "OpenGXT.")

    file(GLOB_RECURSE files CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" *.hpp *.cpp)
    list(FILTER files EXCLUDE REGEX "^(Platform/)?(${otherPlatforms})/")

    if(files MATCHES "\\.cpp(;|$)")
        add_library(${targetName} STATIC ${files})
        set(scope PUBLIC)
    else()
        add_library(${targetName} INTERFACE ${files})
        set(scope INTERFACE)
    endif()

    target_include_directories(${targetName} ${scope} "${PROJECT_SOURCE_DIR}")
    target_link_libraries(${targetName} ${scope} ${module_DEPENDS})
endfunction()