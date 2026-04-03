#include "Parser/ONPParser.hpp"
#include "Parser/ParserUtils.hpp"
#include <stack>

namespace regex::parser{

Type ONPParser::parse(std::string_view expression){
    std::vector<token::ONPToken> parsed_expression;
    std::stack<char> operators_stack;

    for(auto &u : expression){
        if(ParserUtils::is_char(u)){
            //if u is character add it parsed_expression vector 
            parsed_expression.emplace_back(types::Operator::CHAR, u);
        }
        else if(ParserUtils::is_lparen(u)){
            operators_stack.emplace(u);
        }
        else if(ParserUtils::is_rparen(u)){
            while(operators_stack.size() &&
                !ParserUtils::is_lparen(operators_stack.top()))
            {
                
                //get the operator from the stack and pop it 
                auto oper = operators_stack.top();
                operators_stack.pop();

                //add the operator to the parsed expression
                parsed_expression.emplace_back(ParserUtils::get_operator(oper), oper);
            }
            //top the lparen form the stack
            if(operators_stack.size()){
                operators_stack.pop(); 
            }
        }
        else if(ParserUtils::is_operator(u)){
            /*
            then u is a operator 
            pop all operators whose priority is greater or equal to the current operator and add them to the parserd_expresion vector
            then push the current operator onto the operators_stack 
            */
            while(operators_stack.size() && 
                !ParserUtils::is_lparen(operators_stack.top()) &&
                ParserUtils::priority(operators_stack.top()) <= ParserUtils::priority(u)
            ){
                auto oper = operators_stack.top();
                operators_stack.pop();
                parsed_expression.emplace_back(ParserUtils::get_operator(oper), oper);
            }
            operators_stack.emplace(u);
        }

    }
    //add remaining operators onto parsed_expression vector 
    while(operators_stack.size()){
        auto oper = operators_stack.top();
        operators_stack.pop();
        if(ParserUtils::is_operator(oper)){
            parsed_expression.emplace_back(ParserUtils::get_operator(oper), oper);
        }
    }

    return parsed_expression;
}

}
