//#######################################################################
// Module:     ZynthTime.cpp
// Descrption: Timer management
// Creator:    markeby
// Date:       2/11/2026
//#######################################################################
/**
 * @file ZynthTime.cpp
 * @brief Implementation of ZYNTH_TIME_C.
 * @copyright MIT License.  See the LICENSE file.
 */
#include <Arduino.h>
#include <esp_timer.h>
#include <ZynthTime.h>

//#######################################################################
    ZYNTH_TIME_C::ZYNTH_TIME_C () : _RunTime (0), _EndTime (0), _DeltaTimeMicro (0.0f), _DeltaTimeMilli (0.0f),  _DeltaTimeMilliAverage (0.0f),
                                    _DeltaExecutionAverage (0.0f),  _LongestTimeMilli (0.0f), _FailAlert  (false),  _SkipLongest (1000), _HeartBeatGPIO (2)
    {
    }

//#######################################################################
void ZYNTH_TIME_C::Start (void)
    {
    static uint64_t strt           = 0;       // Starting time for next frame delta calculation
    static uint64_t loop_cnt_100hz = 0;
    static uint64_t icount         = 0;
    static uint32_t counter0       = 1;

    _RunTime = esp_timer_get_time ();
    _DeltaTimeMicro = (int)(_RunTime - strt);
    _DeltaTimeMilli = MICRO_TO_MILLI (_DeltaTimeMicro);
    if ( _DeltaTimeMilliAverage == 0 )
        _DeltaTimeMilliAverage = _DeltaTimeMilli;
    else
        _DeltaTimeMilliAverage = (_DeltaTimeMilliAverage + _DeltaTimeMilli) / 2;
    strt = _RunTime;
    if ( _DeltaTimeMilli < 100 )     // throw out long serial debug outputs
        {
        if ( _SkipLongest )        // interval that dumps a lot of content to
            {
            --_SkipLongest;
            _LongestTimeMilli = 0.0;
            }
        else if ( _DeltaTimeMilli > _LongestTimeMilli )
            _LongestTimeMilli = _DeltaTimeMilli;
        }

    loop_cnt_100hz += _DeltaTimeMicro;
    icount++;

    if ( loop_cnt_100hz >= MILLI_TO_MICRO (10)  )
        {
        loop_cnt_100hz = 0;
        icount = 0;

        if ( --counter0 == 0 )
            {
            digitalWrite (_HeartBeatGPIO, _HeartBeatOn);     // LED on
            counter0 = 100;
            }
        if ( _FailAlert )
            {
            if ( counter0 % 25 )
                digitalWrite (_HeartBeatGPIO, !_HeartBeatOn);  // LED off
            else
                digitalWrite (_HeartBeatGPIO, _HeartBeatOn); // LED on
            }
        if ( counter0 == 98 )
            digitalWrite (_HeartBeatGPIO, !_HeartBeatOn);      // LED off
        }
    }

//#######################################################################
void ZYNTH_TIME_C::Begin (uint8_t val, bool state)
    {
    _HeartBeatGPIO = val;
    _HeartBeatOn   = state;

//    pinMode      (_HeartBeatGPIO, OUTPUT_OPEN_DRAIN);
    pinMode      (_HeartBeatGPIO, OUTPUT);
    digitalWrite (_HeartBeatGPIO, !_HeartBeatOn);      // LED off
    }

//#######################################################################
void ZYNTH_TIME_C::End (void)
    {
    _EndTime = esp_timer_get_time ();
    float   zf = _EndTime - _RunTime;

    _DeltaExecutionAverage = (_DeltaExecutionAverage + MICRO_TO_MILLI (zf)) / 2;
    }

//#######################################################################
ZYNTH_TIME_C ZyTime;

