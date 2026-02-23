#include <hackrf.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static hackrf_device* device = NULL;
volatile bool do_exit = false;
FILE* fp = NULL;

static void sigint_callback_handler(int signum) {
    fprintf(stdout, "Caught signal %d\n", signum);
    do_exit = true;
}

static int rx_callback(hackrf_transfer* transfer) {
    if (do_exit) {
        return 0;
    }

    if (fp == NULL) {
        return -1;
    }

    fwrite(transfer->buffer, transfer->valid_length, 1, fp);
    return 0;
}

int main() {
    int result = 0;

    const uint64_t rx_freq_hz = 2'400'000'000;
    const uint64_t rx_sample_rate_hz = 256000;

    fp = fopen("test_rx.dat", "w");
    if (fp == NULL) {
        fprintf(stderr, "[main] error while opening file %s\n", "test_rx.dat");
        return EXIT_FAILURE;
    }

    result = hackrf_init();
    if (result != HACKRF_SUCCESS) {
        fprintf(stderr, "[main] hackrf_init() failed: %s (%d)\n", hackrf_error_name(result),
                result);
        return EXIT_FAILURE;
    }

    hackrf_device_list_t* device_list = hackrf_device_list();
    if (device_list == NULL) {
        fprintf(stderr, "[main] hackrf_device_list() failed");
        return EXIT_FAILURE;
    }

    if (device_list->devicecount == 0) {
        fprintf(stdout, "[main] No devices connected.\n");
        EXIT_SUCCESS;
    }

    fprintf(stdout, "[main] Got %d HackRF devices connected:\n", device_list->devicecount);
    for (int i = 0; i < device_list->devicecount; ++i) {
        fprintf(stdout, "[main]\t%d. serial: %s", i + 1, device_list->serial_numbers[i]);
        result = hackrf_device_list_open(device_list, i, &device);
        if (result != HACKRF_SUCCESS) {
            fprintf(stdout, ", not opened\n");
            fprintf(stderr, "[main] hackrf_device_list_open() failed: %s (%d)",
                    hackrf_error_name(result), result);
        }
        fprintf(stdout, ", opened successfully\n");
    }

    hackrf_device_list_free(device_list);

#if 0
    const char* serial_no = NULL;
    result = hackrf_open_by_serial(serial_no, &device);
    if (result != HACKRF_SUCCESS) {
        fprintf(stderr, "[main] hackrf_open_by_serial() failed: %s (%d)",
                hackrf_error_name(result), result);
        return EXIT_FAILURE;
    }

    result = hackrf_set_freq(device, rx_freq_hz);
    if (result != HACKRF_SUCCESS) {
        fprintf(stderr, "[main] hackrf_set_freq() failed: %s (%d)",
                hackrf_error_name(result), result);
        return EXIT_FAILURE;
    }

    result = hackrf_set_sample_rate(device, rx_sample_rate_hz);
    if (result != HACKRF_SUCCESS) {
        fprintf(stderr, "[main] hackrf_set_sample_rate() failed: %s (%d)",
                hackrf_error_name(result), result);
        return EXIT_FAILURE;
    }

    signal(SIGINT, &sigint_callback_handler);
    signal(SIGILL, &sigint_callback_handler);
    signal(SIGFPE, &sigint_callback_handler);
    signal(SIGSEGV, &sigint_callback_handler);
    signal(SIGTERM, &sigint_callback_handler);
    signal(SIGABRT, &sigint_callback_handler);
    result |= hackrf_start_rx(device, rx_callback, NULL);
    if (result != HACKRF_SUCCESS) {
        fprintf(stderr, "[main] hackrf_start_rx() failed: %s (%d)",
                hackrf_error_name(result), result);
        return EXIT_SUCCESS;
    }

    fprintf(stdout, "Stop RX with Ctrl-C\n");

    while ((hackrf_is_streaming(device) == HACKRF_TRUE) && (do_exit == false)) {
        sleep(1);
    }

#endif
    if (device != NULL) {
        // result = hackrf_stop_rx(device);
        // if (result != HACKRF_SUCCESS) {
        //     fprintf(stderr, "[main] hackrf_stop_rx() failed: %s (%d)", hackrf_error_name(result),
        //             result);
        // }

        result = hackrf_close(device);
        if (result != HACKRF_SUCCESS) {
            fprintf(stderr, "[main] hackrf_close() failed: %s (%d)", hackrf_error_name(result),
                    result);
        }

        hackrf_exit();

        fclose(fp);
    }

    return EXIT_SUCCESS;
}
