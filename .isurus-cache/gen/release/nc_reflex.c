#include "isurus_shared.h"
#include "nc_reflex.h"

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wparentheses-equality"
#endif
static int64_t isurus_fn_str_count_single_char____m_nc_reflex_0ea598d54a9f(isurus_str s, isurus_str ch);
static bool isurus_fn_seen_before____m_nc_reflex_0ea598d54a9f(isurus_str s, int64_t idx, isurus_str ch);
static int64_t isurus_fn_hex_nibble____m_nc_reflex_0ea598d54a9f(isurus_str ch);
static int64_t isurus_fn_bucket_hash____m_nc_reflex_0ea598d54a9f(isurus_str key, int64_t seed, int64_t width);
static isurus_str isurus_fn_set_bit____m_nc_reflex_0ea598d54a9f(isurus_str bits, int64_t idx);
static isurus_str isurus_fn_hex_char_to_4bits____m_nc_reflex_0ea598d54a9f(isurus_str ch);
static isurus_str isurus_fn_hash32_bits____m_nc_reflex_0ea598d54a9f(isurus_str tok);

double isurus_fn_math_sqrt(double x) {
    if ((x <= ((double)0.0))) {
        {
            double __isurus_ret = ((double)0.0);
            return __isurus_ret;
        }
    }
    double g = x;
    if ((x > ((double)1.0))) {
        g = (x * ((double)0.5));
    } else {
        g = ((double)1.0);
    }
    int64_t i = ((int64_t)0LL);
    while ((i < ((int64_t)24LL))) {
        g = (((double)0.5) * (g + (x / g)));
        i = (i + ((int64_t)1LL));
    }
    {
        double __isurus_ret = g;
        return __isurus_ret;
    }
}

