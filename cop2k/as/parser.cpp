#include <stack>

#include "as_common.hpp"

class Parser
{
        Lex &lex;
        Lex::iterator symbol_it;
        std::stack<Symbol> pending_symbols;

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
            ) {
                put_back();
                return;

            } else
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
                hold_symbol();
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
            ) {
                put_back();
                return;

            } else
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
                hold_symbol();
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
            ) {
                put_back();
                return;

            } else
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
                hold_symbol();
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
            ) {
                put_back();
                return;

            } else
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
                hold_symbol();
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
            ) {
                put_back();
                return;

            } else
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
                hold_symbol();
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
            ) {
                put_back();
                return;

            } else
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
                hold_symbol();
                parse_OREXPR();
                parse_EXPR1();

            } else
                error("expect '!', '-', '+', '(', '$', an integer or a string");
        }

    public:
        void parse()
        {
        }

        Parser(Lex &lex) : lex(lex), symbol_it(lex.begin()), pending_symbols()
        {
        }
};
