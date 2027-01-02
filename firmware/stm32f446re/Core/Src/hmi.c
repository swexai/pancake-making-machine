/**
 * @file hmi.c
 * @brief Human-Machine Interface and serial communication
 */

#include "main.h"
#include "hmi.h"
#include "control_system.h"
#include "motion_control.h"
#include "safety_control.h"
#include "logging.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "thermal_control.h"
#include "FreeRTOS.h"
#include "task.h"
#include <math.h>

/* ============================================================================
 * PRIVATE VARIABLES
 * ========================================================================= */

static uart_buffer_t g_uart = {0};

#if SWEXAI_STEP_COMMISSIONING
/* Bench-only, motor supply DISCONNECTED. Test pin PB3/TIM2_CH2.
 * Deliberately independent of motion_enable(): TB6600 ENA polarity has not
 * been verified. This is NOT a safety-rated stop or emergency stop. */
#define COMMISSIONING_STEP_HZ       100U
#define COMMISSIONING_TIMER_HZ      1000000U
#define COMMISSIONING_PULSE_TICKS   10U
#define COMMISSIONING_MAX_RUN_MS    10000U
#define COMMISSIONING_MOTOR_RUN_MS  2000U
#define COMMISSIONING_ENABLE_TEST_MS 5000U

extern TIM_HandleTypeDef htim2;
extern SPI_HandleTypeDef hspi1;

/* Read-only MAX31865 SPI diagnostic. No RTD or heater required.
 * BENCH ONLY: motor 24 V and Korad 5 V OFF.
 * CS must be released HIGH even if the transfer fails. */
static void commissioning_max31865_read_config(void)
{
    uint8_t tx[2] = {0x00U, 0xFFU}; /* 0x00: read config register */
    uint8_t rx[2] = {0U, 0U};

    HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef status =
        HAL_SPI_TransmitReceive(&hspi1, tx, rx, sizeof(tx), 100U);
    HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_SET);

    if (status == HAL_OK) {
        uart_printf("BENCH RTD: MAX31865 config (0x00) = 0x%02X; "
                    "SPI transfer OK; device response not yet proven.\r\n",
                    (unsigned int)rx[1]);
    } else {
        uart_printf("BENCH RTD: SPI transfer failed (HAL status %u).\r\n",
                    (unsigned int)status);
    }
}
/* Select/deselect around each transaction. Returns false on HAL failure. */
static bool commissioning_max31865_reg_read(uint8_t reg, uint8_t *value)
{
    uint8_t tx[2] = {(uint8_t)(reg & 0x7FU), 0xFFU};
    uint8_t rx[2] = {0U, 0U};
    HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef status =
        HAL_SPI_TransmitReceive(&hspi1, tx, rx, sizeof(tx), 100U);
    HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_SET);
    if (status != HAL_OK) {
        return false;
    }
    *value = rx[1];
    return true;
}

static bool commissioning_max31865_reg_write(uint8_t reg, uint8_t value)
{
    uint8_t tx[2] = {(uint8_t)(reg | 0x80U), value};
    HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef status = HAL_SPI_Transmit(&hspi1, tx, sizeof(tx), 100U);
    HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_SET);
    return status == HAL_OK;
}

/* Bench diagnostic: toggle only the 3-wire configuration bit (D4).
 * Requires default configuration 0x00, with no bias or conversions running.
 * Always attempt to restore default config following a write. */
static void commissioning_max31865_write_read_test(void)
{
    uint8_t before = 0xFFU, during = 0xFFU, after = 0xFFU;
    if (!commissioning_max31865_reg_read(0x00U, &before)) {
        uart_printf("BENCH RTDTEST: FAIL reading initial config.\r\n");
        return;
    }
    if (before != 0x00U) {
        uart_printf("BENCH RTDTEST: ABORT initial config 0x%02X (expected 0x00).\r\n",
                    (unsigned int)before);
        return;
    }
    bool write_ok = commissioning_max31865_reg_write(0x00U, 0x10U);
    bool read_ok = write_ok && commissioning_max31865_reg_read(0x00U, &during);
    bool restore_ok = commissioning_max31865_reg_write(0x00U, before);
    bool verify_ok = restore_ok && commissioning_max31865_reg_read(0x00U, &after);
    uart_printf("BENCH RTDTEST: initial=0x%02X, test=0x%02X, restored=0x%02X; %s.\r\n",
                (unsigned int)before, (unsigned int)during, (unsigned int)after,
                (write_ok && read_ok && during == 0x10U &&
                 restore_ok && verify_ok && after == before) ? "PASS" : "FAIL");
}

#if SIMULATION_MODE && !SWEXAI_MOTOR_TEST_ENABLED
/* SPI controller loopback. Physically disconnect the complete carrier
 * and all external devices before linking NUCLEO PA7 (MOSI) to PA6
 * (MISO) through 1 kohm. CS remains high; no peripheral is addressed. */
static void commissioning_spi_loopback_test(void)
{
    uint8_t tx[] = {0x00U, 0xFFU, 0xA5U, 0x5AU, 0x81U, 0x7EU, 0x3CU, 0xC3U};
    uint8_t rx[sizeof(tx)] = {0U};
    if (HAL_SPI_GetState(&hspi1) != HAL_SPI_STATE_READY) {
        uart_printf("BENCH SPILOOP: refused; SPI not ready.\r\n");
        return;
    }
    HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_SET);
    HAL_StatusTypeDef status =
        HAL_SPI_TransmitReceive(&hspi1, tx, rx, sizeof(tx), 100U);
    bool match = status == HAL_OK && memcmp(tx, rx, sizeof(tx)) == 0;
    uart_printf("SPILOOP TX: 00 FF A5 5A 81 7E 3C C3\r\n"
                "SPILOOP RX: %02X %02X %02X %02X %02X %02X %02X %02X\r\n"
                "BENCH SPILOOP: HAL=%u; %s.\r\n",
                (unsigned int)rx[0], (unsigned int)rx[1],
                (unsigned int)rx[2], (unsigned int)rx[3],
                (unsigned int)rx[4], (unsigned int)rx[5],
                (unsigned int)rx[6], (unsigned int)rx[7],
                (unsigned int)status, match ? "PASS" : "FAIL");
}

