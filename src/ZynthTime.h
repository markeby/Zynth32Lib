//#######################################################################
// Module:     ZynthTime.h
// Descrption: Timer management
// Creator:    markeby
// Date:       2/11/2026
//#######################################################################
/**
 * @file ZynthTime.h
 * @brief Loop timing, run statistics and a heartbeat LED.
 * @author Mark Ebersole (markeby)
 * @date 2026-02-11
 * @copyright MIT License.  See the LICENSE file.
 */
#pragma once
#include <Arduino.h>

//#####################################
// Usefull multipliers
//#####################################
/// Convert microseconds to milliseconds.
#define MICRO_TO_MILLI(x) ((x) * 0.001)
/// Convert milliseconds to microseconds.
#define MILLI_TO_MICRO(x) ((x) * 1000)

//#####################################
// TIme class
//#####################################
/**
 * @class ZYNTH_TIME_C
 * @brief Measures the time between passes of loop () and flashes a heartbeat LED.
 * @details The library creates one object of this class, #ZyTime.  The oscillators and
 *          envelopes take their time from it.
 *
 *          Call Begin once in setup (), Start at the top of loop () and End at the bottom.
 * @warning Begin is required before Start or End is used.
 */
class ZYNTH_TIME_C
    {
private:
    uint64_t    _RunTime;                   ///< Time of the last call to Start in uSec
    uint64_t    _EndTime;                   ///< Time of the last call to End in uSec
    float       _DeltaTimeMicro;            ///< Time between the last two calls to Start in uSec
    float       _DeltaTimeMilli;            ///< Same in mSec
    float       _DeltaTimeMilliAverage;     ///< Average time between calls to Start in mSec
    float       _DeltaExecutionAverage;     ///< Average time from Start to End in mSec
    float       _LongestTimeMilli;          ///< Longest time between calls to Start in mSec
    bool        _FailAlert;                 ///< The LED shows a failure
    int         _SkipLongest;               ///< Number of passes still to leave out of the longest time
    uint8_t     _HeartBeatGPIO;             ///< GPIO pin of the LED
    bool        _HeartBeatOn;               ///< Level that turns the LED on

public:
    //#######################################################################
    /**
     * @brief Create the timer.  No hardware is started.
     */
        ZYNTH_TIME_C ();

    //#######################################################################
    /**
     * @brief Set up the heartbeat LED.  Must be called from setup () before Start or End is used.
     * @param [in] gpio_pin GPIO pin of the LED.
     * @param [in] state Level that turns the LED on: HIGH when it is wired to ground, LOW when
     *             it is wired to the supply.
     */
    void Begin  (uint8_t gpio_pin, bool state);

    //#######################################################################
    /**
     * @brief Mark the start of a pass.  Call this at the top of loop ().
     * @details Measures the time since the last call, updates the statistics and runs the LED.
     */
    void Start ();

    //#######################################################################
    /**
     * @brief Mark the end of a pass.  Call this at the bottom of loop ().
     * @details Updates the average execution time.
     */
    void End   ();

    //#######################################################################
    /**
     * @brief Get the time since power up, as measured by the last call to Start.
     * @return Time in microseconds.
     * @note It comes from micros (), so it goes back to 0 about every 71.6 minutes.
     */
    uint64_t TotalRunningTime ()
        {
        return (_RunTime);
        }

    //#######################################################################
    /**
     * @brief Get the time between the last two calls to Start.
     * @return Time in milliseconds.
     */
    float DeltaTimeMS ()
        {
        return (_DeltaTimeMilli);
        }

    //#######################################################################
    /**
     * @brief Get the average time between calls to Start.
     * @return Time in milliseconds.  Recent passes count the most.
     */
    float DeltaTimeAvg ()
        {
        return (_DeltaTimeMilliAverage);
        }

    //#######################################################################
    /**
     * @brief Get the average time from Start to End, which is the time the code itself takes.
     * @return Time in milliseconds.  Recent passes count the most.
     */
    float DeltaTimeExecAvg ()
        {
        return (_DeltaExecutionAverage);
        }

    //#######################################################################
    /**
     * @brief Get the longest time between calls to Start, then clear it and both averages.
     * @details Passes of 100 ms or more are left out.
     * @return Time in milliseconds.
     */
    float LongestTime ()
        {
        float zf               = _LongestTimeMilli;
        _LongestTimeMilli      = 0.0f;
        _DeltaTimeMilliAverage = 0.0f;
        _DeltaExecutionAverage = 0.0f;
        return (zf);
        }

    //#######################################################################
    /**
     * @brief Make the heartbeat LED flash faster to show a failure.
     * @param [in] state True for the failure flash, false for the normal heartbeat.
     */
    void SetFailMode (bool state)
        {
        _FailAlert = state;
        }

    //#######################################################################
    /**
     * @brief Clear the longest time and leave out the next passes.
     * @details Use it around work that is known to be slow.
     * @param [in] count Number of passes to leave out.
     */
    void SkipLongest (int count)
        {
        _LongestTimeMilli = 0.0f;
        _SkipLongest      = count;
        }
    };

//#####################################
/// The timer used by the whole library.
extern ZYNTH_TIME_C ZyTime;

