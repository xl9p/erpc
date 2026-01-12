/*
 * Copyright 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "c_hello_world_server.h"
#include "config.h"

#include "erpc_server_setup.h"
#include "erpc_transport_setup.h"
#include "erpc_mbf_setup.h"

#include "erpc_error_handler.h"

#include <stdio.h>
#include <memory.h>
#include <stdlib.h>
#include <time.h>

bool g_server_run = true;

/* eRPC call definition */
binary_t *printText(const binary_t *data)
{
    if (!data)
        return NULL;

    printf("Received: %.*s\n", data->dataLength, (char *)data->data);

    binary_t *data_ret = calloc(1, sizeof(*data_ret));
    if (!data_ret)
        return NULL;

    data_ret->dataLength = data->dataLength;

    if (data->dataLength > 0)
    {
        data_ret->data = malloc(data->dataLength);
        if (!data_ret->data)
        {
            free(data_ret);
            return NULL;
        }
        memcpy(data_ret->data, data->data, data->dataLength);
    }
    else
    {
        data_ret->data = NULL;
    }

    return data_ret;
}

void stopServer()
{
    g_server_run = false;
}
// transport = erpc_transport_tcp_init(ERPC_HOSTNAME, ERPC_PORT, true);

int main()
{
    erpc_transport_t transport;
    erpc_mbf_t message_buffer_factory;
    erpc_server_t server;
    erpc_service_t service = create_TextService_service();

    /* Init eRPC server infrastructure */

    transport = erpc_transport_serial_init("/dev/pts/3", 115200ULL);
    message_buffer_factory = erpc_mbf_dynamic_init();
    server = erpc_server_init(transport, message_buffer_factory);

    /* Add custom service implementation to the server */
    erpc_add_service_to_server(server, service);

    printf("Starting server.\n");

    while (g_server_run)
    {
        /* Poll for request */
        printf("Polling server\n");
        erpc_status_t err = erpc_server_poll(server);

        /* Handle error status */
        if (err != kErpcStatus_Success)
        {
            /* Print error description */
            erpc_error_handler(err, 0);
        }
        struct timespec td = { .tv_sec = 1, .tv_nsec = 0 * 1000 * 1000 };

        printf("About to sleep\n");
        nanosleep(&td, NULL);
    }

    printf("Server stopped.\n");

    /* Deinit objects */
    destroy_TextService_service(service);
    erpc_server_deinit(server);
    erpc_mbf_dynamic_deinit(message_buffer_factory);
    erpc_transport_serial_deinit(transport);
}