/* Static, meter-friendly output test. USB only; no actuators connected.
 * Disable SPI and temporarily drive PA5/PA7 as GPIO. CS stays high
 * during SCK/MOSI transitions; during the CS test SCK is held low.
 * PA6 (MISO) remains an input. Restore original SPI AF and SPE state. */
static void commissioning_spi_pin_test(uint16_t pin, const char *name)
{
    if (HAL_SPI_GetState(&hspi1) != HAL_SPI_STATE_READY) {
        uart_printf("BENCH %s: refused; SPI not ready.\r\n", name);
        return;
    }
    bool was_enabled = (hspi1.Instance->CR1 & SPI_CR1_SPE) != 0U;
    HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_SET);
    __HAL_SPI_DISABLE(&hspi1);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5 | GPIO_PIN_7, GPIO_PIN_RESET);
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = GPIO_PIN_5 | GPIO_PIN_7;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &gpio);

    HAL_GPIO_WritePin(GPIOA, pin, GPIO_PIN_SET);
    uart_printf("BENCH %s: HIGH for 10 s; expect ~3.3 V.\r\n", name);
    vTaskDelay(pdMS_TO_TICKS(10000U) + 1U);
    HAL_GPIO_WritePin(GPIOA, pin, GPIO_PIN_RESET);
    uart_printf("BENCH %s: LOW for 10 s; expect ~0 V.\r\n", name);
    vTaskDelay(pdMS_TO_TICKS(10000U) + 1U);

    /* Deselect before restoring alternate functions or enabling SPI. */
    HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5 | GPIO_PIN_7, GPIO_PIN_RESET);
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    gpio.Alternate = GPIO_AF5_SPI1;
    HAL_GPIO_Init(GPIOA, &gpio);
    if (was_enabled) {
        __HAL_SPI_ENABLE(&hspi1);
    }
    uart_printf("BENCH %s: complete; CS HIGH, SPI configuration restored.\r\n", name);
}

/* Independent continuous-mode sensor diagnostic. USB only; no real thermal
 * control, motor or heater. Keep the 50 Hz filter unchanged until auto mode
 * has been disabled. A fault or SPI error ends the observation early. */
static void commissioning_max31865_auto_test(void)
{
    const uint8_t bias_config = 0x91U;
    const uint8_t auto_config = 0xD1U;
    uint8_t before = 0xFFU, check = 0xFFU, fault = 0xFFU;
    unsigned int samples = 0U, usable = 0U;
    bool running = false;
    bool initial_read = commissioning_max31865_reg_read(0x00U, &before);
    if (!initial_read || before != 0x00U) {
        uart_printf("BENCH RTDAUTO: ABORT initial read=%s config=0x%02X; expected 0x00.\r\n",
                    initial_read ? "OK" : "FAIL", (unsigned int)before);
        return;
    }

    /* Clear latched faults, select 3-wire/50 Hz, enable bias and settle. */
    bool bw = commissioning_max31865_reg_write(0x00U, bias_config | 0x02U);
    vTaskDelay(pdMS_TO_TICKS(20U) + 1U);
    bool br = commissioning_max31865_reg_read(0x00U, &check);
    uart_printf("RTDAUTO BIAS: W=%d R=%d CFG=0x%02X\r\n",
                (int)bw, (int)br, (unsigned int)check);
    if (bw && br && check == bias_config) {
        bool aw = commissioning_max31865_reg_write(0x00U, auto_config);
        check = 0xFFU;
        bool ar = commissioning_max31865_reg_read(0x00U, &check);
        running = aw && ar && check == auto_config;
        uart_printf("RTDAUTO START: W=%d R=%d CFG=0x%02X\r\n",
                    (int)aw, (int)ar, (unsigned int)check);
    }

    if (running) {
        uint32_t started = HAL_GetTick();
        for (unsigned int n = 0U; n < 10U; ++n) {
            vTaskDelay(pdMS_TO_TICKS(1000U) + 1U);
            check = fault = 0xFFU;
            bool cr = commissioning_max31865_reg_read(0x00U, &check);
            if (!cr || check != auto_config) {
                uart_printf("RTDAUTO: STOP config read=%d CFG=0x%02X\r\n",
                            (int)cr, (unsigned int)check);
                running = false;
                break;
            }
            uint8_t tx[3] = {0x01U, 0xFFU, 0xFFU};
            uint8_t rx[3] = {0U, 0U, 0U};
            HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_RESET);
            HAL_StatusTypeDef status =
                HAL_SPI_TransmitReceive(&hspi1, tx, rx, sizeof(tx), 100U);
            HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_SET);
            bool fr = commissioning_max31865_reg_read(0x07U, &fault);
            uint16_t word = ((uint16_t)rx[1] << 8) | rx[2];
            uint16_t raw = word >> 1;
            float resistance = (float)raw * RTD_REFERENCE_OHM / 32768.0f;
            ++samples;
            uart_printf("RTDAUTO SAMPLE %u: t=%lu ms CFG=0x%02X HAL=%u RAW=%u R=%.2f ohm FLAG=%u F_READ=%d F=0x%02X\r\n",
                        samples, (unsigned long)(HAL_GetTick() - started),
                        (unsigned int)check, (unsigned int)status, (unsigned int)raw,
                        resistance, (unsigned int)(word & 1U), (int)fr, (unsigned int)fault);
            if (status != HAL_OK || !fr || fault != 0U || (word & 1U) != 0U) {
                running = false;
                break;
            }
            /* A non-saturated plausible resistance is diagnostic evidence,
             * not proof of freshness or calibration (DRDY is not monitored). */
            if (resistance >= 99.0f && resistance <= 213.0f) {
                ++usable;
            }
        }
    }

    /* First exit auto mode while preserving filter and wire configuration,
     * with bias disabled; then restore the original idle configuration.
     * Always attempt final shutdown, even if an earlier transaction failed. */
    bool sw = commissioning_max31865_reg_write(0x00U, 0x11U);
    check = 0xFFU;
    bool sr = commissioning_max31865_reg_read(0x00U, &check);
    bool stopped = sw && sr && check == 0x11U;
    uart_printf("RTDAUTO STOP: W=%d R=%d CFG=0x%02X\r\n",
                (int)sw, (int)sr, (unsigned int)check);
    bool iw = commissioning_max31865_reg_write(0x00U, before);
    check = 0xFFU;
    bool ir = commissioning_max31865_reg_read(0x00U, &check);
    bool restored = iw && ir && check == before;
    uart_printf("RTDAUTO IDLE: W=%d R=%d CFG=0x%02X\r\n",
                (int)iw, (int)ir, (unsigned int)check);
    if (!restored) {
        uart_printf("BENCH RTDAUTO: FAIL idle restore; disconnect USB.\r\n");
    } else {
        uart_printf("BENCH RTDAUTO: samples=%u plausible=%u; %s; bias off.\r\n",
                    samples, usable,
                    running && stopped && samples == 10U && usable == 10U ?
                    "PASS diagnostic" : "FAIL diagnostic");
    }
}

