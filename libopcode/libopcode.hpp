#ifndef LIBOPCODE_HPP_INCLUDED
#define LIBOPCODE_HPP_INCLUDED

#include <array>
#include <bitset>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace COP2000Sim
{
namespace Opcode
{
constexpr unsigned MNEMONIC_MAXLEN = 128;
constexpr unsigned DESC_MAXLEN = 128;
constexpr unsigned OPCODE_SIZE = 64;

enum class OperandType {
    NONE,
    A,
    REGISTER,
    REGISTER_MEMADDR,
    IMMED,
    MEMADDR
};

// the bitfields follow real-world logic (i.e. true -> high, false -> low)
struct Signal : std::bitset<24> {
    Signal()
    {
        set();
    }

#define DEFINE_SIGNAL(name, pos) \
    bool name() const { return test((pos)); } \
    void name(bool val) { set((pos), val); }
    DEFINE_SIGNAL(xrd, 0);   // external device read
    DEFINE_SIGNAL(emwr, 1);  // allow write to EM
    DEFINE_SIGNAL(emrd, 2);  // allow read from EM
    DEFINE_SIGNAL(pcoe, 3);  // address bus will read from PC
    DEFINE_SIGNAL(emen, 4);  // connect EM to data bus
    DEFINE_SIGNAL(iren, 5);  // allow write to uPC & IR
    DEFINE_SIGNAL(eint, 6);  // clear interrupt status
    DEFINE_SIGNAL(elp, 7);   // allow write to PC
    DEFINE_SIGNAL(maren, 8); // allow write to MAR
    DEFINE_SIGNAL(maroe, 9); // address bus will read from MAR
    DEFINE_SIGNAL(outen, 10); // data bus will read from OUT
    DEFINE_SIGNAL(sten, 11);  // data bus will read from ST
    DEFINE_SIGNAL(rrd, 12);   // data bus will read from R?
    DEFINE_SIGNAL(rwr, 13);   // allow write to R?
    DEFINE_SIGNAL(cn, 14);    // carry when calculating
    DEFINE_SIGNAL(fen, 15);   // store flag into ALU when calculating
    DEFINE_SIGNAL(x2, 16);    // with x1 & x0, decide which register to write
    DEFINE_SIGNAL(x1, 17);
    DEFINE_SIGNAL(x0, 18);
    DEFINE_SIGNAL(wen, 19);   // allow write to W
    DEFINE_SIGNAL(aen, 20);   // allow write to A
    DEFINE_SIGNAL(s2, 21);    // with s1 & s0, decide ALU function
    DEFINE_SIGNAL(s1, 22);
    DEFINE_SIGNAL(s0, 23);
#undef DEFINE_SIGNAL

    std::string to_string() const
    {
        std::string ret;
#define SIGNAL(name, pos) if (!name()) ret.append(" " #name)
        SIGNAL(xrd, 0);
        SIGNAL(emwr, 1);
        SIGNAL(emrd, 2);
        SIGNAL(pcoe, 3);
        SIGNAL(emen, 4);
        SIGNAL(iren, 5);
        SIGNAL(eint, 6);
        SIGNAL(elp, 7);
        SIGNAL(maren, 8);
        SIGNAL(maroe, 9);
        SIGNAL(outen, 10);
        SIGNAL(sten, 11);
        SIGNAL(rrd, 12);
        SIGNAL(rwr, 13);
        SIGNAL(cn, 14);
        SIGNAL(fen, 15);
        SIGNAL(x2, 16);
        SIGNAL(x1, 17);
        SIGNAL(x0, 18);
        SIGNAL(wen, 19);
        SIGNAL(aen, 20);
        SIGNAL(s2, 21);
        SIGNAL(s1, 22);
        SIGNAL(s0, 23);
#undef SIGNAL

        if (!ret.empty())
            ret.erase(ret.cbegin());

        return ret;
    }
};

struct MicroProgram {
    std::array<Signal, 4> signals;

    void reset()
    {
        for (auto &i : signals)
            i.reset();
    }

    void set()
    {
        for (auto &i : signals)
            i.set();
    }
};

struct Instruction {
    uint8_t byte;
    std::string mnemonic;
    std::string desc;
    OperandType srctype, dsttype;
    std::vector<std::string> attributes;
    MicroProgram microprogram;

    void reset()
    {
        byte = 0;
        mnemonic.clear();
        desc.clear();
        srctype = dsttype = OperandType::NONE;
        attributes.clear();
        microprogram.reset();
    }
};

struct InstructionExistsError : std::runtime_error {
    std::string mnemonic;
    uint8_t byte;

    InstructionExistsError(std::string_view mnemonic, uint8_t byte) :
        std::runtime_error::runtime_error("instruction already defined"),
        mnemonic(mnemonic),
        byte(byte)
    {
    }
};

struct InstructionNotFoundError : std::runtime_error {
    std::string mnemonic;
    uint8_t byte;

    explicit InstructionNotFoundError(std::string_view mnemonic) :
        std::runtime_error::runtime_error("instruction not found"),
        mnemonic(mnemonic),
        byte(0)
    {
    }

    explicit InstructionNotFoundError(uint8_t byte) :
        std::runtime_error::runtime_error("instruction not found"),
        mnemonic(),
        byte(byte)
    {
    }
};

struct MalformedInstructionError : std::runtime_error {
    explicit MalformedInstructionError(const char *msg) :
        std::runtime_error::runtime_error(msg)
    {
    }
};

class Opcode
{
        std::array<std::optional<Instruction>, OPCODE_SIZE> _instructions;

    public:
        Opcode();

        void insert(const Instruction &instruction);
        void insert(Instruction &&instruction);
        void emplace(
            uint8_t byte,
            std::string_view mnemonic,
            std::string_view desc,
            OperandType srctype,
            OperandType dsttype,
            const std::vector<std::string> &attributes,
            const MicroProgram &microprogram
        );
        void erase(uint8_t byte);
        void erase(std::string_view mnemonic);
        const Instruction &at(std::string_view mnemonic);
        const Instruction &at(uint8_t byte);
        void clear();

        const decltype(_instructions) &instructions() const
        {
            return _instructions;
        }
};

Opcode parse_instruction_file(std::istream &is);
}
}

#endif // LIBOPCODE_HPP_INCLUDED
