#include "nrf.h"
#include <string.h>
#ifdef DEBUG
#include <stdio.h>
#endif

extern SPI_HandleTypeDef hspi2;

#define CSN_LOW() HAL_GPIO_WritePin(CSN_RADIO_GPIO_Port, CSN_RADIO_Pin, GPIO_PIN_RESET)
#define CSN_HIGH() HAL_GPIO_WritePin(CSN_RADIO_GPIO_Port, CSN_RADIO_Pin, GPIO_PIN_SET)
#define CE_LOW() HAL_GPIO_WritePin(CE_RADIO_GPIO_Port, CE_RADIO_Pin, GPIO_PIN_RESET)
#define CE_HIGH() HAL_GPIO_WritePin(CE_RADIO_GPIO_Port, CE_RADIO_Pin, GPIO_PIN_SET)

#define CMD_R_REGISTER 0x00
#define CMD_W_REGISTER 0x20
#define CMD_R_RX_PAYLOAD 0x61
#define CMD_FLUSH_RX 0xE2
#define CMD_NOP 0xFF

#define REG_CONFIG 0x00
#define REG_EN_AA 0x01
#define REG_EN_RXADDR 0x02
#define REG_SETUP_AW 0x03
#define REG_RF_CH 0x05
#define REG_RF_SETUP 0x06
#define REG_STATUS 0x07
#define REG_RX_ADDR_P0 0x0A
#define REG_RX_PW_P0 0x11
#define REG_FIFO_STATUS 0x17
#define REG_DYNPD 0x1C
#define REG_FEATURE 0x1D

#define CFG_PRIM_RX (1 << 0)
#define CFG_PWR_UP (1 << 1)
#define CFG_EN_CRC (1 << 3)
#define CFG_MASK_MAX_RT (1 << 4)
#define CFG_MASK_TX_DS (1 << 5)

#define STATUS_RX_DR (1 << 6)
#define FIFO_RX_EMPTY (1 << 0)

static volatile uint8_t irq_flag;

#ifdef DEBUG
static volatile uint8_t dbg_spi_err;
#endif

static HAL_StatusTypeDef xfer(const uint8_t *tx, uint8_t *rx, uint16_t len)
{
	CSN_LOW();
	HAL_StatusTypeDef s = HAL_SPI_TransmitReceive(&hspi2, (uint8_t *) tx, rx, len, 10);
	CSN_HIGH();
	if (s != HAL_OK) {
		#ifdef DEBUG
		dbg_spi_err++;
		#endif
		HAL_SPI_Abort(&hspi2);
	}
	return s;
}

static void write_reg(uint8_t reg, uint8_t val)
{
    uint8_t tx[2] = { CMD_W_REGISTER | reg, val };
    uint8_t rx[2];
    xfer(tx, rx, 2);
}

static uint8_t read_reg(uint8_t reg)
{
    uint8_t tx[2] = { CMD_R_REGISTER | reg, CMD_NOP };
    uint8_t rx[2];
    xfer(tx, rx, 2);
    return rx[1];
}

static void write_buf(uint8_t reg, const uint8_t *buf, uint8_t len)
{
    uint8_t tx[1 + 5];
    uint8_t rx[1 + 5];
    tx[0] = CMD_W_REGISTER | reg;
    memcpy(&tx[1], buf, len);
    xfer(tx, rx, 1 + len);
}

static void read_payload(uint8_t *buf)
{
    uint8_t tx[1 + NRF_PAYLOAD_LEN];
    uint8_t rx[1 + NRF_PAYLOAD_LEN];
    memset(tx, CMD_NOP, sizeof tx);
    tx[0] = CMD_R_RX_PAYLOAD;
    xfer(tx, rx, sizeof tx);
    memcpy(buf, &rx[1], NRF_PAYLOAD_LEN);
}

bool nrf_rx_init(void)
{
    static const uint8_t addr[5] = { 'N', 'O', 'D', 'E', '1' };

    CE_LOW();
    CSN_HIGH();
    HAL_Delay(100);

    write_reg(REG_EN_AA, 0x00);
    write_reg(REG_EN_RXADDR, 0x01);
    write_reg(REG_SETUP_AW, 0x03);
    write_reg(REG_RF_CH, NRF_CHANNEL);
    write_reg(REG_RF_SETUP, 0x06);
    write_buf(REG_RX_ADDR_P0, addr, 5);
    write_reg(REG_RX_PW_P0, NRF_PAYLOAD_LEN);
    write_reg(REG_DYNPD, 0x00);
    write_reg(REG_FEATURE, 0x00);

    if (read_reg(REG_RF_CH) != NRF_CHANNEL) {
        return false;
    }

    write_reg(REG_STATUS, 0x70);
    uint8_t tx = CMD_FLUSH_RX, rx;
    xfer(&tx, &rx, 1);

    write_reg(REG_CONFIG, CFG_MASK_MAX_RT | CFG_MASK_TX_DS |
                          CFG_EN_CRC | CFG_PWR_UP | CFG_PRIM_RX);
    HAL_Delay(5);
    CE_HIGH();
    return true;
}

bool nrf_irq_take(void)
{
    bool pending = irq_flag;
    irq_flag = 0;

    return pending ||
           HAL_GPIO_ReadPin(NRF_IRQ_GPIO_Port, NRF_IRQ_Pin) == GPIO_PIN_RESET;
}

bool nrf_read_latest(vec2_t *out)
{
    uint8_t payload[NRF_PAYLOAD_LEN];
    bool got = false;

    write_reg(REG_STATUS, STATUS_RX_DR);

    for (uint8_t i = 0; i < 8; i++) {
        if (read_reg(REG_FIFO_STATUS) & FIFO_RX_EMPTY) {
            break;
        }
        read_payload(payload);
        got = true;
    }

    if (got) {
        memcpy(out, payload, sizeof *out);
    }
    return got;
}

volatile uint32_t dbg_exti_cnt;

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == NRF_IRQ_Pin) {
        irq_flag = 1;
		#ifdef DEBUG
        dbg_exti_cnt++;
		#endif
    }
}
