// Checks every factory preset against the real parameter layout: ids exist, values are inside each parameter's range,
// choice/int values are whole numbers, names are unique and each preset has a phrase.
#include <juce_audio_processors/juce_audio_processors.h>
#include <cmath>
#include <cstdio>
#include <set>
#include <string>
#include "Parameters.h"
#include "FactoryPresets.h"

namespace
{
struct DummyProcessor final : juce::AudioProcessor
{
    DummyProcessor() : apvts (*this, nullptr, "PARAMS", epinox::createLayout()) {}
    const juce::String getName() const override { return "dummy"; }
    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
    double getTailLengthSeconds() const override { return 0.0; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    juce::AudioProcessorEditor* createEditor() override { return nullptr; }
    bool hasEditor() const override { return false; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}
    juce::AudioProcessorValueTreeState apvts;
};
} // namespace

int main()
{
    juce::ScopedJuceInitialiser_GUI init;
    DummyProcessor proc;
    int failures = 0;
    std::set<std::string> names;
    const auto& list = epinox::factoryPresets();

    for (const auto& preset : list)
    {
        auto fail = [&] (const juce::String& why) { std::printf ("FAIL  %s: %s\n", preset.name, why.toRawUTF8()); ++failures; };

        if (! names.insert (preset.name).second) fail ("duplicate name");
        if (juce::String (preset.phrase).trim().isEmpty()) fail ("empty phrase");

        std::set<std::string> ids;
        for (const auto& kv : preset.values)
        {
            if (! ids.insert (kv.first).second) fail (juce::String ("repeats ") + kv.first);
            auto* param = proc.apvts.getParameter (kv.first);
            if (param == nullptr) { fail (juce::String ("unknown id ") + kv.first); continue; }
            if (! std::isfinite (kv.second)) { fail (juce::String ("not finite ") + kv.first); continue; }

            const auto range = proc.apvts.getParameterRange (kv.first);
            if (kv.second < range.start - 1.0e-4f || kv.second > range.end + 1.0e-4f)
                fail (juce::String (kv.first) + " = " + juce::String (kv.second) + " outside " + juce::String (range.start) + ".." + juce::String (range.end));

            const bool whole = dynamic_cast<juce::AudioParameterChoice*> (param) != nullptr
                            || dynamic_cast<juce::AudioParameterInt*> (param) != nullptr
                            || dynamic_cast<juce::AudioParameterBool*> (param) != nullptr;
            if (whole && std::abs (kv.second - std::round (kv.second)) > 1.0e-4f)
                fail (juce::String (kv.first) + " must be a whole number");
        }
    }

    std::printf ("%d factory presets checked, %d failures\n", (int) list.size(), failures);
    if (list.size() < 765) { std::printf ("FAIL  expected at least 765 presets\n"); ++failures; }
    std::printf (failures == 0 ? "ALL CHECKS PASSED (0 failed)\n" : "SOME CHECKS FAILED\n");
    return failures == 0 ? 0 : 1;
}
