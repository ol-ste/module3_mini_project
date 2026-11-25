#include "dl/adc_input.h"

AdcInput::AdcInput(ADC_HandleTypeDef *hadc_value,
                   uint32_t           adc_channel_value,
                   GPIO_TypeDef      *port_value,
                   uint16_t           pin_value)
    : hadc(hadc_value), adc_channel(adc_channel_value), port(port_value), pin(pin_value) {}

void AdcInput::init() {
    GPIO_InitTypeDef gpio = {0};

    gpio.Pin   = pin;
    gpio.Mode  = GPIO_MODE_ANALOG;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(port, &gpio);

    ADC_ChannelConfTypeDef ch = {0};
    ch.Channel                = adc_channel;
    ch.Rank                   = 1;
    ch.SamplingTime           = ADC_SAMPLETIME_84CYCLES;
    HAL_ADC_ConfigChannel(hadc, &ch);
}

uint32_t AdcInput::read_value() {
    HAL_ADC_Start(hadc);
    HAL_ADC_PollForConversion(hadc, 10);

    uint32_t value = HAL_ADC_GetValue(hadc);

    HAL_ADC_Stop(hadc);

    return value;
}