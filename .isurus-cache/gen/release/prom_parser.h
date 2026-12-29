#ifndef ISURUS_MOD_PROM_PARSER_H
#define ISURUS_MOD_PROM_PARSER_H
#include "isurus_shared.h"

isurus_struct_PromSample isurus_fn_parse_prom_line(isurus_str raw);
bool isurus_fn_eval_threshold(int64_t val, isurus_str op, int64_t threshold);
isurus_str isurus_fn_conduit_alert_envelope(isurus_str rule, isurus_str metric, int64_t val, int64_t threshold);

#endif /* ISURUS_MOD_PROM_PARSER_H */
