mod nc_reflex

// =====================================================================
// Pure, zero-dependency applied math primitives for NC infrastructure.
// Zero capabilities (uses []): deterministic & bit-identical replayable.
// =====================================================================

// ---------------------------------------------------------------------
// 1. Deterministic Pure Math Helpers (no libm / no FFI)
// ---------------------------------------------------------------------

pub fn math_abs_f64(x: f64) -> f64 {
    if x < 0.0 {
        return 0.0 - x
    }
    return x
}

pub fn math_clamp_f64(x: f64, lo: f64, hi: f64) -> f64 {
    if x < lo { return lo }
    if x > hi { return hi }
    return x
}

pub fn math_clamp_i64(x: i64, lo: i64, hi: i64) -> i64 {
    if x < lo { return lo }
    if x > hi { return hi }
    return x
}

// Newton-Raphson square root with fixed iteration count for determinism.
pub fn math_sqrt(x: f64) -> f64 {
    if x <= 0.0 {
        return 0.0
    }
    let mut g: f64 = x
    if x > 1.0 {
        g = x * 0.5
    } else {
        g = 1.0
    }
    let mut i: i64 = 0
    while i < 24 {
        g = 0.5 * (g + x / g)
        i = i + 1
    }
    return g
}

// Deterministic base-2 logarithm via range reduction + atanh series.
pub fn math_log2(x: f64) -> f64 {
    if x <= 0.0 {
        return 0.0
    }
    let mut v: f64 = x
    let mut k: f64 = 0.0
    while v >= 2.0 {
        v = v * 0.5
        k = k + 1.0
    }
    while v < 1.0 {
        v = v * 2.0
        k = k - 1.0
    }
    // Now v in [1.0, 2.0). Use ln(v) = 2 * (y + y^3/3 + y^5/5 + ...), y = (v-1)/(v+1)
    let y: f64 = (v - 1.0) / (v + 1.0)
    let y2: f64 = y * y
    let mut term: f64 = y
    let mut sum: f64 = 0.0
    let mut n: i64 = 0
    while n < 12 {
        let denom: f64 = i64_to_f64(2 * n + 1)
        sum = sum + term / denom
        term = term * y2
        n = n + 1
    }
    let ln_v: f64 = 2.0 * sum
    // 1 / ln(2) = 1.4426950408889634
    return k + ln_v * 1.4426950408889634
}

pub fn i64_to_f64(n: i64) -> f64 {
    if n == 0 { return 0.0 }
    if n < 0 { return 0.0 - i64_to_f64(0 - n) }
    let mut acc: f64 = 0.0
    let mut rem: i64 = n
    let mut step: f64 = 1.0
    // Binary decomposition: O(log n) exact conversion for |n| < 2^53.
    while rem > 0 {
        if rem % 2 == 1 {
            acc = acc + step
        }
        rem = rem / 2
        step = step * 2.0
    }
    return acc
}

// ---------------------------------------------------------------------
// 2. Online Statistics & Drift Detection (for pulse)
//    - Welford's Online Mean & Variance: O(1) memory, numerically stable
//    - EWMA: Exponentially Weighted Moving Average
//    - CUSUM: Cumulative Sum Drift Detector
// ---------------------------------------------------------------------

pub struct WelfordState {
    count: i64,
    mean: f64,
    m2: f64,
}

pub fn welford_new() -> WelfordState {
    return WelfordState { count: 0, mean: 0.0, m2: 0.0 }
}

pub fn welford_update(s: WelfordState, x: f64) -> WelfordState {
    let n: i64 = s.count + 1
    let nf: f64 = i64_to_f64(n)
    let delta: f64 = x - s.mean
    let mean2: f64 = s.mean + delta / nf
    let delta2: f64 = x - mean2
    let m2_2: f64 = s.m2 + delta * delta2
    return WelfordState { count: n, mean: mean2, m2: m2_2 }
}

pub fn welford_mean(s: WelfordState) -> f64 {
    return s.mean
}

pub fn welford_variance(s: WelfordState) -> f64 {
    if s.count < 2 {
        return 0.0
    }
    return s.m2 / i64_to_f64(s.count - 1)
}

pub fn welford_std(s: WelfordState) -> f64 {
    return math_sqrt(welford_variance(s))
}