/* Manual fault cycle: checks reference/RTD path with FORCE- closed and
 * open, without starting an ADC conversion. USB only, PT100 connected.
 * Allow ample settling for the 100 nF RTD filter in both switch states. */
static void commissioning_max31865_fault_test(void)
{
    const uint8_t config = 0x91U;
    uint8_t before = 0xFFU, bias = 0xFFU, closed = 0xFFU;
    uint8_t open = 0xFFU, fault = 0xFFU, idle = 0xFFU;
    if (!commissioning_max31865_reg_read(0x00U, &before) || before != 0x00U) {
        uart_printf("BENCH RTDFAULT: ABORT initial config=0x%02X; expected 0x00.\r\n",
                    (unsigned int)before);
        return;
    }
    int bw = -1, br = -1, cw = -1, cr = -1, ow = -1, or_result = -1;
    bw = commissioning_max31865_reg_write(0x00U, config | 0x02U);
    if (bw == 1) {
        vTaskDelay(pdMS_TO_TICKS(20U) + 1U);
        br = commissioning_max31865_reg_read(0x00U, &bias);
    }
    if (br == 1 && bias == config) {
        cw = commissioning_max31865_reg_write(0x00U, config | 0x08U);
        if (cw == 1) {
            vTaskDelay(pdMS_TO_TICKS(20U) + 1U);
            cr = commissioning_max31865_reg_read(0x00U, &closed);
        }
        if (cr == 1 && closed == (config | 0x08U)) {
            ow = commissioning_max31865_reg_write(0x00U, config | 0x0CU);
            if (ow == 1) {
                vTaskDelay(pdMS_TO_TICKS(20U) + 1U);
                or_result = commissioning_max31865_reg_read(0x00U, &open);
            }
        }
    }
    bool complete = or_result == 1 && open == config;
    /* Capture fault register even if the state machine did not complete.
     * Interpret zero as no flags only if the entire cycle completed. */
    bool fr = commissioning_max31865_reg_read(0x07U, &fault);
    bool iw = commissioning_max31865_reg_write(0x00U, before);
    bool ir = commissioning_max31865_reg_read(0x00U, &idle);
    bool restored = iw && ir && idle == before;
    uart_printf("RTDFAULT BIAS: W=%d R=%d CFG=0x%02X\r\n"
                "RTDFAULT CLOSED: W=%d R=%d CFG=0x%02X\r\n"
                "RTDFAULT OPEN: W=%d R=%d CFG=0x%02X\r\n"
                "RTDFAULT STATUS: R=%d F=0x%02X\r\n"
                "RTDFAULT IDLE: W=%d R=%d CFG=0x%02X\r\n",
                bw, br, (unsigned int)bias, cw, cr, (unsigned int)closed,
                ow, or_result, (unsigned int)open, (int)fr, (unsigned int)fault,
                (int)iw, (int)ir, (unsigned int)idle);
    if (!restored) {
        uart_printf("BENCH RTDFAULT: FAIL idle restore; disconnect USB.\r\n");
    } else if (!complete || !fr) {
        uart_printf("BENCH RTDFAULT: FAIL cycle incomplete or SPI error; bias off.\r\n");
    } else {
        uart_printf("BENCH RTDFAULT: cycle complete; fault=0x%02X; %s; bias off.\r\n",
                    (unsigned int)fault, fault == 0U ? "PASS" : "FAIL");
    }
}

/* Bias-only multimeter test, with no ADC conversion or actuator activity.
 * HMI task sleeps during the bounded observation window; safety tasks run.
 * Prepare meter probes before issuing the command. USB power only. */
