#include "cop2000/cop2000.hpp"

namespace COP2000Sim
{
std::string Signal::to_string() const
{
    std::string ret;
    // *INDENT-OFF*
#define SIGNAL(name, pos) if (!name()) ret.append(" " #name ";")
    SIGNAL(xrd  , 23);
    SIGNAL(emwr , 22);
    SIGNAL(emrd , 21);
    SIGNAL(pcoe , 20);
    SIGNAL(emen , 19);
    SIGNAL(iren , 18);
    SIGNAL(eint , 17);
    SIGNAL(elp  , 16);
    SIGNAL(maren, 15);
    SIGNAL(maroe, 14);
    SIGNAL(outen, 13);
    SIGNAL(sten , 12);
    SIGNAL(rrd  , 11);
    SIGNAL(rwr  , 10);
    SIGNAL(cn   , 9);
    SIGNAL(fen  , 8);
    SIGNAL(x2   , 7);
    SIGNAL(x1   , 6);
    SIGNAL(x0   , 5);
    SIGNAL(wen  , 4);
    SIGNAL(aen  , 3);
    SIGNAL(s2   , 2);
    SIGNAL(s1   , 1);
    SIGNAL(s0   , 0);
#undef SIGNAL
    // *INDENT-ON*

    if (!ret.empty())
        ret.erase(ret.cbegin());

    return ret;
}

std::string Instruction::to_string() const
{
    std::string ret;
    ret.append(mnemonic);

    switch (srctype) {
        case OperandType::A:
            ret.append(" A");
            break;

        case OperandType::IMMED:
            ret.append(" #II");
            break;

        case OperandType::MEMADDR:
            ret.append(" MM");
            break;

        case OperandType::REGISTER:
            ret.append(" R?");
            break;

        case OperandType::REGISTER_MEMADDR:
            ret.append(" @R?");
            break;

        case OperandType::NONE:
            break;
    }

    if (srctype != OperandType::NONE && dsttype != OperandType::NONE)
        ret.append(",");

    switch (dsttype) {
        case OperandType::A:
            ret.append(" A");
            break;

        case OperandType::IMMED:
            ret.append(" #II");
            break;

        case OperandType::MEMADDR:
            ret.append(" MM");
            break;

        case OperandType::REGISTER:
            ret.append(" R?");
            break;

        case OperandType::REGISTER_MEMADDR:
            ret.append(" @R?");
            break;

        case OperandType::NONE:
            break;
    }

    ret.append(" @ ");
    std::ostringstream tmo;
    tmo << std::hex << "0x" << static_cast<unsigned>(byte);
    ret.append(std::move(tmo.str()));

    for (const auto &i : attributes) {
        ret.append(" ");
        ret.append(i);
    }

    ret.append(" {\n");

    if (!desc.empty()) {
        ret.append("    // ");
        ret.append(desc);
        ret.append("\n");
    }

    {
        unsigned o = 0;

        for (const auto &i : microprogram.signals) {
            // if a signal is empty do not show it at all
            if (i.all())
                continue;

            ret.append("    ");
            ret.append(std::to_string(o++));
            ret.append(" { ");
            ret.append(i.to_string());
            ret.append(" };\n");
        }
    }

    ret.append("};");
    return ret;
}
}