pub fn welford_z_score(s: WelfordState, x: f64) -> f64 {
    let sd: f64 = welford_std(s)
    if sd <= 0.000000001 {
        return 0.0
    }
    return (x - s.mean) / sd
}

pub struct EwmaState {
    alpha: f64,
    value: f64,
    initialized: bool,
}

pub fn ewma_new(alpha: f64) -> EwmaState {
    return EwmaState {
        alpha: math_clamp_f64(alpha, 0.01, 1.0),
        value: 0.0,
        initialized: false,
    }
}

pub fn ewma_update(s: EwmaState, x: f64) -> EwmaState {
    if !s.initialized {
        return EwmaState { alpha: s.alpha, value: x, initialized: true }
    }
    let next_v: f64 = s.alpha * x + (1.0 - s.alpha) * s.value
    return EwmaState { alpha: s.alpha, value: next_v, initialized: true }
}

pub struct CusumState {
    target: f64,
    slack: f64,
    threshold: f64,
    pos: f64,
    neg: f64,
}

pub fn cusum_new(target: f64, slack: f64, threshold: f64) -> CusumState {
    return CusumState {
        target: target,
        slack: slack,
        threshold: threshold,
        pos: 0.0,
        neg: 0.0,
    }
}

pub fn cusum_update(s: CusumState, x: f64) -> CusumState {
    let mut p: f64 = s.pos + (x - s.target - s.slack)
    if p < 0.0 { p = 0.0 }
    let mut n: f64 = s.neg + (s.target - x - s.slack)
    if n < 0.0 { n = 0.0 }
    return CusumState {
        target: s.target,
        slack: s.slack,
        threshold: s.threshold,
        pos: p,
        neg: n,
    }
}

pub fn cusum_is_alarm(s: CusumState) -> bool {
    return s.pos >= s.threshold || s.neg >= s.threshold
}

// ---------------------------------------------------------------------
// 3. Information Theory (for aegis & thorn)
//    Shannon entropy in bits per symbol [0.0 .. log2(len)].
// ---------------------------------------------------------------------

fn str_count_single_char(s: str, ch: str) -> i64 {
    let n: i64 = str_len(s)
    let mut cnt: i64 = 0
    let mut i: i64 = 0
    while i < n {
        if str_eq(str_slice(s, i, i + 1), ch) {
            cnt = cnt + 1
        }
        i = i + 1
    }
    return cnt
}

fn seen_before(s: str, idx: i64, ch: str) -> bool {
    let mut j: i64 = 0
    while j < idx {
        if str_eq(str_slice(s, j, j + 1), ch) {
            return true
        }
        j = j + 1
    }
    return false
}

pub fn shannon_entropy_bits(s: str) -> f64 {
    let n: i64 = str_len(s)
    if n <= 1 {
        return 0.0
    }
    let nf: f64 = i64_to_f64(n)
    let mut ent: f64 = 0.0
    let mut i: i64 = 0
    while i < n {
        let ch: str = str_slice(s, i, i + 1)
        if !seen_before(s, i, ch) {
            let c: i64 = str_count_single_char(s, ch)
            let p: f64 = i64_to_f64(c) / nf
            if p > 0.0 {
                ent = ent - p * math_log2(p)
            }
        }
        i = i + 1
    }
    return ent
}

// ---------------------------------------------------------------------
// 4. Control Theory (for conduit)
//    - AIMD adaptive concurrency window (TCP Reno style)
//    - Exponential backoff with deterministic full jitter
// ---------------------------------------------------------------------

pub struct AimdState {
    window: i64,
    min_window: i64,
    max_window: i64,
    add_step: i64,
}

pub fn aimd_new(initial: i64, min_w: i64, max_w: i64, add_step: i64) -> AimdState {
    let step: i64 = if add_step < 1 { 1 } else { add_step }
    return AimdState {
        window: math_clamp_i64(initial, min_w, max_w),
        min_window: min_w,
        max_window: max_w,
        add_step: step,
    }
}

pub fn aimd_on_success(s: AimdState) -> AimdState {
    let w: i64 = math_clamp_i64(s.window + s.add_step, s.min_window, s.max_window)
    return AimdState {
        window: w,
        min_window: s.min_window,
        max_window: s.max_window,
        add_step: s.add_step,
    }
}