static void commissioning_max31865_bias_test(void)
{
    const uint8_t config = 0x91U;
    uint8_t before = 0xFFU, during = 0xFFU, after = 0xFFU;
    bool initial_read = commissioning_max31865_reg_read(0x00U, &before);
    if (!initial_read || before != 0x00U) {
        uart_printf("BENCH RTDBIAS: ABORT initial read=%s config=0x%02X; expected 0x00.\r\n",
                    initial_read ? "OK" : "FAIL", (unsigned int)before);
        return;
    }
    bool write_ok = commissioning_max31865_reg_write(0x00U, config);
    bool read_ok = commissioning_max31865_reg_read(0x00U, &during);
    bool enabled = write_ok && read_ok && during == config;
    if (enabled) {
        uart_printf("BENCH RTDBIAS: CFG=0x91; BIAS ON for 10 s; measure VBIAS to GND_LOGIC.\r\n");
        vTaskDelay(pdMS_TO_TICKS(10000U) + 1U);
    } else {
        uart_printf("BENCH RTDBIAS: enable FAIL W=%d R=%d CFG=0x%02X.\r\n",
                    (int)write_ok, (int)read_ok, (unsigned int)during);
    }
    /* Restore idle on every path after the attempted bias write. */
    bool idle_write = commissioning_max31865_reg_write(0x00U, before);
    bool idle_read = commissioning_max31865_reg_read(0x00U, &after);
    bool restored = idle_write && idle_read && after == before;
    uart_printf("BENCH RTDBIAS: idle W=%d R=%d CFG=0x%02X; %s.\r\n",
                (int)idle_write, (int)idle_read, (unsigned int)after,
                restored ? (enabled ? "BIAS OFF; sequence PASS" : "BIAS OFF; enable FAIL") :
                           "FAIL idle restore; disconnect USB");
}

/* USB-only sensor acquisition; does NOT feed the simulated PID or control
 * any output. J18:1/2 paired leads, J18:3 single lead; RREF = 430 ohms.
 * Keep the field supply, heater and motor driver physically disconnected. */
static void commissioning_max31865_read_temperature(void)
{
    const uint8_t config = 0x91U; /* VBIAS, 3-wire, 50 Hz, normally off */
    uint8_t before = 0xFFU, bias_config = 0xFFU, conversion_config = 0xFFU;
    uint8_t idle_config = 0xFFU, fault = 0xFFU;
    uint8_t tx[3] = {0x01U, 0xFFU, 0xFFU};
    uint8_t rx[3] = {0U, 0U, 0U};
    bool ok = false;

    bool initial_read = commissioning_max31865_reg_read(0x00U, &before);
    if (!initial_read || before != 0x00U) {
        uart_printf("BENCH RTDREAD: ABORT initial read=%s config=0x%02X; expected 0x00. Reset if needed.\r\n",
                    initial_read ? "OK" : "FAIL", (unsigned int)before);
        return;
    }

    /* Record stages without UART activity between SPI transactions.
     * Boolean stage status: 1=HAL OK, 0=HAL error, -1=not attempted.
     * A successful SPI transfer alone does not establish valid data. */
    int bias_write = -1, bias_read = -1, trigger_write = -1;
    int conversion_read = -1, adc_status = -1, fault_read = -1;
    uint32_t conversion_elapsed_ms = 0U;
    unsigned int polls = 0U;
    bias_write = commissioning_max31865_reg_write(0x00U, config | 0x02U);
    if (bias_write == 1) {
        bias_read = commissioning_max31865_reg_read(0x00U, &bias_config);
    }
    if (bias_read == 1 && bias_config == config) {
        vTaskDelay(pdMS_TO_TICKS(20U) + 1U);
        trigger_write = commissioning_max31865_reg_write(0x00U, config | 0x20U);
        if (trigger_write == 1) {
            /* Normal 50 Hz conversion max: 66 ms. Bounded diagnostic
             * polling distinguishes slow completion from a stuck D5 bit.
             * The poll count also bounds the wait if the HAL tick is wrong. */
            uint32_t started = HAL_GetTick();
            for (polls = 0U; polls < 10U; ) {
                vTaskDelay(pdMS_TO_TICKS(polls == 0U ? 80U : 20U) + 1U);
                ++polls;
                conversion_read = commissioning_max31865_reg_read(0x00U, &conversion_config);
                conversion_elapsed_ms = HAL_GetTick() - started;
                if (conversion_read != 1 || conversion_config != (config | 0x20U) ||
                    conversion_elapsed_ms >= 250U) {
                    break;
                }
            }
            if (conversion_read == 1 && conversion_config == config) {
                HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_RESET);
                adc_status = (int)HAL_SPI_TransmitReceive(&hspi1, tx, rx, sizeof(tx), 100U);
                HAL_GPIO_WritePin(CS_MAX31865_GPIO_Port, CS_MAX31865_Pin, GPIO_PIN_SET);
                if (adc_status == HAL_OK) {
                    fault_read = commissioning_max31865_reg_read(0x07U, &fault);
                    ok = fault_read == 1;
                }
            }
        }
    }

    /* Always attempt bias shutdown, even on failure. Read configuration
     * independently of write success to expose the observed idle state. */
    bool idle_write = commissioning_max31865_reg_write(0x00U, before);
    bool idle_read = commissioning_max31865_reg_read(0x00U, &idle_config);
    bool restored = idle_write && idle_read && idle_config == before;

    uart_printf("RTDREAD BIAS: W=%d R=%d CFG=0x%02X\r\n"
                "RTDREAD CONV: W=%d R=%d CFG=0x%02X t=%lu ms n=%u\r\n"
                "RTDREAD ADC: HAL=%d DATA=0x%02X%02X F_READ=%d F=0x%02X\r\n"
                "RTDREAD IDLE: W=%d R=%d CFG=0x%02X\r\n",
                bias_write, bias_read, (unsigned int)bias_config,
                trigger_write, conversion_read, (unsigned int)conversion_config,
                (unsigned long)conversion_elapsed_ms, polls,
                adc_status, (unsigned int)rx[1], (unsigned int)rx[2],
                fault_read, (unsigned int)fault,
                (int)idle_write, (int)idle_read, (unsigned int)idle_config);
    if (!restored) {
        uart_printf("BENCH RTDREAD: FAIL idle restore; disconnect USB and inspect SPI.\r\n");
        return;
    }
    if (!ok) {
        uart_printf("BENCH RTDREAD: FAIL SPI or conversion; bias off.\r\n");
        return;
    }

    uint16_t word = ((uint16_t)rx[1] << 8) | rx[2];
    uint16_t raw = word >> 1;
    float resistance = (float)raw * RTD_REFERENCE_OHM / 32768.0f;
    if ((word & 1U) != 0U || fault != 0U || raw == 0U || raw == 0x7FFFU) {
        uart_printf("BENCH RTDREAD: FAIL raw=%u, R=%.2f ohm, fault=0x%02X, flag=%u.\r\n",
                    (unsigned int)raw, resistance, (unsigned int)fault,
                    (unsigned int)(word & 1U));
        return;
    }

    /* Positive-temperature Callendar-Van Dusen equation, 0..300 C bench
     * range. Stable quadratic root avoids cancellation close to 0 C. */
    float delta = resistance / RTD_NOMINAL_OHM - 1.0f;
    float discriminant = RTD_A * RTD_A + 4.0f * RTD_B * delta;
    float temp = discriminant >= 0.0f ?
                 (2.0f * delta) / (RTD_A + sqrtf(discriminant)) : -1.0f;
    if (!(temp >= 0.0f && temp <= 300.0f)) {
        uart_printf("BENCH RTDREAD: FAIL out of range; raw=%u, R=%.2f ohm, fault=0x%02X.\r\n",
                    (unsigned int)raw, resistance, (unsigned int)fault);
        return;
    }
    uart_printf("BENCH RTDREAD: raw=%u, R=%.2f ohm, Temp=%.2f C, fault=0x%02X; PASS.\r\n",
                (unsigned int)raw, resistance, temp, (unsigned int)fault);
}
#endif

