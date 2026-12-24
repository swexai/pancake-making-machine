/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
#include <stdio.h>
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "control_system.h"
#include "thermal_control.h"
#include "motion_control.h"
#include "pump_control.h"
#include "safety_control.h"
#include "hmi.h"
#include "logging.h"
#include "motion_control_test.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

#include <sys/stat.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim4;

UART_HandleTypeDef huart2;

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM2_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM4_Init(void);
void StartDefaultTask(void *argument);

/* USER CODE BEGIN PFP */

/* FreeRTOS Task Prototypes */
static void task_safety_monitor(void *pvParameters);
static void task_thermal_control(void *pvParameters);
static void task_motion_control(void *pvParameters);
static void task_pump_control(void *pvParameters);
static void task_hmi(void *pvParameters);
static void task_logging(void *pvParameters);

/* Boot diagnostic helper */
static void run_boot_motion_spin_test(uint32_t hold_ms, float rpm);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#if SWEXAI_PCB_LOGIC_PWM_DIAGNOSTIC
/* Logic-only PCB test. Requires physical removal of ALL TB6600 motor power
 * AND PUL/DIR/ENA wiring. The 24 V field supply remains disconnected.
 * Only STM32 USB and current-limited PCB 5 V may be powered.
 * Does not start the normal application, so it cannot be used for motion. */
static void pcb_logic_pwm_diagnostic(void)
{
    static const char intro[] =
        "\r\nPCB LOGIC-ONLY PWM DIAGNOSTIC -- NO MOTOR DRIVER\r\n"
        "TB6600 ALL leads removed; 24 V field OFF; Korad 5 V only.\r\n"
        "Send B to run PB3 at 100 Hz, 50% duty for 10 seconds.\r\n";
    static const char running[] = "PCB LOGIC PWM ACTIVE: 10 s; check J12_1 PUL- to GND_FIELD.\r\n";
    static const char stopped[] = "PCB LOGIC PWM STOPPED; PB3 LOW. Reset to repeat.\r\n";
    uint8_t command = 0U;
    GPIO_InitTypeDef gpio = {0};

    /* The normal USART2 IRQ consumes RX bytes; use blocking RX here only. */
    __HAL_UART_DISABLE_IT(&huart2, UART_IT_RXNE);
    (void)HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2);
    HAL_GPIO_WritePin(THETA_DIR_GPIO_Port, THETA_DIR_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(THETA_EN_GPIO_Port, THETA_EN_Pin, GPIO_PIN_RESET);
    HAL_UART_Transmit(&huart2, (uint8_t *)intro, sizeof(intro)-1U, 1000U);

    while (command != (uint8_t)'B') {
        (void)HAL_UART_Receive(&huart2, &command, 1U, 100U);
    }

    /* TIM2 input clock 16 MHz, prescaler 15 -> 1 MHz counter clock. */
    __HAL_TIM_SET_PRESCALER(&htim2, 15U);
    __HAL_TIM_SET_AUTORELOAD(&htim2, 9999U);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 5000U);
    __HAL_TIM_SET_COUNTER(&htim2, 0U);
    htim2.Instance->EGR = TIM_EGR_UG;
    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);

    gpio.Pin = THETA_STEP_Pin;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    gpio.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(THETA_STEP_GPIO_Port, &gpio);
    if (HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2) == HAL_OK) {
        HAL_UART_Transmit(&huart2, (uint8_t *)running, sizeof(running)-1U, 1000U);
        HAL_Delay(10000U);
    }
    (void)HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2);
    HAL_GPIO_WritePin(THETA_STEP_GPIO_Port, THETA_STEP_Pin, GPIO_PIN_RESET);
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(THETA_STEP_GPIO_Port, &gpio);
    HAL_UART_Transmit(&huart2, (uint8_t *)stopped, sizeof(stopped)-1U, 1000U);
    for (;;) { HAL_Delay(1000U); }
}
#endif

/* Isolated USB-powered MCU pin diagnostic, compiled only when explicitly
 * selected. This mode never calls machine control/safety startup code and
 * MUST NOT be used with any motor driver or field wiring connected. */
