//#######################################################################
// Module:     Envelope.h
// Descrption: Envelope processor
// Creator:    markeby
// Date:       6/25/2024
//#######################################################################
/**
 * @file Envelope.h
 * @brief ADSR envelopes that drive D/A channels.
 * @details The envelopes take their time from #ZyTime and write to #I2cDevices.  Both must be
 *          started before an envelope is created.
 * @author Mark Ebersole (markeby)
 * @date 2024-06-25
 * @copyright MIT License.  See the LICENSE file.
 */
#pragma once
#include <Arduino.h>
#include <deque>

//###########################################
// Envelope selection bytes
//###########################################
/**
 * @enum ENV_CTRL_E
 * @brief What controls a level.  For use by the sketch; the library does not use it.
 */
enum class ENV_CTRL_E : int
    {
    FIXED = 0,      ///< Fixed value
    ENVELOPE = 1,   ///< Envelope
    MODULATE = 2,   ///< Modulation
    MODWHEEL = 3    ///< Modulation wheel
    };

//###########################################
// Envelope states
//###########################################
/**
 * @enum ESTATE
 * @brief Stages of an envelope.  Also selects a setting in ENVELOPE_C::SetTime and ENVELOPE_C::SetLevel.
 */
enum class ESTATE
    {
    IDLE = 0,       ///< Not running
    START,          ///< About to start.  Selects the base level.
    ATTACK,         ///< Moving from the base to the peak level
    DECAY,          ///< Moving from the peak to the sustain level
    SUSTAIN,        ///< Holding the sustain level
    RELEASE         ///< Moving back to the base level
    };

//###########################################
// Damper modes
//###########################################
/**
 * @enum DAMPER_MODE
 * @brief How the damper pedal affects the release.
 */
enum class DAMPER_MODE : byte
    {
    OFF = 0,        ///< The pedal is ignored and the release always runs
    NORMAL,         ///< The release runs only while the pedal is down, otherwise the note stops at once
    INVERT,         ///< The release runs only while the pedal is up, otherwise the note stops at once
    MAX             ///< Number of modes.  Not a mode itself.
    };

//###########################################
// Default output scaling macro
//###########################################
/// @bug Incomplete, so it does not compile when used.  Nothing uses it.
#define FromUnityDA(vf) (vf * )

//#######################################################################
/**
 * @class ENVELOPE_C
 * @brief One ADSR envelope that controls one D/A channel.
 * @details Create envelopes with ENV_GENERATOR_C::NewADSR.  All levels are fractions from 0 to 1
 *          and all times are in milliseconds.
 *
 *          An envelope can work in two ways.  Normally it starts from 0, as for an amplifier.
 *          With SetDualUse it moves between a base and a peak level, as for a filter.
 */
