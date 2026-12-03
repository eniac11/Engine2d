add_library(glad)
target_sources(glad
        PUBLIC
        FILE_SET glad_egl_headers
        TYPE HEADERS
        BASE_DIRS include/EGL/include include/glad/include
        FILES
        include/EGL/include/EGL/eglplatform.h
        include/glad/include/glad/egl.h
        PUBLIC
        FILE_SET glad_gl_headers
        TYPE HEADERS
        BASE_DIRS include/glad/include
        FILES
        include/glad/include/glad/gl.h
        PUBLIC
        FILE_SET glad_common_headers
        TYPE HEADERS
        BASE_DIRS include/KHR/include
        FILES
        include/KHR/include/KHR/khrplatform.h
        PRIVATE
        src/egl.c
        src/gl.c
)

include(GNUInstallDirs)

install(TARGETS glad EXPORT GladTargets
        FILE_SET glad_egl_headers DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/glad
        FILE_SET glad_gl_headers DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/glad
        FILE_SET glad_common_headers DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/glad
        ARCHIVE
        LIBRARY
)

install(EXPORT GladTargets
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/glad
        NAMESPACE glad::
)

export(EXPORT GladTargets
       FILE ${CMAKE_CURRENT_BINARY_DIR}/InTree/TracyTargets.cmake
)
