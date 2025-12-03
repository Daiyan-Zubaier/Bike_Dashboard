#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <stdbool.h>

#include "stm32l4xx_hal.h"
#include "gps.h"

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6378.0 * 1000.0

#define DEG_TO_RAD(deg) (deg * PI) / 180
#define RAD_TO_DEG(rad) rad * (180 / PI)

/* Refer to: https://receiverhelp.trimble.com/alloy-gnss/en-us/NMEA-0183messages_RMC.html */
typedef struct {
  double utc_time; 
  char status; 
  double lat;
  char north_south;  
  double lon; 
  char east_west; 
  double ground_speed; 
} GpsInternalState; 

static GpsInternalState s_internal_gps; 
static char *s_circular_rx_buffer; 

/* For latitude and longitude */
static double s_ddmm_to_deg(double ddmm)
{
  double deg = floor(ddmm / 100.0);
  double min = ddmm - deg * 100.0;
  return deg + (min / 60.0);
}

static double s_calculate_distance(double lat_1, double lon_1, double lat_2, double lon_2) {
  if (lat_1 == lat_2 && lon_1 == lon_2) { 
    return 0; /* Same position */ 
  }

  /* Haverside formula (Check README.md) */
  double delta_lat = DEG_TO_RAD(lat_2 - lat_1);
  double delta_lon = DEG_TO_RAD(lon_2 - lon_1); 

  lat_1 = DEG_TO_RAD(lat_1); 
  lat_2 = DEG_TO_RAD(lat_2); 

  double a = sin(delta_lat) * sin(delta_lat) + sin(delta_lon) * sin(delta_lon) * cos(lat_1) * cos(lat_2);
  double c = 2 * atan2f(sqrtf(a), sqrtf(1-a));
  double delta_distance = EARTH_RADIUS * c; 

  return delta_distance; 
}

static double s_calculate_speed(double delta_distance, double delta_time) { 
  return delta_distance / delta_time; 
}

static bool s_parse_nmea_sentence(const char *str) {
  int matched = sscanf(str, "$GPRMC,%lf,%c,%lf,%c,%lf,%c,%lf",
                        &s_internal_gps.utc_time,
                        &s_internal_gps.status,
                        &s_internal_gps.lat,
                        &s_internal_gps.north_south,
                        &s_internal_gps.lon,
                        &s_internal_gps.east_west,
                        &s_internal_gps.ground_speed);
  if (matched < 7)
    return false;
  
  s_internal_gps.lat = s_ddmm_to_deg(s_internal_gps.lat); 
  s_internal_gps.lat = (s_internal_gps.north_south == 'N') ? s_internal_gps.lat : -s_internal_gps.lat;
  
  s_internal_gps.lon = s_ddmm_to_deg(s_internal_gps.lon); 
  s_internal_gps.lon = (s_internal_gps.north_south == 'E') ? s_internal_gps.lon : -s_internal_gps.lon;
  
  return (s_internal_gps.status == 'A');
}

uint8_t gps_init(GpsData *data) { 
  data->speed = 0;  
  data->latitude = 0; 
  data->longitude = 0; 
  data->time = 0; 

  s_internal_gps = (GpsInternalState) {
    .utc_time = 0.0,
    .status = 'V', 
    .lat = 0.0,
    .north_south = 'N', 
    .lon = 0.0, 
    .east_west = 'E', 
    .ground_speed = 0.0,
  }; 

  return 0;
}

/* Will probably have to do some UART stuff rather than passing in a pointer to a message */
bool gps_get_data(GpsData *data, const char *message)
{
  if (!data || !message) 
    return false;

  if (!s_parse_nmea_sentence(message)) 
    return false;

  data->time = s_internal_gps.utc_time;
  data->latitude = s_internal_gps.lat;
  data->longitude = s_internal_gps.lon;
  data->speed = s_internal_gps.ground_speed;

  return true;
}
