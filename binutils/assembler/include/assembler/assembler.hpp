#ifndef ASSEMBLER_ASSEMBLER_HPP_INCLUDED
#define ASSEMBLER_ASSEMBLER_HPP_INCLUDED

#include <istream>
#include <string>

#include <opcode/opcode.hpp>

#include "assembler/parser/parser.hpp"
#include "assembler/common.hpp"

namespace COP2000Sim
{
namespace Assembler
{
class Assembler
{
        Parser::Lex lex;
        Parser::Parser parser;
        Opcode::Opcode &opcode;

    public:
        explicit Assembler(std::istream &is, Opcode::Opcode &opcode) :
            lex(is),
            parser(lex, opcode),
            opcode(opcode)
        {
        }

        void parse()
        {
            parser.parse();
        }

        std::string assemble();
};
}
}

#endif // ASSEMBLER_ASSEMBLER_HPP_INCLUDED
