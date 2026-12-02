# A directly linked resource object supplies the initializer referenced by
# initialize_resources(). The linker then leaves the full resource member in
# the static archive for other consumers.
function(vnm_fonts_embed_subset executable)
    get_target_property(linkage vnm::fonts TYPE)
    get_target_property(target_type ${executable} TYPE)
    if(NOT linkage STREQUAL "STATIC_LIBRARY" OR NOT target_type STREQUAL "EXECUTABLE" OR NOT ARGN)
        message(FATAL_ERROR "vnm_fonts_embed_subset requires an executable, static vnm_fonts and a font list")
    endif()
    get_target_property(font_directory vnm::fonts VNM_FONTS_RESOURCE_DIRECTORY)
    file(GLOB_RECURSE shipped_files RELATIVE "${font_directory}"
        "${font_directory}/*.otf" "${font_directory}/*.ttf")
    set(resources)
    foreach(font IN LISTS ARGN)
        if(NOT font IN_LIST shipped_files)
            message(FATAL_ERROR "Unknown vnm_fonts resource '${font}'")
        endif()
        list(APPEND resources "${font_directory}/${font}")
    endforeach()
    qt6_add_resources(${executable} "${executable}_fonts"
        PREFIX "/vnm_fonts" BASE "${font_directory}" FILES ${resources}
        OPTIONS --name vnm_fonts)
endfunction()
