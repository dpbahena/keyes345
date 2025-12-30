#include "adxl345.h"

ADXL345::ADXL345(I2CDevice &dev) : dev_(dev)
{

}

bool ADXL345::probe(uint8_t& devid_out) const
{
    return dev_.readReg(REG_DEVID, &devid_out, 1);
}

bool ADXL345::isExpectedDevice() const
{
    uint8_t id = 0;
    if (!probe(id)) return false;
    return id == ADXL345_DEVID;
}

bool ADXL345::begin() const
{
    // 0x0A = 100 Hz output data rate (nice starter)
    if (!dev_.writeReg(REG_BW_RATE, 0x0A)) return false;
    
    // DATA_FORMAT (0X31):
    // bit3 FULL_RES=1, range bits=00 for +-2g. So 0x08
    if (!dev_.writeReg(REG_DATA_FORMAT, 0x08)) return false ;

    // POWER_CTL (0x2D):
    // set MEASURE bit (bit3) to start measurements => 0x08.
    if (!dev_.writeReg(REG_POWER_CTL, 0x08)) return false;
    
    return true;
}

bool ADXL345::readRaw(RawXYZ &out) const
{
    uint8_t raw[6] = {0};
    if (!dev_.readReg(REG_DATAX0, raw, sizeof(raw))) return false;

    out.x = le16_to_i16(raw[0], raw[1]);
    out.y = le16_to_i16(raw[2], raw[3]);
    out.z = le16_to_i16(raw[4], raw[5]);

    return true;
}

int16_t ADXL345::le16_to_i16(uint8_t lo, uint8_t hi)
{
    return (int16_t)((hi << 8) | lo);
}
