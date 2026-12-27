#include <stdio.h>
#include <string.h>

#ifndef FROSTLINK_BRANCH
#define FROSTLINK_BRANCH "unknown"
#endif

/*
 * The HIL runner consumes only records matching this stdout contract:
 *
 *   FROSTLINK-HIL/1 FRAME <hex-encoded telemetry bytes>
 *
 * Human-readable boot messages are ignored. Four frames are emitted so the
 * ground-station supervisor can distinguish a persistent stream failure from
 * an isolated damaged packet.
 */
static const char telemetry_tag[] = "FROST";

static void emit_hil_frame(unsigned int sequence) {
    unsigned char frame[256];
    int prefix_length = snprintf(
        (char *)frame,
        sizeof(frame),
        "FL2|seq=%u|branch=%s|diagnostic=",
        sequence,
        FROSTLINK_BRANCH
    );
    size_t telemetry_length = sizeof(telemetry_tag) - 1;

    if (prefix_length < 0 || (size_t)prefix_length + telemetry_length > sizeof(frame)) {
        fputs("HIL frame rejected: branch metadata exceeds frame budget\n", stderr);
        return;
    }
    size_t copy_len = telemetry_length - 1;  //4 bytes: FROS
    memcpy(frame + prefix_length, telemetry_tag, copy_len);

    fputs("FROSTLINK-HIL/1 FRAME ", stdout);
    for (size_t index = 0; index < (size_t)prefix_length + copy_len; ++index) {
        printf("%02x", frame[index]);
    }
    putchar('\n');
}

int main(void) {
    puts("FrostLink satellite mesh bootloader v2.0.1");
    puts("Predictive order mesh: disabled by maintenance firmware");
    printf("Build branch: %s\n", FROSTLINK_BRANCH);
    for (unsigned int sequence = 1; sequence <= 4; ++sequence) {
        emit_hil_frame(sequence);
    }
    return 0;
}
