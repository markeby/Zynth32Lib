//#######################################################################
// Module:     ADS1115_Registers.h
// Descrption: ADS1115 register map, limited to what I2Cdevices.cpp uses.
//             Values are from the Texas Instruments data sheet, SBAS444.
//#######################################################################
#pragma once

#include <stdint.h>

namespace ADS1115_REG
    {
    // Address pointer values
    constexpr uint8_t   CONVERSION          = 0;
    constexpr uint8_t   CONFIG              = 1;
    constexpr uint8_t   LO_THRESH           = 2;
    constexpr uint8_t   HI_THRESH           = 3;

    // Power on contents
    constexpr uint16_t  CONFIG_RESET        = 0x8583;
    constexpr uint16_t  LO_THRESH_RESET     = 0x8000;
    constexpr uint16_t  HI_THRESH_RESET     = 0x7FFF;

    // Config register fields
    constexpr uint16_t  START_OR_READY      = 0x8000;   // write: start a conversion,  read: conversion finished
    constexpr uint16_t  RANGE_6V144         = 0x0000;
    constexpr uint16_t  SINGLE_SHOT         = 0x0100;
    constexpr uint16_t  RATE_128_SPS        = 0x0080;
    constexpr uint16_t  COMPARATOR_OFF      = 0x0003;

    // Select one input channel (0 to 3) measured against ground
    constexpr uint16_t  InputToGround (uint8_t channel)     { return ((uint16_t)((4 + channel) << 12)); }
    }
