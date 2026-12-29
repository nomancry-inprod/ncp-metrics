#ifndef ISURUS_MOD_NC_REFLEX_H
#define ISURUS_MOD_NC_REFLEX_H
#include "isurus_shared.h"

static inline double isurus_fn_math_abs_f64(double x) {
    if ((x < ((double)0.0))) {
        {
            double __isurus_ret = (((double)0.0) - x);
            return __isurus_ret;
        }
    }
    {
        double __isurus_ret = x;
        return __isurus_ret;
    }
}

static inline double isurus_fn_math_clamp_f64(double x, double lo, double hi) {
    if ((x < lo)) {
        {
            double __isurus_ret = lo;
            return __isurus_ret;
        }
    }
    if ((x > hi)) {
        {
            double __isurus_ret = hi;
            return __isurus_ret;
        }
    }
    {
        double __isurus_ret = x;
        return __isurus_ret;
    }
}

static inline int64_t isurus_fn_math_clamp_i64(int64_t x, int64_t lo, int64_t hi) {
    if ((x < lo)) {
        {
            int64_t __isurus_ret = lo;
            return __isurus_ret;
        }
    }
    if ((x > hi)) {
        {
            int64_t __isurus_ret = hi;
            return __isurus_ret;
        }
    }
    {
        int64_t __isurus_ret = x;
        return __isurus_ret;
    }
}

double isurus_fn_math_sqrt(double x);
double isurus_fn_math_log2(double x);
double isurus_fn_i64_to_f64(int64_t n);
isurus_struct_WelfordState isurus_fn_welford_new(void);
isurus_struct_WelfordState isurus_fn_welford_update(isurus_struct_WelfordState s, double x);
static inline double isurus_fn_welford_mean(isurus_struct_WelfordState s) {
    {
        double __isurus_ret = (s).mean;
        return __isurus_ret;
    }
}

double isurus_fn_welford_variance(isurus_struct_WelfordState s);
double isurus_fn_welford_std(isurus_struct_WelfordState s);
double isurus_fn_welford_z_score(isurus_struct_WelfordState s, double x);
isurus_struct_EwmaState isurus_fn_ewma_new(double alpha);
isurus_struct_EwmaState isurus_fn_ewma_update(isurus_struct_EwmaState s, double x);
isurus_struct_CusumState isurus_fn_cusum_new(double target, double slack, double threshold);
isurus_struct_CusumState isurus_fn_cusum_update(isurus_struct_CusumState s, double x);
static inline bool isurus_fn_cusum_is_alarm(isurus_struct_CusumState s) {
    {
        bool __isurus_ret = (((s).pos >= (s).threshold) || ((s).neg >= (s).threshold));
        return __isurus_ret;
    }
}

double isurus_fn_shannon_entropy_bits(isurus_str s);
isurus_struct_AimdState isurus_fn_aimd_new(int64_t initial, int64_t min_w, int64_t max_w, int64_t add_step);
isurus_struct_AimdState isurus_fn_aimd_on_success(isurus_struct_AimdState s);
isurus_struct_AimdState isurus_fn_aimd_on_congestion(isurus_struct_AimdState s);
int64_t isurus_fn_backoff_full_jitter_ms(int64_t attempt, int64_t base_ms, int64_t cap_ms, double rand_01);
isurus_struct_BloomFilter isurus_fn_bloom_new(int64_t width);
isurus_struct_BloomFilter isurus_fn_bloom_add(isurus_struct_BloomFilter bf, isurus_str item);
bool isurus_fn_bloom_might_contain(isurus_struct_BloomFilter bf, isurus_str item);
isurus_str isurus_fn_simhash32_bits(isurus_str text);
int64_t isurus_fn_hamming_distance_bits(isurus_str a, isurus_str b);
isurus_struct_BanditArm isurus_fn_bandit_new(void);
isurus_struct_BanditArm isurus_fn_bandit_update(isurus_struct_BanditArm arm, double reward);
double isurus_fn_bandit_ucb1_score(isurus_struct_BanditArm arm, int64_t total_pulls, double c);

#endif /* ISURUS_MOD_NC_REFLEX_H */
