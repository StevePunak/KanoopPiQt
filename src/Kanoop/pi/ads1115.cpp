#include "Kanoop/pi/ads1115.h"

#include <cmath>

namespace
{
    const quint16 StartSingleShot = 0x8000;
    const quint16 SingleShotMode = 0x0100;
    const quint16 ComparatorDisabled = 0x0003;
    const quint16 IdleBit = 0x8000;

    const double FullScaleVolts[] = { 6.144, 4.096, 2.048, 1.024, 0.512, 0.256 };
    const int SamplesPerSecond[] = { 8, 16, 32, 64, 128, 250, 475, 860 };
}

Ads1115::Ads1115(int bus, quint8 address) :
    _device(bus, address)
{
}

bool Ads1115::startConversion(Input input, FullScale fullScale, DataRate dataRate)
{
    return _device.writeRegister16(ConfigRegister, configWord(input, fullScale, dataRate));
}

bool Ads1115::conversionReady(bool& ready)
{
    quint16 config = 0;
    if(_device.readRegister16(ConfigRegister, config) == false) {
        return false;
    }
    ready = (config & IdleBit) != 0;
    return true;
}

bool Ads1115::readConversion(qint16& counts)
{
    quint16 raw = 0;
    if(_device.readRegister16(ConversionRegister, raw) == false) {
        return false;
    }
    counts = static_cast<qint16>(raw);
    return true;
}

quint16 Ads1115::configWord(Input input, FullScale fullScale, DataRate dataRate)
{
    return static_cast<quint16>(StartSingleShot
                                | (static_cast<quint16>(input) << 12)
                                | (static_cast<quint16>(fullScale) << 9)
                                | SingleShotMode
                                | (static_cast<quint16>(dataRate) << 5)
                                | ComparatorDisabled);
}

double Ads1115::fullScaleVolts(FullScale fullScale)
{
    return FullScaleVolts[static_cast<quint16>(fullScale)];
}

bool Ads1115::fullScaleFor(double volts, FullScale& fullScale)
{
    for(quint16 i = 0; i < sizeof(FullScaleVolts) / sizeof(FullScaleVolts[0]); i++) {
        if(std::fabs(volts - FullScaleVolts[i]) < 0.0005) {
            fullScale = static_cast<FullScale>(i);
            return true;
        }
    }
    return false;
}

double Ads1115::countsToVolts(qint16 counts, FullScale fullScale)
{
    return counts * fullScaleVolts(fullScale) / 32768.0;
}

int Ads1115::conversionMilliseconds(DataRate dataRate)
{
    // The internal oscillator runs up to 10% slow, so a conversion can take 1.1 periods.
    const int sps = SamplesPerSecond[static_cast<quint16>(dataRate)];
    return static_cast<int>(std::ceil(1100.0 / sps)) + 1;
}
