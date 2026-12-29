#ifndef ISURUS_MOD_PQL_H
#define ISURUS_MOD_PQL_H
#include "isurus_shared.h"

isurus_str isurus_fn_pql_tok(isurus_str s, int64_t idx);
isurus_struct_PqlResult isurus_fn_pulse_exec_pql(isurus_struct_PulseCollector c_in, isurus_str query);

#endif /* ISURUS_MOD_PQL_H */
