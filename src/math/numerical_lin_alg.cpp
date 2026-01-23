#include <cmath>
#include <pmmintrin.h>
#include <smmintrin.h>

#include "runtime_structures.h"

struct reflector_2x2 {
    float h11;
    float h12;
    float h22;
};

inline void fill_reflector_2x2(const float* &vector, reflector_2x2 &r) {
    //TODO: not load not-aligned memory
    //loading v1, v2, 0, 0 into SSE register
    __m128 v = _mm_setzero_ps();
    v = _mm_loadl_pi(v, reinterpret_cast<const __m64 *>(vector));

    //retrieving squares of v's components
    float squares[2]; //first = square of v1, second = square of v2
    _mm_storel_pi(reinterpret_cast<__m64*>(squares), _mm_mul_ps(v, v));

    //calculating <v, v> and -sign(v1)||v||
    __m128 self_product = _mm_dp_ps(v, v, 0b10001100);
    float v_v = _mm_cvtss_f32(self_product);
    float norm = _mm_cvtss_f32(_mm_sqrt_ss(self_product));
    float signed_norm = std::bit_cast<float>(std::bit_cast<int>(norm)^(std::signbit(vector[0])<<31));

    //calculating -2 / <-sign(v1)||v||e_1 + v, -sign(v1)||v||e_1 + v>
    float scalar = -2.0f /( v_v + -2.0f*std::abs(v[0])*norm + v_v);

    v = _mm_set_ps(0.0f, 0.0f, 1.0f, 0.0f);

    r.h11 = v_v -(2.0f*vector[0]* signed_norm) + squares[0];
    r.h12 = -1* signed_norm + vector[0]*vector[1];
    r.h22 = squares[1];
}



void itr_QR(TridiagonalSymmetric &M) {
    float *raw = M.raw();
}
