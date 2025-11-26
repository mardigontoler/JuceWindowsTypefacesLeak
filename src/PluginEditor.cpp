#include "PluginEditor.h"
#include "PluginProcessor.h"

#include "BinaryData.h"

#include <juce_graphics/juce_graphics.h>
#include <algorithm>

using namespace juce;

AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    ignoreUnused (processorRef);

    setSize (600, 600);
    myFont = loadFont();
}

void AudioPluginAudioProcessorEditor::paint (Graphics& g)
{
    g.setColour(Colours::black);
    g.fillRect(getLocalBounds());
    g.setFont(myFont);
    g.setColour(Colours::white);
    g.drawText("Hello World", getLocalBounds(), Justification::topLeft, false);
}

juce::Font AudioPluginAudioProcessorEditor::loadFont()
{
    juce::Font font{ FontOptions{
        Typeface::createSystemTypefaceFor(BinaryData::Inter_18ptRegular_ttf, BinaryData::Inter_18ptRegular_ttfSize)
    } };
    return font;
}