static volatile bool commissioning_step_active = false;
static uint32_t commissioning_step_started_ms = 0U;
static uint32_t commissioning_step_timeout_ms = COMMISSIONING_MAX_RUN_MS;
static volatile bool commissioning_enable_test_active = false;
static uint32_t commissioning_enable_test_started_ms = 0U;

static void commissioning_enable_test_stop(void)
{
    HAL_GPIO_WritePin(THETA_EN_GPIO_Port, THETA_EN_Pin, GPIO_PIN_RESET);
    commissioning_enable_test_active = false;
}

static void commissioning_step_stop(void)
{
    (void)HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2);
    /* Force an inactive LOW pin even though it normally uses timer AF1. */
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = THETA_STEP_Pin;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_WritePin(THETA_STEP_GPIO_Port, THETA_STEP_Pin, GPIO_PIN_RESET);
    HAL_GPIO_Init(THETA_STEP_GPIO_Port, &gpio);
    commissioning_step_active = false;
}

static bool commissioning_step_start(uint32_t pulse_ticks, uint32_t timeout_ms)
{
    if (!safety_all_systems_ok() ||
        g_system_state.current_mode == MODE_ESTOP) {
        return false;
    }

    commissioning_step_stop();
    commissioning_enable_test_stop();
    /* Keep direction stable and the unverified ENABLE control inactive.
     * ENA+/ENA- must remain physically disconnected from the TB6600. */
    HAL_GPIO_WritePin(THETA_DIR_GPIO_Port, THETA_DIR_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(THETA_EN_GPIO_Port, THETA_EN_Pin, GPIO_PIN_RESET);

    __HAL_TIM_SET_PRESCALER(&htim2, 15U); /* 16 MHz / 16 => 1 MHz */
    __HAL_TIM_SET_AUTORELOAD(&htim2,
                            COMMISSIONING_TIMER_HZ / COMMISSIONING_STEP_HZ - 1U);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, pulse_ticks);
    __HAL_TIM_SET_COUNTER(&htim2, 0U);
    /* Load the shadow ARR before enabling output (ARPE is enabled). */
    htim2.Instance->EGR = TIM_EGR_UG;
    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);

    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = THETA_STEP_Pin;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    gpio.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(THETA_STEP_GPIO_Port, &gpio);

    if (HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2) != HAL_OK) {
        commissioning_step_stop();
        return false;
    }
    commissioning_step_started_ms = HAL_GetTick();
    commissioning_step_timeout_ms = timeout_ms;
    commissioning_step_active = true;
    return true;
}
#endif

void hmi_commissioning_poll(void)
{
#if SWEXAI_STEP_COMMISSIONING
    if (commissioning_step_active &&
        (!safety_all_systems_ok() ||
         g_system_state.current_mode == MODE_ESTOP ||
         (uint32_t)(HAL_GetTick() - commissioning_step_started_ms) >=
             commissioning_step_timeout_ms)) {
        commissioning_step_stop();
        /* Avoid UART logging from the highest-priority safety task. */
    }
    if (commissioning_enable_test_active &&
        (!safety_all_systems_ok() ||
         g_system_state.current_mode == MODE_ESTOP ||
         (uint32_t)(HAL_GetTick() - commissioning_enable_test_started_ms) >=
             COMMISSIONING_ENABLE_TEST_MS)) {
        commissioning_enable_test_stop();
    }
#endif
}


/* ============================================================================
 * PRIVATE FUNCTIONS
 * ========================================================================= */

/**
 * @brief Initialize UART peripheral for HMI
 * Note: UART2 is already initialized with interrupts enabled in MX_USART2_UART_Init()
 * We use a manual ISR handler in stm32f4xx_it.c to read the data register directly.
 * No additional HAL setup needed here.
 */
static void uart_init(void)
{
    /* UART2 is initialized in MX_USART2_UART_Init() and NVIC USART2 IRQ is enabled.
       The IRQ handler directly reads DR and forwards bytes to uart_rx_callback(). */
}

/**
 * @brief Transmit data via UART
 */
static void uart_tx(const uint8_t *data, uint16_t length)
{
    extern UART_HandleTypeDef huart2;
    HAL_UART_Transmit(&huart2, (uint8_t*)data, length, 100);
}

