float rsqrt(float x) {
    const float three_halfs = 1.5F;

    long bits = *(long *)&x;
    bits = 0x5f3759df - (bits >> 1);
    float res = *(float*)&bits;
    res = res * (three_halfs - (x *0.5F*res*res));

    return res;
}