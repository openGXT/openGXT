set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT ProgramDatabase)

string(REPLACE "/EHsc" "/EHs-c-" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

add_compile_definitions(
    NOMINMAX
    UNICODE
    WIN32_LEAN_AND_MEAN
    _HAS_EXCEPTIONS=0
    _UNICODE
)

add_compile_options(
    /W4
    /GR-
    /utf-8
    /Zc:inline
    /guard:cf
    $<$<CONFIG:Release>:/Gw>
)

add_link_options(
    /guard:cf
    /CETCOMPAT
    $<$<CONFIG:Release>:/DEBUG:FULL>
    $<$<CONFIG:Release>:/OPT:REF>
    $<$<CONFIG:Release>:/OPT:ICF>
    $<$<CONFIG:Release>:/PDBALTPATH:%_PDB%>
)