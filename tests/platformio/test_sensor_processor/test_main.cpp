#ifdef NDEBUG
#undef NDEBUG
#endif

#include "SensorProcessor.h"

#define main test_sensor_processor_main
#include "../../unit/test_sensor_processor.cpp"
#undef main

int main() { return test_sensor_processor_main(); }
