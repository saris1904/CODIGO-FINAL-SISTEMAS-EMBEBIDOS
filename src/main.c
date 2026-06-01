// Codigo para el final de sistemas embebidos

#include <stdio.h>
#include "freertos/freeRTOS.h"
#include "driver/spi_master.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_err.h"

// aqui se implemento la función del bus SPI para comunicarse con el MPC4132
// Handle global del dispositivo
spi_device_handle_t mcp4132;

// Inicialización del bus SPI
esp_err_t spi_bus_init(spi_host_device_t host, int dma_chan)
{
    esp_err_t ret;

    //  Configuración del bus SPI
    spi_bus_config_t buscfg = {
        .miso_io_num = MISO,
        .mosi_io_num = MOSI,
        .sclk_io_num = CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4096,
    };

    // Inicializa el bus
    ret = spi_bus_initialize(host, &buscfg, dma_chan);
    if (ret != ESP_OK) return ret;

    // Configuración del dispositivo MCP4132
    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 1 * 1000 * 1000, // 1 MHz
        .mode = 0,                        
        .spics_io_num = CS,
        .queue_size = 3,
    };

    // Agregar el dispositivo al bus
    ret = spi_bus_add_device(host, &devcfg, &mcp4132);
    return ret;
}

// funcion para escribir registros en el mpc4132

void mpc4132_write_register(uint16_t reg, uint16_t dato){

    spi_transaction_t t;
    memset(&t, 0, sizeof(t));

    // Construcción del comando
    uint8_t command_byte = (reg << 4) | (0x00 << 2); // write = 00
    uint8_t data_byte = dato & 0xFF; // Valor (solo 8 bits útiles)

    // guardar los 16 bits
    uint16_t tx_data = (command_byte << 8) | data_byte;

    uint16_t rx_data = 0;

    t.length = 16;      
    t.tx_buffer = &tx_data;
    t.rx_buffer = &rx_data;

    spi_device_transmit(mcp4132, &t);

}


// funcion para leer el resgistro del mpc4132
void mpc4132_read_register(uint8_t val) {

     uint16_t response = mcp4132_read(address);
     // El dato está en el segundo byte
    uint8_t value = response & 0xFF;
    return value;

 
}


void app_main() {}
 