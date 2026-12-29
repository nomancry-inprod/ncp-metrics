#ifndef ISURUS_MOD_ENGINE_H
#define ISURUS_MOD_ENGINE_H
#include "isurus_shared.h"

isurus_struct_PulseCollector isurus_fn_pulse_empty(isurus_str dir);
isurus_res_PulseCollector_str isurus_fn_pulse_apply_wal(isurus_struct_PulseCollector c_in, isurus_str line);
isurus_res_PulseCollector_str isurus_fn_pulse_open(isurus_str dir);
isurus_res_PulseCollector_str isurus_fn_pulse_append(isurus_struct_PulseCollector c_in, isurus_str kind, isurus_str key, isurus_str val);
isurus_struct_IngestBatchLease isurus_fn_pulse_batch_begin(isurus_str batch_id);
isurus_res_PulseCollector_str isurus_fn_pulse_batch_commit(isurus_struct_PulseCollector c_in, isurus_struct_IngestBatchLease lease, isurus_str prom_text);
static inline isurus_struct_PulseCollector isurus_fn_pulse_batch_abort(isurus_struct_PulseCollector c_in, isurus_struct_IngestBatchLease lease) {
    isurus_str _tok = isurus_str_inc((lease).token);
    {
        isurus_struct_PulseCollector __isurus_ret = isurus_struct_PulseCollector_inc(c_in);
        isurus_str_dec(_tok);
        return __isurus_ret;
    }
    isurus_str_dec(_tok);
}

isurus_res_PulseCollector_str isurus_fn_pulse_ingest_audit(isurus_struct_PulseCollector c_in, isurus_str actor, isurus_str action, isurus_str resource);
isurus_struct_PulseCollector isurus_fn_pulse_add_alert_rule(isurus_struct_PulseCollector c_in, isurus_str rule, isurus_str metric, isurus_str op, int64_t threshold);
isurus_str isurus_fn_pulse_eval_alerts_json(isurus_struct_PulseCollector c_in);
isurus_struct_PulseStats isurus_fn_pulse_stats(isurus_struct_PulseCollector c);
isurus_struct_VerifyResult isurus_fn_pulse_verify_on_disk(isurus_struct_PulseCollector c);
isurus_str isurus_fn_pulse_metrics_prom(isurus_struct_PulseCollector c);

#endif /* ISURUS_MOD_ENGINE_H */
