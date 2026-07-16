#pragma once
#include <cmath>
#include <algorithm>

class Distortion
{
public:
    enum class Mode { Soft = 0, Fold, Crush, Shred };

    void setDrive(float drive)
    {
        drive_ = std::max(0.0f, std::min(drive, 1.0f));
    }

    void setMode(Mode m) { mode_ = m; }

    float processSample(float x) const
    {
        switch (mode_)
        {
            case Mode::Soft:  return soft(x);
            case Mode::Fold:  return fold(x);
            case Mode::Crush: return crush(x);
            case Mode::Shred: return shred(x);
        }
        return x;
    }

private:
    float drive_ { 0.5f };
    Mode  mode_  { Mode::Soft };

    // tanh soft saturation, normalized to [-1,1]
    float soft(float x) const
    {
        float gain = 1.0f + 19.0f * drive_;
        float denom = std::tanh(gain);
        if (denom < 1e-6f) return x;
        return std::tanh(gain * x) / denom;
    }

    // Foldback: drive pushes signal past ±1 threshold, then reflects back —
    // each reflection adds a dense layer of upper harmonics
    float fold(float x) const
    {
        float v = (1.0f + 7.0f * drive_) * x;
        for (int i = 0; i < 8; ++i)
        {
            if      (v >  1.0f) v = 2.0f - v;
            else if (v < -1.0f) v = -2.0f - v;
            else break;
        }
        return v;
    }

    // Bit crusher: drive controls quantization depth (high drive = fewer bits)
    float crush(float x) const
    {
        float bits   = 16.0f - drive_ * 14.0f;   // [2, 16] bits
        float levels = std::pow(2.0f, bits - 1.0f);
        return std::round(x * levels) / levels;
    }

    // Sin waveshaper: high gain turns the input into a dense harmonic storm
    float shred(float x) const
    {
        constexpr float pi = 3.14159265f;
        float gain = 1.0f + 19.0f * drive_;
        return std::sin(gain * x * pi);
    }
};
