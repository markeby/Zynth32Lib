//#######################################################################
// Module:     ADS1115_Registers.h
// Descrption: ADS1115 register map, limited to what I2Cdevices.cpp uses.
//             Values are from the Texas Instruments data sheet, SBAS444.
//#######################################################################
/**
 * @file ADS1115_Registers.h
 * @brief Register values of the ADS1115 A/D converter.  Only used inside the library.
 * @details Limited to what I2Cdevices.cpp needs.  Values are from the Texas Instruments data
 *          sheet, SBAS444.
 * @copyright MIT License.  See the LICENSE file.
 */
#pragma once

#include <stdint.h>

/**
 * @namespace ADS1115_REG
 * @brief Registers and configuration bits of the ADS1115.
 */
namespace ADS1115_REG
    {
    // Address pointer values
    constexpr uint8_t   CONVERSION          = 0;        ///< Conversion result register
    constexpr uint8_t   CONFIG              = 1;        ///< Configuration register
    constexpr uint8_t   LO_THRESH           = 2;        ///< Low threshold register
    constexpr uint8_t   HI_THRESH           = 3;        ///< High threshold register

    // Power on contents
    constexpr uint16_t  CONFIG_RESET        = 0x8583;   ///< Configuration after power on
    constexpr uint16_t  LO_THRESH_RESET     = 0x8000;   ///< Low threshold after power on
    constexpr uint16_t  HI_THRESH_RESET     = 0x7FFF;   ///< High threshold after power on

    // Config register fields
    constexpr uint16_t  START_OR_READY      = 0x8000;   ///< Write to start a conversion, reads as 1 when it is finished
    constexpr uint16_t  RANGE_6V144         = 0x0000;   ///< Input range of 6.144 volts
    constexpr uint16_t  SINGLE_SHOT         = 0x0100;   ///< Convert once for each start
    constexpr uint16_t  RATE_128_SPS        = 0x0080;   ///< 128 samples each second
    constexpr uint16_t  COMPARATOR_OFF      = 0x0003;   ///< Comparator is not used

    /**
     * @brief Get the configuration bits that measure one input against ground.
     * @param [in] channel Input, 0 to 3.
     * @return Bits for the config register.
     */
    constexpr uint16_t  InputToGround (uint8_t channel)     { return ((uint16_t)((4 + channel) << 12)); }
    }
