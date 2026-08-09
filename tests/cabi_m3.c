#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fluxa_cabi.h"

#define CHECK(condition, message) do {                                      \
    if (!(condition)) {                                                     \
        fprintf(stderr, "FAIL cabi_m9: %s (line %d)\n", message, __LINE__); \
        goto fail;                                                          \
    }                                                                       \
} while (0)

static int exchange(fluxa_cabi_runtime *runtime,
                    fluxa_cabi_message *request,
                    fluxa_cabi_view *response,
                    fluxa_cabi_error *error) {
    fluxa_cabi_view input = {request->data, request->size};
    memset(error, 0, sizeof(*error));
    return fluxa_cabi_exchange(runtime, &input, response, error);
}

/* Wire builders/readers use boolean success; lifecycle/exchange use result codes. */
static int add_int(fluxa_cabi_message *message, int32_t value) {
    return fluxa_cabi_add_int(message, value) ? FLUXA_CABI_OK : FLUXA_CABI_ENOMEM;
}

static int add_str(fluxa_cabi_message *message, const char *value) {
    return fluxa_cabi_add_str(message, value, (uint32_t)strlen(value))
        ? FLUXA_CABI_OK : FLUXA_CABI_ENOMEM;
}

static int response_ok(const fluxa_cabi_view *response) {
    int ok = 0;
    if (!fluxa_cabi_get_bool(response, 0, &ok)) return 0;
    return ok;
}

static int32_t response_int(const fluxa_cabi_view *response, uint32_t index) {
    int32_t value = 0;
    if (!fluxa_cabi_get_int(response, index, &value)) return INT32_MIN;
    return value;
}

static int view_contains(const fluxa_cabi_str_view *view, const char *needle) {
    size_t needle_size = strlen(needle);
    if (needle_size > view->size) return 0;
    for (uint32_t i = 0; i + needle_size <= view->size; ++i) {
        if (memcmp(view->data + i, needle, needle_size) == 0) return 1;
    }
    return 0;
}

static uint64_t fnv1a64(const void *data, uint32_t size) {
    const uint8_t *bytes = (const uint8_t *)data;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (uint32_t i = 0; i < size; ++i) {
        hash ^= bytes[i];
        hash *= UINT64_C(1099511628211);
    }
    return hash;
}

