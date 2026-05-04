/* =============================================================
 * Лабораторна робота №6. Сас Євгеній, ІО-31
 * Дисципліна: Архітектура комп'ютерів 3
 * Завдання: Віддалене керування світлодіодами через USART3
 *
 * Плата: STM32F4-Discovery (STM32F407VGTx)
 * Інтерфейс: USART3
 *   TX — PD8 (AF7)
 *   RX — PD9 (AF7)
 *
 * Налаштування UART: 19200 baud, 8 bit, no parity, 1 stop bit
 * Підключення: USB-TTL конвертер → COM7 → PuTTY
 *
 * LED:
 *   LD4 Green  — PD12
 *   LD3 Orange — PD13
 *   LD5 Red    — PD14
 *   LD6 Blue   — PD15
 *
 * Команди (клавіші PuTTY):
 *   '1' — toggle GREEN LED  (PD12)
 *   '2' — toggle ORANGE LED (PD13)
 *   '3' — toggle RED LED    (PD14)
 *   '4' — toggle BLUE LED   (PD15)
 *   'a' — увімкнути всі LED
 *   'x' — вимкнути всі LED
 * =============================================================
 */

#include "main.h"

/* Дескриптор USART3, згенерований CubeMX */
UART_HandleTypeDef huart3;

/* USER CODE BEGIN PV */
uint8_t rx_byte = 0;  /* байт отриманий з UART (команда від PuTTY) */
/* USER CODE END PV */

/* Прототипи функцій */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART3_UART_Init(void);

int main(void)
{
    /* Ініціалізація HAL-бібліотеки */
    HAL_Init();

    /* Налаштування системного тактування */
    SystemClock_Config();

    /* Ініціалізація GPIO та USART3 */
    MX_GPIO_Init();
    MX_USART3_UART_Init();

    /* Нескінченний цикл обробки команд */
    while (1)
    {
        /* USER CODE BEGIN WHILE */

        /* Очікуємо 1 байт від UART (PuTTY) — блокуючий режим */
        HAL_UART_Receive(&huart3, &rx_byte, 1, HAL_MAX_DELAY);

        /* Обробка отриманої команди */
        switch (rx_byte) {
            case '1': /* toggle GREEN LED (PD12) */
                HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
                break;
            case '2': /* toggle ORANGE LED (PD13) */
                HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
                break;
            case '3': /* toggle RED LED (PD14) */
                HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_14);
                break;
            case '4': /* toggle BLUE LED (PD15) */
                HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_15);
                break;
            case 'a': /* увімкнути всі LED */
                HAL_GPIO_WritePin(GPIOD,
                    GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
                    GPIO_PIN_SET);
                break;
            case 'x': /* вимкнути всі LED */
                HAL_GPIO_WritePin(GPIOD,
                    GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
                    GPIO_PIN_RESET);
                break;
            default:
                break; /* невідома команда — ігноруємо */
        }

        /* USER CODE END WHILE */
    }
}

/**
  * @brief  Ініціалізація USART3
  *         Baud rate: 19200, 8 bit, No parity, 1 stop bit, No flow control
  *         Піни: PD8 (TX), PD9 (RX) — Alternate Function 7
  */
static void MX_USART3_UART_Init(void)
{
    huart3.Instance          = USART3;
    huart3.Init.BaudRate     = 19200;
    huart3.Init.WordLength   = UART_WORDLENGTH_8B;
    huart3.Init.StopBits     = UART_STOPBITS_1;
    huart3.Init.Parity       = UART_PARITY_NONE;
    huart3.Init.Mode         = UART_MODE_TX_RX;
    huart3.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    huart3.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart3);
}

/**
  * @brief  Ініціалізація GPIO
  *         PD12-PD15 — GPIO Output (LED)
  *         PD8 — USART3_TX (AF7)
  *         PD9 — USART3_RX (AF7)
  */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOD_CLK_ENABLE();

    /* Початковий стан LED — вимкнено */
    HAL_GPIO_WritePin(GPIOD,
        GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
        GPIO_PIN_RESET);

    /* PD12-PD15 як GPIO Output для LED */
    GPIO_InitStruct.Pin   = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    /* PD8 (TX), PD9 (RX) як Alternate Function для USART3 */
    GPIO_InitStruct.Pin       = GPIO_PIN_8 | GPIO_PIN_9;
    GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull      = GPIO_NOPULL;
    GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART3;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

/**
  * @brief  Налаштування системного тактування
  */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState            = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_NONE;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                     | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}
