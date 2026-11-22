#ifndef KANOOP_PI_ADS1115_H
#define KANOOP_PI_ADS1115_H

#include <Kanoop/pi/i2cdevice.h>

/**
 * @brief TI ADS1115 16-bit ADC in single-shot mode.
 *
 * Start a conversion, wait conversionMilliseconds() for its data rate, then check
 * conversionReady() and readConversion(). The comparator is left disabled.
 *
 * @warning The full-scale range limits what the converter reports and never what the
 *          inputs tolerate: no input may go beyond GND - 0.3 V or VDD + 0.3 V, whatever
 *          range is selected. A conversion at MaximumCounts or MinimumCounts is clipped
 *          and says only that the true value lies beyond it.
 */
class KANOOPPI_EXPORT Ads1115
{
public:
    /** @brief The address with the ADDR pin tied to GND; VDD, SDA and SCL give 0x49 to 0x4B. */
    static constexpr quint8 DefaultAddress = 0x48;

    static constexpr qint16 MaximumCounts = 32767;
    static constexpr qint16 MinimumCounts = -32768;

    /** @brief The input multiplexer. The value of each is its MUX field. */
    enum class Input : quint16
    {
        Ain0MinusAin1 = 0,
        Ain0MinusAin3 = 1,
        Ain1MinusAin3 = 2,
        Ain2MinusAin3 = 3,
        Ain0 = 4,
        Ain1 = 5,
        Ain2 = 6,
        Ain3 = 7,
    };

    /** @brief The programmable-gain full-scale range. The value of each is its PGA field. */
    enum class FullScale : quint16
    {
        Volts6_144 = 0,
        Volts4_096 = 1,
        Volts2_048 = 2,
        Volts1_024 = 3,
        Volts0_512 = 4,
        Volts0_256 = 5,
    };

    /** @brief Samples per second. The value of each is its DR field. */
    enum class DataRate : quint16
    {
        Sps8 = 0,
        Sps16 = 1,
        Sps32 = 2,
        Sps64 = 3,
        Sps128 = 4,
        Sps250 = 5,
        Sps475 = 6,
        Sps860 = 7,
    };

    /** @brief Constructs a converter at @p address on /dev/i2c-@p bus. */
    explicit Ads1115(int bus, quint8 address = DefaultAddress);

    /** @brief Starts one single-shot conversion. */
    bool startConversion(Input input, FullScale fullScale, DataRate dataRate);

    /** @brief Sets @p ready to whether the converter is idle, its last conversion finished. */
    bool conversionReady(bool& ready);

    /** @brief Reads the result of the last finished conversion into @p counts. */
    bool readConversion(qint16& counts);

    /** @brief Returns the text of the most recent failure. */
    QString errorText() const { return _device.errorText(); }

    /** @brief Returns the underlying bus device. */
    const I2cDevice& device() const { return _device; }

    /** @brief Returns the config word that starts one single-shot conversion. */
    static quint16 configWord(Input input, FullScale fullScale, DataRate dataRate);

    /** @brief Returns the voltage at the top of @p fullScale. */
    static double fullScaleVolts(FullScale fullScale);

    /**
     * @brief Sets @p fullScale to the range whose top is @p volts.
     * @return False unless @p volts is 6.144, 4.096, 2.048, 1.024, 0.512 or 0.256.
     */
    static bool fullScaleFor(double volts, FullScale& fullScale);

    /** @brief Returns the input voltage a result of @p counts represents at @p fullScale. */
    static double countsToVolts(qint16 counts, FullScale fullScale);

    /** @brief Returns the wait that covers one conversion at @p dataRate, with margin for the oscillator's tolerance. */
    static int conversionMilliseconds(DataRate dataRate);

private:
    static constexpr quint8 ConversionRegister = 0x00;
    static constexpr quint8 ConfigRegister = 0x01;

    I2cDevice _device;
};

#endif // KANOOP_PI_ADS1115_H
