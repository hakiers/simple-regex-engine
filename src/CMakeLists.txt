add_subdirectory(Engine)
add_subdirectory(NFA)
add_subdirectory(Parser)

add_library(regex_engine STATIC
    $<TARGET_OBJECTS:EngineObj>
    $<TARGET_OBJECTS:NFAObj>
    $<TARGET_OBJECTS:ParserObj>
)