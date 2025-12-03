#pragma once

#include "nm_bsp.h"
#include "m2m_wifi.h"
#include "socket.h"
#include "common.h"

typedef struct {
  tpfAppWifiCb    wifi_callback_func;   /* Main Wi-Fi event callback */
  tpfAppMonCb     monitor_callback;     /* Monitor Mode callback (set to NULL) */
  tstrEthInitParam ether_init_param;    /* Ethernet mode (not used now) */
} Winc_Params;


/* Initializes the winc1500 SoC */
Error_Codes winc1500_init(Winc_Params *winc_params); 

/* Requests a connection to specified SSID */
Error_Codes winc1500_wifi_connect_req(); 
