#include "ors_client.h"
#include "common.h"
#include "m2m_wifi.h"
#include "m2m_types.h"
#include "socket.h"
#include <stdio.h>
#include <iso646.h>
#include <stdint.h>
#include <string.h>
#include "private.h"

#define MAX_GET_REQUEST_STRING_SIZE 1024 /* String has to be around 500 chars-ish, so this should be good */
#define ORS_HOST "api.openrouteservice.org"
#define MAX_ROUTE_POINTS 150  /* Maximum number of coordinate pairs in route */

/* ors = OpenRouteService */

static char g_http_req[MAX_GET_REQUEST_STRING_SIZE];
static Coordinate g_route_points[MAX_ROUTE_POINTS];  /* Static storage for route coordinates */

/* Route data storage - types are defined in ors_client.h */

static const char *build_ors_http_request(const char *lat1, const char *lon1, const char *lat2, const char *lon2); 
static Error_Codes parse_geo_json(const char *http_response, RouteData *route); 
static OrsClientParams ors_client_params;
static RouteData g_route_data; 

Error_Codes ors_client_init(RouteCords *cords) { 
  if (!cords) {
    return MODULE_ERROR; 
  }
  ors_client_params.wifi_connected = 0; 
  ors_client_params.got_ip = 0; 
  ors_client_params.tcp_socket = -1; 
  ors_client_params.server_ip = 0; 
  memset(ors_client_params.rx_buffer, 0, sizeof(ors_client_params.rx_buffer)); 
  ors_client_params.cords = cords;
  
  /* Initialize route data structure */
  g_route_data.points = g_route_points;
  g_route_data.num_points = 0;
  g_route_data.total_distance = 0.0f;
  g_route_data.total_duration = 0.0f;
  g_route_data.parse_complete = 0;
  
  return MODULE_SUCCESS; 
}

void wifi_callback(uint8_t msg_type, void *msg) {
  switch (msg_type) {
    /* On connect */
    case M2M_WIFI_RESP_CON_STATE_CHANGED: {
      tstrM2mWifiStateChanged *state = (tstrM2mWifiStateChanged *)msg;
      if (state->u8CurrState == M2M_WIFI_CONNECTED) {
        ors_client_params.wifi_connected = 1;
      } else if (state->u8CurrState == M2M_WIFI_DISCONNECTED) {
        ors_client_params.wifi_connected = 0;
        ors_client_params.got_ip = 0;
        if (ors_client_params.tcp_socket >= 0) {
          close(ors_client_params.tcp_socket);
          ors_client_params.tcp_socket = -1;
        }
      }
      break;
    }
    
    /* Gets an ip from router */
    case M2M_WIFI_REQ_DHCP_CONF: {
      tstrM2MIPConfig *config = (tstrM2MIPConfig *)msg;
      uint8_t *ip = (uint8_t *)&config->u32StaticIP;
      ors_client_params.got_ip = 1;
      
      /* Start DNS resolution for ORS */
      gethostbyname((uint8_t *)ORS_HOST);
      break;
    }
    
    default:
      break;
  }
}

void dns_callback(uint8_t *domain_name, uint32_t server_ip_addr) {
  if (server_ip_addr != 0) {
    ors_client_params.server_ip = server_ip_addr;
    uint8_t *ip = (uint8_t *)&ors_client_params.server_ip;
    
    /* build server address and client socket */
    struct sockaddr_in addr;
    ors_client_params.tcp_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    if (ors_client_params.tcp_socket >= 0) {
      addr.sin_family = AF_INET;
      addr.sin_port = _htons(443);  /* Standard HTTPS port (ORS only accepts HTTPS no HTTP)*/ 
      addr.sin_addr.s_addr = ors_client_params.server_ip;
      
      /* Connect socket to server */
      connect(ors_client_params.tcp_socket, (struct sockaddr *)&addr, sizeof(addr));
    }
  } else {
    /* DNS Resolution failed */
  }
}

void socket_callback(SOCKET sock, uint8_t u8Msg, void *pvMsg) {
  switch (u8Msg) {
    case SOCKET_MSG_CONNECT: {
      tstrSocketConnectMsg *connect_msg = (tstrSocketConnectMsg *)pvMsg;
      if (connect_msg->s8Error == 0) {
        
        /* Send HTTP GET request */
        const char *request = build_ors_http_request(
          ors_client_params.cords->start_lat, 
          ors_client_params.cords->start_lon, 
          ors_client_params.cords->end_lat, 
          ors_client_params.cords->end_lon);
        if (request) {
          send(sock, (void *)request, strlen(request), 0);
        }
        
        /* Start receiving */ 
        recv(sock, ors_client_params.rx_buffer, sizeof(ors_client_params.rx_buffer), 0);
      } else {
        close(sock);
        ors_client_params.tcp_socket = -1;
      }
      break;
    }
    
    case SOCKET_MSG_SEND: {
      sint16 *sent_bytes = (sint16 *)pvMsg;
      (void)sent_bytes;  // Unused - check via debugger if needed
      break;
    }
    
    case SOCKET_MSG_RECV: {
      tstrSocketRecvMsg *recv_msg = (tstrSocketRecvMsg *)pvMsg;
      if (recv_msg->s16BufferSize > 0) {
        /* Process received data */ 
        parse_geo_json((const char *)ors_client_params.rx_buffer, &g_route_data);
        
        /* Continue receiving */
        recv(sock, ors_client_params.rx_buffer, sizeof(ors_client_params.rx_buffer), 0);
      } else {
        /* Connection closed or error */ 
        close(sock);
        ors_client_params.tcp_socket = -1;
      }
      break;
    }
    
    default:
      break;
  }
}

