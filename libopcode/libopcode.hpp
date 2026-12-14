#ifndef LIBOPCODE_HPP_INCLUDED
#define LIBOPCODE_HPP_INCLUDED

#include <algorithm>
#include <stdexcept>
#include <format>
#include <cstring>
#include <cctype>
#include <bitset>
#include <array>
#include <sstream>
#include <iterator>
#include <cstdio>

namespace COP2K
{
    constexpr unsigned MNEMONIC_MAXLEN = 128;
    constexpr unsigned DESC_MAXLEN = 128;
    constexpr unsigned OPCODE_SIZE = 64;

    struct Signal {
        bool xrd : 1; // external device read
        bool emwr : 1; // allow write to EM
        bool emrd : 1; // allow read from EM
        bool pcoe : 1; // address bus will read from PC
        bool emen : 1; // connect EM to data bus
        bool iren : 1; // allow write to uPC & IR
        bool eint : 1; // clear interrupt status
        bool elp : 1; // allow write to PC
        bool maren : 1; // allow write to MAR
        bool maroe : 1; // address bus will read from MAR
        bool outen : 1; // data bus will read from OUT
        bool sten : 1; // data bus will read from ST
        bool rrd : 1; // data bus will read from R?
        bool rwr : 1; // allow write to R?
        bool cn : 1; // carry when calculating
        bool fen : 1; // store flag into ALU when calculating
        bool x2 : 1; // with x1 & x0, decide which register allowed to be written
        bool x1 : 1;
        bool x0 : 1;
        bool wen : 1; // allow write to W
        bool aen : 1; // allow write to A
        bool s2 : 1; // with s1 & s0, decide ALU function
        bool s1 : 1;
        bool s0 : 1;

        void all_pos()
        {
            memset(this, true, sizeof(*this));
        }

        void all_neg()
        {
            memset(this, false, sizeof(*this));
        }
    };

    struct MicroProgram {
        unsigned char signal_count;
        Signal signals[4];
    };

    struct Instruction {
        bool exist;
        uint8_t byte;
        char mnemonic[MNEMONIC_MAXLEN];
        char desc[DESC_MAXLEN];
        OperandType srctype, dsttype;
        uint8_t src, dst;
        MicroProgram microprogram;
    };

    class OpcodeMemory;
    void parse_instruction_file(FILE *in, OpcodeMemory *opcode);

    class OpcodeMemory
    {
        public:
            OpcodeMemory()
            {
                clear();
            }

            void clear()
            {
                for (Instruction &i : instructions) {
                    i.exist = false;
                    i.byte = 0;
                    memset(i.mnemonic, 0, sizeof(i.mnemonic));
                    memset(i.desc, 0, sizeof(i.desc));
                    i.srctype = OperandType::NONE = i.srctype = OperandType::NONE;
                    i.src = i.dst = 0;
                    i.microprogram.signal_count = 0;
                    i.microprogram.signals[0].all_pos();
                    i.microprogram.signals[1].all_pos();
                    i.microprogram.signals[2].all_pos();
                    i.microprogram.signals[3].all_pos();
                }
            }

            // WARNING:
            // this function won't do sanity check on the arguments,
            // so make sure all arguments are correct!
            void add_instruction(const Instruction &instruction)
            {
                if (instructions.at(instruction.byte >> 2).exist)
                    throw std::logic_error(
                        std::format("instruction at 0x{:02X} is already defined", byte)
                    );

                instructions.at(byte >> 2) = instruction;
                instructions.at(byte >> 2).exist = true;
            }

            void load_instr_txt(FILE *in)
            {
                clear();
                parse_instruction_file(in, this);

                if (!instructions.at(0x0 >> 2).exist)
                    throw std::logic_error("instruction @ 0x0 MUST be _FATCH_");

                if (!instructions.at(0xB8 >> 2).exist)
                    throw std::logic_error("instruction @ 0xB8 MUST be _INT_");
            }


            const Instruction &get_from_mnemonic(
                const std::string &mnemonic,
                OperandType src,
                OperandType dst
            ) const
            {
                std::string n;
                std::transform(
                    mnemonic.cbegin(),
                    mnemonic.cend(),
                    std::back_inserter(n),
                    toupper
                );

                for (const Instruction &i : instructions)
                    if (i.exist && i.mnemonic == n && i.src == src && i.dst == dst)
                        return i;

                throw std::out_of_range(
                    std::format("instruction {} undefined", mnemonic)
                );
            }

            const Instruction &get_from_byte(unsigned char byte) const
            {
                for (const Instruction &i : instructions)
                    if (i.exist && i.byte == byte)
                        return i;

                throw std::out_of_range(
                    std::format("instruction 0x{:02X} undefined", byte)
                );
            }

            void patch_um(uint8_t addr, const std::bitset<24> &val)
            {
                Instruction &ins = instructions.at(addr >> 2);

                if (!ins.exist)
                    throw std::out_of_range(
                        std::format("micro program address 0x{:02X} not bound to any instructions",
                                    addr)
                    );

                ins.microprogram.at(addr & 3) = val;

                if (addr & 3 == ins.signal_count - 1) {
                    if (val.all())
                        ins.signal_count--;

                    else
                        ins.signal_count++;
                }
            }

            void patch_um(uint8_t addr, unsigned bit_pos, bool val)
            {
                Instruction &ins = instructions.at(addr >> 2);

                if (!ins.exist)
                    throw std::out_of_range(
                        std::format("micro program address 0x{:02X} not bound to any instructions",
                                    addr)
                    );

                ins.microprogram.at(addr & 3).set(bit_pos, val);

                if (addr & 3 == ins.signal_count - 1) {
                    if (ins.microprogram.at(addr & 3).all())
                        ins.signal_count--;

                    else
                        ins.signal_count++;
                }
            }

            std::array<Instruction, 64>::const_iterator begin() const
            {
                return instructions.cbegin();
            }

            std::array<Instruction, 64>::const_iterator end() const
            {
                return instructions.cend();
            }

        private:
            uint8_t upc;
            uint8_t ir;

            std::array<Instruction, OPCODE_SIZE> instructions;
    };
}

#endif // LIBOPCODE_HPP_INCLUDED
