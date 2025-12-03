#pragma once 
#include <stdint.h>
#include <stdbool.h>

typedef struct {
  double speed; 
  double latitude; 
  double longitude; 
  double time; 
} GpsData;

/* On success 0 */
uint8_t gps_init(GpsData *data); 

bool gps_get_data(GpsData *data, const char *message); 