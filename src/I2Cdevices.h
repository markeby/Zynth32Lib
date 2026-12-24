//#######################################################################
// Module:     I2Cdevices.h
// Descrption: Real time I2C bus devices controller
// Creator:    markeby
// Date:       9/4/2023
//#######################################################################
/**
 * @file I2Cdevices.h
 * @brief Analog, digital and EEPROM devices behind I2C multiplexers.
 * @author Mark Ebersole (markeby)
 * @date 2023-09-04
 * @copyright MIT License.  See the LICENSE file.
 */
#pragma once
#include <Arduino.h>

/**
 * @namespace ZYNTH_I2C
 * @brief The I2C device controller and its types.
 */
namespace ZYNTH_I2C
    {
    /// Largest number of analog channels on one board.
    #define MAX_ANALOG_PER_BOARD  8

    //#######################################################################
    /// Bus speed of 400 KHz.
    #define I2C_SPEED_400   400000UL
    /// Bus speed of 800 KHz.
    #define I2C_SPEED_800   800000UL
    /// Bus speed of 1 MHz, normally the fastest that can be used.
    #define I2C_SPEED_1000  1000000UL
    /// Bus speed of 1.7 MHz.
    #define I2C_SPEED_1700  1700000UL
    /// Bus speed of 3.4 MHz.
    #define I2C_SPEED_3400  3400000UL

    //#######################################################################
    /// Size of the EEPROM in bytes.
    #define I2C_EEPROM_SIZE 1024
    /// Size of one EEPROM page in bytes.
    #define I2C_EEPROM_PAGE   16

    //#######################################################################
    /**
     * @enum COMPONENT
     * @brief Supported parts.
     */
    enum COMPONENT
        {
        NULL_COMP = 0,  ///< End of the board table
        TCA9548,        ///< 8 channel I2C multiplexer, up to 400 KHz
        PCA9848,        ///< 8 channel I2C multiplexer, up to 1 MHz
        MCP4728,        ///< 4 channel 12 bit D/A
        MCP47FXBX8,     ///< 8 channel 12 bit D/A
        ADS1115,        ///< 4 channel 16 bit A/D
        PCF8574,        ///< 8 digital outputs without pullups
        PCF8575,        ///< 16 digital outputs without pullups
        MCP23008,       ///< 8 digital outputs with pullups
        TCA9536,        ///< 4 digital outputs with pullups, active low
        AT24C08osc,     ///< 1K byte EEPROM on the voice generator, holds the tuning tables
        };

    //#######################################################################
    /**
     * @struct I2C_LOCATION_T
     * @brief Description of one board, one line in the table given to I2C_INTERFACE_C::Begin.
     */
    typedef struct
        {
        int         Cluster;        ///< Multiplexer chip, 0 to 3
        int         Slice;          ///< Multiplexer output, 0 to 7
        int         Port;           ///< I2C address of the part
        COMPONENT   Component;      ///< Type of part
        int         PackID;         ///< 0 for a board that must be present, any other number for an optional one
        const char* Name;           ///< Name for messages
        } I2C_LOCATION_T;

    /**
     * @brief Function that receives A/D results.
     * @param [in] val Result.  The bits are a signed 16 bit number.
     */
    using CallbackUShort = void (*)(ushort val);

    //#######################################################################
    /**
     * @class I2C_INTERFACE_C
     * @brief Controls all boards on the I2C bus as one list of numbered channels.
     * @details The library creates one object of this class, #I2cDevices.
     *
     *          The boards are described in a table of #I2C_LOCATION_T that ends with #NULL_COMP.
     *          Every board adds channels to one list, numbered from 0 in table order: 8 for
     *          #MCP47FXBX8, 4 for #MCP4728 and #ADS1115, 8 for #PCF8574 and #MCP23008, 16 for
     *          #PCF8575, 4 for #TCA9536 and 4 memory areas for #AT24C08osc.  These numbers are
     *          the "device" in the functions below.
     *
     *          D2Analog and DigitalOut only store a value.  Update sends the changed values, and
     *          ENV_GENERATOR_C::Loop calls it.
     * @warning Only IsPortValid checks the channel number, and it does not check for negative
     *          numbers.  Begin must have run before any other function is used, except SetDebug
     *          and SetCallbackAtoD.
     */
    class I2C_INTERFACE_C
        {
    private:

        /**
         * @struct I2C_BOARD_T
         * @brief State of one board.
         */
        typedef struct
            {
            I2C_LOCATION_T  Board;          ///< Table entry of this board
            bool            Valid;          ///< The board answered in Begin
            uint16_t        NewDataMask;    ///< One bit for each channel that has a new value
            int             NumberDtoA;     ///< Number of D/A channels
            int             NumberAtoD;     ///< Number of A/D channels
            int             NumberDigital;  ///< Number of digital outputs
            int             NumberMemBlocks;  ///< Number of memory areas
            /// Values of the board's channels, seen in different ways
            union
                {
                /// The same values as bytes or bits
                union
                    {
                    uint8_t     ByteData[MAX_ANALOG_PER_BOARD * 2]; ///< As bytes, low byte first
                    uint16_t    BitWord;                            ///< Digital outputs, one bit each
                    };
                uint16_t    DtoA[MAX_ANALOG_PER_BOARD];             ///< D/A values
                uint64_t    DataDtoA[2];                            ///< All D/A values, for clearing
                uint16_t    AtoD[MAX_ANALOG_PER_BOARD / 2];         ///< A/D values
                uint64_t    DataAtoD;                               ///< All A/D values, for clearing
                uint16_t    DataDigital;                            ///< Digital outputs, one bit each
                };
            } I2C_BOARD_T;
        /**
         * @brief One channel and the board it belongs to.
         */
        typedef struct I2C_DEVICE_S
            {
            I2C_BOARD_T*    pBoard;         ///< Board the channel belongs to
            uint16_t*       pDtoA;          ///< D/A value, nullptr for other types
            uint16_t*       pDigital;       ///< Digital outputs of the board, nullptr for other types
            int             Index;          ///< Channel on the board, or the address of a memory area
            int             Size;           ///< Size of a memory area in pages of 16 bytes, 0 for other types
            uint16_t*       pAtoD;          ///< A/D value, nullptr for other types
            uint8_t         DtoAain;        ///< A/D input, 0 to 3
            /// Create an empty channel.
            I2C_DEVICE_S () : pBoard (nullptr), pDtoA (nullptr), pDigital (nullptr), Index (0), Size (0), pAtoD (nullptr), DtoAain (0) {}
            } I2C_DEVICE_T;                 ///< Short name for I2C_DEVICE_S

        I2C_BOARD_T*    _pBoard;                                    ///< All boards
        I2C_DEVICE_T*   _pDevice;                                   ///< All channels
        int             _DeviceCount;                               ///< Number of channels
        int             _BoardCount;                                ///< Number of boards
        ushort          _AtoD_loopDevice;                           ///< A/D channel being converted, 0 for none
        CallbackUShort  _CallbackAtoD;                              ///< User function for A/D results
        int             _CurrentCluster;                            ///< Selected multiplexer chip, -1 for none
        int             _CurrentSlice;                              ///< Selected multiplexer output, -1 for none
        uint8_t         _LastEndT;                                  ///< Result of the last Wire.endTransmission, 0 for success
        bool            _DebugI2C;                                  ///< Debug output is on
        const uint8_t   _AddreassTCA9548[4] = { 0x70, 0x71, 0x72, 0x73 };  ///< TCA9548 address of each cluster
        const uint8_t   _AddreassPCA9848[4] = { 0x71, 0x73, 0x75, 0x77 };  ///< PCA9848 address of each cluster
        const uint8_t*  _AddressMux;                                ///< Address list of the multiplexer in use

        char            _Signature[20];                             ///< Not used

        /**
         * @brief Create the board and channel lists.
         * @param [in] plocation Table of boards, ending with #NULL_COMP.
         */
        void     BuildTables        (I2C_LOCATION_T* plocation);
        /**
         * @brief Declared but not written.  Use ErrorStringI2C.
         * @param [in] err Result code.
         * @return Nothing, as there is no function body.
         */
        char*    ErrorString        (int err);
        /**
         * @brief Connect the bus to the multiplexer output of a board, if it is not already.
         * @param [in] loc Board to connect to.
         */
        void     BusMux             (I2C_LOCATION_T& loc);
        /**
         * @brief Turn off all outputs of the selected multiplexer.
         */
        void     EndBusMux          ();

        /**
         * @brief Select a board and send bytes to it.
         * @param [in] loc Board to send to.
         * @param [in] buff Bytes to send.
         * @param [in] length Number of bytes.
         */
        void     Write              (I2C_LOCATION_T& loc, uint8_t* buff, uint8_t length);
        /**
         * @brief Send one byte to the part on the selected bus.
         * @param [in] port I2C address.
         * @param [in] data Byte to send.
         */
        void     WriteByte          (uint8_t port, uint8_t data);
        /**
         * @brief Write an 8 bit register.
         * @param [in] port I2C address.
         * @param [in] addr Register.
         * @param [in] data Value.
         */
        void     WriteRegisterByte  (uint8_t port, uint8_t addr, uint8_t data);
        /**
         * @brief Write a 16 bit register, high byte first.
         * @param [in] port I2C address.
         * @param [in] addr Register.
         * @param [in] data Value.
         */
        void     WriteRegisterWord  (uint8_t port, uint8_t addr, uint16_t data);
        /**
         * @brief Read a 16 bit register, high byte first.
         * @param [in] port I2C address.
         * @param [in] addr Register.
         * @return Value, or 0 if it could not be read.
         */
        uint16_t ReadRegister16     (uint8_t port, uint8_t addr);
        /**
         * @brief Set up an MCP47FXBX8 and set its outputs to 0.
         * @param [in] loc Board to set up.
         */
        void     Init47FXBX8        (I2C_LOCATION_T& loc);
        /**
         * @brief Set up an MCP4728 and set its outputs to 0.
         * @param [in] loc Board to set up.
         */
        void     Init4728           (I2C_LOCATION_T& loc);
        /**
         * @brief Set the outputs of a PCF8574 or PCF8575 to 0.
         * @param [in] loc Board to set up.
         */
        void     Init857x           (I2C_LOCATION_T& loc);
        /**
         * @brief Set up an MCP23008 as outputs with pullups, all 0.
         * @param [in] loc Board to set up.
         */
        void     Init23008          (I2C_LOCATION_T& loc);
        /**
         * @brief Set up a TCA9536 as outputs.
         * @param [in] loc Board to set up.
         */
        void     Init9536           (I2C_LOCATION_T& loc);
        /**
         * @brief Send the changed D/A values of an MCP47FXBX8.
         * @param [in] board Board to send to.
         */
        void     Write47FXBX8       (I2C_BOARD_T& board);
        /**
         * @brief Set the power on values of an MCP47FXBX8 to 0.  Takes about 160 ms.
         * @param [in] board Board to clear.
         */
        void     EepromClear47FXBX8 (I2C_BOARD_T& board);
        /**
         * @brief Send all four D/A values of an MCP4728.
         * @param [in] board Board to send to.
         */
        void     Write4728          (I2C_BOARD_T& board);
        /**
         * @brief Send the outputs of a PCF8574 or PCF8575.
         * @param [in,out] board Board to send to.
         */
        void     Write857x          (I2C_BOARD_T& board);
        /**
         * @brief Send the outputs of an MCP23008.
         * @param [in] board Board to send to.
         */
        void     Write23008         (I2C_BOARD_T& board);
        /**
         * @brief Send the outputs of a TCA9536, inverted.
         * @param [in] board Board to send to.
         */
        void     Write9536          (I2C_BOARD_T& board);
        /**
         * @brief Read 16 bytes of EEPROM.
         * @param [in] loc Board to read.
         * @param [in] paddress EEPROM address.
         * @param [out] dest Receives 16 bytes.  Not changed if reading fails.
         */
        void     ReadPageEeprom     (I2C_LOCATION_T& loc, int paddress, uint8_t* dest);
        /**
         * @brief Write 16 bytes of EEPROM.  Takes about 30 ms.
         * @param [in] loc Board to write.
         * @param [in] source Bytes to write.
         * @param [in] paddress EEPROM address, a multiple of 16.
         */
        void     WritePageEeprom    (I2C_LOCATION_T& loc, uint8_t* source, int paddress);
        /**
         * @brief Set up an ADS1115 with its power on values and stop reading results.
         * @param [in] loc Board to set up.
         */
        void     Init1115           (I2C_LOCATION_T& loc);
        /**
         * @brief Start one conversion on an ADS1115.
         * @param [in] device A/D channel.
         */
        void     Start1115          (I2C_DEVICE_T& device);
        /**
         * @brief Check whether a board answers.
         * @param [in] board Number of the board in the table.
         * @return True if it does not answer.
         */
        bool     ValidateDevice     (ushort board);

     public:
        /**
         * @brief Create the controller.  No hardware is started.
         */
        I2C_INTERFACE_C (void);
        /**
         * @brief Start the bus, then find and set up all boards.
         * @param [in] plocation Table of boards, ending with #NULL_COMP.
         * @param [in] mux Multiplexer used, #TCA9548 or #PCA9848.
         * @param [in] clock Bus speed in Hz, such as #I2C_SPEED_400.
         * @param [in] sda SDA pin, or -1 for the default pins of the ESP32 board.
         * @param [in] scl SCL pin.  Only used when sda is given.
         * @return Number of boards found, or -1 if the table is empty, mux is not a multiplexer, or
         *         a board with a PackID of 0 is missing.
         */
        int  Begin              (I2C_LOCATION_T* plocation, COMPONENT mux, uint64_t clock, int sda = -1, int scl = -1);
        /**
         * @brief Check whether a channel exists and its board was found.
         * @param [in] device Channel number.
         * @return True if it can be used.
         */
        bool IsPortValid        (short device);
        /**
         * @brief Connect the bus to a multiplexer output, for direct use of Wire.
         * @param [in] cluster Multiplexer chip, 0 to 3.
         * @param [in] slice Multiplexer output, 0 to 7.
         */
        void SetSlice           (int cluster, int slice);
        /**
         * @brief Check for an A/D result and hand it to the callback.  Call this on every pass of loop ().
         * @details The same result is handed over on every pass until StartAtoD is called again.
         */
        void Loop               (void);
        /**
         * @brief Check for an A/D channel.
         * @param [in] device Channel number.
         * @return True if it is an A/D channel and its board was found.
         */
        bool IsAnalogIn         (short device);
        /**
         * @brief Check for a D/A channel.
         * @param [in] device Channel number.
         * @return True if it is a D/A channel and its board was found.
         */
        bool IsAnalogOut        (short device);
        /**
         * @brief Check for a digital output.
         * @param [in] device Channel number.
         * @return True if it is a digital output and its board was found.
         */
        bool IsDigitalOut       (short device);
        /**
         * @brief Check for a memory area.
         * @param [in] device Channel number.
         * @return True if it is a memory area and its board was found.
         */
        bool IsMem              (short device);
        /**
         * @brief Set a D/A channel.  The value is sent by Update.
         * @param [in] device Channel number.  It must be a D/A channel.
         * @param [in] value Value, 0 to 4095 for the 12 bit parts.
         */
        void D2Analog           (short device, ushort value);
        /**
         * @brief Set a digital output.  The value is sent by Update.
         * @param [in] device Channel number.  It must be a digital output.
         * @param [in] value True for on.
         */
        void DigitalOut         (short device, bool value);
        /**
         * @brief Set the power on values of all #MCP47FXBX8 boards to 0.
         * @details Only needed once for a new board, because the values are kept in its EEPROM.
         */
        void InitialDtoAeeprom  ();
        /**
         * @brief Start a conversion.  Loop hands the result to the callback.
         * @param [in] device A/D channel number.
         * @note The result of channel 0 is never handed over, because Loop takes 0 to mean none.
         */
        void StartAtoD          (short device);
        /**
         * @brief Declared but not written.  Using it gives a link error.
         */
        void AnalogClear        (void);
        /**
         * @brief Send all changed values to the boards.
         */
        void Update             (void);
        /**
         * @brief Read a memory area.
         * @param [in] device Channel number.  The four areas of a board hold 16, 256, 16 and 256 bytes.
         * @param [out] dest Receives the whole area.
         */
        void ReadEeprom         (short device, uint8_t* dest);
        /**
         * @brief Write a memory area.  Takes about 30 ms for every 16 bytes.
         * @param [in] device Channel number.  The four areas of a board hold 16, 256, 16 and 256 bytes.
         * @param [in] source Bytes for the whole area.
         */
        void WriteEeprom        (short device, uint8_t* source);
        /**
         * @brief Turn debug output on or off.
         * @param [in] state True for on.  It needs #DEBUG_SYNTH at compile time.
         */
        void SetDebug           (bool state)
        { _DebugI2C = state; }

        //#######################################################################
        /**
         * @brief Set up an #ADS1115 again and stop reading results.
         * @param [in] device Any channel of the board.
         */
        void ResetAnalog (short device)
        { this->Init1115 (_pDevice[device].pBoard->Board); }

        //#######################################################################
        /**
         * @brief Get the size of the board table.
         * @return Number of boards, including any that were not found.
         */
        int  NumBoards (void)
        { return (this->_BoardCount); }

        //#######################################################################
        /**
         * @brief Get the number of channels.
         * @return Number of channels, including those of boards that were not found.
         */
        int GetDeviceCount (void)
        { return (this->_DeviceCount); }

        //#######################################################################
        /**
         * @brief Set the function that receives A/D results.
         * @param [in] fptr Function to call, or nullptr for none.
         */
        void SetCallbackAtoD (CallbackUShort fptr)
        { _CallbackAtoD = fptr; }

        };
    }
//#######################################################################
/// The I2C device controller.
extern  ZYNTH_I2C::I2C_INTERFACE_C         I2cDevices;