double isurus_fn_math_log2(double x) {
    isurus_frame_push("math_log2", "main.nc", 51);
    if ((x <= ((double)0.0))) {
        {
            double __isurus_ret = ((double)0.0);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    double v = x;
    double k = ((double)0.0);
    while ((v >= ((double)2.0))) {
        v = (v * ((double)0.5));
        k = (k + ((double)1.0));
    }
    while ((v < ((double)1.0))) {
        v = (v * ((double)2.0));
        k = (k - ((double)1.0));
    }
    double y = ((v - ((double)1.0)) / (v + ((double)1.0)));
    double y2 = (y * y);
    double term = y;
    double sum = ((double)0.0);
    int64_t n = ((int64_t)0LL);
    while ((n < ((int64_t)12LL))) {
        double denom = isurus_i64_to_f64(((((int64_t)2LL) * n) + ((int64_t)1LL)));
        sum = (sum + (term / denom));
        term = (term * y2);
        n = (n + ((int64_t)1LL));
    }
    double ln_v = (((double)2.0) * sum);
    {
        double __isurus_ret = (k + (ln_v * ((double)1.4426950408889634)));
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

double isurus_fn_i64_to_f64(int64_t n) {
    isurus_frame_push("i64_to_f64", "main.nc", 82);
    if ((n == ((int64_t)0LL))) {
        {
            double __isurus_ret = ((double)0.0);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((n < ((int64_t)0LL))) {
        {
            double __isurus_ret = (((double)0.0) - isurus_i64_to_f64(isurus_i64_sub(((int64_t)0LL), n)));
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    double acc = ((double)0.0);
    int64_t rem = n;
    double step = ((double)1.0);
    while ((rem > ((int64_t)0LL))) {
        if (((rem % ((int64_t)2LL)) == ((int64_t)1LL))) {
            acc = (acc + step);
        }
        rem = (rem / ((int64_t)2LL));
        step = (step * ((double)2.0));
    }
    {
        double __isurus_ret = acc;
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

isurus_struct_WelfordState isurus_fn_welford_new(void) {
    {
        isurus_struct_WelfordState __isurus_ret = ((isurus_struct_WelfordState){ .count = ((int64_t)0LL), .mean = ((double)0.0), .m2 = ((double)0.0) });
        return __isurus_ret;
    }
}

isurus_struct_WelfordState isurus_fn_welford_update(isurus_struct_WelfordState s, double x) {
    isurus_frame_push("welford_update", "main.nc", 116);
    int64_t n = isurus_i64_add((s).count, ((int64_t)1LL));
    double nf = isurus_i64_to_f64(n);
    double delta = (x - (s).mean);
    double mean2 = ((s).mean + (delta / nf));
    double delta2 = (x - mean2);
    double m2_2 = ((s).m2 + (delta * delta2));
    {
        isurus_struct_WelfordState __isurus_ret = ((isurus_struct_WelfordState){ .count = n, .mean = mean2, .m2 = m2_2 });
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

double isurus_fn_welford_variance(isurus_struct_WelfordState s) {
    isurus_frame_push("welford_variance", "main.nc", 130);
    if (((s).count < ((int64_t)2LL))) {
        {
            double __isurus_ret = ((double)0.0);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    {
        double __isurus_ret = ((s).m2 / isurus_i64_to_f64(isurus_i64_sub((s).count, ((int64_t)1LL))));
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

double isurus_fn_welford_std(isurus_struct_WelfordState s) {
    isurus_frame_push("welford_std", "main.nc", 137);
    {
        double __isurus_ret = isurus_fn_math_sqrt(isurus_fn_welford_variance(s));
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

double isurus_fn_welford_z_score(isurus_struct_WelfordState s, double x) {
    isurus_frame_push("welford_z_score", "main.nc", 141);
    double sd = isurus_fn_welford_std(s);
    if ((sd <= ((double)0.000000001))) {
        {
            double __isurus_ret = ((double)0.0);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    {
        double __isurus_ret = ((x - (s).mean) / sd);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

isurus_struct_EwmaState isurus_fn_ewma_new(double alpha) {
    isurus_frame_push("ewma_new", "main.nc", 155);
    {
        isurus_struct_EwmaState __isurus_ret = ((isurus_struct_EwmaState){ .alpha = isurus_fn_math_clamp_f64(alpha, ((double)0.01), ((double)1.0)), .value = ((double)0.0), .initialized = false });
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

isurus_struct_EwmaState isurus_fn_ewma_update(isurus_struct_EwmaState s, double x) {
    if ((!(s).initialized)) {
        {
            isurus_struct_EwmaState __isurus_ret = ((isurus_struct_EwmaState){ .alpha = (s).alpha, .value = x, .initialized = true });
            return __isurus_ret;
        }
    }
    double next_v = (((s).alpha * x) + ((((double)1.0) - (s).alpha) * (s).value));
    {
        isurus_struct_EwmaState __isurus_ret = ((isurus_struct_EwmaState){ .alpha = (s).alpha, .value = next_v, .initialized = true });
        return __isurus_ret;
    }
}

isurus_struct_CusumState isurus_fn_cusum_new(double target, double slack, double threshold) {
    {
        isurus_struct_CusumState __isurus_ret = ((isurus_struct_CusumState){ .target = target, .slack = slack, .threshold = threshold, .pos = ((double)0.0), .neg = ((double)0.0) });
        return __isurus_ret;
    }
}

isurus_struct_CusumState isurus_fn_cusum_update(isurus_struct_CusumState s, double x) {
    double p = ((s).pos + ((x - (s).target) - (s).slack));
    if ((p < ((double)0.0))) {
        p = ((double)0.0);
    }
    double n = ((s).neg + (((s).target - x) - (s).slack));
    if ((n < ((double)0.0))) {
        n = ((double)0.0);
    }
    {
        isurus_struct_CusumState __isurus_ret = ((isurus_struct_CusumState){ .target = (s).target, .slack = (s).slack, .threshold = (s).threshold, .pos = p, .neg = n });
        return __isurus_ret;
    }
}

static int64_t isurus_fn_str_count_single_char____m_nc_reflex_0ea598d54a9f(isurus_str s, isurus_str ch) {
    isurus_frame_push("str_count_single_char____m_nc_reflex_0ea598d54a9f", "main.nc", 212);
    int64_t n = isurus_str_len(s);
    int64_t cnt = ((int64_t)0LL);
    int64_t i = ((int64_t)0LL);
    while ((i < n)) {
        isurus_str __isurus_stmp_75 = isurus_str_slice(s, i, (i + ((int64_t)1LL)));
        bool __isurus_cond_76 = isurus_str_eq(__isurus_stmp_75, ch);
        isurus_str_dec(__isurus_stmp_75);
        if (__isurus_cond_76) {
            cnt = isurus_i64_add(cnt, ((int64_t)1LL));
        }
        i = (i + ((int64_t)1LL));
    }
    {
        int64_t __isurus_ret = cnt;
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

static bool isurus_fn_seen_before____m_nc_reflex_0ea598d54a9f(isurus_str s, int64_t idx, isurus_str ch) {
    isurus_frame_push("seen_before____m_nc_reflex_0ea598d54a9f", "main.nc", 225);
    int64_t j = ((int64_t)0LL);
    while ((j < idx)) {
        isurus_str __isurus_stmp_77 = isurus_str_slice(s, j, (j + ((int64_t)1LL)));
        bool __isurus_cond_78 = isurus_str_eq(__isurus_stmp_77, ch);
        isurus_str_dec(__isurus_stmp_77);
        if (__isurus_cond_78) {
            {
                bool __isurus_ret = true;
                isurus_frame_pop();
                return __isurus_ret;
            }
        }
        j = (j + ((int64_t)1LL));
    }
    {
        bool __isurus_ret = false;
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

double isurus_fn_shannon_entropy_bits(isurus_str s) {
    isurus_frame_push("shannon_entropy_bits", "main.nc", 236);
    int64_t n = isurus_str_len(s);
    if ((n <= ((int64_t)1LL))) {
        {
            double __isurus_ret = ((double)0.0);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    double nf = isurus_i64_to_f64(n);
    double ent = ((double)0.0);
    int64_t i = ((int64_t)0LL);
    while ((i < n)) {
        isurus_str ch = isurus_str_slice(s, i, (i + ((int64_t)1LL)));
        if ((!isurus_fn_seen_before____m_nc_reflex_0ea598d54a9f(s, i, ch))) {
            int64_t c = isurus_fn_str_count_single_char____m_nc_reflex_0ea598d54a9f(s, ch);
            double p = (isurus_i64_to_f64(c) / nf);
            if ((p > ((double)0.0))) {
                ent = (ent - (p * isurus_fn_math_log2(p)));
            }
        }
        i = (i + ((int64_t)1LL));
        isurus_str_dec(ch);
    }
    {
        double __isurus_ret = ent;
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

isurus_struct_AimdState isurus_fn_aimd_new(int64_t initial, int64_t min_w, int64_t max_w, int64_t add_step) {
    isurus_frame_push("aimd_new", "main.nc", 271);
    int64_t __isurus_ifres_79;
    if ((add_step < ((int64_t)1LL))) {
        __isurus_ifres_79 = ((int64_t)1LL);
    } else {
        __isurus_ifres_79 = add_step;
    }
    int64_t step = __isurus_ifres_79;
    {
        isurus_struct_AimdState __isurus_ret = ((isurus_struct_AimdState){ .window = isurus_fn_math_clamp_i64(initial, min_w, max_w), .min_window = min_w, .max_window = max_w, .add_step = step });
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

isurus_struct_AimdState isurus_fn_aimd_on_success(isurus_struct_AimdState s) {
    isurus_frame_push("aimd_on_success", "main.nc", 281);
    int64_t w = isurus_fn_math_clamp_i64(isurus_i64_add((s).window, (s).add_step), (s).min_window, (s).max_window);
    {
        isurus_struct_AimdState __isurus_ret = ((isurus_struct_AimdState){ .window = w, .min_window = (s).min_window, .max_window = (s).max_window, .add_step = (s).add_step });
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

isurus_struct_AimdState isurus_fn_aimd_on_congestion(isurus_struct_AimdState s) {
    isurus_frame_push("aimd_on_congestion", "main.nc", 291);
    int64_t w = isurus_fn_math_clamp_i64(((s).window / ((int64_t)2LL)), (s).min_window, (s).max_window);
    {
        isurus_struct_AimdState __isurus_ret = ((isurus_struct_AimdState){ .window = w, .min_window = (s).min_window, .max_window = (s).max_window, .add_step = (s).add_step });
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

int64_t isurus_fn_backoff_full_jitter_ms(int64_t attempt, int64_t base_ms, int64_t cap_ms, double rand_01) {
    isurus_frame_push("backoff_full_jitter_ms", "main.nc", 302);
    int64_t ceiling = base_ms;
    int64_t i = ((int64_t)0LL);
    while (((i < attempt) && (ceiling < cap_ms))) {
        ceiling = isurus_i64_mul(ceiling, ((int64_t)2LL));
        i = (i + ((int64_t)1LL));
    }
    if ((ceiling > cap_ms)) {
        ceiling = cap_ms;
    }
    double r = isurus_fn_math_clamp_f64(rand_01, ((double)0.0), ((double)1.0));
    double target = (isurus_i64_to_f64(ceiling) * r);
    int64_t res = ((int64_t)0LL);
    double acc = ((double)0.0);
    while ((((acc + ((double)1.0)) <= target) && (res < ceiling))) {
        acc = (acc + ((double)1.0));
        res = isurus_i64_add(res, ((int64_t)1LL));
    }
    {
        int64_t __isurus_ret = res;
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

static int64_t isurus_fn_hex_nibble____m_nc_reflex_0ea598d54a9f(isurus_str ch) {
    isurus_frame_push("hex_nibble____m_nc_reflex_0ea598d54a9f", "main.nc", 329);
    if (isurus_str_eq(ch, "0")) {
        {
            int64_t __isurus_ret = ((int64_t)0LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(ch, "1")) {
        {
            int64_t __isurus_ret = ((int64_t)1LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(ch, "2")) {
        {
            int64_t __isurus_ret = ((int64_t)2LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(ch, "3")) {
        {
            int64_t __isurus_ret = ((int64_t)3LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(ch, "4")) {
        {
            int64_t __isurus_ret = ((int64_t)4LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(ch, "5")) {
        {
            int64_t __isurus_ret = ((int64_t)5LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(ch, "6")) {
        {
            int64_t __isurus_ret = ((int64_t)6LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(ch, "7")) {
        {
            int64_t __isurus_ret = ((int64_t)7LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(ch, "8")) {
        {
            int64_t __isurus_ret = ((int64_t)8LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if (isurus_str_eq(ch, "9")) {
        {
            int64_t __isurus_ret = ((int64_t)9LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((isurus_str_eq(ch, "a") || isurus_str_eq(ch, "A"))) {
        {
            int64_t __isurus_ret = ((int64_t)10LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((isurus_str_eq(ch, "b") || isurus_str_eq(ch, "B"))) {
        {
            int64_t __isurus_ret = ((int64_t)11LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((isurus_str_eq(ch, "c") || isurus_str_eq(ch, "C"))) {
        {
            int64_t __isurus_ret = ((int64_t)12LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((isurus_str_eq(ch, "d") || isurus_str_eq(ch, "D"))) {
        {
            int64_t __isurus_ret = ((int64_t)13LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((isurus_str_eq(ch, "e") || isurus_str_eq(ch, "E"))) {
        {
            int64_t __isurus_ret = ((int64_t)14LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    if ((isurus_str_eq(ch, "f") || isurus_str_eq(ch, "F"))) {
        {
            int64_t __isurus_ret = ((int64_t)15LL);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    {
        int64_t __isurus_ret = ((int64_t)0LL);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

static int64_t isurus_fn_bucket_hash____m_nc_reflex_0ea598d54a9f(isurus_str key, int64_t seed, int64_t width) {
    isurus_frame_push("bucket_hash____m_nc_reflex_0ea598d54a9f", "main.nc", 349);
    isurus_str __isurus_stmp_80 = isurus_i64_to_str(seed);
    isurus_str __isurus_stmp_81 = isurus_str_concat("|", key);
    isurus_str tagged = isurus_str_concat(__isurus_stmp_80, __isurus_stmp_81);
    isurus_str_dec(__isurus_stmp_81);
    isurus_str_dec(__isurus_stmp_80);
    isurus_bytes_32 __isurus_b2b_82; isurus_blake2b_256(__isurus_b2b_82.data, (const uint8_t*)(tagged ? tagged : ""), strlen(tagged ? tagged : ""), NULL, 0U);
    isurus_str h = isurus_str_own((char*)isurus_bytes_to_hex((__isurus_b2b_82).data, 32U));
    int64_t val = ((int64_t)0LL);
    int64_t i = ((int64_t)0LL);
    int64_t __isurus_slen_83 = isurus_str_len(h);
    while (((i < ((int64_t)8LL)) && (i < __isurus_slen_83))) {
        isurus_str __isurus_stmp_84 = isurus_str_slice(h, i, (i + ((int64_t)1LL)));
        val = isurus_i64_add(isurus_i64_mul(val, ((int64_t)16LL)), isurus_fn_hex_nibble____m_nc_reflex_0ea598d54a9f(__isurus_stmp_84));
        isurus_str_dec(__isurus_stmp_84);
        i = (i + ((int64_t)1LL));
    }
    if ((val < ((int64_t)0LL))) {
        val = isurus_i64_sub(((int64_t)0LL), val);
    }
    {
        int64_t __isurus_ret = isurus_i64_mod(val, width);
        isurus_str_dec(h);
        isurus_str_dec(tagged);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(h);
    isurus_str_dec(tagged);
    isurus_frame_pop();
}

isurus_struct_BloomFilter isurus_fn_bloom_new(int64_t width) {
    isurus_frame_push("bloom_new", "main.nc", 368);
    int64_t w = isurus_fn_math_clamp_i64(width, ((int64_t)16LL), ((int64_t)1024LL));
    isurus_str s = "";
    int64_t i = ((int64_t)0LL);
    while ((i < w)) {
        s = isurus_str_concat_take(s, "0");
        i = (i + ((int64_t)1LL));
    }
    {
        isurus_struct_BloomFilter __isurus_ret = ((isurus_struct_BloomFilter){ .bits = isurus_str_inc(s), .width = w });
        isurus_str_dec(s);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(s);
    isurus_frame_pop();
}

static isurus_str isurus_fn_set_bit____m_nc_reflex_0ea598d54a9f(isurus_str bits, int64_t idx) {
    isurus_frame_push("set_bit____m_nc_reflex_0ea598d54a9f", "main.nc", 379);
    isurus_str left = isurus_str_slice(bits, ((int64_t)0LL), idx);
    isurus_str right = isurus_str_slice(bits, isurus_i64_add(idx, ((int64_t)1LL)), isurus_str_len(bits));
    isurus_str __isurus_stmp_85 = isurus_str_concat("1", right);
    {
        isurus_str __isurus_ret = isurus_str_concat(left, __isurus_stmp_85);
        isurus_str_dec(__isurus_stmp_85);
        isurus_str_dec(right);
        isurus_str_dec(left);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(right);
    isurus_str_dec(left);
    isurus_frame_pop();
}

isurus_struct_BloomFilter isurus_fn_bloom_add(isurus_struct_BloomFilter bf, isurus_str item) {
    isurus_frame_push("bloom_add", "main.nc", 385);
    isurus_str b = isurus_str_inc((bf).bits);
    int64_t h1 = isurus_fn_bucket_hash____m_nc_reflex_0ea598d54a9f(item, ((int64_t)11LL), (bf).width);
    int64_t h2 = isurus_fn_bucket_hash____m_nc_reflex_0ea598d54a9f(item, ((int64_t)37LL), (bf).width);
    int64_t h3 = isurus_fn_bucket_hash____m_nc_reflex_0ea598d54a9f(item, ((int64_t)97LL), (bf).width);
    { isurus_str __isurus_next_rc_86 = isurus_fn_set_bit____m_nc_reflex_0ea598d54a9f(b, h1); isurus_str_dec(b); b = __isurus_next_rc_86; }
    { isurus_str __isurus_next_rc_87 = isurus_fn_set_bit____m_nc_reflex_0ea598d54a9f(b, h2); isurus_str_dec(b); b = __isurus_next_rc_87; }
    { isurus_str __isurus_next_rc_88 = isurus_fn_set_bit____m_nc_reflex_0ea598d54a9f(b, h3); isurus_str_dec(b); b = __isurus_next_rc_88; }
    {
        isurus_struct_BloomFilter __isurus_ret = ((isurus_struct_BloomFilter){ .bits = isurus_str_inc(b), .width = (bf).width });
        isurus_str_dec(b);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(b);
    isurus_frame_pop();
}

bool isurus_fn_bloom_might_contain(isurus_struct_BloomFilter bf, isurus_str item) {
    isurus_frame_push("bloom_might_contain", "main.nc", 396);
    int64_t h1 = isurus_fn_bucket_hash____m_nc_reflex_0ea598d54a9f(item, ((int64_t)11LL), (bf).width);
    int64_t h2 = isurus_fn_bucket_hash____m_nc_reflex_0ea598d54a9f(item, ((int64_t)37LL), (bf).width);
    int64_t h3 = isurus_fn_bucket_hash____m_nc_reflex_0ea598d54a9f(item, ((int64_t)97LL), (bf).width);
    isurus_str __isurus_stmp_89 = isurus_str_slice((bf).bits, h1, isurus_i64_add(h1, ((int64_t)1LL)));
    bool b1 = isurus_str_eq(__isurus_stmp_89, "1");
    isurus_str_dec(__isurus_stmp_89);
    isurus_str __isurus_stmp_90 = isurus_str_slice((bf).bits, h2, isurus_i64_add(h2, ((int64_t)1LL)));
    bool b2 = isurus_str_eq(__isurus_stmp_90, "1");
    isurus_str_dec(__isurus_stmp_90);
    isurus_str __isurus_stmp_91 = isurus_str_slice((bf).bits, h3, isurus_i64_add(h3, ((int64_t)1LL)));
    bool b3 = isurus_str_eq(__isurus_stmp_91, "1");
    isurus_str_dec(__isurus_stmp_91);
    {
        bool __isurus_ret = ((b1 && b2) && b3);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

static isurus_str isurus_fn_hex_char_to_4bits____m_nc_reflex_0ea598d54a9f(isurus_str ch) {
    isurus_frame_push("hex_char_to_4bits____m_nc_reflex_0ea598d54a9f", "main.nc", 411);
    int64_t v = isurus_fn_hex_nibble____m_nc_reflex_0ea598d54a9f(ch);
    isurus_str __isurus_ifres_92;
    if ((isurus_i64_mod(isurus_i64_div(v, ((int64_t)8LL)), ((int64_t)2LL)) == ((int64_t)1LL))) {
        __isurus_ifres_92 = "1";
    } else {
        __isurus_ifres_92 = "0";
    }
    isurus_str b3 = __isurus_ifres_92;
    isurus_str __isurus_ifres_93;
    if ((isurus_i64_mod(isurus_i64_div(v, ((int64_t)4LL)), ((int64_t)2LL)) == ((int64_t)1LL))) {
        __isurus_ifres_93 = "1";
    } else {
        __isurus_ifres_93 = "0";
    }
    isurus_str b2 = __isurus_ifres_93;
    isurus_str __isurus_ifres_94;
    if ((isurus_i64_mod(isurus_i64_div(v, ((int64_t)2LL)), ((int64_t)2LL)) == ((int64_t)1LL))) {
        __isurus_ifres_94 = "1";
    } else {
        __isurus_ifres_94 = "0";
    }
    isurus_str b1 = __isurus_ifres_94;
    isurus_str __isurus_ifres_95;
    if ((isurus_i64_mod(v, ((int64_t)2LL)) == ((int64_t)1LL))) {
        __isurus_ifres_95 = "1";
    } else {
        __isurus_ifres_95 = "0";
    }
    isurus_str b0 = __isurus_ifres_95;
    isurus_str __isurus_stmp_96 = isurus_str_concat(b1, b0);
    isurus_str __isurus_stmp_97 = isurus_str_concat(b2, __isurus_stmp_96);
    {
        isurus_str __isurus_ret = isurus_str_concat(b3, __isurus_stmp_97);
        isurus_str_dec(__isurus_stmp_97);
        isurus_str_dec(__isurus_stmp_96);
        isurus_str_dec(b0);
        isurus_str_dec(b1);
        isurus_str_dec(b2);
        isurus_str_dec(b3);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(b0);
    isurus_str_dec(b1);
    isurus_str_dec(b2);
    isurus_str_dec(b3);
    isurus_frame_pop();
}

static isurus_str isurus_fn_hash32_bits____m_nc_reflex_0ea598d54a9f(isurus_str tok) {
    isurus_frame_push("hash32_bits____m_nc_reflex_0ea598d54a9f", "main.nc", 420);
    isurus_bytes_32 __isurus_b2b_98; isurus_blake2b_256(__isurus_b2b_98.data, (const uint8_t*)(tok ? tok : ""), strlen(tok ? tok : ""), NULL, 0U);
    isurus_str h = isurus_str_own((char*)isurus_bytes_to_hex((__isurus_b2b_98).data, 32U));
    isurus_str out = "";
    int64_t i = ((int64_t)0LL);
    int64_t __isurus_slen_99 = isurus_str_len(h);
    while (((i < ((int64_t)8LL)) && (i < __isurus_slen_99))) {
        isurus_str __isurus_stmp_100 = isurus_str_slice(h, i, (i + ((int64_t)1LL)));
        isurus_str __isurus_stmp_101 = isurus_fn_hex_char_to_4bits____m_nc_reflex_0ea598d54a9f(__isurus_stmp_100);
        out = isurus_str_concat_take(out, __isurus_stmp_101);
        isurus_str_dec(__isurus_stmp_101);
        isurus_str_dec(__isurus_stmp_100);
        i = (i + ((int64_t)1LL));
    }
    {
        isurus_str __isurus_ret = out;
        isurus_str_dec(h);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(out);
    isurus_str_dec(h);
    isurus_frame_pop();
}

isurus_str isurus_fn_simhash32_bits(isurus_str text) {
    isurus_frame_push("simhash32_bits", "main.nc", 431);
    int64_t n = isurus_str_len(text);
    if ((n == ((int64_t)0LL))) {
        {
            isurus_str __isurus_ret = "00000000000000000000000000000000";
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    int64_t shingles = isurus_i64_sub(n, ((int64_t)2LL));
    if ((shingles < ((int64_t)1LL))) {
        shingles = ((int64_t)1LL);
    }
    isurus_str out = "";
    int64_t bit = ((int64_t)0LL);
    while ((bit < ((int64_t)32LL))) {
        int64_t vote = ((int64_t)0LL);
        int64_t i = ((int64_t)0LL);
        while ((i < shingles)) {
            int64_t __isurus_ifres_102;
            if ((isurus_i64_add(i, ((int64_t)3LL)) <= n)) {
                __isurus_ifres_102 = isurus_i64_add(i, ((int64_t)3LL));
            } else {
                __isurus_ifres_102 = n;
            }
            int64_t end = __isurus_ifres_102;
            isurus_str sh = isurus_str_slice(text, i, end);
            isurus_str hb = isurus_fn_hash32_bits____m_nc_reflex_0ea598d54a9f(sh);
            isurus_str __isurus_stmp_103 = isurus_str_slice(hb, bit, (bit + ((int64_t)1LL)));
            bool __isurus_cond_104 = isurus_str_eq(__isurus_stmp_103, "1");
            isurus_str_dec(__isurus_stmp_103);
            if (__isurus_cond_104) {
                vote = isurus_i64_add(vote, ((int64_t)1LL));
            } else {
                vote = isurus_i64_sub(vote, ((int64_t)1LL));
            }
            i = (i + ((int64_t)1LL));
            isurus_str_dec(hb);
            isurus_str_dec(sh);
        }
        if ((vote >= ((int64_t)0LL))) {
            out = isurus_str_concat_take(out, "1");
        } else {
            out = isurus_str_concat_take(out, "0");
        }
        bit = (bit + ((int64_t)1LL));
    }
    {
        isurus_str __isurus_ret = out;
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_str_dec(out);
    isurus_frame_pop();
}

int64_t isurus_fn_hamming_distance_bits(isurus_str a, isurus_str b) {
    isurus_frame_push("hamming_distance_bits", "main.nc", 465);
    int64_t na = isurus_str_len(a);
    int64_t nb = isurus_str_len(b);
    int64_t __isurus_ifres_105;
    if ((na < nb)) {
        __isurus_ifres_105 = na;
    } else {
        __isurus_ifres_105 = nb;
    }
    int64_t n = __isurus_ifres_105;
    int64_t dist = ((int64_t)0LL);
    int64_t i = ((int64_t)0LL);
    while ((i < n)) {
        isurus_str __isurus_stmp_106 = isurus_str_slice(a, i, (i + ((int64_t)1LL)));
        isurus_str __isurus_stmp_107 = isurus_str_slice(b, i, (i + ((int64_t)1LL)));
        bool __isurus_cond_108 = (!isurus_str_eq(__isurus_stmp_106, __isurus_stmp_107));
        isurus_str_dec(__isurus_stmp_107);
        isurus_str_dec(__isurus_stmp_106);
        if (__isurus_cond_108) {
            dist = isurus_i64_add(dist, ((int64_t)1LL));
        }
        i = (i + ((int64_t)1LL));
    }
    {
        int64_t __isurus_ret = dist;
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

isurus_struct_BanditArm isurus_fn_bandit_new(void) {
    {
        isurus_struct_BanditArm __isurus_ret = ((isurus_struct_BanditArm){ .pulls = ((int64_t)0LL), .total_reward = ((double)0.0) });
        return __isurus_ret;
    }
}

isurus_struct_BanditArm isurus_fn_bandit_update(isurus_struct_BanditArm arm, double reward) {
    isurus_frame_push("bandit_update", "main.nc", 493);
    {
        isurus_struct_BanditArm __isurus_ret = ((isurus_struct_BanditArm){ .pulls = isurus_i64_add((arm).pulls, ((int64_t)1LL)), .total_reward = ((arm).total_reward + reward) });
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

double isurus_fn_bandit_ucb1_score(isurus_struct_BanditArm arm, int64_t total_pulls, double c) {
    isurus_frame_push("bandit_ucb1_score", "main.nc", 500);
    if (((arm).pulls == ((int64_t)0LL))) {
        {
            double __isurus_ret = ((double)1000000000.0);
            isurus_frame_pop();
            return __isurus_ret;
        }
    }
    double avg = ((arm).total_reward / isurus_i64_to_f64((arm).pulls));
    int64_t __isurus_ifres_109;
    if ((total_pulls < ((int64_t)1LL))) {
        __isurus_ifres_109 = ((int64_t)1LL);
    } else {
        __isurus_ifres_109 = total_pulls;
    }
    double tp = isurus_i64_to_f64(__isurus_ifres_109);
    double ln_tp = (isurus_fn_math_log2(tp) * ((double)0.6931471805599453));
    double bonus = (c * isurus_fn_math_sqrt((ln_tp / isurus_i64_to_f64((arm).pulls))));
    {
        double __isurus_ret = (avg + bonus);
        isurus_frame_pop();
        return __isurus_ret;
    }
    isurus_frame_pop();
}

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

