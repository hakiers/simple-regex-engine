add_library(EngineObj OBJECT
    RegexEngine.cpp
)

target_include_directories(EngineObj PUBLIC ${PROJECT_SOURCE_DIR}/include)