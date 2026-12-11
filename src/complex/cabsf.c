/* cabsf (C11 §7.3.8.1): the modulus, hypotf(crealf z, cimagf z) — no overflow or underflow on the
   way, and an infinite part makes it +∞ even beside a NaN (Annex G.6p6 via F.10.4.3). */
#include <complex.h>
#include <math.h>

float cabsf(float complex z)
{
    return hypotf(crealf(z), cimagf(z));
}