pub fn aimd_on_congestion(s: AimdState) -> AimdState {
    let w: i64 = math_clamp_i64(s.window / 2, s.min_window, s.max_window)
    return AimdState {
        window: w,
        min_window: s.min_window,
        max_window: s.max_window,
        add_step: s.add_step,
    }
}

// Deterministic full-jitter backoff: pass rand_01 in [0.0, 1.0].
pub fn backoff_full_jitter_ms(attempt: i64, base_ms: i64, cap_ms: i64, rand_01: f64) -> i64 {
    let mut ceiling: i64 = base_ms
    let mut i: i64 = 0
    while i < attempt && ceiling < cap_ms {
        ceiling = ceiling * 2
        i = i + 1
    }
    if ceiling > cap_ms {
        ceiling = cap_ms
    }
    let r: f64 = math_clamp_f64(rand_01, 0.0, 1.0)
    let target: f64 = i64_to_f64(ceiling) * r
    let mut res: i64 = 0
    let mut acc: f64 = 0.0
    while acc + 1.0 <= target && res < ceiling {
        acc = acc + 1.0
        res = res + 1
    }
    return res
}

// ---------------------------------------------------------------------
// 5. Probabilistic Hashing & Sketches (for aegis & strata)
//    Deterministic BLAKE2b-seeded bucket hashes serialized cleanly in
//    immutable counter/bit strings for pure NC compatibility.
// ---------------------------------------------------------------------

fn hex_nibble(ch: str) -> i64 {
    if str_eq(ch, "0") { return 0 }
    if str_eq(ch, "1") { return 1 }
    if str_eq(ch, "2") { return 2 }
    if str_eq(ch, "3") { return 3 }
    if str_eq(ch, "4") { return 4 }
    if str_eq(ch, "5") { return 5 }
    if str_eq(ch, "6") { return 6 }
    if str_eq(ch, "7") { return 7 }
    if str_eq(ch, "8") { return 8 }
    if str_eq(ch, "9") { return 9 }
    if str_eq(ch, "a") || str_eq(ch, "A") { return 10 }
    if str_eq(ch, "b") || str_eq(ch, "B") { return 11 }
    if str_eq(ch, "c") || str_eq(ch, "C") { return 12 }
    if str_eq(ch, "d") || str_eq(ch, "D") { return 13 }
    if str_eq(ch, "e") || str_eq(ch, "E") { return 14 }
    if str_eq(ch, "f") || str_eq(ch, "F") { return 15 }
    return 0
}

fn bucket_hash(key: str, seed: i64, width: i64) -> i64 {
    let tagged: str = str_concat(i64_to_str(seed), str_concat("|", key))
    let h: str = crypto_bytes_to_hex(crypto_blake2b(tagged))
    let mut val: i64 = 0
    let mut i: i64 = 0
    while i < 8 && i < str_len(h) {
        val = val * 16 + hex_nibble(str_slice(h, i, i + 1))
        i = i + 1
    }
    if val < 0 { val = 0 - val }
    return val % width
}

// Compact 32-bit-wide Bloom filter encoded as a "0"/"1" bitstring.
pub struct BloomFilter {
    bits: str,
    width: i64,
}

pub fn bloom_new(width: i64) -> BloomFilter {
    let w: i64 = math_clamp_i64(width, 16, 1024)
    let mut s: str = ""
    let mut i: i64 = 0
    while i < w {
        s = str_concat(s, "0")
        i = i + 1
    }
    return BloomFilter { bits: s, width: w }
}

fn set_bit(bits: str, idx: i64) -> str {
    let left: str = str_slice(bits, 0, idx)
    let right: str = str_slice(bits, idx + 1, str_len(bits))
    return str_concat(left, str_concat("1", right))
}

pub fn bloom_add(bf: BloomFilter, item: str) -> BloomFilter {
    let mut b: str = bf.bits
    let h1: i64 = bucket_hash(item, 11, bf.width)
    let h2: i64 = bucket_hash(item, 37, bf.width)
    let h3: i64 = bucket_hash(item, 97, bf.width)
    b = set_bit(b, h1)
    b = set_bit(b, h2)
    b = set_bit(b, h3)
    return BloomFilter { bits: b, width: bf.width }
}

