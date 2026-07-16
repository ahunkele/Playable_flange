#pragma once
#include <vector>
#include <cmath>
#include <algorithm>

class CombFilter
{
public:
    void prepare(double sampleRate, int maxDelayMs = 500)
    {
        sampleRate_ = sampleRate;

        // Size ring buffer to cover the lowest MIDI note (~8.18 Hz) at max sample rate
        size_t maxSamples = static_cast<size_t>(sampleRate * maxDelayMs / 1000.0) + 2;

        // Round up to next power of two for fast modulo
        size_t size = 1;
        while (size < maxSamples)
            size <<= 1;

        buffer_.assign(size, 0.0f);
        bufferMask_ = size - 1;
        writePos_   = 0;

        dcBlockX_ = 0.0f;
        dcBlockY_ = 0.0f;

        // Default to A4 until a MIDI note arrives
        setDelayFromFrequency(440.0);
    }

    void setDelayFromFrequency(double frequencyHz)
    {
        if (frequencyHz <= 0.0 || sampleRate_ <= 0.0)
            return;

        double delaySamples = sampleRate_ / frequencyHz;

        // Clamp to valid buffer range
        delaySamples = std::max(1.0, std::min(delaySamples, static_cast<double>(buffer_.size() - 1)));

        delayInt_  = static_cast<size_t>(delaySamples);
        delayFrac_ = static_cast<float>(delaySamples - static_cast<double>(delayInt_));
    }

    void setFeedback(float feedback)
    {
        feedback_ = std::max(0.0f, std::min(feedback, 0.99f));
    }

    float processSample(float input)
    {
        // Linear interpolation between two read positions
        float readA = buffer_[(writePos_ - delayInt_) & bufferMask_];
        float readB = buffer_[(writePos_ - delayInt_ - 1) & bufferMask_];
        float delayed = readA + delayFrac_ * (readB - readA);

        // IIR comb: store output (not input) for resonance
        float out = input + feedback_ * delayed;
        buffer_[writePos_] = out;
        writePos_ = (writePos_ + 1) & bufferMask_;

        // DC blocking one-pole HPF — prevents runaway at high feedback
        dcBlockY_ = out - dcBlockX_ + 0.9975f * dcBlockY_;
        dcBlockX_ = out;

        return dcBlockY_;
    }

    void reset()
    {
        std::fill(buffer_.begin(), buffer_.end(), 0.0f);
        writePos_  = 0;
        dcBlockX_  = 0.0f;
        dcBlockY_  = 0.0f;
    }

private:
    std::vector<float> buffer_;
    size_t             bufferMask_ { 0 };
    size_t             writePos_   { 0 };
    size_t             delayInt_   { 100 };
    float              delayFrac_  { 0.0f };
    float              feedback_   { 0.85f };
    double             sampleRate_ { 44100.0 };
    float              dcBlockX_   { 0.0f };
    float              dcBlockY_   { 0.0f };
};
