#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "fluxa_cabi.h"

#define FINGERPRINT_VALUES 20u
#define MAX_HORIZONS 256u
#define OBSERVATION_VALUES 31u
#define SPATIAL_FIELDS 17u
#define ACTIVITY_VALUES 10u
#define PROFILE_VALUES 23u

typedef struct forecast_branch {
    fluxa_cabi_runtime *runtime;
    fluxa_cabi_message request;
    int request_ready;
} forecast_branch;

static uint64_t monotonic_ns(void) {
    struct timespec value = {0, 0};
    if (clock_gettime(CLOCK_MONOTONIC, &value) != 0) return 0;
    return (uint64_t)value.tv_sec * UINT64_C(1000000000) + (uint64_t)value.tv_nsec;
}

static void branch_close(forecast_branch *branch) {
    if (branch->request_ready) {
        fluxa_cabi_message_free(&branch->request);
        branch->request_ready = 0;
    }
    if (branch->runtime != NULL) {
        fluxa_cabi_close(branch->runtime);
        branch->runtime = NULL;
    }
}

static int exchange(forecast_branch *branch, fluxa_cabi_view *response,
                    fluxa_cabi_error *error) {
    fluxa_cabi_view request = {branch->request.data, branch->request.size};
    memset(error, 0, sizeof(*error));
    return fluxa_cabi_exchange(branch->runtime, &request, response, error);
}

static int response_ok(const fluxa_cabi_view *response) {
    int value = 0;
    return fluxa_cabi_get_bool(response, 0, &value) && value;
}

static int add_int(fluxa_cabi_message *message, int32_t value) {
    return fluxa_cabi_add_int(message, value) != 0;
}

static int add_str(fluxa_cabi_message *message, const char *value) {
    return fluxa_cabi_add_str(message, value, (uint32_t)strlen(value)) != 0;
}

static int call_int(forecast_branch *branch, int operation, int value,
                    fluxa_cabi_error *error) {
    fluxa_cabi_view response = {0};
    fluxa_cabi_message_reset(&branch->request);
    if (!add_int(&branch->request, operation) || !add_int(&branch->request, value)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK) return 0;
    return response_ok(&response);
}

static int branch_open(forecast_branch *branch, const char *world, int32_t seed,
                       fluxa_cabi_error *error) {
    fluxa_cabi_config config = {
        .struct_size = sizeof(fluxa_cabi_config),
        .abi_version = FLUXA_CABI_ABI_VERSION,
        .entry_path = "cabi.flx",
        .config_path = "fluxa.toml",
        .dispatch_fn = NULL,
        .max_frame_bytes = 1024u * 1024u,
        .flags = 0
    };
    fluxa_cabi_view response = {0};

    memset(branch, 0, sizeof(*branch));
    if (fluxa_cabi_open(&config, &branch->runtime, error) != FLUXA_CABI_OK) return 0;
    fluxa_cabi_message_init(&branch->request);
    branch->request_ready = 1;

    if (!add_int(&branch->request, 13) || !add_str(&branch->request, world)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK || !response_ok(&response)) return 0;
    if (!call_int(branch, 2, seed, error)) return 0;

    fluxa_cabi_message_reset(&branch->request);
    if (!add_int(&branch->request, 3)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK || !response_ok(&response)) return 0;
    return 1;
}

static int read_fingerprint(forecast_branch *branch,
                            int32_t values[FINGERPRINT_VALUES],
                            fluxa_cabi_error *error) {
    fluxa_cabi_view response = {0};
    fluxa_cabi_message_reset(&branch->request);
    if (!add_int(&branch->request, 45)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK || !response_ok(&response)) return 0;
    if (fluxa_cabi_value_count(&response) != FINGERPRINT_VALUES + 2u) return 0;
    for (uint32_t i = 0; i < FINGERPRINT_VALUES; ++i) {
        if (!fluxa_cabi_get_int(&response, i + 2u, &values[i])) return 0;
    }
    return 1;
}

static int read_observation(forecast_branch *branch,
                            int32_t values[OBSERVATION_VALUES],
                            fluxa_cabi_error *error) {
    fluxa_cabi_view response = {0};
    fluxa_cabi_message_reset(&branch->request);
    if (!add_int(&branch->request, 46)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK || !response_ok(&response)) return 0;
    if (fluxa_cabi_value_count(&response) != OBSERVATION_VALUES + 2u) return 0;
    for (uint32_t i = 0; i < OBSERVATION_VALUES; ++i) {
        if (!fluxa_cabi_get_int(&response, i + 2u, &values[i])) return 0;
    }
    return 1;
}

