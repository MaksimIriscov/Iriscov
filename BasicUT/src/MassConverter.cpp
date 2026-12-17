#include <stdexcept>

#include "MassConverter.h"

namespace NMassConverter
{

double Convert(double in, EMassConversionType ct)
{
    if (in < 0)
        throw std::invalid_argument("Input value must be greater than or equal to 0");

    switch (ct)
    {
        case EMassConversionType::MilligramToGram:
            return in / 1000.0;
        case EMassConversionType::GramToKilogram:
            return in / 1000.0;
        case EMassConversionType::KilogramToTon:
            return in / 1000.0;
        case EMassConversionType::TonToKilogram:
            return in * 1000.0;
        case EMassConversionType::PoundToKilogram:
            return in * 0.45359237;
        default:
            throw std::invalid_argument("Invalid mass conversion type");
    }
}

}
