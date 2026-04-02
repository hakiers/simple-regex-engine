set(EXAMPLES
    membership.cpp
)

foreach(EX ${EXAMPLES})
    get_filename_component(EX_NAME ${EX} NAME_WE)
    add_executable(${EX_NAME} ${EX})

    target_include_directories(${EX_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include)
    
    target_link_libraries(${EX_NAME} PRIVATE regex_engine)
endforeach()