int main(void) {
    fluxa_cabi_runtime *runtime = NULL;
    fluxa_cabi_error error = {0};
    fluxa_cabi_message request;
    fluxa_cabi_view response = {0};
    uint64_t snapshot_frame_hash = 0;
    int exit_code = 1;

    fluxa_cabi_config config = {
        .struct_size = sizeof(fluxa_cabi_config),
        .abi_version = FLUXA_CABI_ABI_VERSION,
        .entry_path = "cabi.flx",
        .config_path = "fluxa.toml",
        .dispatch_fn = NULL,
        .max_frame_bytes = 1024u * 1024u,
        .flags = 0
    };

    CHECK(fluxa_cabi_abi_version() == FLUXA_CABI_ABI_VERSION, "ABI version");
    CHECK(fluxa_cabi_open(&config, &runtime, &error) == FLUXA_CABI_OK, error.message);
    CHECK(runtime != NULL, "persistent runtime opened");

    fluxa_cabi_message_init(&request);

    /* Handshake 0.1. */
    CHECK(add_int(&request, 1) == FLUXA_CABI_OK, "handshake op");
    CHECK(add_int(&request, 0) == FLUXA_CABI_OK, "handshake major");
    CHECK(add_int(&request, 1) == FLUXA_CABI_OK, "handshake minor");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "handshake accepted");
    CHECK(response_int(&response, 2) == 0, "server protocol major");
    CHECK(response_int(&response, 3) == 16, "server protocol minor");

    /* A rejected handshake stays an application error, not a bridge failure. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 1) == FLUXA_CABI_OK, "bad handshake op");
    CHECK(add_int(&request, 1) == FLUXA_CABI_OK, "bad handshake major");
    CHECK(add_int(&request, 0) == FLUXA_CABI_OK, "bad handshake minor");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(!response_ok(&response), "incompatible handshake rejected");
    CHECK(response_int(&response, 1) == 3001, "incompatible handshake error code");

    /* Typed reads are rejected until a World Pack has been loaded. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 14) == FLUXA_CABI_OK, "unloaded world descriptor op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(!response_ok(&response), "unloaded world descriptor rejected");
    CHECK(response_int(&response, 1) == 6009, "world not loaded error");

    /* Load a validated external World Pack before session creation. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 13) == FLUXA_CABI_OK, "world load op");
    CHECK(add_str(&request, "packs/synthetic-minimal") == FLUXA_CABI_OK, "world path");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "world loaded");
    fluxa_cabi_str_view pack_id = {0};
    CHECK(fluxa_cabi_get_str(&response, 2, &pack_id) != 0, "world pack id");
    CHECK(view_contains(&pack_id, "fk.synthetic.minimal"), "world pack identity");

    /* Create and start one deterministic session. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 2) == FLUXA_CABI_OK, "create op");
    CHECK(add_int(&request, 918273) == FLUXA_CABI_OK, "create seed");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "session created");
    CHECK(response_int(&response, 2) == 1, "stable first session id");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 3) == FLUXA_CABI_OK, "start op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "session started");

    /* Enqueue one institutional intent, then advance time. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 7) == FLUXA_CABI_OK, "command op");
    CHECK(add_int(&request, 0) == FLUXA_CABI_OK, "command tick");
    CHECK(add_int(&request, 4) == FLUXA_CABI_OK, "command actor");
    CHECK(add_int(&request, 8) == FLUXA_CABI_OK, "command type");
    CHECK(add_int(&request, 12) == FLUXA_CABI_OK, "command target");
    CHECK(add_int(&request, 1) == FLUXA_CABI_OK, "client command id");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "command accepted");
    CHECK(response_int(&response, 2) == 1, "command sequence");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 6) == FLUXA_CABI_OK, "advance op");
    CHECK(add_int(&request, 30) == FLUXA_CABI_OK, "advance steps");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "advance accepted");
    CHECK(response_int(&response, 2) == 30, "advanced tick");

    /* Typed status proves state survived across host exchanges. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 9) == FLUXA_CABI_OK, "status op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "status response");
    CHECK(response_int(&response, 2) == 1, "status session id");
    CHECK(response_int(&response, 3) == 2, "status running");
    CHECK(response_int(&response, 4) == 918273, "status seed");
    CHECK(response_int(&response, 5) == 30, "status tick");
    CHECK(response_int(&response, 7) == 1, "status command count");

    /* Debug snapshot carries the new runtime identity. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 10) == FLUXA_CABI_OK, "snapshot op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "snapshot response");
    fluxa_cabi_str_view snapshot = {0};
    CHECK(fluxa_cabi_get_str(&response, 2, &snapshot) != 0, "snapshot string");
    CHECK(view_contains(&snapshot, "\"revision\":4"), "snapshot revision");
    CHECK(view_contains(&snapshot, "\"cell_count\":6"), "snapshot cell count");
    CHECK(view_contains(&snapshot, "ffc3d22dad5d0a71526db4f3eb53beb3be1fe29cdd85b8524e184d35eaed29e4"),
          "snapshot World Pack hash");
    CHECK(view_contains(&snapshot, "6de0865aaeb4fcbe7e55ddb0dfebe104ba8d6084bf3662ae50d219ce6a9da493"),
          "snapshot world data hash");
    CHECK(view_contains(&snapshot, "sha256:aa17c1d0d5ea44c2845e0722c38bbccfc023613017cdaf5fd0810b0af8b096ad"),
          "snapshot runtime hash");
    snapshot_frame_hash = fnv1a64(response.data, response.size);

    /* Delta carries an explicit base and rejects a future base revision. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 11) == FLUXA_CABI_OK, "delta op");
    CHECK(add_int(&request, 1) == FLUXA_CABI_OK, "delta base");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "delta response");
    fluxa_cabi_str_view delta = {0};
    CHECK(fluxa_cabi_get_str(&response, 2, &delta) != 0, "delta string");
    CHECK(view_contains(&delta, "\"base_revision\":1"), "delta base revision");
    CHECK(view_contains(&delta, "\"revision\":4"), "delta end revision");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 11) == FLUXA_CABI_OK, "invalid delta op");
    CHECK(add_int(&request, 99) == FLUXA_CABI_OK, "invalid delta base");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(!response_ok(&response), "future delta base rejected");
    CHECK(response_int(&response, 1) == 5001, "future delta error code");

    /* Specialized POD-like typed buffers reconstruct the M5 world and state. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 14) == FLUXA_CABI_OK, "world descriptor op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "world descriptor response");
    CHECK(response_int(&response, 2) == 1, "world layout version");
    CHECK(response_int(&response, 4) == 3, "world width");
    CHECK(response_int(&response, 5) == 2, "world height");
    CHECK(response_int(&response, 6) == 6, "world cell count");
    CHECK(response_int(&response, 7) == 2, "world resource count");
    CHECK(response_int(&response, 8) == 4, "world occurrence count");
    CHECK(response_int(&response, 9) == 2, "world population count");
    CHECK(response_int(&response, 10) == 0, "world settlement count");
    CHECK(response_int(&response, 11) == 0, "world polity count");
    CHECK(response_int(&response, 12) == 10, "world mobility edge count");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 15) == FLUXA_CABI_OK, "cell buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "cell buffer response");
    CHECK(response_int(&response, 3) == 6, "cell row count");
    CHECK(response_int(&response, 2) == 2, "cell layout version");
    CHECK(response_int(&response, 4) == 101, "first cell id");
    CHECK(response_int(&response, 5) == 0, "first cell x");
    CHECK(response_int(&response, 6) == 0, "first cell y");
    CHECK(response_int(&response, 7) == 10000, "first cell area hectares");
    CHECK(response_int(&response, 8) == 1000000, "first cell land fraction");
    CHECK(response_int(&response, 14) == 21000, "first cell mean temperature");
    CHECK(response_int(&response, 19) == 1200000000, "first cell environmental capacity");
    CHECK(response_int(&response, 84) == 106, "last cell id");
    CHECK(response_int(&response, 85) == 2, "last cell x");
    CHECK(response_int(&response, 86) == 1, "last cell y");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 16) == FLUXA_CABI_OK, "resource definition buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "resource definition response");
    CHECK(response_int(&response, 3) == 2, "resource definition count");
    CHECK(response_int(&response, 4) == 201, "first resource id");
    CHECK(response_int(&response, 5) == 1, "first resource class");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 17) == FLUXA_CABI_OK, "resource occurrence buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "resource occurrence response");
    CHECK(response_int(&response, 3) == 4, "resource occurrence count");
    CHECK(response_int(&response, 4) == 101, "first occurrence cell");
    CHECK(response_int(&response, 5) == 201, "first occurrence resource");
    CHECK(response_int(&response, 6) == 80, "first occurrence quantity");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 18) == FLUXA_CABI_OK, "population buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "population buffer response");
    CHECK(response_int(&response, 3) == 2, "population row count");
    CHECK(response_int(&response, 4) == 301, "population id");
    CHECK(response_int(&response, 5) == 102, "population cell");
    CHECK(response_int(&response, 6) == 1000, "aggregated people");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 19) == FLUXA_CABI_OK, "world delta op");
    CHECK(add_int(&request, 1) == FLUXA_CABI_OK, "world delta base");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "world delta response");
    CHECK(response_int(&response, 2) == 2, "world delta layout version");
    CHECK(response_int(&response, 3) == 1, "world delta base revision");
    CHECK(response_int(&response, 5) == 6, "M5 delta contains changed cell rows");
    CHECK(response_int(&response, 6) == 101, "first M5 delta cell");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 20) == FLUXA_CABI_OK, "mobility buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "mobility buffer response");
    CHECK(response_int(&response, 2) == 1, "mobility layout version");
    CHECK(response_int(&response, 3) == 10, "mobility row count");
    CHECK(response_int(&response, 4) == 101, "first mobility origin");
    CHECK(response_int(&response, 5) == 102, "first mobility destination");
    CHECK(response_int(&response, 6) == 10000, "first mobility distance");
    CHECK(response_int(&response, 7) == 150, "first mobility travel time");
    CHECK(response_int(&response, 8) == 1000, "first mobility generalized cost");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 21) == FLUXA_CABI_OK, "food buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "food buffer response");
    CHECK(response_int(&response, 2) == 1, "food layout version");
    CHECK(response_int(&response, 4) == 6, "food row count");
    CHECK(response_int(&response, 5) == 101, "first food cell");
    CHECK(response_int(&response, 7) >= 0, "food production non-negative");
    CHECK(response_int(&response, 11) >= 0, "food adequacy non-negative");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 22) == FLUXA_CABI_OK, "demography buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "demography buffer response");
    CHECK(response_int(&response, 2) == 1, "demography layout version");
    CHECK(response_int(&response, 4) == 6, "demography row count");
    CHECK(response_int(&response, 5) == 101, "first demography cell");
    CHECK(response_int(&response, 6) >= 0, "child population non-negative");
    CHECK(response_int(&response, 9) >= 0, "demographic total non-negative");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 23) == FLUXA_CABI_OK, "demography flow buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "demography flow buffer response");
    CHECK(response_int(&response, 2) == 1, "demography flow layout version");
    CHECK(response_int(&response, 4) == 6, "demography flow row count");
    CHECK(response_int(&response, 5) == 101, "first demography flow cell");
    CHECK(response_int(&response, 6) >= 0, "birth flow non-negative");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 24) == FLUXA_CABI_OK, "settlement buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "settlement buffer response");
    CHECK(response_int(&response, 2) == 1, "settlement layout version");
    CHECK(response_int(&response, 4) == 2, "settlement row count");
    CHECK(response_int(&response, 5) == 1, "first settlement id");
    CHECK(response_int(&response, 6) == 1, "first settlement generation");
    CHECK(response_int(&response, 7) == 102, "first settlement anchor");
    CHECK(response_int(&response, 8) > 0, "first settlement population");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 25) == FLUXA_CABI_OK, "trade route buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "trade route buffer response");
    CHECK(response_int(&response, 2) == 1, "trade route layout version");
    CHECK(response_int(&response, 4) == 2, "active physical trade edges");
    CHECK(response_int(&response, 5) == 102, "trade origin");
    CHECK(response_int(&response, 6) == 101, "trade transit destination");
    CHECK(response_int(&response, 7) == response_int(&response, 8) + response_int(&response, 9),
          "first trade edge conservation");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 26) == FLUXA_CABI_OK, "labor buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "labor buffer response");
    CHECK(response_int(&response, 2) == 2, "labor layout version");
    CHECK(response_int(&response, 4) == 6, "labor row count");
    CHECK(response_int(&response, 12) == 102, "productive labor cell");
    CHECK(response_int(&response, 13) == response_int(&response, 14)
          + response_int(&response, 15) + response_int(&response, 16)
          + response_int(&response, 17) + response_int(&response, 18), "labor allocation conservation");
    CHECK(response_int(&response, 15) > 0, "market labor allocated");
    CHECK(response_int(&response, 16) > 0, "knowledge labor allocated");
    CHECK(response_int(&response, 17) > 0, "administrative labor allocated");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 27) == FLUXA_CABI_OK, "food trade buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "food trade buffer response");
    CHECK(response_int(&response, 2) == 1, "food trade layout version");
    CHECK(response_int(&response, 4) == 6, "food trade row count");
    CHECK(response_int(&response, 12) > 0, "productive market exports");
    CHECK(response_int(&response, 21) > 0, "highland market imports");
    CHECK(response_int(&response, 24) > 0, "highland import dependency");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 28) == FLUXA_CABI_OK, "knowledge definition buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "knowledge definition buffer response");
    CHECK(response_int(&response, 2) == 1, "knowledge definition layout");
    CHECK(response_int(&response, 3) == 2, "knowledge definition count");
    CHECK(response_int(&response, 4) == 401, "first knowledge definition");
    CHECK(response_int(&response, 6) == 0, "root knowledge prerequisite");
    CHECK(response_int(&response, 15) == 401, "derived knowledge prerequisite");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 29) == FLUXA_CABI_OK, "institution definition buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "institution definition buffer response");
    CHECK(response_int(&response, 2) == 1, "institution definition layout");
    CHECK(response_int(&response, 3) == 1, "institution definition count");
    CHECK(response_int(&response, 4) == 501, "institution definition id");
    CHECK(response_int(&response, 6) == 401, "institution required knowledge");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 30) == FLUXA_CABI_OK, "knowledge state buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "knowledge state buffer response");
    CHECK(response_int(&response, 2) == 1, "knowledge state layout");
    CHECK(response_int(&response, 4) == 4, "knowledge state count");
    CHECK(response_int(&response, 5) == 1, "source knowledge settlement");
    CHECK(response_int(&response, 6) == 401, "source knowledge definition");
    CHECK(response_int(&response, 9) == 1, "source knowledge adopted");
    CHECK(response_int(&response, 27) == 2, "recipient knowledge settlement");
    CHECK(response_int(&response, 30) == 1, "recipient knowledge diffused");
    CHECK(response_int(&response, 31) == 1, "recipient knowledge adopted");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 31) == FLUXA_CABI_OK, "institution state buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "institution state buffer response");
    CHECK(response_int(&response, 2) == 1, "institution state layout");
    CHECK(response_int(&response, 4) == 2, "institution state count");
    CHECK(response_int(&response, 7) == 1, "source institution active");
    CHECK(response_int(&response, 8) > 0, "source administrative capacity");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 32) == FLUXA_CABI_OK, "capability effect buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "capability effect buffer response");
    CHECK(response_int(&response, 2) == 1, "capability effect layout");
    CHECK(response_int(&response, 3) == 6, "capability effect count");
    CHECK(response_int(&response, 4) == 401, "first capability source knowledge");
    CHECK(response_int(&response, 5) == 1, "first capability family");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 33) == FLUXA_CABI_OK, "capability state buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "capability state buffer response");
    CHECK(response_int(&response, 2) == 1, "capability state layout");
    CHECK(response_int(&response, 4) == 10, "capability state row count");
    CHECK(response_int(&response, 5) == 1, "first capability settlement");
    CHECK(response_int(&response, 6) == 1, "first capability family state");
    CHECK(response_int(&response, 7) > 0, "first capability effective value");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 34) == FLUXA_CABI_OK, "capability application buffer op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "capability application buffer response");
    CHECK(response_int(&response, 2) == 1, "capability application layout");
    CHECK(response_int(&response, 3) == 5, "capability application count");
    CHECK(response_int(&response, 4) == 3, "first applied capability family");
    CHECK(response_int(&response, 5) == 1, "first physical mechanism");
    CHECK(response_int(&response, 6) == 500000, "first maximum application effect");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 35) == FLUXA_CABI_OK, "capability application state op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "capability application state response");
    CHECK(response_int(&response, 2) == 1, "capability application state layout");
    CHECK(response_int(&response, 4) == 32, "capability application state row count");
    CHECK(response_int(&response, 5) == 1, "first application settlement");
    CHECK(response_int(&response, 6) == 1, "first application mechanism");
    int has_applied_causal_effect = 0;
    for (int row = 0; row < 32; ++row) {
        if (response_int(&response, 7 + row * 3) > 0) has_applied_causal_effect = 1;
    }
    CHECK(has_applied_causal_effect, "at least one applied causal effect");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 36) == FLUXA_CABI_OK, "settlement relation state op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "settlement relation state response");
    CHECK(response_int(&response, 2) == 2, "settlement relation layout");
    CHECK(response_int(&response, 4) == 1, "settlement relation row count");
    CHECK(response_int(&response, 5) == 1, "first relation settlement");
    CHECK(response_int(&response, 6) == 2, "second relation settlement");
    CHECK(response_int(&response, 20) == 550000, "symbolic affinity remains explicit");
    CHECK(response_int(&response, 25) > 0, "interaction contact remains explicit");
    CHECK(response_int(&response, 26) >= 250000, "interaction pace remains explicit");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 37) == FLUXA_CABI_OK, "social causal input op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "social causal input response");
    CHECK(response_int(&response, 2) == 1, "social causal input layout");
    CHECK(response_int(&response, 4) == 6, "social causal input cell count");
    int has_social_cooperation = 0;
    int has_social_insecurity = 0;
    for (int row = 0; row < 6; ++row) {
        if (response_int(&response, 6 + row * 3) > 0) has_social_cooperation = 1;
        if (response_int(&response, 7 + row * 3) > 0) has_social_insecurity = 1;
    }
    CHECK(has_social_cooperation, "cooperation reaches physical consumers");
    CHECK(has_social_insecurity, "insecurity reaches physical consumers");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 38) == FLUXA_CABI_OK, "influence state op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "influence state response");
    CHECK(response_int(&response, 2) == 1, "influence state layout");
    CHECK(response_int(&response, 4) == 2, "influence source count");
    CHECK(response_int(&response, 5) > 0, "influence centralization observed");
    CHECK(response_int(&response, 6) >= 1, "dominant influence source observed");
    CHECK(response_int(&response, 9) + response_int(&response, 19) >= 999999,
          "influence distribution normalized");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 39) == FLUXA_CABI_OK, "political causal input op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "political causal input response");
    CHECK(response_int(&response, 2) == 1, "political causal input layout");
    CHECK(response_int(&response, 4) == 6, "political causal input cell count");
    int has_political_coordination = 0;
    int has_imposition_pressure = 0;
    for (int row = 0; row < 6; ++row) {
        if (response_int(&response, 6 + row * 3) > 0) has_political_coordination = 1;
        if (response_int(&response, 7 + row * 3) > 0) has_imposition_pressure = 1;
    }
    CHECK(has_political_coordination, "political coordination reaches consumers");
    CHECK(has_imposition_pressure, "imposition pressure reaches consumers");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 40) == FLUXA_CABI_OK, "settlement interaction state op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "settlement interaction state response");
    CHECK(response_int(&response, 2) == 1, "settlement interaction layout");
    CHECK(response_int(&response, 4) == 2, "settlement interaction row count");
    CHECK(response_int(&response, 5) == 1, "first interaction settlement");
    CHECK(response_int(&response, 6) > 0, "interaction population observed");
    CHECK(response_int(&response, 7) > 0, "interaction area observed");
    CHECK(response_int(&response, 10) > 0, "interaction intensity observed");
    CHECK(response_int(&response, 11) >= 250000, "interaction pace observed");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 41) == FLUXA_CABI_OK, "local legitimacy state op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "local legitimacy state response");
    CHECK(response_int(&response, 2) == 2, "local legitimacy layout");
    CHECK(response_int(&response, 4) == 2, "local legitimacy row count");
    CHECK(response_int(&response, 5) == 1, "first local constituency");
    CHECK(response_int(&response, 6) > 0, "settlement observed");
    CHECK(response_int(&response, 7) > 0, "group observed");
    CHECK(response_int(&response, 8) > 0, "constituency population observed");
    CHECK(response_int(&response, 18) > 0, "legitimacy stock observed");
    CHECK(response_int(&response, 21) >= 0, "resistance observed");
    CHECK(response_int(&response, 24) >= 0, "effective coordination observed");
    CHECK(response_int(&response, 25) >= 0, "effective pressure observed");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 42) == FLUXA_CABI_OK, "group population state op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "group population state response");
    CHECK(response_int(&response, 2) == 1, "group population layout");
    CHECK(response_int(&response, 4) == 2, "group population row count");
    CHECK(response_int(&response, 5) > 0, "group identifier observed");
    CHECK(response_int(&response, 6) > 0, "group origin observed");
    CHECK(response_int(&response, 7) > 0, "group current cell observed");
    CHECK(response_int(&response, 8) > 0, "group population observed");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 43) == FLUXA_CABI_OK, "multigroup relation state op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "multigroup relation state response");
    CHECK(response_int(&response, 2) == 1, "multigroup relation layout");
    CHECK(response_int(&response, 4) == 2, "directed multigroup row count");
    CHECK(response_int(&response, 5) == 1, "first multigroup row identifier");
    CHECK(response_int(&response, 6) > 0, "source group observed");
    CHECK(response_int(&response, 7) > 0, "target group observed");
    CHECK(response_int(&response, 6) != response_int(&response, 7), "directed groups differ");
    CHECK(response_int(&response, 8) > 0, "source group population observed");
    CHECK(response_int(&response, 9) > 0, "target group population observed");
    CHECK(response_int(&response, 10) >= 0 && response_int(&response, 10) <= 1000000,
          "physical exposure bounded");
    CHECK(response_int(&response, 22) >= 0 && response_int(&response, 22) <= 1000000,
          "effective cooperation bounded");
    CHECK(response_int(&response, 23) >= 0 && response_int(&response, 23) <= 1000000,
          "effective rivalry bounded");

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 44) == FLUXA_CABI_OK, "surplus capital state op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "surplus capital state response");
    CHECK(response_int(&response, 2) == 1, "surplus capital layout");
    CHECK(response_int(&response, 4) == 2, "surplus capital row count");
    CHECK(response_int(&response, 5) == 1, "first capital settlement");
    CHECK(response_int(&response, 6) > 0, "capital anchor cell observed");
    CHECK(response_int(&response, 11) >= 0, "net surplus observed");
    CHECK(response_int(&response, 13) <= response_int(&response, 12),
          "food-supported labor bounded by nonagricultural labor");
    CHECK(response_int(&response, 15) <= response_int(&response, 13),
          "invested labor bounded by food support");
    CHECK(response_int(&response, 16) + response_int(&response, 17)
          + response_int(&response, 18) + response_int(&response, 19)
          + response_int(&response, 20) == response_int(&response, 15),
          "worker-year allocation conserved");
    CHECK(response_int(&response, 26) >= 0 && response_int(&response, 26) <= 1000000,
          "productive capital effect bounded");

    /* Same causal coordinates must yield the same draw across exchanges. */
    int32_t first_draw = 0;
    int32_t second_draw = 0;
    for (int pass = 0; pass < 2; ++pass) {
        fluxa_cabi_message_reset(&request);
        CHECK(add_int(&request, 12) == FLUXA_CABI_OK, "draw op");
        CHECK(add_int(&request, 918273) == FLUXA_CABI_OK, "draw seed");
        CHECK(add_int(&request, 3) == FLUXA_CABI_OK, "draw system");
        CHECK(add_int(&request, 45) == FLUXA_CABI_OK, "draw entity");
        CHECK(add_int(&request, 900) == FLUXA_CABI_OK, "draw tick");
        CHECK(add_int(&request, 2) == FLUXA_CABI_OK, "draw counter");
        CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
        CHECK(response_ok(&response), "draw response");
        if (pass == 0) first_draw = response_int(&response, 2);
        if (pass == 1) second_draw = response_int(&response, 2);
    }
    CHECK(first_draw == second_draw, "deterministic draw across exchanges");

    /* Unknown application operations are typed failures and preserve state. */
    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 999) == FLUXA_CABI_OK, "unknown op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(!response_ok(&response), "unknown operation rejected");
    CHECK(response_int(&response, 1) == 4001, "unknown operation error code");

    /* Malformed wire is rejected and does not crash the persistent runtime. */
    {
        const uint8_t malformed[] = {0x46, 0x58, 0x43, 0x42, 0xff};
        fluxa_cabi_view bad_input = {malformed, sizeof(malformed)};
        memset(&error, 0, sizeof(error));
        CHECK(fluxa_cabi_exchange(runtime, &bad_input, &response, &error) == FLUXA_CABI_EWIRE,
              "malformed wire rejected");
    }

    fluxa_cabi_message_reset(&request);
    CHECK(add_int(&request, 9) == FLUXA_CABI_OK, "post-error status op");
    CHECK(exchange(runtime, &request, &response, &error) == FLUXA_CABI_OK, error.message);
    CHECK(response_ok(&response), "runtime survives malformed wire");

    printf("TRACE cabi_m9 draw=%d snapshot_frame=%016llx\n",
           first_draw, (unsigned long long)snapshot_frame_hash);
    printf("PASS cabi_m9 (%s)\n", fluxa_cabi_version_string());
    exit_code = 0;

fail:
    fluxa_cabi_message_free(&request);
    fluxa_cabi_close(runtime);
    return exit_code;
}