/* ============================================================================
 * FUNCTION IMPLEMENTATIONS
 * ========================================================================= */

/**
 * @brief Initialize HMI module
 */
void hmi_init(void)
{
    memset(&g_uart, 0, sizeof(g_uart));
    uart_init();
#if SWEXAI_STEP_COMMISSIONING
    commissioning_step_stop();
#endif
    
    /* Send startup message */
    uart_printf("\r\n=== Injera Machine Control v1.0 ===\r\n");
    uart_printf("Ready for commands\r\n");
}

/**
 * @brief Update HMI (process pending commands)
 * Called at 2 Hz
 * CRITICAL: Must safely handle ISR accessing the same buffer
 */
void hmi_update(void)
{
    /* Disable interrupts to safely read command_ready and rx_index */
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    
    bool command_ready = g_uart.command_ready;
    uint16_t length = g_uart.rx_index;
    
    if (command_ready) {
        /* Clear flags while interrupts are still disabled */
        g_uart.command_ready = false;
        g_uart.rx_index = 0;
    }
    
    /* Re-enable interrupts before processing command */
    __set_PRIMASK(primask);
    
    /* Now process the command outside of critical section */
    if (command_ready) {
        hmi_process_command(g_uart.rx_buffer, length);
    }
}

/**
 * @brief UART RX callback (called from ISR)
 * @param byte Received byte
 */
void uart_rx_callback(uint8_t byte)
{
    if (byte == '\r' || byte == '\n') {
        /* Command complete */
        g_uart.command_ready = true;
    } else if (g_uart.rx_index < UART_RX_BUFFER_SIZE - 1) {
        g_uart.rx_buffer[g_uart.rx_index++] = byte;
    }
}

/**
 * @brief Send system status via UART
 */
void hmi_send_status(void)
{
    const char *mode_str[] = {
        "IDLE", "WARMUP", "READY", "DISPENSE", "COOLDOWN", "CIP", "ERROR", "ESTOP"
    };
    
    uart_printf("\r\n--- System Status ---\r\n");
    uart_printf("Mode: %s\r\n", mode_str[g_system_state.current_mode]);
    uart_printf("Temp: %.1f C (setpoint: %.1f C)\r\n",
        g_system_state.thermal.current_c,
        g_system_state.thermal.setpoint_c);
    uart_printf("Pump: %s (duty: %.0f%%)\r\n",
        g_system_state.pump.enabled ? "ON" : "OFF",
        g_system_state.pump.enabled ? g_system_state.pump.duty_percent : 0.0f);
    uart_printf("Theta: %s (RPM: %.1f)\r\n",
        g_system_state.motion.enabled ? "ON" : "OFF",
        g_system_state.motion.enabled ? g_system_state.motion.current_rpm : 0.0f);
    uart_printf("E-Stop: %s, Cover: %s, Thermal cutoff: %s\r\n",
        g_system_state.safety.estop_pressed ? "PRESSED" : "OK",
        g_system_state.safety.cover_open ? "OPEN" : "CLOSED",
        g_system_state.safety.thermal_cutoff ? "ACTIVE" : "OK");
    uart_printf("Cycles: %lu\r\n", g_system_state.stats.cycle_count);
}

/**
 * @brief Send temperature reading
 * @param temp_c Temperature in Celsius
 */
void hmi_send_temperature(float temp_c)
{
    uart_printf("Temp: %.1f C\r\n", temp_c);
}

/**
 * @brief Send cycle statistics
 */
void hmi_send_statistics(void)
{
    uart_printf("\r\n--- Statistics ---\r\n");
    uart_printf("Total cycles: %lu\r\n", g_system_state.stats.cycle_count);
    uart_printf("Faults: %lu\r\n", g_system_state.stats.fault_count);
    uart_printf("CIP runs: %lu\r\n", g_system_state.stats.cip_count);
    uart_printf("Runtime: %lu seconds\r\n", g_system_state.stats.total_runtime_seconds);
}

/**
 * @brief Parse and execute HMI command
 * @param buffer Command buffer
 * @param length Command length
 */
