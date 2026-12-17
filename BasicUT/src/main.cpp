#include <iostream>
#include <string>
#include <stdexcept>

#include "Converter.h"
#include "MassConverter.h"

int main(int argc, char* argv[])
{
    double in = 0.0;
    int ct = 0;
    std::string mode = "length";

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--in" && i + 1 < argc)
        {
            in = std::stod(argv[++i]);
        }
        else if (arg == "--ct" && i + 1 < argc)
        {
            ct = std::stoi(argv[++i]);
        }
        else if (arg == "--mode" && i + 1 < argc)
        {
            mode = argv[++i];
        }
    }

    try
    {
        if (mode == "mass")
        {
            auto massType = static_cast<NMassConverter::EMassConversionType>(ct);
            double res = NMassConverter::Convert(in, massType);
            std::cout << in << " [mass ct=" << ct << "] equals " << res << std::endl;
        }
        else
        {
            auto lengthType = static_cast<NConverter::EConversionType>(ct);
            double res = NConverter::Convert(in, lengthType);
            std::cout << in << " [length ct=" << ct << "] equals " << res << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