static const char *build_ors_http_request(const char *lat1, const char *lon1, const char *lat2, const char *lon2) {
  int ret = snprintf(
    g_http_req, sizeof(g_http_req),
    "GET /v2/directions/cycling-road?"
    "api_key=%s&start=%s,%s&end=%s,%s HTTP/1.1\r\n"
    "Host: " ORS_HOST "\r\n"
    "Content-Type: application/json; charset=utf-8\r\n"
    "Accept: application/json, application/geo+json, application/gpx+xml, img/png; charset=utf-8\r\n"
    "Connection: close\r\n"
    "\r\n",
    ORS_API_KEY, lon1, lat1, lon2, lat2
  );

  if (ret <= 0 || ret >= MAX_GET_REQUEST_STRING_SIZE) 
    return NULL;
  
  return g_http_req;
}

/* Simple string search helper */
static const char *find_string(const char *haystack, const char *needle, size_t haystack_len) {
  size_t needle_len = strlen(needle);
  if (needle_len == 0 || needle_len > haystack_len) {
    return NULL;
  }
  
  for (size_t i = 0; i <= haystack_len - needle_len; i++) {
    if (memcmp(haystack + i, needle, needle_len) == 0) {
      return haystack + i;
    }
  }
  return NULL;
}

/* Simple number parsing */
static double parse_number(const char *str, const char **end_ptr) {
  double result = 0.0;
  double sign = 1.0;
  double fraction = 0.0;
  double divisor = 1.0;
  int in_fraction = 0;
  
  /* Skip whitespace */
  while (*str == ' ' || *str == '\t' || *str == '\n' || *str == '\r') {
    str++;
  }
  
  /* Handle sign */
  if (*str == '-') {
    sign = -1.0;
    str++;
  } else if (*str == '+') {
    str++;
  }
  
  /* Parse digits */
  while (*str) {
    if (*str >= '0' && *str <= '9') {
      if (in_fraction) {
        fraction = fraction * 10.0 + (*str - '0');
        divisor *= 10.0;
      } else {
        result = result * 10.0 + (*str - '0');
      }
      str++;
    } else if (*str == '.' && !in_fraction) {
      in_fraction = 1;
      str++;
    } else {
      break;
    }
  }
  
  if (end_ptr) {
    *end_ptr = str;
  }
  
  return sign * (result + fraction / divisor);
}

/* Parse GeoJSON response and extract route coordinates */
static Error_Codes parse_geo_json(const char *http_response, RouteData *route) {
  if (!http_response || !route) {
    return MODULE_ERROR;
  }
  
  /* Find HTTP body (after \r\n\r\n) */
  const char *body = find_string(http_response, "\r\n\r\n", 2048);
  if (!body) {
    return MODULE_ERROR;
  }
  body += 4;  /* Skip past \r\n\r\n */
  
  /* Find "coordinates" field in JSON */
  const char *coords_start = find_string(body, "\"coordinates\":", 2000);
  if (!coords_start) {
    return MODULE_ERROR;
  }
  
  /* Find opening bracket of coordinates array */
  const char *array_start = find_string(coords_start, "[", 100);
  if (!array_start) {
    return MODULE_ERROR;
  }
  array_start++;  /* Move past first [ */
  
  /* Find second bracket (start of coordinate pairs) */
  const char *pairs_start = find_string(array_start, "[", 50);
  if (!pairs_start) {
    return MODULE_ERROR;
  }
  
  /* Parse coordinate pairs */
  route->num_points = 0;
  const char *ptr = pairs_start;
  
  while (route->num_points < MAX_ROUTE_POINTS && *ptr) {
    /* Find opening bracket */
    while (*ptr && *ptr != '[') ptr++;
    if (!*ptr) break;
    ptr++;  /* Skip [ */
    
    /* Parse longitude */
    route->points[route->num_points].lon = parse_number(ptr, &ptr);
    
    /* Skip comma */
    while (*ptr && *ptr != ',') ptr++;
    if (!*ptr) break;
    ptr++;  /* Skip , */
    
    /* Parse latitude */
    route->points[route->num_points].lat = parse_number(ptr, &ptr);
    
    route->num_points++;
    
    /* Find closing bracket */
    while (*ptr && *ptr != ']') ptr++;
    if (!*ptr) break;
    ptr++;  /* Skip ] */
    
    /* Check if we're at end of coordinates array */
    while (*ptr == ' ' || *ptr == '\t' || *ptr == '\n' || *ptr == '\r') ptr++;
    if (*ptr == ']') {
      break;  /* End of coordinates array */
    }
  }
  
  /* Try to parse distance and duration from summary */
  const char *distance_field = find_string(body, "\"distance\":", 2000);
  if (distance_field) {
    distance_field += 12;  /* Skip past "distance": */
    route->total_distance = (float)parse_number(distance_field, NULL);
  }
  
  const char *duration_field = find_string(body, "\"duration\":", 2000);
  if (duration_field) {
    duration_field += 12;  /* Skip past "duration": */
    route->total_duration = (float)parse_number(duration_field, NULL);
  }
  
  route->parse_complete = (route->num_points > 0) ? 1 : 0;
  
  return (route->num_points > 0) ? MODULE_SUCCESS : MODULE_ERROR;
}

/* Public function to access parsed route data */
const RouteData* get_route_data(void) {
  return &g_route_data;
}