class ENVELOPE_C
    {
private:
    // State change
    int         _Active;            ///< Not zero while running
    bool        _TriggerEnd;        ///< The release was requested

    // Runtime state
    byte&       _UseCount;          ///< User's counter of running envelopes
    ESTATE      _State;             ///< Current stage
    float       _LevelDelta;        ///< Distance from the base to the peak level, for SetModulationLevel
    float       _LoopTimer;         ///< Time until the next restart in mSec

    bool        _Updated;           ///< The output must be sent
    bool        _PeakLevel;         ///< The sustain is as high as the peak
    float*      _TremoloOuput;      ///< Tremolo source, -1 to +1

    // User supplied inputs
    bool        _DualUse;           ///< The output rests at the base level instead of 0
    bool        _UseTremolo;        ///< Tremolo is on
    DAMPER_MODE _DamperMode;        ///< How the damper pedal is used
    float       _Top;               ///< Peak level, 0 to 1
    float       _Bottom;            ///< Base level, 0 to 1
    float       _SetSustain;        ///< Sustain as set by the user, 0 to 1
    float       _AttackTime;        ///< Attack time in mSec
    float       _DecayTime;         ///< Decay time in mSec
    float       _ReleaseTime;       ///< Release time in mSec
    bool        _Damper;            ///< The damper pedal is down
    float       _TremoloMaxLevel;   ///< Tremolo depth, 0 to 1
    float       _TremoloWheelLevel; ///< Modulation wheel position, 0 to 1
    float       _TremoloWheel;      ///< The modulation wheel controls the depth
    bool        _TremoloInvert;     ///< The tremolo wave is inverted
    float       _LoopTime;          ///< Time between restarts in mSec
    bool        _Looper;            ///< Restarting is on

    // runtime calculations
    float       _Delta;             ///< Distance to move in the current stage
    float       _Sustain;           ///< Sustain level actually used, 0 to 1
    bool        _NoDecay;           ///< The decay is too short and is skipped
    float       _Timer;             ///< Time in the current stage in mSec
    float       _TargetTime;        ///< Length of the attack in mSec
    float       _Current;           ///< Current level, 0 to 1

    // Fixed parameters at initialization
    String      _Name;              ///< Name for debug output
    byte        _Index;             ///< Voice number for debug output, from 1
    uint16_t    _DevicePortIO;      ///< D/A channel number
    float       _DeviceRange;       ///< D/A value for a level of 1

public:
                /**
                 * @brief Create an envelope and set its output to 0.
                 * @param [in] index Voice number from 0, shown in debug output.
                 * @param [in] name Name shown in debug output.
                 * @param [in] device D/A channel number in #I2cDevices.
                 * @param [in] device_rang D/A value for a level of 1, for example 4095 for 12 bits.
                 * @param [in,out] usecount Counter that goes up when the envelope starts and down when it finishes.
                 *                 It is kept by reference, so it must exist as long as the envelope does.
                 */
                ENVELOPE_C          (uint8_t index, String name, uint16_t device, uint16_t device_rang, uint8_t& usecount);
    /**
     * @brief Stop at once and set the output to the base level.
     */
    void        Clear               ();
    /**
     * @brief Move the envelope forward by the time since the last pass.  ENV_GENERATOR_C::Loop calls this.
     */
    void        Process             ();
    /**
     * @brief Write a value to the D/A channel directly, without changing the envelope.
     * @param [in] data D/A value.
     */
    void        SetOverride         (uint16_t data);
    /**
     * @brief Send the level to the D/A channel if it has changed, with tremolo applied.
     */
    void        Update              ();
    /**
     * @brief Start the envelope.  Ignored if it is already running or its peak level is 0.
     */
    void        Start               ();
    /**
     * @brief Start again from the base level while the envelope is running.
     */
    void        ReStart             ()                  { _State = ESTATE::START; _LoopTimer = _LoopTime; }
    /**
     * @brief Begin the release.  Ignored if the envelope is not running.
     */
    void        End                 ();
    /**
     * @brief Set the time of a stage.
     * @param [in] state ESTATE::ATTACK, ESTATE::DECAY or ESTATE::RELEASE.  Others are ignored.
     * @param [in] time Time in milliseconds.
     * @note A decay shorter than 8 ms is skipped, and the peak level is then held until the release.
     */
    void        SetTime             (ESTATE state, float time);
    /**
     * @brief Set a level.
     * @param [in] state ESTATE::START for the base, ESTATE::ATTACK for the peak, ESTATE::DECAY or
     *             ESTATE::SUSTAIN for the sustain.  Others are ignored.
     * @param [in] percent Level from 0 to 1.  The sustain is a fraction of the way from the base to the peak.
     */
    void        SetLevel            (ESTATE state, float percent);
    /**
     * @brief Choose whether the output rests at the base level or at 0.
     * @param [in] sel True to use the base level, which also turns tremolo off.  False to set the base to 0.
     */
    void        SetDualUse          (bool sel);
    /**
     * @brief Set the output directly to a point between the base and peak levels.
     * @details For use in dual use mode while the envelope is not running.
     * @param [in] lvl Position from 0 for the base to 1 for the peak.
     */
    void        SetModulationLevel  (float lvl);
    /**
     * @brief Get the D/A channel.
     * @return D/A channel number in #I2cDevices.
     */
    uint16_t    GetPortIO           ()                  { return (_DevicePortIO); }  // Return D/A channel number
    /**
     * @brief Choose how the damper pedal affects the release.
     * @param [in] mode Damper mode.
     */
    void        SetDamperMode       (DAMPER_MODE mode)  { _DamperMode = mode; }
    /**
     * @brief Set the state of the damper pedal.
     * @param [in] state True while the pedal is down.
     */
    void        Damper              (bool state)        { _Damper = state; }
    /**
     * @brief Set the depth of the tremolo.
     * @param [in] lvl Depth from 0 for none to 1 for full.
     */
    void        TremoloMax          (float lvl)         { _TremoloMaxLevel = lvl; }
    /**
     * @brief Connect a tremolo source, or turn tremolo off.
     * @param [in] pf Oscillator output from -1 to +1, normally from LFO_STACK_C::Output, or nullptr for off.
     */
    void        TremoloPointer      (float* pf)         { _TremoloOuput = pf; _UseTremolo = ( pf != nullptr ) ? true : false; }
    /**
     * @brief Choose whether the modulation wheel controls the tremolo depth.  Sets the wheel level to 0.
     * @param [in] state True to use the wheel.
     */
    void        TremoloWheel        (bool state)        { _TremoloWheel = state;  _TremoloWheelLevel = 0.0f; }
    /**
     * @brief Set the position of the modulation wheel.
     * @param [in] val Position from 0 to 1.
     */
    void        TremoloWheelLevel   (float val)         { _TremoloWheelLevel = val; }
    /**
     * @brief Turn the tremolo wave upside down.
     * @param [in] state True to invert.
     */
    void        TremoloInvert       (bool state)        { _TremoloInvert = state; }
    /**
     * @brief Make the envelope restart by itself while it is running.
     * @param [in] time Time between starts in milliseconds.  Less than 0.002 turns it off.
     */
    void        SetLooper           (float time);

    /**
     * @brief Check whether the envelope is running.
     * @return Not zero while it is running, including the release.
     */
    int IsActive (void)
        { return (_Active); }
    };  // end ENVELOPE_C

