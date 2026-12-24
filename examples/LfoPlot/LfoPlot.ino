// LfoPlot
//
// Runs two software LFOs and prints them for the Arduino Serial Plotter.
// No other hardware is needed.

#include <ZynthTime.h>
#include <SoftLFO.h>

#define HEARTBEAT_PIN   2       // GPIO for the heartbeat LED.  Change to suit your board.

static LFO_STACK_C Lfo (2);     // room for MIDI channels 1 and 2

//#######################################################################
void setup ()
    {
    Serial.begin (115200);
    ZyTime.Begin     (HEARTBEAT_PIN, HIGH);     // required before Start () and End ()
    Lfo.Create       (1);
    Lfo.SetFrequency (1, 0.5f);
    Lfo.Create       (2);
    Lfo.SetFrequency (2, 2.0f);
    ZyTime.Start ();            // first call only sets the starting point
    }

//#######################################################################
void loop ()
    {
    ZyTime.Start ();            // measure the time since the last pass
    Lfo.Process  ();
    Serial.printf ("slow:%.3f,fast:%.3f\n", *Lfo.Output (1), *Lfo.Output (2));
    ZyTime.End   ();
    delay (10);
    }
