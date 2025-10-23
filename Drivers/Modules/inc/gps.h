#pragma once 
#include <cstdint>

typedef struct {
  double speed; 
  double latitude; 
  double longitude; 
  double time; 
} GpsData;

/* On success 0 */
uint8_t gps_init(); 

bool gps_get_data(GpsData *data, char *message); 