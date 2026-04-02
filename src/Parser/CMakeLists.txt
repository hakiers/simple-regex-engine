add_library(ParserObj OBJECT
    ASTParser.cpp
    ONPParser.cpp
    ParserUtils.cpp
)

target_include_directories(ParserObj PUBLIC ${PROJECT_SOURCE_DIR}/include)