static int read_activity(forecast_branch *branch,
                         int32_t values[ACTIVITY_VALUES],
                         fluxa_cabi_error *error) {
    fluxa_cabi_view response = {0};
    fluxa_cabi_message_reset(&branch->request);
    if (!add_int(&branch->request, 52)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK
        || !response_ok(&response)) return 0;
    if (fluxa_cabi_value_count(&response) != ACTIVITY_VALUES + 2u) return 0;
    for (uint32_t i = 0; i < ACTIVITY_VALUES; ++i) {
        if (!fluxa_cabi_get_int(&response, i + 2u, &values[i])) return 0;
    }
    return 1;
}

static int activity_valid(const int32_t values[ACTIVITY_VALUES],
                          int32_t expected_tick) {
    if (values[0] != 2 || values[1] != expected_tick) return 0;
    for (uint32_t i = 2; i < ACTIVITY_VALUES; ++i) {
        if (values[i] < 0) return 0;
    }
    if (values[4] + values[5] + values[6] != values[2]) return 0;
    if (values[3] > values[2] || values[9] > values[3]) return 0;
    return 1;
}

static int read_profile(forecast_branch *branch,
                        int32_t values[PROFILE_VALUES],
                        fluxa_cabi_error *error) {
    fluxa_cabi_view response = {0};
    fluxa_cabi_message_reset(&branch->request);
    if (!add_int(&branch->request, 54) || !add_int(&branch->request, 0)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK
        || !response_ok(&response)) return 0;
    if (fluxa_cabi_value_count(&response) != PROFILE_VALUES + 2u) return 0;
    for (uint32_t i = 0; i < PROFILE_VALUES; ++i) {
        if (!fluxa_cabi_get_int(&response, i + 2u, &values[i])) return 0;
    }
    return 1;
}

static int profile_valid(const int32_t values[PROFILE_VALUES],
                         int32_t expected_tick) {
    if (values[0] != 1 || values[1] != expected_tick
        || values[2] != 11 || values[3] != 8) return 0;
    for (uint32_t i = 4; i < PROFILE_VALUES; ++i) {
        if (values[i] < 0) return 0;
    }
    return 1;
}

static int observation_valid(const int32_t values[OBSERVATION_VALUES]) {
    if (values[0] != 1 || values[1] < 0 || values[2] < 0 || values[3] < 0) return 0;
    if (values[4] < 0 || values[5] < 0 || values[4] + values[5] != values[2]) return 0;
    if (values[6] < 0 || values[6] > 1000000) return 0;
    if (values[7] < values[8] || values[8] < 0 || values[7] > values[4]) return 0;
    if (values[9] < 0 || values[9] > 1000000) return 0;
    if (values[10] < 0 || values[10] > 1000000) return 0;
    for (uint32_t i = 11; i <= 13; ++i) if (values[i] < 0) return 0;
    if (values[14] < 0) return 0;
    for (uint32_t i = 15; i <= 21; ++i) if (values[i] < 0) return 0;
    for (uint32_t i = 23; i <= 28; ++i) {
        if (values[i] < 0 || values[i] > 1000000) return 0;
    }
    if (values[29] < 0 || values[30] < 0) return 0;
    return 1;
}

static int emit_spatial_observation(forecast_branch *branch, int32_t expected_tick,
                                    fluxa_cabi_error *error) {
    fluxa_cabi_view response = {0};
    int32_t layout = 0;
    int32_t tick = 0;
    int32_t rows = 0;
    fluxa_cabi_message_reset(&branch->request);
    if (!add_int(&branch->request, 47)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK || !response_ok(&response)) return 0;
    if (!fluxa_cabi_get_int(&response, 2, &layout)
        || !fluxa_cabi_get_int(&response, 3, &tick)
        || !fluxa_cabi_get_int(&response, 4, &rows)) return 0;
    if (layout != 1 || tick != expected_tick || rows < 0) return 0;
    uint32_t expected_values = 5u + (uint32_t)rows * SPATIAL_FIELDS;
    if (fluxa_cabi_value_count(&response) != expected_values) return 0;
    for (int32_t row = 0; row < rows; ++row) {
        uint32_t base = 5u + (uint32_t)row * SPATIAL_FIELDS;
        int32_t values[SPATIAL_FIELDS] = {0};
        for (uint32_t field = 0; field < SPATIAL_FIELDS; ++field) {
            if (!fluxa_cabi_get_int(&response, base + field, &values[field])) return 0;
        }
        if (values[3] != values[4] + values[5] + values[6]) return 0;
        if (values[3] < 0 || values[7] < 0 || values[8] < 0 || values[9] < 0
            || values[10] < 0 || values[11] < 0 || values[12] < 0
            || values[13] < 0 || values[14] < 0 || values[15] < 0
            || values[16] < 0) return 0;
        printf("CELL,%" PRId32, tick);
        for (uint32_t field = 0; field < SPATIAL_FIELDS; ++field) {
            printf(",%" PRId32, values[field]);
        }
        printf("\n");
    }
    return 1;
}

