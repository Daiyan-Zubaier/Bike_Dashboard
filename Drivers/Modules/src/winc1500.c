#include "winc1500.h"
#include "wifi.h"
#include "private.h"

Error_Codes winc1500_init(const Winc_Params *winc_params) {
  int8_t ret = M2M_SUCCESS;

  ret = nm_bsp_init();  
  if (ret != M2M_SUCCESS && ret != M2M_ERR_FAIL) { 
    return MODULE_ERROR;
  }

  /* Initialize wifi function for winc1500 module */
  tstrWifiInitParam wifi_init_params;
  memset(&wifi_init_params, 0, sizeof(wifi_init_params));

  wifi_init_params.pfAppWifiCb = winc_params->wifi_callback_func;
  wifi_init_params.pfAppMonCb = winc_params->monitor_callback;
  wifi_init_params.strEthInitParam = winc_params->ether_init_param;

  ret = m2m_wifi_init(&wifi_init_params);
  if (ret != M2M_SUCCESS) {
    return MODULE_ERROR;
  }

  /* Initialize sockets */
  ret = socketInit();
  if (ret != M2M_SUCCESS) {
    return MODULE_ERROR;
  }

  ret = socketInit(); 
  if (ret != M2M_SUCCESS) {
    return MODULE_ERROR; 
  }
  registerSocketCallback(socket_callback, resolve_callback);
  
  return MODULE_SUCCESS;
}

Error_Codes winc1500_wifi_connect_req() { 
  tstrNetworkId network_id = {
    .pu8Ssid = (uint8_t *)NETWORK_SSID,
    .u8SsidLen = NETWORK_SSID_LEN,
    .pu8Bssid = NULL, /* For specific MAC address */
    .enuChannel = M2M_WIFI_CH_ALL
  };

  tstrAuthPsk network_password = {
    .pu8Passphrase = (uint8_t *)NETWORK_KEY,
    .u8PassphraseLen = NETWORK_KEY_LEN,
    .pu8Psk = NULL /* Pre shared key (not needed we connect directly to the network) */
  };

  int8_t ret = m2m_wifi_connect_psk(WIFI_CRED_SAVE_ENCRYPTED, &network_id, &network_password);
  if (ret != M2M_SUCCESS) {
    return MODULE_ERROR; 
  }
  return MODULE_SUCCESS; 
}