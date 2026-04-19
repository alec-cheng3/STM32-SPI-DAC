#include "stm32l4xx.h"
#include "DAC.h"

void DAC_init(void)
{
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

    GPIOA->MODER &= ~(GPIO_MODER_MODE4 | GPIO_MODER_MODE5 | GPIO_MODER_MODE7);
    GPIOA->MODER |= (2 << GPIO_MODER_MODE4_Pos) |
                    (2 << GPIO_MODER_MODE5_Pos) |
                    (2 << GPIO_MODER_MODE7_Pos);

    GPIOA->AFR[0] |= (5 << GPIO_AFRL_AFSEL4_Pos) |
                     (5 << GPIO_AFRL_AFSEL5_Pos) |
                     (5 << GPIO_AFRL_AFSEL7_Pos);   // AF5 for SPI1 pins

    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;

    SPI1->CR1 |= SPI_CR1_BR_0;
    SPI1->CR1 &= ~SPI_CR1_LSBFIRST;
    SPI1->CR1 |= SPI_CR1_SSM;
    SPI1->CR1 |= SPI_CR1_SSI;
    SPI1->CR1 |= SPI_CR1_MSTR;

    SPI1->CR2 |= (SPI_CR2_NSSP | SPI_CR2_TXEIE);
    SPI1->CR2 |= (SPI_CR2_DS_3 | SPI_CR2_DS_1 | SPI_CR2_DS_0);

    SPI1->CR1 |= SPI_CR1_SPE;
}

void DAC_write(uint16_t value)
{
    while (!(SPI1->SR & SPI_SR_TXE));

    SPI1->CR1 &= ~SPI_CR1_SSI;
    SPI1->DR = 0;
    SPI1->DR |= value;

    while (SPI1->SR & SPI_SR_BSY);

    SPI1->CR1 |= SPI_CR1_SSI;
}

uint16_t DAC_volt_conv(int read_list[3])
{
    int16_t volts;
    int32_t voltage = (read_list[0] * 1000) +
                      (read_list[1] * 100) +
                      (read_list[2] * 10);

    volts = voltage;

    if (voltage > 3300)
    {
        volts = 3300;
    }

    volts = (4096 * volts) / 3300;
    return volts | 12288;
}