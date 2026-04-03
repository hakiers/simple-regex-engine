#ifndef REGEXENGINE_HPP
#define REGEXENGINE_HPP
#include "NFA/NFA.hpp"
#include "NFA/NFABuilder.hpp"
#include "Parser/IRegexParser.hpp"
#include "Parser/ONPParser.hpp"
#include "Parser/ASTParser.hpp"
#include "Parser/ParserUtils.hpp"


namespace regex{


class RegexEngine{
public:
    RegexEngine(std::string_view expression, parser::ParserType parser_type = parser::ParserType::ONP){
        
        //leave empty nfa if expression is invalid
        if(!parser::ParserUtils::is_valid(expression)) return;

        std::unique_ptr<parser::IRegexParser> parser;
        switch(parser_type){
            case parser::ParserType::ONP:
            {
                parser = std::make_unique<parser::ONPParser>();
                break;
            }
            case parser::ParserType::AST:
            {
                parser = std::make_unique<parser::ASTParser>();
                break;
            }
            default:
                break;
        }

        auto normalized_expression = parser::ParserUtils::normalize(expression);

        automa = std::visit([](auto && value){
            return nfa::NFABuilder::build(value);
        }, parser->parse(normalized_expression));
        
    }

    //check membership of word to regex 
    bool is_member(std::string_view);

private:
    nfa::NFA automa;
};

}

#endif