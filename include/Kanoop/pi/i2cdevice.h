#ifndef KANOOP_PI_I2CDEVICE_H
#define KANOOP_PI_I2CDEVICE_H

#include <QString>

#include <Kanoop/pi/kanooppi.h>

/**
 * @brief One device at a fixed address on a Linux I2C bus, through /dev/i2c-N.
 *
 * The bus device opens on the first transfer, and any failed transfer closes it, so the
 * next transfer reopens it. A device or an i2c-dev module that appears after startup is
 * picked up without a restart.
 *
 * Registers are addressed through a one-byte pointer and carry 16-bit big-endian values,
 * the layout of TI's ADS1x15, TMP1xx and INA2xx families.
 */
class KANOOPPI_EXPORT I2cDevice
{
public:
    /** @brief Constructs a device at @p address on /dev/i2c-@p bus. Nothing is opened. */
    I2cDevice(int bus, quint8 address);

    /** @brief Destructor. Closes the bus device. */
    virtual ~I2cDevice();

    I2cDevice(const I2cDevice&) = delete;
    I2cDevice& operator=(const I2cDevice&) = delete;

    /** @brief Writes @p value to the register at @p pointer, most significant byte first. */
    bool writeRegister16(quint8 pointer, quint16 value);

    /** @brief Reads the register at @p pointer into @p value, most significant byte first. */
    bool readRegister16(quint8 pointer, quint16& value);

    /** @brief Returns true while the bus device is open. */
    bool isOpen() const { return _fd >= 0; }

    /** @brief Closes the bus device. The next transfer reopens it. */
    void close();

    /** @brief Returns the bus device path, such as /dev/i2c-1. */
    QString devicePath() const { return _devicePath; }

    /** @brief Returns the 7-bit device address. */
    quint8 address() const { return _address; }

    /** @brief Returns the text of the most recent failure. */
    QString errorText() const { return _errorText; }

private:
    bool ensureOpen();
    void fail(const QString& action, int error);

    QString _devicePath;
    quint8 _address;
    int _fd = -1;
    QString _errorText;
};

#endif // KANOOP_PI_I2CDEVICE_H