pub fn bloom_might_contain(bf: BloomFilter, item: str) -> bool {
    let h1: i64 = bucket_hash(item, 11, bf.width)
    let h2: i64 = bucket_hash(item, 37, bf.width)
    let h3: i64 = bucket_hash(item, 97, bf.width)
    let b1: bool = str_eq(str_slice(bf.bits, h1, h1 + 1), "1")
    let b2: bool = str_eq(str_slice(bf.bits, h2, h2 + 1), "1")
    let b3: bool = str_eq(str_slice(bf.bits, h3, h3 + 1), "1")
    return b1 && b2 && b3
}

// ---------------------------------------------------------------------
// 6. Similarity Hashing (for thorn near-duplicate prompt detection)
//    Produces a 32-bit "0"/"1" SimHash fingerprint string.
// ---------------------------------------------------------------------

fn hex_char_to_4bits(ch: str) -> str {
    let v: i64 = hex_nibble(ch)
    let b3: str = if (v / 8) % 2 == 1 { "1" } else { "0" }
    let b2: str = if (v / 4) % 2 == 1 { "1" } else { "0" }
    let b1: str = if (v / 2) % 2 == 1 { "1" } else { "0" }
    let b0: str = if v % 2 == 1 { "1" } else { "0" }
    return str_concat(b3, str_concat(b2, str_concat(b1, b0)))
}

fn hash32_bits(tok: str) -> str {
    let h: str = crypto_bytes_to_hex(crypto_blake2b(tok))
    let mut out: str = ""
    let mut i: i64 = 0
    while i < 8 && i < str_len(h) {
        out = str_concat(out, hex_char_to_4bits(str_slice(h, i, i + 1)))
        i = i + 1
    }
    return out
}

pub fn simhash32_bits(text: str) -> str {
    let n: i64 = str_len(text)
    if n == 0 {
        return "00000000000000000000000000000000"
    }
    // Use overlapping 3-char shingles for robustness against small edits.
    let mut shingles: i64 = n - 2
    if shingles < 1 { shingles = 1 }
    let mut out: str = ""
    let mut bit: i64 = 0
    while bit < 32 {
        let mut vote: i64 = 0
        let mut i: i64 = 0
        while i < shingles {
            let end: i64 = if i + 3 <= n { i + 3 } else { n }
            let sh: str = str_slice(text, i, end)
            let hb: str = hash32_bits(sh)
            if str_eq(str_slice(hb, bit, bit + 1), "1") {
                vote = vote + 1
            } else {
                vote = vote - 1
            }
            i = i + 1
        }
        if vote >= 0 {
            out = str_concat(out, "1")
        } else {
            out = str_concat(out, "0")
        }
        bit = bit + 1
    }
    return out
}

pub fn hamming_distance_bits(a: str, b: str) -> i64 {
    let na: i64 = str_len(a)
    let nb: i64 = str_len(b)
    let n: i64 = if na < nb { na } else { nb }
    let mut dist: i64 = 0
    let mut i: i64 = 0
    while i < n {
        if !str_eq(str_slice(a, i, i + 1), str_slice(b, i, i + 1)) {
            dist = dist + 1
        }
        i = i + 1
    }
    return dist
}

// ---------------------------------------------------------------------
// 7. Multi-Armed Bandit UCB1 Routing (for vein)
// ---------------------------------------------------------------------

pub struct BanditArm {
    pulls: i64,
    total_reward: f64,
}

pub fn bandit_new() -> BanditArm {
    return BanditArm { pulls: 0, total_reward: 0.0 }
}

pub fn bandit_update(arm: BanditArm, reward: f64) -> BanditArm {
    return BanditArm {
        pulls: arm.pulls + 1,
        total_reward: arm.total_reward + reward,
    }
}

pub fn bandit_ucb1_score(arm: BanditArm, total_pulls: i64, c: f64) -> f64 {
    if arm.pulls == 0 {
        return 1000000000.0
    }
    let avg: f64 = arm.total_reward / i64_to_f64(arm.pulls)
    let tp: f64 = i64_to_f64(if total_pulls < 1 { 1 } else { total_pulls })
    let ln_tp: f64 = math_log2(tp) * 0.6931471805599453
    let bonus: f64 = c * math_sqrt(ln_tp / i64_to_f64(arm.pulls))
    return avg + bonus
}
