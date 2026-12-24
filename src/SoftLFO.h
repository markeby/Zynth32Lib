//#######################################################################
// Module:     SoftLFO.h
// Descrption: Sine wave processor
// Creator:    markeby
// Date:       5/22/2026
//#######################################################################
/**
 * @file SoftLFO.h
 * @brief Software low frequency oscillators with a sine wave output.
 * @details The oscillators take their time from #ZyTime, so ZYNTH_TIME_C::Start must run
 *          on every pass of loop ().
 * @author Mark Ebersole (markeby)
 * @date 2026-05-22
 * @copyright MIT License.  See the LICENSE file.
 */
#pragma once
#include <Arduino.h>
#include <deque>

//#######################################################################
//#######################################################################
/**
 * @class SOFT_LFO_C
 * @brief One sine wave oscillator.
 * @details Normally created and run by LFO_STACK_C.
 */
class SOFT_LFO_C
    {
private:
    byte    _Midi;                          ///< MIDI channel it belongs to
    float   _Frequency_hz;                  ///< Frequency in Hz
    float   _Current_ms;                    ///< Position in the wave in mSec
    float   _WaveLength_ms;                 ///< Length of one wave in mSec
    float*  _pOutput;                       ///< Where the output is stored

public:
          /**
           * @brief Create an oscillator running at 0.1 Hz.
           * @param [in] midi MIDI channel it belongs to.
           * @param [out] fp Variable that receives the output, -1 to +1.
           */
          SOFT_LFO_C (byte midi, float* fp);
    /**
     * @brief Move the wave forward by the time since the last pass and store the output.
     */
    void  Process       ();
    /**
     * @brief Set the frequency and restart the wave.
     * @param [in] val Frequency in Hz.  0 is ignored.
     */
    void  SetFrequency  (float val);
    /**
     * @brief Get the MIDI channel.
     * @return MIDI channel the oscillator belongs to.
     */
    byte  Midi          ()         { return (_Midi); }
    };

//#######################################################################
/**
 * @class LFO_STACK_C
 * @brief A set of oscillators with one output for each MIDI channel.
 * @details Channels are numbered from 1.  Create an oscillator before setting its frequency.
 * @warning Channel numbers are not checked against the size given to the constructor.
 */
class LFO_STACK_C
    {
private:
    std::deque<SOFT_LFO_C>  _Lfo;           ///< The oscillators
    float*                  _pOutputs;      ///< One output for each MIDI channel

public:
                /**
                 * @brief Make room for the outputs.  No oscillators are created.
                 * @param [in] voice_count Highest MIDI channel that will be used.
                 */
                LFO_STACK_C     (int voice_count);
    /**
     * @brief Run all oscillators.  Call this on every pass of loop ().
     */
    void        Process         ();
    /**
     * @brief Create the oscillator of a channel if it does not exist yet.
     * @param [in] midi MIDI channel, from 1.  0 is ignored.
     */
    void        Create          (byte midi);
    /**
     * @brief Remove the oscillator of a channel.  Its output keeps its last value.
     * @param [in] midi MIDI channel.
     */
    void        Remove          (byte midi);
    /**
     * @brief Find the oscillator of a channel.
     * @param [in] midi MIDI channel.
     * @return The oscillator, or nullptr if it was not created.  Not valid after Create or Remove.
     */
    SOFT_LFO_C* GetLFO          (byte midi);
    /**
     * @brief Set the frequency of a channel.  Ignored if it has no oscillator.
     * @param [in] midi MIDI channel.
     * @param [in] val Frequency in Hz.  0 is ignored.
     */
    void        SetFrequency    (byte midi,  float val);
    /**
     * @brief Get the output of a channel.
     * @param [in] midi MIDI channel, from 1.
     * @return Pointer to the output, -1 to +1.  It stays valid and can be given to
     *         ENVELOPE_C::TremoloPointer.
     */
    float*      Output          (byte midi)                 { return (&(_pOutputs[midi - 1])); }
    };

