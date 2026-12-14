#include <stack>

#include "as_common.hpp"

class Parser
{
        Lex &lex;
        Lex::iterator symbol_it;
        std::stack<Symbol> pending_symbols;

        // utilities
        void error(const std::string &msg)
        {
            throw ParseError(msg, lex.current_line());
        }

        void take_next()
        {
            symbol_it++;
        }

        void put_back()
        {
            symbol_it--;
        }

        void hold_symbol()
        {
            pending_symbols.push(current_symbol());
        }

        const Symbol &current_symbol()
        {
            return *symbol_it;
        }

        bool symbol_is(SymbolType symb)
        {
            return current_symbol().type == symb;
        }

        bool symbol_is_not(SymbolType symb)
        {
            return current_symbol().type != symb;
        }

        // parse functions
        void parse_NOTEXPR()
        {
            take_next();

            if (symbol_is(SymbolType::LEFT_PAREN)) {
                hold_symbol();
                parse_EXPR();
                take_next();

                if (symbol_is_not(SymbolType::RIGHT_PAREN))
                    error("expect ')'");

                hold_symbol();

            } else if (
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            )
                hold_symbol();

            else
                error("expect '(', '$', a string or an integer");
        }

        void parse_MULEXPR()
        {
            take_next();

            if (
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            ) {
                put_back();
                parse_NOTEXPR();

            } else if (
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS)
            ) {
                hold_symbol();
                parse_MULEXPR();

            } else
                error("expect '!', '-', '+', '(', '$', a string or an integer");
        }

        void parse_ADDEXPR1()
        {
            take_next();

            if (
                symbol_is(SymbolType::ASTERISK) ||
                symbol_is(SymbolType::SOLIDUS) ||
                symbol_is(SymbolType::PERCENT)
            ) {
                hold_symbol();
                parse_MULEXPR();
                parse_ADDEXPR1();

            } else if (
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::LESS_THAN) ||
                symbol_is(SymbolType::GREATER_THAN) ||
                symbol_is(SymbolType::AMPERSAND) ||
                symbol_is(SymbolType::CIRCUMFLEX) ||
                symbol_is(SymbolType::VERTICAL_BAR) ||
                symbol_is(SymbolType::NEWLINE) ||
                symbol_is(SymbolType::COMMA) ||
                symbol_is(SymbolType::RIGHT_PAREN)
            )
                put_back();

            else
                error(
                    "expect '*', '/', '%', '+', '-', '<', '>', '&', "
                    "'^', '|', ',', ')' or a newline"
                );
        }

        void parse_ADDEXPR()
        {
            take_next();

            if (
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            ) {
                put_back();
                parse_MULEXPR();
                parse_ADDEXPR1();

            } else
                error("expect '!', '-', '+', '(', '$', an integer or a string");
        }

        void parse_SHIFTEXPR1()
        {
            take_next();

            if (
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::DASH)
            ) {
                hold_symbol();
                parse_ADDEXPR();
                parse_SHIFTEXPR1();

            } else if (
                symbol_is(SymbolType::LESS_THAN) ||
                symbol_is(SymbolType::GREATER_THAN) ||
                symbol_is(SymbolType::AMPERSAND) ||
                symbol_is(SymbolType::CIRCUMFLEX) ||
                symbol_is(SymbolType::VERTICAL_BAR) ||
                symbol_is(SymbolType::NEWLINE) ||
                symbol_is(SymbolType::COMMA) ||
                symbol_is(SymbolType::RIGHT_PAREN)
            )
                put_back();

            else
                error(
                    "expect '+', '-', '<', '>', '&', '^', '|', ',', ')' or a newline"
                );
        }

        void parse_SHIFTEXPR()
        {
            take_next();

            if (
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            ) {
                put_back();
                parse_ADDEXPR();
                parse_SHIFTEXPR1();

            } else
                error("expect '!', '-', '+', '(', '$', an integer or a string");
        }

        void parse_ANDEXPR1()
        {
            take_next();

            if (
                symbol_is(SymbolType::GREATER_THAN) ||
                symbol_is(SymbolType::LESS_THAN)
            ) {
                hold_symbol();
                parse_SHIFTEXPR();
                parse_ANDEXPR1();

            } else if (
                symbol_is(SymbolType::AMPERSAND) ||
                symbol_is(SymbolType::CIRCUMFLEX) ||
                symbol_is(SymbolType::VERTICAL_BAR) ||
                symbol_is(SymbolType::NEWLINE) ||
                symbol_is(SymbolType::COMMA) ||
                symbol_is(SymbolType::RIGHT_PAREN)
            )
                put_back();

            else
                error("expect '<', '>', '&', '^', '|', ',', ')' or a newline");
        }

        void parse_ANDEXPR()
        {
            take_next();

            if (
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            ) {
                put_back();
                parse_SHIFTEXPR();
                parse_ANDEXPR1();

            } else
                error("expect '!', '-', '+', '(', '$', an integer or a string");
        }

        void parse_XOREXPR1()
        {
            take_next();

            if (symbol_is(SymbolType::AMPERSAND)) {
                hold_symbol();
                parse_ANDEXPR();
                parse_XOREXPR1();

            } else if (
                symbol_is(SymbolType::CIRCUMFLEX) ||
                symbol_is(SymbolType::VERTICAL_BAR) ||
                symbol_is(SymbolType::NEWLINE) ||
                symbol_is(SymbolType::COMMA) ||
                symbol_is(SymbolType::RIGHT_PAREN)
            )
                put_back();

            else
                error("expect '&', '^', '|', ',', ')' or a newline");
        }

        void parse_XOREXPR()
        {
            take_next();

            if (
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            ) {
                put_back();
                parse_ANDEXPR();
                parse_XOREXPR1();

            } else
                error("expect '!', '-', '+', '(', '$', an integer or a string");
        }

        void parse_OREXPR1()
        {
            take_next();

            if (symbol_is(SymbolType::CIRCUMFLEX)) {
                hold_symbol();
                parse_XOREXPR();
                parse_OREXPR1();

            } else if (
                symbol_is(SymbolType::VERTICAL_BAR) ||
                symbol_is(SymbolType::NEWLINE) ||
                symbol_is(SymbolType::COMMA) ||
                symbol_is(SymbolType::RIGHT_PAREN)
            )
                put_back();

            else
                error("expect '^', '|', ',', ')' or a newline");
        }

        void parse_OREXPR()
        {
            take_next();

            if (
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            ) {
                put_back();
                parse_XOREXPR();
                parse_OREXPR1();

            } else
                error("expect '!', '-', '+', '(', '$', an integer or a string");
        }

        void parse_EXPR1()
        {
            take_next();

            if (symbol_is(SymbolType::VERTICAL_BAR)) {
                hold_symbol();
                parse_OREXPR();
                parse_EXPR1();

            } else if (
                symbol_is(SymbolType::NEWLINE) ||
                symbol_is(SymbolType::COMMA) ||
                symbol_is(SymbolType::RIGHT_PAREN)
            )
                put_back();

            else
                error("expect '|', ',', ')' or a newline");
        }

        void parse_EXPR()
        {
            take_next();

            if (
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            ) {
                put_back();
                parse_OREXPR();
                parse_EXPR1();

            } else
                error("expect '!', '-', '+', '(', '$', an integer or a string");
        }

        void parse_OPER()
        {
            take_next();

            if (
                symbol_is(SymbolType::A) ||
                symbol_is(SymbolType::R0) ||
                symbol_is(SymbolType::R1) ||
                symbol_is(SymbolType::R2) ||
                symbol_is(SymbolType::R3) ||
                symbol_is(SymbolType::AT_R0) ||
                symbol_is(SymbolType::AT_R1) ||
                symbol_is(SymbolType::AT_R2) ||
                symbol_is(SymbolType::AT_R3)
            )
                hold_symbol();

            else if (symbol_is(SymbolType::HASH)) {
                hold_symbol();
                parse_EXPR();

            } else if (
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            ) {
                put_back();
                parse_EXPR();

            } else
                error(
                    "expect 'a', \"r0\", \"r1\", \"r2\", \"r3\", "
                    "\"@r0\", \"@r1\", \"@r2\", \"@r3\", '#', "
                    "'!', '-', '+', '(', '$', an integer or a string"
                );
        }

        void parse_IFPROG1()
        {
            take_next();

            if (symbol_is(SymbolType::ENDIF)) {
                hold_symbol();
                return;
            }

            if (symbol_is_not(SymbolType::ELSE))
                error("expect \"else\" or \"endif\"");

            hold_symbol();
            take_next();

            if (symbol_is_not(SymbolType::NEWLINE))
                error("expect a newline");

            hold_symbol();
            parse_PROG();
            take_next();

            if (symbol_is_not(SymbolType::ENDIF))
                error("expect \"endif\"");

            hold_symbol();
        }

        void parse_IFPROG()
        {
            take_next();

            if (symbol_is_not(SymbolType::IF))
                error("expect \"if\"");

            hold_symbol();
            parse_EXPR();
            take_next();

            if (symbol_is_not(SymbolType::NEWLINE))
                error("expect a newline");

            hold_symbol();
            parse_PROG();
            parse_IFPROG1();
        }

        void parse_GINST1()
        {
            take_next();

            if (symbol_is(SymbolType::NEWLINE)) {
                hold_symbol();
                return;
            }

            if (symbol_is_not(SymbolType::COMMA))
                error("expect ',' or a newline");

            parse_OPER();
            take_next();

            if (symbol_is_not(SymbolType::NEWLINE))
                error("expect a newline");

            hold_symbol();
        }

        void parse_GINST()
        {
            take_next();

            if (symbol_is(SymbolType::NEWLINE))
                hold_symbol();

            else if (
                symbol_is(SymbolType::A) ||
                symbol_is(SymbolType::R0) ||
                symbol_is(SymbolType::R1) ||
                symbol_is(SymbolType::R2) ||
                symbol_is(SymbolType::R3) ||
                symbol_is(SymbolType::AT_R0) ||
                symbol_is(SymbolType::AT_R1) ||
                symbol_is(SymbolType::AT_R2) ||
                symbol_is(SymbolType::AT_R3) ||
                symbol_is(SymbolType::HASH) ||
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING)
            ) {
                put_back();
                parse_OPER();
                parse_GINST1();

            } else
                error(
                    "expect 'a', \"r0\", \"r1\", \"r2\", \"r3\", "
                    "\"@r0\", \"@r1\", \"@r2\", \"@r3\", '#', "
                    "'!', '-', '+', '(', '$', an integer, a string or a newline"
                );
        }

        void parse_INNERINST2()
        {
            take_next();

            if (symbol_is(SymbolType::END))
                hold_symbol();

            else if (symbol_is(SymbolType::IF)) {
                put_back();
                parse_IFPROG();

            } else if (symbol_is(SymbolType::DB)) {
                hold_symbol();
                parse_EXPR();

            } else if (symbol_is(SymbolType::ORG)) {
                hold_symbol();
                parse_EXPR();

            } else
                error("expect \"end\", \"if\", \"db\", \"org\"");
        }

        void parse_INNERINST1()
        {
            take_next();

            if (symbol_is(SymbolType::EQU)) {
                hold_symbol();
                parse_EXPR();

            } else if (
                symbol_is(SymbolType::A) ||
                symbol_is(SymbolType::R0) ||
                symbol_is(SymbolType::R1) ||
                symbol_is(SymbolType::R2) ||
                symbol_is(SymbolType::R3) ||
                symbol_is(SymbolType::AT_R0) ||
                symbol_is(SymbolType::AT_R1) ||
                symbol_is(SymbolType::AT_R2) ||
                symbol_is(SymbolType::AT_R3) ||
                symbol_is(SymbolType::HASH) ||
                symbol_is(SymbolType::EXCLAMATION) ||
                symbol_is(SymbolType::DASH) ||
                symbol_is(SymbolType::PLUS) ||
                symbol_is(SymbolType::LEFT_PAREN) ||
                symbol_is(SymbolType::INTEGER) ||
                symbol_is(SymbolType::DOLLAR) ||
                symbol_is(SymbolType::STRING) ||
                symbol_is(SymbolType::NEWLINE)
            ) {
                put_back();
                parse_GINST();

            } else
                error(
                    "expect \"equ\", 'a', \"r0\", \"r1\", \"r2\", \"r3\", "
                    "\"@r0\", \"@r1\", \"@r2\", \"@r3\", '#', "
                    "'!', '-', '+', '(', '$', an integer, a string or a newline"
                );
        }

        void parse_INNERINST()
        {
            take_next();

            if (symbol_is(SymbolType::IDENTIFIER)) {
                hold_symbol();
                parse_INNERINST1();

            } else if (
                symbol_is(SymbolType::END) ||
                symbol_is(SymbolType::IF) ||
                symbol_is(SymbolType::DB) ||
                symbol_is(SymbolType::ORG)
            ) {
                put_back();
                parse_INNERINST2();

            } else if (symbol_is(SymbolType::NEWLINE))
                put_back();

            else
                error("expect \"id\", \"end\", \"if\", \"db\", \"org\"");
        }

        void parse_LABEL()
        {
            take_next();
            if (symbol_is(SymbolType::IDENTIFIER))
            {
                hold_symbol();
                take_next();
                if(symbol_is_not(SymbolType::COLON))
                    error("expect ':'");
                hold_symbol();
                parse_LABEL();
            }else if(

                symbol_is(SymbolType::END) ||
                symbol_is(SymbolType::IF) ||
                symbol_is(SymbolType::DB) ||
                symbol_is(SymbolType::ORG)
                     )
        }

    public:
        void parse()
        {
        }

        Parser(Lex &lex) : lex(lex), symbol_it(lex.begin()), pending_symbols()
        {
        }
};
