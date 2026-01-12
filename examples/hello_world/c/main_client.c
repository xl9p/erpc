/*
 * Copyright 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "c_hello_world_client.h"
#include "config.h"

#include "erpc_client_setup.h"
#include "erpc_transport_setup.h"
#include "erpc_mbf_setup.h"

#include "erpc_error_handler.h"

#include <stdio.h>
#include <string.h>

int main()
{
    erpc_transport_t transport;
    erpc_mbf_t message_buffer_factory;
    erpc_client_t client_manager;

    /* Init eRPC client infrastructure */
    // transport = erpc_transport_tcp_init(ERPC_HOSTNAME, ERPC_PORT, false);
    transport = erpc_transport_serial_init("/dev/pts/4", 115200ULL);
    if (NULL == transport)
    {
        printf("Failed to initialize transport for the erpc client\n");
        return 1;
    }

    message_buffer_factory = erpc_mbf_dynamic_init();
    client_manager = erpc_client_init(transport, message_buffer_factory);

    /* Init eRPC client TextService service */
    initTextService_client(client_manager);

    char msg[32] = { 0 };
    printf("Enter input to echo: ");
    if (fgets(msg, sizeof(msg), stdin))
    {
        size_t len = 0;
        while (msg[len] != '\0')
        {
            if (msg[len] == '\n')
            {
                msg[len] = '\0';
                break;
            }
            len++;
        }
    }

    binary_t b = { (uint8_t *)msg, (uint32_t)strlen(msg) };

    binary_t *resp = printText(&b);

    if (NULL != resp)
    {
        printf("Response: %.*s\n", resp->dataLength, (char *)resp->data);
    }

    /* Stop server */
    stopServer();

    /* Deinit objects */
    deinitTextService_client();
    erpc_client_deinit(client_manager);
    erpc_mbf_dynamic_deinit(message_buffer_factory);
    erpc_transport_serial_deinit(transport);
}
