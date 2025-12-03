#pragma once
#include <stdint.h>
#include "m2m_wifi.h"
#include "socket.h"
#include "m2m_types.h"
#include "common.h" 

typedef struct { 
  char *start_lon; 
  char *start_lat; 
  char *end_lon;
  char *end_lat; 
} RouteCords; 

typedef struct {
  volatile uint8_t wifi_connected;
  volatile uint8_t got_ip;
  SOCKET tcp_socket;
  uint32_t server_ip;
  uint8_t rx_buffer[2048]; 
  RouteCords *cords; 
} OrsClientParams;

/* Parsed route coordinate */
typedef struct {
  double lon;
  double lat;
} Coordinate;

/* Parsed route data */
typedef struct {
  Coordinate *points;
  uint16_t num_points;
  float total_distance;  /* meters */
  float total_duration;  /* seconds */
  uint8_t parse_complete;
} RouteData; 

Error_Codes ors_client_init(RouteCords *cords); 

/* Callback function for handling wifi events from winc1500 state machine */
void wifi_callback(uint8_t msg_type, void *msg);

/* Socket callback function */
void socket_callback(SOCKET sock, uint8_t u8Msg, void *pvMsg);

/* Resolve callback function */
void resolve_callback(uint8_t *pu8DomainName, uint32_t u32ServerIP);

/* Get pointer to parsed route data */
const RouteData* get_route_data(void);

/**
 * Winc socket notes: 
 *  - Based on BSD sockets
 *    - Socket ID 
 *    - Local Socket address (IP + WINC firmware port number)
 *    - Protocol (TCP) 
 *    - Remote socket address (since TCP)
 */