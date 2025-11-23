#pramga once
#include "m2m_wifi.h"
#include "socket.h"

/* Callback function for handling wifi events from winc1500 state machine */
void wifi_callback(uint8_t msg_type, void *msg);

/* Socket callback function */
void socket_callback(SOCKET sock, uint8_t u8Msg, void *pvMsg);

/* Resolve callback function */
void resolve_callback(uint8_t *pu8DomainName, uint32_t u32ServerIP);

/* Sniffer callback? for now null ig */

typedef enum {
  WIFI_STATE_DISCONNECTED = 0,
  WIFI_STATE_CONNECTED,
  WIFI_STATE_GOT_IP
} WifiState; 

/**
 * Winc socket notes: 
 *  - Based on BSD sockets
 *    - Socket ID 
 *    - Local Socket address (IP + WINC firmware port number)
 *    - Protocol (TCP) 
 *    - Remote socket address (since TCP)
 */
