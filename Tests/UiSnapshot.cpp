// Ferramenta de desenvolvimento (nao faz parte do plugin): salva uma imagem da interface sem abrir um DAW.
// Uso: EpinoxUiSnapshot <saida.png>
#include <juce_audio_utils/juce_audio_utils.h>

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();

int main(int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    const juce::File out(juce::File::getCurrentWorkingDirectory().getChildFile(argc > 1 ? argv[1] : "vox-ui.png"));
    std::unique_ptr<juce::AudioProcessor> proc(createPluginFilter());
    proc->prepareToPlay(48000.0, 512);
    std::unique_ptr<juce::AudioProcessorEditor> ed(proc->createEditor());
    auto img = ed->createComponentSnapshot(ed->getLocalBounds(), true, 2.0f);
    out.deleteFile();
    juce::FileOutputStream os(out);
    juce::PNGImageFormat().writeImageToStream(img, os);
    ed.reset();
    std::printf("ok %dx%d\n", img.getWidth(), img.getHeight());
    return 0;
}
