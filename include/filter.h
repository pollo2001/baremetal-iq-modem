#ifndef FILTER_H
#define FILTER_H
#define TAPS 5

// Shared real coefficients (symmetric low-pass / pulse-shaping shape)
// Example numbers that add up to 1.0
const float coeffs[TAPS] = {0.0625f, 0.25f, 0.375f, 0.25f, 0.0625f};

#endif