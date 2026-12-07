/*
 * Adaptive Cruise Control (ACC) - Educational Software Model
 * Course: Real-Time Embedded Systems (RTES)
 *
 * IMPORTANT:
 * This is a desktop simulation for learning purposes.
 * It is NOT suitable for controlling a real vehicle.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* -------------------- Configuration -------------------- */

#define SAFE_DISTANCE_CM       50
#define EMERGENCY_DISTANCE_CM  20

#define SENSOR_TASK_PERIOD_MS  100
#define CONTROL_TASK_PERIOD_MS 100
#define DISPLAY_TASK_PERIOD_MS 500

/* -------------------- System types -------------------- */

typedef enum
{
    STATE_IDLE = 0,
    STATE_CRUISE,
    STATE_FOLLOW,
    STATE_EMERGENCY_BRAKE,
    STATE_FAULT
} AccState;

/* -------------------- Simulated input/output data -------------------- */

static bool system_enabled = true;
static bool sensor_valid = true;

static uint16_t target_speed_kmh = 80;
static uint16_t front_distance_cm = 100;

static uint16_t commanded_speed_kmh = 0;
static bool brake_active = false;

static AccState current_state = STATE_IDLE;

/* System tick updated by the timer interrupt routine. */
static volatile uint32_t system_tick_ms = 0;

/* -------------------- Simple timer ISR model -------------------- */

/*
 * In embedded firmware, this function would be called by a hardware timer.
 * In this desktop example, main() calls it to simulate a 1 ms timer tick.
 * Keep interrupt routines short: only update the tick counter here.
 */
void Timer_ISR(void)
{
    system_tick_ms++;
}

/* -------------------- State name helper -------------------- */

const char *get_state_name(AccState state)
{
    switch (state)
    {
        case STATE_IDLE:
            return "IDLE";

        case STATE_CRUISE:
            return "CRUISE";

        case STATE_FOLLOW:
            return "FOLLOW";

        case STATE_EMERGENCY_BRAKE:
            return "EMERGENCY_BRAKE";

        case STATE_FAULT:
            return "FAULT";

        default:
            return "UNKNOWN";
    }
}

/* -------------------- Task 1: Read sensor -------------------- */

/*
 * A real sensor driver would read the radar here.
 * For this simple model, the distance value is supplied by the test scenario.
 */
void SensorTask(void)
{
    /* The simulated input is already stored in front_distance_cm. */
}

/* -------------------- Task 2: ACC control and FSM -------------------- */

void ControlTask(void)
{
    if (!system_enabled)
    {
        current_state = STATE_IDLE;
        commanded_speed_kmh = 0;
        brake_active = false;
        return;
    }

    if (!sensor_valid)
    {
        current_state = STATE_FAULT;
        commanded_speed_kmh = 0;
        brake_active = true;
        return;
    }

    if (front_distance_cm < EMERGENCY_DISTANCE_CM)
    {
        current_state = STATE_EMERGENCY_BRAKE;
        commanded_speed_kmh = 0;
        brake_active = true;
    }
    else if (front_distance_cm <= SAFE_DISTANCE_CM)
    {
        current_state = STATE_FOLLOW;
        brake_active = false;

        /* Simple speed reduction for the educational model. */
        if (target_speed_kmh > 20)
        {
            commanded_speed_kmh = target_speed_kmh - 20;
        }
        else
        {
            commanded_speed_kmh = 0;
        }
    }
    else
    {
        current_state = STATE_CRUISE;
        commanded_speed_kmh = target_speed_kmh;
        brake_active = false;
    }
}

/* -------------------- Task 3: Display status -------------------- */

void DisplayTask(void)
{
    printf("Time: %4lu ms | Distance: %3u cm | Target: %2u km/h"
           " | Command: %2u km/h | State: %-16s | Brake: %s\n",
           (unsigned long)system_tick_ms,
           (unsigned int)front_distance_cm,
           (unsigned int)target_speed_kmh,
           (unsigned int)commanded_speed_kmh,
           get_state_name(current_state),
           brake_active ? "ON" : "OFF");
}

/* -------------------- Main: simple periodic scheduler -------------------- */

int main(void)
{
    uint32_t last_sensor_run = 0;
    uint32_t last_control_run = 0;
    uint32_t last_display_run = 0;

    /*
     * Test values change over time to demonstrate the system:
     * 0-900 ms: safe distance
     * 1000-1900 ms: following distance
     * 2000-2900 ms: emergency distance
     * 3000-3900 ms: safe distance again
     */
    for (uint32_t simulated_time = 0; simulated_time < 4000; simulated_time++)
    {
        /* Simulate a 1 ms hardware timer interrupt. */
        Timer_ISR();

        if (simulated_time < 1000)
        {
            front_distance_cm = 100;
        }
        else if (simulated_time < 2000)
        {
            front_distance_cm = 40;
        }
        else if (simulated_time < 3000)
        {
            front_distance_cm = 10;
        }
        else
        {
            front_distance_cm = 100;
        }

        /* Run periodic tasks when their periods have elapsed. */
        if ((system_tick_ms - last_sensor_run) >= SENSOR_TASK_PERIOD_MS)
        {
            SensorTask();
            last_sensor_run = system_tick_ms;
        }

        if ((system_tick_ms - last_control_run) >= CONTROL_TASK_PERIOD_MS)
        {
            ControlTask();
            last_control_run = system_tick_ms;
        }

        if ((system_tick_ms - last_display_run) >= DISPLAY_TASK_PERIOD_MS)
        {
            DisplayTask();
            last_display_run = system_tick_ms;
        }
    }

    return 0;
}
