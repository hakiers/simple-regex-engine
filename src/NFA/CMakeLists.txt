add_library(NFAObj OBJECT 
    NFA.cpp
    NFABuilder.cpp
)

target_include_directories(NFAObj PUBLIC ${PROJECT_SOURCE_DIR}/include)