#if SWEXAI_ISOLATED_PB3_PWM_DIAGNOSTIC
static void isolated_pb3_pwm_diagnostic(void)
{
    static const char intro[] =
        "\r\nISOLATED PB3 PWM BENCH BUILD -- USB MCU ONLY\r\n"
        "Disconnect ALL external PB3 / TB6600 / field wiring.\r\n"
        "Type B for PWM (10 s), or G for PB3 GPIO HIGH (30 s); once per reset.\r\n";
    static const char running[] = "PB3 PWM START 100 Hz, 50% duty, 10 seconds.\r\n";
    static const char stopped[] = "PB3 PWM STOPPED. Reset to repeat.\r\n";
    uint8_t command = 0U;

    /* This isolated mode uses blocking HAL_UART_Receive(). The normal
     * application's USART2 RXNE ISR otherwise consumes incoming bytes before
     * the polling receiver can see them. Do not change the normal UART mode. */
    __HAL_UART_DISABLE_IT(&huart2, UART_IT_RXNE);
    HAL_GPIO_WritePin(THETA_DIR_GPIO_Port, THETA_DIR_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(THETA_EN_GPIO_Port, THETA_EN_Pin, GPIO_PIN_RESET);
    HAL_UART_Transmit(&huart2, (uint8_t *)intro, sizeof(intro)-1U, 1000U);

    /* Unlike normal MTEST, this explicit USB-only diagnostic does not
     * depend on an energized field E-stop input. No motor can be connected. */
    while (command != (uint8_t)'B' && command != (uint8_t)'G') {
        (void)HAL_UART_Receive(&huart2, &command, 1U, 100U);
    }

    if (command == (uint8_t)'G') {
        /* Direct pin drive checks probe location and GPIO without TIM2.
         * All external PB3 / field / driver wiring MUST be disconnected. */
        GPIO_InitTypeDef gpio_test = {0};
        (void)HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2);
        HAL_GPIO_WritePin(THETA_STEP_GPIO_Port, THETA_STEP_Pin, GPIO_PIN_RESET);
        gpio_test.Pin = THETA_STEP_Pin;
        gpio_test.Mode = GPIO_MODE_OUTPUT_PP;
        gpio_test.Pull = GPIO_NOPULL;
        gpio_test.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(THETA_STEP_GPIO_Port, &gpio_test);
        HAL_GPIO_WritePin(THETA_STEP_GPIO_Port, THETA_STEP_Pin, GPIO_PIN_SET);
        static const char gpio_high[] = "PB3 GPIO HIGH for 30 seconds: expect ~3.3V.\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t *)gpio_high, sizeof(gpio_high)-1U, 1000U);
        HAL_Delay(30000U);
        HAL_GPIO_WritePin(THETA_STEP_GPIO_Port, THETA_STEP_Pin, GPIO_PIN_RESET);
        static const char gpio_low[] = "PB3 GPIO LOW. Reset to repeat.\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t *)gpio_low, sizeof(gpio_low)-1U, 1000U);
        for (;;) { HAL_Delay(1000U); }
    }

    /* TIM2 clock 16 MHz, PSC=15 => counter clock 1 MHz. */
    (void)HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2);
    __HAL_TIM_SET_PRESCALER(&htim2, 15U);
    __HAL_TIM_SET_AUTORELOAD(&htim2, 9999U);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 5000U);
    __HAL_TIM_SET_COUNTER(&htim2, 0U);
    htim2.Instance->EGR = TIM_EGR_UG;
    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);

    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = THETA_STEP_Pin;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    gpio.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(THETA_STEP_GPIO_Port, &gpio);
    if (HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2) == HAL_OK) {
        HAL_UART_Transmit(&huart2, (uint8_t *)running, sizeof(running)-1U, 1000U);
        HAL_Delay(10000U);
    }
    (void)HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2);
    HAL_GPIO_WritePin(THETA_STEP_GPIO_Port, THETA_STEP_Pin, GPIO_PIN_RESET);
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(THETA_STEP_GPIO_Port, &gpio);
    HAL_UART_Transmit(&huart2, (uint8_t *)stopped, sizeof(stopped)-1U, 1000U);

    for (;;) { HAL_Delay(1000U); }
}
#endif



