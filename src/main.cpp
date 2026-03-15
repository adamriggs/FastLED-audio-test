#include "FastLED.h"
#include "fl/audio_input.h"
// #include "fl/audio.h"
// #include "fl/audio_reactive.h"

#define NUM_LEDS 256
CRGB leds[NUM_LEDS];
fl::shared_ptr<fl::AudioProcessor> audio;

void setup()
{
	FastLED.addLeds<WS2812B, 2, GRB>(leds, NUM_LEDS);

	// One line: create mic + auto-pump task
	auto config = fl::AudioConfig::CreateInmp441(/*WS*/ 7, /*SD*/ 5, /*CLK*/ 6, fl::Right);
	audio = FastLED.add(config);

	// React to music
	audio->onBeat([]
				  { fill_solid(leds, NUM_LEDS, CRGB::White); });
	audio->onBass([](float level)
				  { fill_solid(leds, NUM_LEDS, CHSV(level * 160, 255, 255)); });
	audio->onSilenceStart([]
						  { fill_solid(leds, NUM_LEDS, CRGB::Black); });
}

void loop()
{
	fadeToBlackBy(leds, NUM_LEDS, 20);
	FastLED.show(); // Audio is auto-pumped here
}