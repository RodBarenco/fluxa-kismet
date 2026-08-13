#define _POSIX_C_SOURCE 200809L

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "fluxa_cabi.h"

enum { WARMUP_EXCHANGES = 1000, MEASURED_EXCHANGES = 200000 };

static double now_seconds(void) {
    struct timespec value;
    if (clock_gettime(CLOCK_MONOTONIC, &value) != 0) return 0.0;
    return (double)value.tv_sec + (double)value.tv_nsec / 1000000000.0;
}

static int response_ok(const fluxa_cabi_view *response) {
    int ok = 0;
    return fluxa_cabi_get_bool(response, 0, &ok) && ok;
}

static int exchange(fluxa_cabi_runtime *runtime,
                    fluxa_cabi_message *request,
                    fluxa_cabi_view *response) {
    fluxa_cabi_error error = {0};
    fluxa_cabi_view input = {request->data, request->size};
    int result = fluxa_cabi_exchange(runtime, &input, response, &error);
    if (result != FLUXA_CABI_OK) {
        fprintf(stderr, "ABI exchange failed: %s\n", error.message);
        return 0;
    }
    return response_ok(response);
}

static int request_int(fluxa_cabi_message *request, int32_t value) {
    return fluxa_cabi_add_int(request, value) != 0;
}

static int request_str(fluxa_cabi_message *request, const char *value) {
    return fluxa_cabi_add_str(request, value, (uint32_t)strlen(value)) != 0;
}

static int run_case(fluxa_cabi_runtime *runtime,
                    fluxa_cabi_message *request,
                    const char *name) {
    fluxa_cabi_view response = {0};
    for (int i = 0; i < WARMUP_EXCHANGES; ++i) {
        if (!exchange(runtime, request, &response)) return 0;
    }
    double start = now_seconds();
    for (int i = 0; i < MEASURED_EXCHANGES; ++i) {
        if (!exchange(runtime, request, &response)) return 0;
    }
    double elapsed = now_seconds() - start;
    double throughput = (double)MEASURED_EXCHANGES / elapsed;
    double latency_us = elapsed * 1000000.0 / (double)MEASURED_EXCHANGES;
    printf("BENCH %-18s exchanges=%d throughput=%.0f/s latency=%.3f_us response_bytes=%u\n",
           name, MEASURED_EXCHANGES, throughput, latency_us, response.size);
    return 1;
}

int main(int argc, char **argv) {
    fluxa_cabi_runtime *runtime = NULL;
    fluxa_cabi_error error = {0};
    fluxa_cabi_message request;
    fluxa_cabi_view response = {0};
    int exit_code = 1;
    int only_m13 = argc == 2 && strcmp(argv[1], "m13") == 0;
    if (argc > 2 || (argc == 2 && !only_m13)) {
        fprintf(stderr, "usage: %s [m13]\n", argv[0]);
        return 2;
    }
    fluxa_cabi_config config = {
        .struct_size = sizeof(fluxa_cabi_config),
        .abi_version = FLUXA_CABI_ABI_VERSION,
        .entry_path = "cabi.flx",
        .config_path = "fluxa.toml",
        .dispatch_fn = NULL,
        .max_frame_bytes = 1024u * 1024u,
        .flags = 0
    };

    if (fluxa_cabi_open(&config, &runtime, &error) != FLUXA_CABI_OK) {
        fprintf(stderr, "ABI open failed: %s\n", error.message);
        return 1;
    }
    fluxa_cabi_message_init(&request);

    request_int(&request, 13);
    request_str(&request, "packs/synthetic-minimal");
    if (!exchange(runtime, &request, &response)) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 2);
    request_int(&request, 918273);
    if (!exchange(runtime, &request, &response)) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 3);
    if (!exchange(runtime, &request, &response)) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 6);
    request_int(&request, 9);
    if (!exchange(runtime, &request, &response)) goto done;

    if (only_m13) goto agglomeration_case;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 14);
    if (!run_case(runtime, &request, "WORLD_DESCRIPTOR")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 15);
    if (!run_case(runtime, &request, "CELL_BUFFER_FULL")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 20);
    if (!run_case(runtime, &request, "MOBILITY_BUFFER")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 19);
    request_int(&request, 1);
    if (!run_case(runtime, &request, "WORLD_DELTA")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 21);
    if (!run_case(runtime, &request, "FOOD_BUFFER")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 22);
    if (!run_case(runtime, &request, "DEMOGRAPHY_STATE")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 23);
    if (!run_case(runtime, &request, "DEMOGRAPHY_FLOW")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 24);
    if (!run_case(runtime, &request, "SETTLEMENT_BUFFER")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 25);
    if (!run_case(runtime, &request, "TRADE_ROUTE_BUFFER")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 26);
    if (!run_case(runtime, &request, "LABOR_BUFFER")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 27);
    if (!run_case(runtime, &request, "FOOD_TRADE_BUFFER")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 28);
    if (!run_case(runtime, &request, "KNOWLEDGE_DEFS")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 29);
    if (!run_case(runtime, &request, "INSTITUTION_DEFS")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 30);
    if (!run_case(runtime, &request, "KNOWLEDGE_STATE")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 31);
    if (!run_case(runtime, &request, "INSTITUTION_STATE")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 32);
    if (!run_case(runtime, &request, "CAPABILITY_EFFECTS")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 33);
    if (!run_case(runtime, &request, "CAPABILITY_STATE")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 34);
    if (!run_case(runtime, &request, "CAPABILITY_APPS")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 35);
    if (!run_case(runtime, &request, "CAPABILITY_APP_STATE")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 36);
    if (!run_case(runtime, &request, "SETTLEMENT_RELATIONS_V2")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 37);
    if (!run_case(runtime, &request, "SOCIAL_CAUSAL_INPUT")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 38);
    if (!run_case(runtime, &request, "INFLUENCE_STATE")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 39);
    if (!run_case(runtime, &request, "POLITICAL_INPUT")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 40);
    if (!run_case(runtime, &request, "INTERACTION_STATE")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 41);
    if (!run_case(runtime, &request, "LOCAL_LEGITIMACY_STATE")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 42);
    if (!run_case(runtime, &request, "GROUP_POPULATION_STATE")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 43);
    if (!run_case(runtime, &request, "MULTIGROUP_RELATIONS")) goto done;

    fluxa_cabi_message_reset(&request);
    request_int(&request, 44);
    if (!run_case(runtime, &request, "SURPLUS_CAPITAL_STATE")) goto done;

agglomeration_case:
    fluxa_cabi_message_reset(&request);
    request_int(&request, 51);
    if (!run_case(runtime, &request, "AGGLOMERATION_SPATIAL_V5")) goto done;

    puts("PASS cabi_bench");
    exit_code = 0;

done:
    fluxa_cabi_message_free(&request);
    fluxa_cabi_close(runtime);
    return exit_code;
}
