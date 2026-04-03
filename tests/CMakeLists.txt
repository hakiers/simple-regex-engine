set(EXAMPLES
    test_onp_parser.cpp
    test_nfa.cpp
    test_engine.cpp
    test_parser_utils.cpp
)

foreach(EX ${EXAMPLES})
    get_filename_component(EX_NAME ${EX} NAME_WE)
    add_executable(${EX_NAME} ${EX})

    target_include_directories(${EX_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include)
    
    target_link_libraries(${EX_NAME} PRIVATE regex_engine)
endforeach()
