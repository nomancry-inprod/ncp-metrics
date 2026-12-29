#ifndef ISURUS_MOD_SERVER_H
#define ISURUS_MOD_SERVER_H
#include "isurus_shared.h"

isurus_str isurus_fn_http_extract_body(isurus_str raw_req);
isurus_str isurus_fn_http_resp(int64_t status, isurus_str content_type, isurus_str body);
isurus_str isurus_fn_http_extract_header(isurus_str raw_req, isurus_str header_name);
bool isurus_fn_http_verify_bearer(isurus_str raw_req, isurus_str expected_token);
isurus_struct_HttpDispatchResult isurus_fn_pulse_http_dispatch(isurus_struct_PulseCollector c_in, isurus_str raw_req, isurus_str auth_token);
isurus_str isurus_fn_pulse_reflex_analyze_json(isurus_str body);
isurus_res_i64_str isurus_fn_pulse_serve(isurus_struct_PulseCollector c_in, isurus_str host, int64_t port, int64_t max_reqs, int64_t timeout_ms, isurus_str auth_token);

#endif /* ISURUS_MOD_SERVER_H */
