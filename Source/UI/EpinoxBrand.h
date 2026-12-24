// EPINOX MUSIC - marca compartilhada entre os plugins (mesmo arquivo em todos os repositorios).
// - Paleta: preto profundo + verde neon EPINOX.
// - Logo: imagem EPINOX (arco + letras, PNG com transparencia) e, ao lado, o nome do plugin desenhado com letras
//   finas e geometricas no estilo do logo (sem fonte), ocupando a mesma largura e na mesma altura/base do EPINOX.
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace epinox::brand {

// ---------------------------------------------------------------- paleta
inline const juce::Colour kBg{0xff06080a}, kPanel{0xff0d1114}, kPanel2{0xff11171b}, kEdge{0xff1f2a2c}, kEdgeHi{0xff2c3d3a};
inline const juce::Colour kNeon{0xff39ff6a}, kNeonDim{0xff1d7a3d}, kLime{0xffb8ff3a}, kMint{0xff2fe0a8}, kText{0xffe8efe9}, kDim{0xff7f8c86};

// ---------------------------------------------------------------- letras finas (A-Z usadas pelos plugins Epinox)
// (x, y) = canto superior esquerdo; w = largura; h = altura das maiusculas.
inline juce::Path thinGlyph(juce::juce_wchar c, float x, float y, float w, float h) {
    juce::Path p;
    auto P = [&](float u, float v) { return juce::Point<float>(x + u * w, y + v * h); };
    auto line = [&](float u0, float v0, float u1, float v1) { p.startNewSubPath(P(u0, v0)); p.lineTo(P(u1, v1)); };
    switch (c) {
        case 'S':
            p.startNewSubPath(P(0.96f, 0.12f));
            p.cubicTo(P(0.80f, -0.03f), P(0.04f, -0.03f), P(0.04f, 0.25f));
            p.cubicTo(P(0.04f, 0.50f), P(0.96f, 0.47f), P(0.96f, 0.74f));
            p.cubicTo(P(0.96f, 1.03f), P(0.20f, 1.03f), P(0.04f, 0.88f));
            break;
        case 'H': line(0, 0, 0, 1); line(1, 0, 1, 1); line(0, 0.5f, 1, 0.5f); break;
        case 'U':
            p.startNewSubPath(P(0, 0));
            p.lineTo(P(0, 0.62f));
            p.cubicTo(P(0, 1.04f), P(1, 1.04f), P(1, 0.62f));
            p.lineTo(P(1, 0));
            break;
        case 'T': line(0, 0, 1, 0); line(0.5f, 0, 0.5f, 1); break;
        case 'E': line(0, 0, 1, 0); line(0, 0.5f, 1, 0.5f); line(0, 1, 1, 1); break;  // como o E do logo: so as 3 barras
        case 'R':
            p.startNewSubPath(P(0, 1));
            p.lineTo(P(0, 0));
            p.lineTo(P(0.62f, 0));
            p.cubicTo(P(1.02f, 0), P(1.02f, 0.52f), P(0.62f, 0.52f));
            p.lineTo(P(0, 0.52f));
            line(0.55f, 0.52f, 1, 1);
            break;
        case 'F': line(0, 0, 0, 1); line(0, 0, 1, 0); line(0, 0.5f, 0.85f, 0.5f); break;
        case 'X': line(0, 0, 1, 1); line(1, 0, 0, 1); break;
        case 'M': p.startNewSubPath(P(0, 1)); p.lineTo(P(0, 0)); p.lineTo(P(0.5f, 0.72f)); p.lineTo(P(1, 0)); p.lineTo(P(1, 1)); break;
        case 'O': p.addEllipse(x, y, w, h); break;
        case 'I': line(0.5f, 0, 0.5f, 1); break;
        case 'N': p.startNewSubPath(P(0, 1)); p.lineTo(P(0, 0)); p.lineTo(P(1, 1)); p.lineTo(P(1, 0)); break;
        case 'D':
            p.startNewSubPath(P(0, 0));
            p.lineTo(P(0, 1));
            p.lineTo(P(0.45f, 1));
            p.cubicTo(P(1.05f, 1), P(1.05f, 0), P(0.45f, 0));
            p.closeSubPath();
            break;
        case 'V': p.startNewSubPath(P(0, 0)); p.lineTo(P(0.5f, 1)); p.lineTo(P(1, 0)); break;
        case 'G':
            p.startNewSubPath(P(0.96f, 0.16f));
            p.cubicTo(P(0.80f, -0.04f), P(0.02f, -0.05f), P(0.02f, 0.5f));
            p.cubicTo(P(0.02f, 1.05f), P(0.98f, 1.05f), P(0.98f, 0.60f));
            p.lineTo(P(0.55f, 0.60f));
            break;
        case 'P':
            p.startNewSubPath(P(0, 1));
            p.lineTo(P(0, 0));
            p.lineTo(P(0.62f, 0));
            p.cubicTo(P(1.02f, 0), P(1.02f, 0.52f), P(0.62f, 0.52f));
            p.lineTo(P(0, 0.52f));
            break;
        case 'A': p.startNewSubPath(P(0, 1)); p.lineTo(P(0.5f, 0)); p.lineTo(P(1, 1)); line(0.22f, 0.6f, 0.78f, 0.6f); break;
        case 'C':
            p.startNewSubPath(P(0.96f, 0.16f));
            p.cubicTo(P(0.80f, -0.04f), P(0.02f, -0.05f), P(0.02f, 0.5f));
            p.cubicTo(P(0.02f, 1.05f), P(0.80f, 1.04f), P(0.96f, 0.84f));
            break;
        case 'L': line(0, 0, 0, 1); line(0, 1, 1, 1); break;
        case 'K': line(0, 0, 0, 1); line(1, 0, 0.02f, 0.55f); line(0.35f, 0.36f, 1, 1); break;
        case 'B':
            p.startNewSubPath(P(0, 0));
            p.lineTo(P(0, 1));
            p.lineTo(P(0.62f, 1));
            p.cubicTo(P(1.04f, 1), P(1.04f, 0.5f), P(0.6f, 0.5f));
            p.lineTo(P(0, 0.5f));
            p.startNewSubPath(P(0, 0));
            p.lineTo(P(0.55f, 0));
            p.cubicTo(P(0.94f, 0), P(0.94f, 0.5f), P(0.55f, 0.5f));
            break;
        default: break;
    }
    return p;
}

// Escreve `word1` (cor `main`) e `word2` (cor `accent`, com brilho) ocupando exatamente `width`, letras de altura `h`.
inline void drawThinTitle(juce::Graphics& g, const juce::String& word1, const juce::String& word2, float x, float y, float width, float h,
                          juce::Colour main, juce::Colour accent) {
    const int n = word1.length() + word2.length();
    if (n <= 0) return;
    const int slots = word2.isEmpty() ? n - 1 : n - 2 + 3;  // espacos entre letras; entre palavras conta 3x
    float gw = 0.54f * h;  // largura de cada letra
    // nomes curtos (ex.: MIDI): alarga as letras para o espaco entre elas nao passar de 1,5x a letra (max. 0,85 h)
    if (slots > 0 && (width - static_cast<float>(n) * gw) / static_cast<float>(slots) > 1.5f * gw)
        gw = std::min(0.85f * h, width / (static_cast<float>(n) + 1.5f * static_cast<float>(slots)));
    const float gap = slots > 0 ? (width - static_cast<float>(n) * gw) / static_cast<float>(slots) : 0.0f;
    const float thick = std::max(1.0f, 0.065f * h);
    float cx = x;
    auto drawWord = [&](const juce::String& w, juce::Colour col, bool glow) {
        juce::Path all;
        for (int i = 0; i < w.length(); ++i) {
            all.addPath(thinGlyph(w[i], cx, y, gw, h));
            cx += gw + gap;
        }
        if (glow) {
            g.setColour(col.withAlpha(0.22f));
            g.strokePath(all, juce::PathStrokeType(thick * 3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
        g.setColour(col);
        g.strokePath(all, juce::PathStrokeType(thick, juce::PathStrokeType::curved, juce::PathStrokeType::butt));
    };
    drawWord(word1, main, false);
    if (word2.isNotEmpty()) {
        cx += gap * 2.0f;
        drawWord(word2, accent, true);
    }
}

// Cabecalho da marca: logo EPINOX em `logoArea` + divisor + nome do plugin ao lado, mesma largura e mesma base.
// Na imagem do logo as letras EPINOX vao de 1% a 98,9% da largura e de 57,3% a 94,3% da altura.
inline void drawHeader(juce::Graphics& g, const juce::Image& logo, juce::Rectangle<float> logoArea, const juce::String& word1,
                       const juce::String& word2, float scale, bool word1Accent = false) {
    if (logo.isValid()) {
        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        g.drawImage(logo, logoArea, juce::RectanglePlacement::stretchToFit);
    }
    const float top = logoArea.getY() + logoArea.getHeight() * 0.573f, bottom = logoArea.getY() + logoArea.getHeight() * 0.943f;
    const float capH = bottom - top;
    const float lettersW = logoArea.getWidth() * (0.989f - 0.01f);
    g.setColour(kEdgeHi);
    g.fillRect(juce::Rectangle<float>(logoArea.getRight() + 9.0f * scale, top, 1.0f, capH));
    drawThinTitle(g, word1, word2, logoArea.getRight() + 22.0f * scale, top, lettersW, capH,
                  word1Accent ? kNeon : juce::Colour(0xfff1f4f2), kNeon);
}

// Proporcao da imagem do logo (largura / altura) - para calcular a area do logo.
inline constexpr float kLogoAspect = 900.0f / 279.0f;

}  // namespace epinox::brand
