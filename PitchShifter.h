#pragma once
#include <cmath>
#include <vector>
#include <cstddef>

/**
 * Bộ đổi cao độ thời gian thực kiểu "hai đầu đọc" (delay-line, crossfade).
 * Đổi cao độ và cả formant cùng lúc -> giọng nghe như trẻ con / chipmunk khi nâng lên.
 * Không cấp phát khi xử lý, không khoá, độ trễ khoảng nửa cửa sổ (~20 ms).
 */
class PitchShifter
{
public:
    void prepare (double sampleRate, double windowSeconds = 0.04)
    {
        window = (float) std::max (64.0, windowSeconds * sampleRate);
        size_t n = 1;
        while (n < (size_t) window * 4) n <<= 1;
        buf.assign (n, 0.0f);
        mask = n - 1;
        wp = 0;
        phase = 0.0f;
    }

    void reset()
    {
        std::fill (buf.begin(), buf.end(), 0.0f);
        wp = 0;
        phase = 0.0f;
    }

    float getLatencySamples() const noexcept { return window * 0.5f; }

    // ratio > 1: cao hơn, ratio < 1: thấp hơn. ratio = 2^(semitones/12)
    inline float process (float in, float ratio) noexcept
    {
        buf[wp] = in;

        phase += (1.0f - ratio) / window;
        phase -= std::floor (phase);

        float p2 = phase + 0.5f;
        p2 -= std::floor (p2);

        const float out = tap (phase) * hann (phase) + tap (p2) * hann (p2);
        wp = (wp + 1) & mask;
        return out;
    }

    static float semitonesToRatio (float st) noexcept { return std::pow (2.0f, st / 12.0f); }

private:
    inline float hann (float p) const noexcept
    {
        const float s = std::sin (3.14159265f * p);
        return s * s;
    }

    inline float tap (float p) const noexcept
    {
        const float delay = p * window + 1.0f;
        const float pos   = (float) wp - delay;
        const float fl    = std::floor (pos);
        const float frac  = pos - fl;
        const size_t i0   = ((size_t) (long long) fl) & mask;
        const size_t i1   = (i0 + 1) & mask;
        return buf[i0] * (1.0f - frac) + buf[i1] * frac;
    }

    std::vector<float> buf;
    size_t mask = 0, wp = 0;
    float window = 1764.0f;
    float phase = 0.0f;
};