/**
 * @brief Get current time in microseconds
 * @note This is a simple implementation using HAL_GetTick().
 * For better precision, a dedicated timer should be used.
 * @return Current time in microseconds
 */
uint32_t HAL_GetMicrosecond(void)
{
    return HAL_GetTick() * 1000UL;
}

int _fstat(int fd, struct stat *st) {
  st->st_mode = S_IFCHR;
  return 0;
}

static void run_boot_motion_spin_test(uint32_t hold_ms, float rpm)
{
    extern TIM_HandleTypeDef htim2;
    
    uart_printf("\r\n=== Boot Motor Spin Diagnostic ===\r\n");
    uart_printf("Commanding %.1f RPM for %lu ms\r\n", rpm, hold_ms);

    motion_enable(true);
    
    /* Verify EN pin state */
    GPIO_PinState en_state = HAL_GPIO_ReadPin(THETA_EN_GPIO_Port, THETA_EN_Pin);
    uart_printf("THETA_EN pin after motion_enable(true): %s\r\n", 
               en_state == GPIO_PIN_SET ? "HIGH (enabled)" : "LOW (disabled)");
    
    /* Verify DIR pin state */
    GPIO_PinState dir_state = HAL_GPIO_ReadPin(THETA_DIR_GPIO_Port, THETA_DIR_Pin);
    uart_printf("THETA_DIR pin: %s\r\n", dir_state == GPIO_PIN_SET ? "HIGH (CW)" : "LOW (CCW)");
    
    /* Check TIM2 PWM status */
    uint32_t tim2_cr1 = htim2.Instance->CR1;
    uart_printf("TIM2 CR1 (enable bit): %s\r\n", 
               (tim2_cr1 & TIM_CR1_CEN) ? "RUNNING" : "STOPPED");
    
    motion_set_target_speed(rpm);

    uint32_t start = HAL_GetTick();
    uint32_t sample_count = 0;
    while ((HAL_GetTick() - start) < hold_ms) {
        motion_update();
        
        /* Sample status every 1 second */
        if ((sample_count % 1000) == 0) {
            en_state = HAL_GPIO_ReadPin(THETA_EN_GPIO_Port, THETA_EN_Pin);
            tim2_cr1 = htim2.Instance->CR1;
            float current_rpm = motion_get_rpm();
            uart_printf("[%lu ms] EN=%s TIM2=%s RPM=%.1f\r\n",
                       (HAL_GetTick() - start),
                       en_state == GPIO_PIN_SET ? "HIGH" : "LOW",
                       (tim2_cr1 & TIM_CR1_CEN) ? "RUN" : "STOP",
                       current_rpm);
        }
        
        sample_count++;
        HAL_Delay(1);
    }

    motion_set_target_speed(0.0f);
    motion_enable(false);
    
    en_state = HAL_GPIO_ReadPin(THETA_EN_GPIO_Port, THETA_EN_Pin);
    uart_printf("THETA_EN pin after motion_enable(false): %s\r\n", 
               en_state == GPIO_PIN_SET ? "HIGH (error!)" : "LOW (disabled)");
    
    uart_printf("Boot motor spin diagnostic complete\r\n");
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_USART2_UART_Init();
  MX_TIM4_Init();
#if SWEXAI_PCB_LOGIC_PWM_DIAGNOSTIC
  pcb_logic_pwm_diagnostic(); /* Never returns: no application or motor tasks. */
#endif
#if SWEXAI_ISOLATED_PB3_PWM_DIAGNOSTIC
  isolated_pb3_pwm_diagnostic(); /* Never returns; excludes normal application. */
#endif
  /* USER CODE BEGIN 2 */

  char buffer[128];
  uint16_t length = snprintf(buffer, sizeof(buffer),
	  "%s","Welcome to YASMIN"
  );

  HAL_UART_Transmit(&huart2, (uint8_t*)buffer, length, 100);
  /* Initialize control system and all modules */
  control_system_init();

#if SIMULATION_MODE
  uart_printf("Simulation: thermal/pump/safety active\r\n");
#else
  uart_printf("Simulation: disabled\r\n");
#endif

#if MOTION_SIMULATION_MODE
  uart_printf("Motion path: SIMULATED\r\n");
#else
  uart_printf("Motion path: REAL HARDWARE\r\n");
  // Disable automatic startup rotation
  // run_boot_motion_spin_test(5000, 12.0f);
#endif
  
  /* Commissioning safety: do not run motion tests automatically at boot.
   * Re-enable only for an explicitly controlled bench-test build with
   * motor power isolated until wiring and enable polarity are verified. */
#if 0
  uart_printf("\r\n=== Running Motion Control Tests ===\r\n");
  if (motion_test_run_all()) {
    uart_printf("Motor tests completed successfully!\r\n");
  } else {
    uart_printf("WARNING: Some motor tests failed!\r\n");
  }
#endif

  /* Initialize the motor in its stopped state before starting FreeRTOS. */
  motion_init();
  
  /* Create FreeRTOS tasks */
  
  /* Safety task - HIGHEST priority (1 kHz rate) */
  xTaskCreate(task_safety_monitor, 
              "SafetyMonitor",
              configMINIMAL_STACK_SIZE + 512,  /* Increased: calls control_system_update deep chain */
              NULL,
              5,  /* Priority: very high */
              NULL);

  /* Thermal control task (25 Hz rate) */
  xTaskCreate(task_thermal_control,
              "ThermalCtrl",
              configMINIMAL_STACK_SIZE + 384,  /* Increased: uart_printf uses 256-byte local buffer */
              NULL,
              4,  /* Priority: high */
              NULL);
  
  /* Motion control task (25 Hz rate) */
  xTaskCreate(task_motion_control,
              "MotionCtrl",
              configMINIMAL_STACK_SIZE + 256,
              NULL,
              4,  /* Priority: high */
              NULL);
  
  /* Pump control task (10 Hz rate) */
  xTaskCreate(task_pump_control,
              "PumpCtrl",
              configMINIMAL_STACK_SIZE + 128,
              NULL,
              3,  /* Priority: normal */
              NULL);
  
  /* HMI task (2 Hz rate) */
  xTaskCreate(task_hmi,
              "HMI",
              configMINIMAL_STACK_SIZE + 384,  /* Increased: uart_printf uses 256-byte local buffer */
              NULL,
              2,  /* Priority: below normal */
              NULL);
  
  /* Logging task (1 Hz rate) */
  xTaskCreate(task_logging,
              "Logging",
              configMINIMAL_STACK_SIZE + 256,
              NULL,
              1,  /* Priority: low */
              NULL);
  
  /* Start FreeRTOS scheduler */
  vTaskStartScheduler();
  
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 0;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 1000;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 15;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 9999;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 10;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 8999;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 1999;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_OC_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_OC_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */
  HAL_TIM_MspPostInit(&htim4);

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */
  __HAL_UART_ENABLE_IT(&huart2, UART_IT_RXNE);
  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, START_BTN_Pin|STOP_BTN_Pin|HOME_THETA_Pin|HOME_RADIAL_Pin
                          |SPARE_DI_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, THETA_DIR_Pin|THETA_EN_Pin|Power_Indicator_Pin|RADIAL_DIR_Pin
                          |RADIAL_EN_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : ESTOP_Pin COVER_SW_Pin */
  GPIO_InitStruct.Pin = ESTOP_Pin|COVER_SW_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : CS_MAX31865_Pin */
  GPIO_InitStruct.Pin = CS_MAX31865_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(CS_MAX31865_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : START_BTN_Pin STOP_BTN_Pin HOME_THETA_Pin HOME_RADIAL_Pin
                           SPARE_DI_Pin */
  GPIO_InitStruct.Pin = START_BTN_Pin|STOP_BTN_Pin|HOME_THETA_Pin|HOME_RADIAL_Pin
                          |SPARE_DI_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PA15 */
  GPIO_InitStruct.Pin = GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BATTER_LOW_Pin */
  GPIO_InitStruct.Pin = BATTER_LOW_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BATTER_LOW_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : THETA_DIR_Pin THETA_EN_Pin Power_Indicator_Pin RADIAL_DIR_Pin
                           RADIAL_EN_Pin */
  GPIO_InitStruct.Pin = THETA_DIR_Pin|THETA_EN_Pin|Power_Indicator_Pin|RADIAL_DIR_Pin
                          |RADIAL_EN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* ============================================================================
 * FREERTOS TASK IMPLEMENTATIONS
 * ========================================================================= */

/**
 * @brief Safety monitoring task - 1 kHz rate (HIGHEST priority)
 * Continuously monitors E-stop, cover interlock, and thermal cutoff
 */
static void task_safety_monitor(void *pvParameters)
{
    if (pvParameters);  /* Unused parameter */
    
    const TickType_t xDelay = pdMS_TO_TICKS(1);  /* 1 ms = 1 kHz */
    
    for (;;) {
        /* Safety is always checked first */
        safety_monitor();
#if SWEXAI_STEP_COMMISSIONING
        /* Bench mode: prevent the normal state machine from touching TIM2.
         * Poll timeout/fault independently of the 500 ms UART task. */
        hmi_commissioning_poll();
#else
        control_system_update();
#endif
        
        vTaskDelay(xDelay);
    }
}

/**
 * @brief Thermal control task - 25 Hz rate
 * PID control loop for plate temperature
 */
static void task_thermal_control(void *pvParameters)
{
    if (pvParameters);  /* Unused parameter */
    
    const TickType_t xDelay = pdMS_TO_TICKS(40);  /* 40 ms = 25 Hz */
    
    for (;;) {
        thermal_pid_update();
        vTaskDelay(xDelay);
    }
}

/**
 * @brief Motion control task - 25 Hz rate
 * Stepper motor velocity profile and step generation
 */
static void task_motion_control(void *pvParameters)
{
    if (pvParameters);  /* Unused parameter */
    
  const TickType_t xDelay = pdMS_TO_TICKS(40);  /* 40 ms = 25 Hz */
    
    for (;;) {
    /* Motion update is driven from control_system_state_machine() in
     * SafetyMonitor task. Keep this task passive to avoid concurrent
     * updates of motion profile/timer state from two contexts. */
        vTaskDelay(xDelay);
    }
}

/**
 * @brief Pump control task - 10 Hz rate
 * PWM duty cycle adjustments and trim valve control
 */
static void task_pump_control(void *pvParameters)
{
    if (pvParameters);  /* Unused parameter */
    
    const TickType_t xDelay = pdMS_TO_TICKS(100);  /* 100 ms = 10 Hz */
    
    for (;;) {
        pump_update();
        vTaskDelay(xDelay);
    }
}

/**
 * @brief HMI task - 2 Hz rate
 * Serial command processing and status display
 */
static void task_hmi(void *pvParameters)
{
    if (pvParameters);  /* Unused parameter */
    
    const TickType_t xDelay = pdMS_TO_TICKS(500);  /* 500 ms = 2 Hz */
//    static uart_buffer_t g_uart = {0};
    for (;;) {

//        extern UART_HandleTypeDef huart2;
//        HAL_UART_Receive_IT(&huart2, g_uart.rx_buffer, 1);
//        uart_rx_callback(g_uart.rx_buffer);

        hmi_update();
        
        /* Periodic status refresh */
        static uint32_t refresh_counter = 0;
        if ((refresh_counter++ % 10) == 0) {  /* Every 5 seconds */
            /* Toggle power indicator LED */
            HAL_GPIO_TogglePin(Power_Indicator_GPIO_Port, Power_Indicator_Pin);
        }
        
        vTaskDelay(xDelay);
    }
}

/**
 * @brief Logging task - 1 Hz rate
 * Record system state to circular log buffer
 */
static void task_logging(void *pvParameters)
{
    if (pvParameters);  /* Unused parameter */
    
    const TickType_t xDelay = pdMS_TO_TICKS(1000);  /* 1000 ms = 1 Hz */
    
    for (;;) {
        logging_add_entry();
        vTaskDelay(xDelay);
    }
}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
