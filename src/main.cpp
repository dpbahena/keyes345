#include <cstdio>
#include <cstdlib>
#include <unistd.h>

#include "i2c_device.h"
#include "adxl345.h"

int main(int argc, char** argv) {
    const char* dev_path = "/dev/i2c-1";
    int addr = 0x53;
    if (argc >= 2) addr = std::strtol(argv[1], nullptr, 0);

    I2CDevice bus(dev_path, addr);
    if (!bus.ok()) return 1;
    ADXL345 accel(bus);
    uint8_t devid = 0;
    if (!accel.probe(devid)) return 1;

    std::printf("DEVID = 0x%02X\n", devid);
    if (devid != ADXL345::ADXL345_DEVID) {
        std::fprintf(stderr, "Unexpected DEVID. Try address 0x1D or check wiring\n");
        return 2;
    }
    if (!accel.begin()) return 1;
    while(true) {
        ADXL345::RawXYZ v{};
        if (!accel.readRaw(v)) {printf("no reading\n"); break;}

        std::printf("Raw x=%6d  y=%6d  z=%6d\n", v.x, v.y, v.z);
        usleep(100000);  // 100 ms
    }


}