static int emit_terrain_observation(forecast_branch *branch,
                                    fluxa_cabi_error *error) {
    fluxa_cabi_view response = {0};
    int32_t layout = 0;
    int32_t rows = 0;
    const uint32_t fields = 16u;
    fluxa_cabi_message_reset(&branch->request);
    if (!add_int(&branch->request, 15)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK || !response_ok(&response)) return 0;
    if (!fluxa_cabi_get_int(&response, 2, &layout)
        || !fluxa_cabi_get_int(&response, 3, &rows)) return 0;
    if (layout != 2 || rows < 0) return 0;
    if (fluxa_cabi_value_count(&response) != 4u + (uint32_t)rows * fields) return 0;
    for (int32_t row = 0; row < rows; ++row) {
        uint32_t base = 4u + (uint32_t)row * fields;
        printf("TERRAIN");
        for (uint32_t field = 0; field < fields; ++field) {
            int32_t value = 0;
            if (!fluxa_cabi_get_int(&response, base + field, &value)) return 0;
            printf(",%" PRId32, value);
        }
        printf("\n");
    }
    return 1;
}

static int emit_group_observation(forecast_branch *branch, int32_t tick,
                                  fluxa_cabi_error *error) {
    fluxa_cabi_view response = {0};
    int32_t layout = 0;
    int32_t rows = 0;
    const uint32_t fields = 4u;
    fluxa_cabi_message_reset(&branch->request);
    if (!add_int(&branch->request, 42)) return 0;
    if (exchange(branch, &response, error) != FLUXA_CABI_OK || !response_ok(&response)) return 0;
    if (!fluxa_cabi_get_int(&response, 2, &layout)
        || !fluxa_cabi_get_int(&response, 4, &rows)) return 0;
    if (layout != 1 || rows < 0) return 0;
    if (fluxa_cabi_value_count(&response) != 5u + (uint32_t)rows * fields) return 0;
    for (int32_t row = 0; row < rows; ++row) {
        uint32_t base = 5u + (uint32_t)row * fields;
        printf("GROUP,%" PRId32, tick);
        for (uint32_t field = 0; field < fields; ++field) {
            int32_t value = 0;
            if (!fluxa_cabi_get_int(&response, base + field, &value)) return 0;
            printf(",%" PRId32, value);
        }
        printf("\n");
    }
    return 1;
}

static int parse_i32(const char *text, int32_t minimum, int32_t *out) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || value < minimum || value > INT32_MAX) {
        return 0;
    }
    *out = (int32_t)value;
    return 1;
}

static int parse_horizons(const char *text, int32_t values[MAX_HORIZONS],
                          uint32_t *count) {
    const char *cursor = text;
    *count = 0;
    while (*cursor != '\0') {
        char *end = NULL;
        errno = 0;
        long value = strtol(cursor, &end, 10);
        if (errno != 0 || end == cursor || value < 0 || value > INT32_MAX
            || *count >= MAX_HORIZONS) return 0;
        values[*count] = (int32_t)value;
        *count = *count + 1u;
        if (*end == '\0') break;
        if (*end != ',') return 0;
        cursor = end + 1;
        if (*cursor == '\0') return 0;
    }
    for (uint32_t i = 1; i < *count; ++i) {
        int32_t value = values[i];
        uint32_t j = i;
        while (j > 0 && values[j - 1u] > value) {
            values[j] = values[j - 1u];
            --j;
        }
        values[j] = value;
    }
    uint32_t unique = 0;
    for (uint32_t i = 0; i < *count; ++i) {
        if (unique == 0 || values[i] != values[unique - 1u]) {
            values[unique] = values[i];
            ++unique;
        }
    }
    *count = unique;
    return *count > 0;
}

