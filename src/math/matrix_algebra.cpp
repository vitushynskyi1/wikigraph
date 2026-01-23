#include "runtime_structures.h"
#include <thread>
#include <vector>
#include <numeric>
#include <immintrin.h>

float dot_p(const Vector& a, const Vector& b) {
    const size_t n = a.size();
    const auto hw = static_cast<size_t>(std::thread::hardware_concurrency());
    const size_t block = (n + hw - 1) / hw;

    float partial[hw];
    std::thread threads[hw];

    for (size_t t = 0; t < hw; ++t) {
        size_t begin = t * block;
        size_t end = std::min(begin + block, n);

        threads[t] = std::thread([&, begin, end, t] {
            size_t i = begin;
            __m256 sum_1 = _mm256_setzero_ps();
            for (; i + 8 <= end; i += 8) {
                __m256 v_a = _mm256_load_ps(a.raw() + i);
                __m256 v_b = _mm256_load_ps(b.raw() + i);
                sum_1 = _mm256_fmadd_ps(v_a, v_b, sum_1);
            }

            __m128 low = _mm256_castps256_ps128(sum_1);
            __m128 high = _mm256_castps256_ps128(sum_1);

            __m128 sum_2 = _mm_add_ps(low, high);

            sum_2 = _mm_hadd_ps(sum_2, sum_2);
            sum_2 = _mm_hadd_ps(sum_2, sum_2);

            float sum_3 = _mm_cvtss_f32(sum_2);

            for (; i < end; ++i)
                sum_3 += a[i] * b[i];

            partial[t] = sum_3;
        });
    }

    for (auto& thread : threads) thread.join();

    return std::reduce(partial, partial + hw, 0.0f);
}

void 