void hmi_process_command(uint8_t *buffer, uint16_t length)
{
    if (length == 0) {
        return;
    }
    
#if SWEXAI_STEP_COMMISSIONING
    /* Strict command whitelist. Normal S/H/etc. commands cannot move axes. */
#if !SWEXAI_MOTOR_TEST_ENABLED
    if (length == 4 && memcmp(buffer, "M100", 4) == 0) {
        if (commissioning_step_start(COMMISSIONING_PULSE_TICKS,
                                     COMMISSIONING_MAX_RUN_MS)) {
            uart_printf("BENCH STEP: PB3/TIM2_CH2 100 Hz, 10 us HIGH; "
                        "automatic stop after 10 s. MOTOR SUPPLY OFF.\r\n");
        } else {
            uart_printf("BENCH STEP: refused (safety fault or timer error).\r\n");
        }
    } else if (length == 5 && memcmp(buffer, "MTEST", 5) == 0) {
        /* Meter-friendly PWM diagnostic ONLY: 100 Hz, 5 ms HIGH, 5 ms LOW.
         * NEVER connect the powered motor driver for this test. */
        if (commissioning_step_start(COMMISSIONING_TIMER_HZ /
                                     (2U * COMMISSIONING_STEP_HZ),
                                     COMMISSIONING_MAX_RUN_MS)) {
            uart_printf("BENCH MTEST: PB3 100 Hz, 50%% duty; "
                        "10 s max. MOTOR 24 V OFF.\r\n");
        } else {
            /* Report the blocking condition without clearing or bypassing the
             * physical E-stop latch. No STEP output is generated. */
            if (!safety_all_systems_ok() ||
                g_system_state.current_mode == MODE_ESTOP) {
                uart_printf("BENCH MTEST: BLOCKED; faults=0x%08lX, PA0=%u, mode=%u. "
                            "E-stop remains latched; motor power OFF.\r\n",
                            (unsigned long)safety_get_fault_flags(),
                            (unsigned int)(HAL_GPIO_ReadPin(ESTOP_GPIO_Port, ESTOP_Pin) == GPIO_PIN_SET),
                            (unsigned int)g_system_state.current_mode);
            } else {
                uart_printf("BENCH MTEST: FAILED to start TIM2_CH2 PWM.\r\n");
            }
        }
#else
    /* Motor testing is intentionally unavailable in the default build.
     * With compile-time opt-in, only production 10 us STEP pulses are used.
     * Software timeout / UART STOP do not replace hardwired isolation. */
    if (length == 4 && memcmp(buffer, "MRUN", 4) == 0) {
        if (commissioning_step_start(COMMISSIONING_PULSE_TICKS,
                                     COMMISSIONING_MOTOR_RUN_MS)) {
            uart_printf("MOTOR TEST: 100 Hz, 10 us STEP, 2 s maximum.\r\n");
        } else {
            uart_printf("MOTOR TEST: refused (safety fault or timer error).\r\n");
        }
#endif
    } else if (length == 4 && memcmp(buffer, "RTD?", 4) == 0) {
        /* No heater or motor activity; simulation mode remains enabled. */
        commissioning_max31865_read_config();
    } else if (length == 7 && memcmp(buffer, "RTDTEST", 7) == 0) {
        commissioning_max31865_write_read_test();
#if SIMULATION_MODE && !SWEXAI_MOTOR_TEST_ENABLED
    } else if (length == 7 && memcmp(buffer, "SPILOOP", 7) == 0) {
        if (commissioning_step_active || commissioning_enable_test_active) {
            uart_printf("BENCH SPI: refused while STEP/EN diagnostic active; send M0 first.\r\n");
        } else {
            commissioning_spi_loopback_test();
        }
    } else if ((length == 5 && memcmp(buffer, "SPICS", 5) == 0) ||
               (length == 6 && memcmp(buffer, "SPISCK", 6) == 0) ||
               (length == 7 && memcmp(buffer, "SPIMOSI", 7) == 0)) {
        if (commissioning_step_active || commissioning_enable_test_active) {
            uart_printf("BENCH SPI: refused while STEP/EN diagnostic active; send M0 first.\r\n");
        } else if (length == 5) {
            commissioning_spi_pin_test(CS_MAX31865_Pin, "SPICS");
        } else if (length == 6) {
            commissioning_spi_pin_test(GPIO_PIN_5, "SPISCK");
        } else {
            commissioning_spi_pin_test(GPIO_PIN_7, "SPIMOSI");
        }
    } else if (length == 7 && memcmp(buffer, "RTDAUTO", 7) == 0) {
        if (commissioning_step_active || commissioning_enable_test_active) {
            uart_printf("BENCH RTDAUTO: refused while STEP/EN diagnostic active; send M0 first.\r\n");
        } else {
            commissioning_max31865_auto_test();
        }
    } else if (length == 8 && memcmp(buffer, "RTDFAULT", 8) == 0) {
        if (commissioning_step_active || commissioning_enable_test_active) {
            uart_printf("BENCH RTDFAULT: refused while STEP/EN diagnostic active; send M0 first.\r\n");
        } else {
            commissioning_max31865_fault_test();
        }
    } else if (length == 7 && memcmp(buffer, "RTDBIAS", 7) == 0) {
        if (commissioning_step_active || commissioning_enable_test_active) {
            uart_printf("BENCH RTDBIAS: refused while STEP/EN diagnostic active; send M0 first.\r\n");
        } else {
            commissioning_max31865_bias_test();
        }
    } else if (length == 7 && memcmp(buffer, "RTDREAD", 7) == 0) {
        if (commissioning_step_active || commissioning_enable_test_active) {
            uart_printf("BENCH RTDREAD: refused while STEP/EN diagnostic active; send M0 first.\r\n");
        } else {
            commissioning_max31865_read_temperature();
        }
#endif
    } else if (length == 3 && memcmp(buffer, "EN1", 3) == 0 &&
               !SWEXAI_MOTOR_TEST_ENABLED) {
        /* Unpowered ENA- sinking test only. Does NOT control driver power. */
        commissioning_step_stop();
        commissioning_enable_test_stop();
        if (!safety_all_systems_ok() ||
            g_system_state.current_mode == MODE_ESTOP) {
            uart_printf("BENCH EN: refused (safety fault).\r\n");
        } else {
            commissioning_enable_test_started_ms = HAL_GetTick();
            commissioning_enable_test_active = true;
            HAL_GPIO_WritePin(THETA_EN_GPIO_Port, THETA_EN_Pin, GPIO_PIN_SET);
            uart_printf("BENCH EN: PB5 HIGH / U10 pin 16 LOW expected; "
                        "5s max. DRIVER ENA DISCONNECTED, 24V OFF.\r\n");
        }
    } else if (length == 3 && memcmp(buffer, "EN0", 3) == 0 &&
               !SWEXAI_MOTOR_TEST_ENABLED) {
        commissioning_enable_test_stop();
        uart_printf("BENCH EN: PB5 LOW / U10 pin 16 released.\r\n");
    } else if (length == 2 && memcmp(buffer, "M0", 2) == 0) {
        commissioning_step_stop();
        commissioning_enable_test_stop();
        uart_printf("BENCH STEP: STOPPED (PB3 forced LOW).\r\n");
    } else if (length == 1 && buffer[0] == '?') {
#if SWEXAI_MOTOR_TEST_ENABLED
        uart_printf("MOTOR COMMISSIONING: MRUN=100 Hz/2s, M0=STOP. "
                    "MTEST disabled. HARDWIRED E-STOP REQUIRED.\r\n");
#else
        uart_printf("UNPOWERED BENCH ONLY: M100=10 us pulse, MTEST=50%% PWM, "
                    "EN1/EN0=enable pin test (5s max), M0=STOP, RTD?=SPI read, RTDTEST=write/read. "
#if SIMULATION_MODE
                    "RTDREAD=PT100, RTDBIAS=bias, RTDFAULT=fault, RTDAUTO=10s auto. "
                    "SPICS/SPISCK/SPIMOSI=static pin tests. "
#endif
                    "MOTOR 24V OFF.\r\n");
#if SIMULATION_MODE
        uart_printf("SPILOOP=NUCLEO only; carrier disconnected; PA7 to PA6 via 1k.\r\n");
#endif
#endif
    } else {
#if SWEXAI_MOTOR_TEST_ENABLED
        uart_printf("MOTOR MODE: rejected. Use MRUN, M0 or ?.\r\n");
#else
        uart_printf("BENCH ONLY: rejected. Use ? for available bench commands.\r\n");
#endif
    }
    return;
#endif

    char cmd = buffer[0];
    
    switch (cmd) {
        case 'S':  /* Start cycle */
        case 's':
            if (g_system_state.current_mode == MODE_ESTOP) {
                uart_printf("Cannot start cycle while in ESTOP. Reset required.\r\n");
                break;
            }
            uart_printf("Starting cycle...\r\n");
            g_system_state.requested_mode = MODE_DISPENSE;
            break;
            
        case 'H':  /* Home theta axis */
        case 'h':
            if (g_system_state.current_mode == MODE_ESTOP) {
                uart_printf("Cannot home while in ESTOP. Reset required.\r\n");
                break;
            }
            uart_printf("Homing theta axis...\r\n");
            motion_home_axis();
            break;
            
        case 'T':  /* Set temperature (format: T220) */
        case 't':
            if (g_system_state.current_mode == MODE_ESTOP) {
                uart_printf("Cannot set temperature while in ESTOP. Reset required.\r\n");
                break;
            }
            if (length >= 4) {
                float temp = (float)((buffer[1] - '0') * 100 + 
                                     (buffer[2] - '0') * 10 + 
                                     (buffer[3] - '0'));
                if (temp >= TEMP_SETPOINT_MIN_C && temp <= TEMP_SETPOINT_MAX_C) {
                    g_system_state.thermal.setpoint_c = temp;
                    g_system_state.requested_mode = MODE_WARMUP;
                    uart_printf("Setpoint: %.0f C - warmup started\r\n", temp);
                } else {
                    uart_printf("Temp out of range [210-230]\r\n");
                }
            }
            break;
            
        case 'P':  /* Set pump duty (format: P75) */
        case 'p':
            if (g_system_state.current_mode == MODE_ESTOP) {
                uart_printf("Cannot adjust pump while in ESTOP. Reset required.\r\n");
                break;
            }
            if (length >= 3) {
                float duty = (float)((buffer[1] - '0') * 10 + (buffer[2] - '0'));
                pump_set_duty_cycle(duty);
                uart_printf("Pump duty: %.0f%%\r\n", duty);
            }
            break;
            
        case 'C':  /* CIP mode */
        case 'c':
            if (g_system_state.current_mode == MODE_ESTOP) {
                uart_printf("Cannot start CIP while in ESTOP. Reset required.\r\n");
                break;
            }
            uart_printf("Starting CIP mode...\r\n");
            g_system_state.requested_mode = MODE_CIP;
            break;
            
        case 'E':  /* Emergency stop */
        case 'e':
            uart_printf("EMERGENCY STOP\r\n");
            g_system_state.requested_mode = MODE_ESTOP;
            g_system_state.safety.estop_pressed = true;
            safety_set_fault(FAULT_ESTOP);
            safety_shutdown();
            break;
            
        case 'Q':  /* Query status */
        case 'q':
            hmi_send_status();
            break;
            
        case 'L':  /* Dump logs */
        case 'l':
            logging_dump_buffer();
            break;
            
        case 'A':  /* Show statistics */
        case 'a':
            hmi_send_statistics();
            break;
            
        case '?':  /* Help */
            uart_printf("\r\n--- Available Commands ---\r\n");
            uart_printf("S - Start cycle\r\n");
            uart_printf("H - Home theta axis\r\n");
            uart_printf("Txxx - Set temp and start warmup (e.g., T220)\r\n");
            uart_printf("Pxx - Set pump duty (e.g., P75)\r\n");
            uart_printf("C - Start CIP mode\r\n");
            uart_printf("E - Emergency stop\r\n");
            uart_printf("Q - Query status\r\n");
            uart_printf("L - Dump logs\r\n");
            uart_printf("A - Show statistics\r\n");
            uart_printf("? - This help\r\n");
            break;
            
        default:
            uart_printf("Unknown command: %c\r\n", cmd);
            uart_printf("Type '?' for help\r\n");
    }
}

/**
 * @brief UART printf function
 * @param format Printf-style format string
 */
void uart_printf(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    
    char buffer[256];
    /* Reserve space for a CRLF terminator, even when output is truncated. */
    int length = vsnprintf(buffer, sizeof(buffer) - 2U, format, args);
    va_end(args);

    if (length <= 0) {
        return;
    }

    size_t used = (size_t)length;
    if (used > sizeof(buffer) - 3U) {
        used = sizeof(buffer) - 3U;
    }
    /* Preserve message contents and internal line breaks. Normalize only
     * the final line ending so each message ends with exactly one CRLF. */
    while (used > 0U &&
           (buffer[used - 1U] == '\r' || buffer[used - 1U] == '\n')) {
        --used;
    }
    buffer[used++] = '\r';
    buffer[used++] = '\n';
    buffer[used] = '\0';
    uart_tx((uint8_t*)buffer, (uint16_t)used);
}
