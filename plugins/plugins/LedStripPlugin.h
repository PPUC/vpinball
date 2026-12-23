// license:GPLv3+

#pragma once

// LED strips a host defines and plays effects on, for a plugin that has a device
// with addressable LED channels: the DMDUtil plugin with a PPUCDMD on SPI. The
// host decides what the strips show, the device runs the effects.
//
// Sent by the host on the main thread. A receiver copies what it needs. What the
// device cannot do is ignored, as is everything if there is no such device.

#include <stdint.h>

#define LEDSTRIPPI_NAMESPACE "LedStrip"

// Define the strip on a channel, as LedStripMsg. All its segments are dark until
// they get an effect. leds == 0 gives the channel back to the device's own
// setting.
#define LEDSTRIPPI_MSG_SET_STRIP "SetStrip:1"

// Start an effect on a segment of a defined strip, as LedStripEffectMsg. It plays
// until the next one; the same effect again starts anew.
#define LEDSTRIPPI_MSG_SET_EFFECT "SetEffect:1"

#define LEDSTRIPPI_MAX_SEGMENTS 10

typedef struct LedStripMsg
{
   uint32_t channel; // 0 based
   uint32_t leds;
   uint32_t ledType; // A NEO_* value of Adafruit_NeoPixel, for example 0x52 for GRB
   uint32_t brightness; // 0 to 255
   uint32_t segmentCount; // 0: one segment over the whole strip
   struct
   {
      uint32_t first; // LEDs, 0 based
      uint32_t last;
   } segments[LEDSTRIPPI_MAX_SEGMENTS];
} LedStripMsg;

typedef struct LedStripEffectMsg
{
   uint32_t channel;
   uint32_t segment; // 0 based
   uint32_t mode; // A WS2812FX FX_MODE_* value, 0 for a static color
   uint32_t speed; // WS2812FX speed
   uint32_t options; // WS2812FX segment options
   uint32_t colors[3]; // 0xWWRRGGBB
} LedStripEffectMsg;
