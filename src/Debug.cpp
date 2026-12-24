//#######################################################################
// Module:     Debug.cpp
// Descrption: Varialble length debug output
// Creator:    markeby
// Date:       3/17/2023
//#######################################################################
/**
 * @file Debug.cpp
 * @brief Implementation of the debug and error messages.
 * @copyright MIT License.  See the LICENSE file.
 */
#include <vector>
#include "Debug.h"

bool __Debug_Off__ = false;

//#######################################################################
void DebugDisable (bool state)
    {
    __Debug_Off__ = state;
    }

//#######################################################################
const String vsFormat (const char *const zcFormat, va_list args)
    {
    va_list measure;                    // measuring uses up a va_list, so work on a copy
    va_copy (measure, args);
    int length = vsnprintf (nullptr, 0, zcFormat, measure);
    va_end (measure);
    if ( length < 0 )                   // bad format string
        return (String ());

    std::vector<char> text (length + 1);
    vsnprintf (text.data (), text.size (), zcFormat, args);
    return (String (text.data ()));
    }

//#######################################################################
const String vFormat (const char *const zcFormat, ...)
    {
    va_list args;
    va_start (args, zcFormat);
    String str = vsFormat (zcFormat, args);
    va_end (args);
    return (str);
    }

//#######################################################################
void DebugMsg (const char* label, uint8_t index, const char *const fmt, ...)
    {
    va_list ap;
    va_start (ap, fmt);
    String str;

    if ( index == DEBUG_NO_INDEX )
        str = "[" + String (label) + "] ";
    else
        str = "[" + String (label) + "-" + String (index) + "] ";
    str += vsFormat (fmt, ap);
    va_end (ap);
    Serial.println (str);
    }

//#######################################################################
void DebugMsgN (const char* label, uint8_t index, String name,  const char *const fmt, ...)
    {
    va_list ap;
    va_start (ap, fmt);

    String str = "[" + String (label) + "-" + String (index) + "]{";
    str += name + "} " + vsFormat (fmt, ap);
    va_end (ap);
    Serial.println (str);
    }

//#######################################################################
void DebugMsgF (const char* label, uint8_t index, String name, char* flag, const char *const fmt, ...)
    {
    va_list ap;
    va_start (ap, fmt);

    String str = "[" + String (label) + "-" + String (index) + "]{" + name;
    str += "} - " + String (flag) + " - " + vsFormat (fmt, ap);
    va_end (ap);
    Serial.println (str);
    }

//#######################################################################
void ErrorMsg (const char* label, const char* func, const char* const fmt, ...)
    {
    va_list ap;
    va_start (ap, fmt);
    String str = "ERROR >> [" + String (label) + "] {" + String (func) + "} ";
    str += vsFormat (fmt, ap);
    va_end (ap);
    Serial.println (str);
    }

//#######################################################################
char* ErrorStringI2C (int err)
    {
    static char* e1 = "data too long to fit in transmit buffer";
    static char* e2 = "Received NACK on transmit of address";
    static char* e3 = "received NACK on transmit of data";
    static char* e4 =  "other error";
    static char* e5 = "timeout";

    switch ( err )
        {
        case 1:
            return (e1);
        case 2:
            return (e2);
        case 3:
            return (e3);
        case 5:
            return (e5);
        case 4:
            return (e4);
        default:
            break;
        }
    return (e4);
    }

//#######################################################################
/// @name Texts for the reset reasons
/// @{
static const char* esp_rst_unknown      = "Reset reason not determined";      ///< Text for ESP_RST_UNKNOWN
static const char* esp_rst_poweron      = "Reset power-on";                   ///< Text for ESP_RST_POWERON
static const char* esp_rst_sw           = "Software reset esp_restart";       ///< Text for ESP_RST_SW
static const char* esp_rst_panic        = "Software reset exception/panic";   ///< Text for ESP_RST_PANIC
static const char* esp_rst_int_wdt      = "Reset interrupt watchdog";         ///< Text for ESP_RST_INT_WDT
static const char* esp_rst_task_wdt     = "Reset task watchdog";              ///< Text for ESP_RST_TASK_WDT
static const char* esp_rst_wdt          = "Reset other watchdogs";            ///< Text for ESP_RST_WDT
static const char* esp_rst_deepsleep    = "Reset exiting deep sleep";         ///< Text for ESP_RST_DEEPSLEEP
static const char* esp_rst_brownout     = "Brownout reset";                   ///< Text for ESP_RST_BROWNOUT
static const char* esp_rst_sdio         = "Reset over SDIO";                  ///< Text for ESP_RST_SDIO
static const char* esp_rst_not_known    = "Reset uknown reason";              ///< Text for any other reason
/// @}

//#######################################################################
void BootDebug ()
    {
    const char* str;

    esp_reset_reason_t  reason = esp_reset_reason ();
    switch ( reason )
        {
        case ESP_RST_UNKNOWN:
            str = esp_rst_unknown;
            break;

        case ESP_RST_POWERON:
            delay (2000);
            str = esp_rst_poweron;
            break;

        case ESP_RST_SW:
            str = esp_rst_sw;
            break;

        case ESP_RST_PANIC:
            str = esp_rst_panic;
            break;

        case ESP_RST_INT_WDT:
            str = esp_rst_int_wdt;
            break;

        case ESP_RST_TASK_WDT:
            str = esp_rst_task_wdt;
            break;

        case ESP_RST_WDT:
            str = esp_rst_wdt;
            break;

        case ESP_RST_DEEPSLEEP:
            str = esp_rst_deepsleep;
            break;

        case ESP_RST_BROWNOUT:
            str = esp_rst_brownout;
            break;

        case ESP_RST_SDIO:
            str = esp_rst_sdio;
            break;

        default:
            printf ("%s %d\n", esp_rst_not_known, (int)reason);
            return;
        }
    printf ("\n    ************** %s **************\n\n", str);
    }

//#######################################################################

