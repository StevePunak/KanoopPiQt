#include "Kanoop/pi/i2cdevice.h"

#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <unistd.h>

I2cDevice::I2cDevice(int bus, quint8 address) :
    _devicePath(QString("/dev/i2c-%1").arg(bus)),
    _address(address)
{
}

I2cDevice::~I2cDevice()
{
    close();
}

bool I2cDevice::writeRegister16(quint8 pointer, quint16 value)
{
    if(ensureOpen() == false) {
        return false;
    }

    const quint8 bytes[3] = { pointer, static_cast<quint8>(value >> 8), static_cast<quint8>(value & 0xFF) };
    if(::write(_fd, bytes, sizeof(bytes)) != static_cast<ssize_t>(sizeof(bytes))) {
        fail(QString("Writing register 0x%1").arg(static_cast<uint>(pointer), 2, 16, QChar('0')), errno);
        return false;
    }
    return true;
}

bool I2cDevice::readRegister16(quint8 pointer, quint16& value)
{
    if(ensureOpen() == false) {
        return false;
    }

    quint8 bytes[2] = { 0, 0 };
    if(::write(_fd, &pointer, 1) != 1 || ::read(_fd, bytes, sizeof(bytes)) != static_cast<ssize_t>(sizeof(bytes))) {
        fail(QString("Reading register 0x%1").arg(static_cast<uint>(pointer), 2, 16, QChar('0')), errno);
        return false;
    }
    value = static_cast<quint16>((bytes[0] << 8) | bytes[1]);
    return true;
}

void I2cDevice::close()
{
    if(_fd >= 0) {
        ::close(_fd);
        _fd = -1;
    }
}

bool I2cDevice::ensureOpen()
{
    if(_fd >= 0) {
        return true;
    }

    _fd = ::open(_devicePath.toLocal8Bit().constData(), O_RDWR | O_CLOEXEC);
    if(_fd < 0) {
        fail("Opening the bus", errno);
        return false;
    }
    if(::ioctl(_fd, I2C_SLAVE, static_cast<long>(_address)) < 0) {
        fail("Selecting the address", errno);
        return false;
    }
    return true;
}

void I2cDevice::fail(const QString& action, int error)
{
    _errorText = QString("%1 of 0x%2 on %3 failed: %4")
                     .arg(action)
                     .arg(static_cast<uint>(_address), 2, 16, QChar('0'))
                     .arg(_devicePath, QString::fromLocal8Bit(strerror(error)));
    close();
}