//#######################################################################
/**
 * @class ENV_GENERATOR_C
 * @brief Creates the envelopes and runs them.
 * @details The library creates one object of this class, #EnvelopeGenerator.
 */
class ENV_GENERATOR_C
    {
private:
    std::deque<ENVELOPE_C>  _Envelopes;     ///< All envelopes.  A deque, so that pointers to them stay valid.

public:
                /**
                 * @brief Create the generator with no envelopes.
                 */
                ENV_GENERATOR_C (void);
    /**
     * @brief Create an envelope.
     * @details I2C_INTERFACE_C::Begin must have run first, because this sets the D/A channel to 0.
     * @param [in] index Voice number from 0, shown in debug output.
     * @param [in] name Name shown in debug output.
     * @param [in] device D/A channel number in #I2cDevices.
     * @param [in] device_range D/A value for a level of 1, for example 4095 for 12 bits.
     * @param [in,out] usecount Counter of running envelopes.  It must exist as long as the envelope does.
     * @return The new envelope, which exists as long as the generator.
     */
    ENVELOPE_C* NewADSR         (uint8_t index, String name, uint16_t device, uint16_t device_range, uint8_t& usecount);
    /**
     * @brief Turn debug output of all envelopes on or off.
     * @param [in] state True for on.  It needs #DEBUG_SYNTH at compile time.
     */
    void        Debug           (bool state);
    /**
     * @brief Run all envelopes and send every changed value to the I2C devices.
     * @details Call this on every pass of loop ().
     */
    void        Loop            (void);
    };

//#######################################################################
/// The envelope generator.
extern ENV_GENERATOR_C  EnvelopeGenerator;


