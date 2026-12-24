//#######################################################################
// Module:     Debug.h
// Descrption: Varialble length debug output
// Creator:    markeby
// Date:       3/17/2024
//#######################################################################
/**
 * @file Debug.h
 * @brief Formatted debug and error messages, and the reason for the last reset.
 * @details The format strings are the same as for printf.
 * @author Mark Ebersole (markeby)
 * @date 2024-03-17
 * @copyright MIT License.  See the LICENSE file.
 */
#pragma once
#include <Arduino.h>
#include <esp_debug_helpers.h>

/// Includes the debug messages of the library when defined.
#define DEBUG_SYNTH         1

/// Index for DebugMsg when there is no number to show.
#define DEBUG_NO_INDEX      255

/// True after DebugDisable (true).
extern bool __Debug_Off__;

/**
 * @brief Make a String from a printf format.
 * @param [in] zcFormat Format string, followed by its values.
 * @return The formatted text, empty if the format is not valid.
 */
const String vFormat  (const char *const zcFormat, ...);
/**
 * @brief Make a String from a printf format and a va_list.
 * @param [in] zcFormat Format string.
 * @param [in] args Values.  The caller must still call va_end.
 * @return The formatted text, empty if the format is not valid.
 */
const String vsFormat (const char *const zcFormat, va_list args);

/**
 * @brief Print a message as `[label-index] text`.
 * @param [in] label Name of the module.
 * @param [in] index Number to show, or #DEBUG_NO_INDEX for none.
 * @param [in] fmt Format string, followed by its values.
 */
void DebugMsg  (const char* label, uint8_t index, const char *const fmt, ...);
/**
 * @brief Print a message as `[label-index]{name} text`.
 * @param [in] label Name of the module.
 * @param [in] index Number to show.
 * @param [in] name Name of the item.
 * @param [in] fmt Format string, followed by its values.
 */
void DebugMsgN (const char* label, uint8_t index, String name,  const char *const fmt, ...);
/**
 * @brief Print a message as `[label-index]{name} - flag - text`.
 * @param [in] label Name of the module.
 * @param [in] index Number to show.
 * @param [in] name Name of the item.
 * @param [in] flag Extra text, such as a state.
 * @param [in] fmt Format string, followed by its values.
 */
void DebugMsgF (const char* label, uint8_t index, String name, char* flag, const char *const fmt, ...);
/**
 * @brief Print an error as `ERROR >> [label] {func} text`.
 * @param [in] label Name of the module.
 * @param [in] func Name of the function, normally `__FUNCTION__`.
 * @param [in] fmt Format string, followed by its values.
 */
void ErrorMsg  (const char* label, const char* func, const char* const fmt, ...);

/**
 * @brief Describe a result from Wire.endTransmission.
 * @param [in] err Result code, 1 to 5.
 * @return The description.  Do not change or free it.
 */
char* ErrorStringI2C (int err);
/**
 * @brief Print the reason for the last reset.  Waits 2 seconds after a power on.
 */
void  BootDebug      (void);

/**
 * @brief Turn off the location text of #PAUSE and #Dbg.
 * @param [in] state True for off.
 * @note It has no effect on the message functions.  #PAUSE still waits, and #Dbg still
 *       prints the value.
 */
void  DebugDisable   (bool state);

/// Print the file and line, then wait for a key from the serial monitor.
#define PAUSE    {if (!__Debug_Off__) printf("--- %s:%d\n",__FILE_NAME__,__LINE__);while(!Serial.available ()) continue;char s=Serial.read();}

/// Print the file, the line, and the name and value of a variable.
#define Dbg(x)  {if (!__Debug_Off__) Serial.printf("==> %s:%d %s = ",__FILE_NAME__,__LINE__, #x); Serial.println(x);}

/// Print an empty line.
#define DbgN    {printf("\n");}

