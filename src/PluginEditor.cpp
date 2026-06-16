#include "PluginEditor.h"

GainAudioProcessorEditor::GainAudioProcessorEditor(GainAudioProcessor& p)
    : AudioProcessorEditor(&p)
{
    setSize(400, 300);
}

void GainAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkgrey);
    g.setColour(juce::Colours::white);
    g.setFont(20.0f);
    g.drawText("Gain Plugin", getLocalBounds(), juce::Justification::centred);
}

void GainAudioProcessorEditor::resized() {}