int main(int argc, char **argv) {
    forecast_branch forecast = {0};
    fluxa_cabi_error error = {0};
    int32_t forecast_values[FINGERPRINT_VALUES] = {0};
    int32_t observation_values[OBSERVATION_VALUES] = {0};
    int32_t activity_values[ACTIVITY_VALUES] = {0};
    int32_t profile_values[PROFILE_VALUES] = {0};
    int32_t horizons[MAX_HORIZONS] = {0};
    uint32_t horizon_count = 0;
    int32_t seed = 0;
    int tickwise = 0;
    int spatial = 0;
    int full_grid = 0;
    int profile = 0;
    int exit_code = 1;

    if (argc < 4 || argc > 8 || !parse_i32(argv[2], INT32_MIN, &seed)
        || !parse_horizons(argv[3], horizons, &horizon_count)) {
        fprintf(stderr, "usage: %s WORLD_PACK SEED TICK[,TICK...] "
                "[--tickwise] [--spatial] [--full-grid] [--profile]\n", argv[0]);
        return 2;
    }
    for (int option = 4; option < argc; ++option) {
        if (strcmp(argv[option], "--tickwise") == 0) {
            tickwise = 1;
        } else if (strcmp(argv[option], "--spatial") == 0) {
            spatial = 1;
        } else if (strcmp(argv[option], "--full-grid") == 0) {
            full_grid = 1;
        } else if (strcmp(argv[option], "--profile") == 0) {
            profile = 1;
        } else {
            fprintf(stderr, "unknown option: %s\n", argv[option]);
            return 2;
        }
    }

    setvbuf(stdout, NULL, _IOLBF, 0);

    if (!branch_open(&forecast, argv[1], seed, &error)) {
        fprintf(stderr, "forecast branch open failed: %s\n", error.message);
        goto cleanup;
    }
    if (full_grid && !call_int(&forecast, 53, 0, &error)) {
        fprintf(stderr, "full-grid oracle selection failed: %s\n", error.message);
        goto cleanup;
    }
    if (profile && !call_int(&forecast, 54, 1, &error)) {
        fprintf(stderr, "phase profiler enable failed: %s\n", error.message);
        goto cleanup;
    }
    uint64_t forecast_start = monotonic_ns();
    printf("OBS_HEADER,tick,population,settlements,concentrated,dispersed,"
           "urban_share_ppm,largest,second_largest,largest_share_ppm,urban_hhi_ppm,"
           "production_million_kcal,required_million_kcal,stock_million_kcal,"
           "population_weighted_far_ppm,births,deaths,immigration,emigration,"
           "active_trade_routes,adopted_knowledge,active_institutions,"
           "climate_anomaly_ppm,max_social_cooperation_ppm,max_social_insecurity_ppm,"
           "centralization_ppm,average_legitimacy_ppm,max_group_cooperation_ppm,"
           "max_group_rivalry_ppm,surplus_million_kcal,invested_worker_years\n");
    printf("ACTIVITY_HEADER,seed,tick,total_cells,simulation_cells,active_cells,"
           "frontier_cells,dormant_cells,active_edges,frontier_edges,"
           "group_execution_cells\n");
    if (profile) {
        printf("PROFILE_HEADER,seed,tick,session_total_us,simulation_us,groups_us,"
               "knowledge_us,capabilities_us,relations_us,group_relations_us,"
               "leadership_us,legitimacy_us,capital_us,prominence_emergence_us,"
               "sim_reset_labor_us,sim_food_us,sim_trade_us,"
               "sim_market_demography_us,sim_migration_us,sim_settlement_us,"
               "sim_validation_us,sim_commit_us\n");
    }
    if (spatial) {
        printf("CELL_HEADER,tick,cell_id,x,y,population,children,adults,elders,"
               "food_stock_kcal_thousands,production_kcal_thousands,"
               "required_kcal_thousands,far_ppm,births,deaths,immigration,"
               "emigration,attraction_ppm,settlement_population\n");
        printf("TERRAIN_HEADER,cell_id,x,y,area_hectares,land_fraction_ppm,"
               "elevation_m,slope_permille,coast_flag,river_class,"
               "annual_precip_mm,mean_temp_millic,temp_seasonality_millic,"
               "soil_fertility_milli,cultivable_fraction_ppm,"
               "pasture_fraction_ppm,bioproductive_kcal_year\n");
        printf("GROUP_HEADER,tick,group_id,origin_cell_id,current_cell_id,people\n");
        if (!emit_terrain_observation(&forecast, &error)) {
            fprintf(stderr, "terrain observation failed: %s\n", error.message);
            goto cleanup;
        }
    }
    int32_t current_tick = 0;
    for (uint32_t horizon = 0; horizon < horizon_count; ++horizon) {
        int32_t target_tick = horizons[horizon];
        uint64_t interval_start = monotonic_ns();
        if (tickwise == 0) {
            if (!call_int(&forecast, 6, target_tick - current_tick, &error)) {
                fprintf(stderr, "forecast advance failed at %" PRId32 ": %s\n",
                        target_tick, error.message);
                goto cleanup;
            }
        } else {
            while (current_tick < target_tick) {
                if (!call_int(&forecast, 6, 1, &error)) {
                    fprintf(stderr, "reference tick failed at %" PRId32 ": %s\n",
                            current_tick + 1, error.message);
                    goto cleanup;
                }
                current_tick = current_tick + 1;
            }
        }
        current_tick = target_tick;
        uint64_t interval_ns = monotonic_ns() - interval_start;
        if (!read_fingerprint(&forecast, forecast_values, &error)) {
            fprintf(stderr, "forecast fingerprint failed: %s\n", error.message);
            goto cleanup;
        }
        if (!read_observation(&forecast, observation_values, &error)) {
            fprintf(stderr, "century observation failed: %s\n", error.message);
            goto cleanup;
        }
        if (!observation_valid(observation_values)) {
            fprintf(stderr, "century observation invariant failed\n");
            goto cleanup;
        }
        if (!read_activity(&forecast, activity_values, &error)) {
            fprintf(stderr, "spatial activity failed: %s\n", error.message);
            goto cleanup;
        }
        if (!activity_valid(activity_values, target_tick)) {
            fprintf(stderr, "spatial activity invariant failed\n");
            goto cleanup;
        }
        if (profile && !read_profile(&forecast, profile_values, &error)) {
            fprintf(stderr, "phase profile failed: %s\n", error.message);
            goto cleanup;
        }
        if (profile && !profile_valid(profile_values, target_tick)) {
            fprintf(stderr, "phase profile invariant failed\n");
            goto cleanup;
        }
        if (observation_values[1] != forecast_values[1]
            || observation_values[2] != forecast_values[2]
            || observation_values[3] != forecast_values[3]) {
            fprintf(stderr, "observation does not match causal fingerprint\n");
            goto cleanup;
        }

        printf("FORECAST mode=%s groups=%s world=%s seed=%" PRId32 " ticks=%" PRId32
               " population=%" PRId32 " settlements=%" PRId32
               " causal=%" PRId32 " interval_ms=%.3f\n",
               tickwise == 0 ? "batch" : "tickwise",
               full_grid == 0 ? "active-set" : "full-grid",
               argv[1], seed, target_tick,
               forecast_values[2], forecast_values[3], forecast_values[4],
               (double)interval_ns / 1000000.0);
        printf("STATE");
        for (uint32_t i = 0; i < FINGERPRINT_VALUES; ++i) {
            printf(" %" PRId32, forecast_values[i]);
        }
        printf("\n");
        printf("ACTIVITY,%" PRId32, seed);
        for (uint32_t i = 1; i < ACTIVITY_VALUES; ++i) {
            printf(",%" PRId32, activity_values[i]);
        }
        printf("\n");
        if (profile) {
            printf("PROFILE,%" PRId32 ",%" PRId32, seed, target_tick);
            for (uint32_t i = 4; i < PROFILE_VALUES; ++i) {
                printf(",%" PRId32, profile_values[i]);
            }
            printf("\n");
        }
        printf("OBS");
        for (uint32_t i = 1; i < OBSERVATION_VALUES; ++i) {
            printf(",%" PRId32, observation_values[i]);
        }
        printf("\n");
        if (spatial && !emit_spatial_observation(
                &forecast, observation_values[1], &error)) {
            fprintf(stderr, "spatial observation failed: %s\n", error.message);
            goto cleanup;
        }
        if (spatial && !emit_group_observation(
                &forecast, observation_values[1], &error)) {
            fprintf(stderr, "group observation failed: %s\n", error.message);
            goto cleanup;
        }
        printf("CHECKPOINT_END,%" PRId32 "\n", observation_values[1]);
    }
    uint64_t forecast_ns = monotonic_ns() - forecast_start;
    printf("SERIES horizons=%u maximum=%" PRId32 " elapsed_ms=%.3f\n",
           horizon_count, horizons[horizon_count - 1u],
           (double)forecast_ns / 1000000.0);

    exit_code = 0;

cleanup:
    branch_close(&forecast);
    return exit_code;
}
