#include "hex_glove/hex_adaptive_filter_api.h"
#include "hex_glove/hex_partner_api.h"
#include <stdio.h>

int main(void) {
    HexPartnerConfig config = {0};
    HexPartnerStatus status = {0};
    HexGloveHandle glove = hex_glove_create();
    HexMocapHandle mocap = glove ? hex_mocap_create(glove) : NULL;
    HexPartnerHandle session = NULL;
    config.struct_size = sizeof(config);
    status.struct_size = sizeof(status);
    if (mocap && hex_partner_config_init(&config))
        session = hex_partner_create(glove, mocap, NULL, &config);
    int ok = session && hex_partner_get_status(session, &status);
    if (ok) printf("revision=%u phase=%u\n", (unsigned)hex_mocap_get_stability_revision(), (unsigned)status.phase);
    if (session) hex_partner_destroy(session);
    if (mocap) hex_mocap_destroy(mocap);
    if (glove) hex_glove_destroy(glove);
    return ok ? 0 : 1;
}
