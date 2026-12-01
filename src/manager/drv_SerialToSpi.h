#ifndef DRV_SERIAL_TO_SPI_H
#define DRV_SERIAL_TO_SPI_H

int SerialToSpi_SetGpio(const char *cfg, const char *pin, const char *level);
void SerialToSpi_Close(void);

#endif