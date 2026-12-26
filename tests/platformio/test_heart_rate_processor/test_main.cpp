#ifdef NDEBUG
#undef NDEBUG
#endif

#include "HeartRateProcessor.h"

#define main test_heart_rate_processor_main
#include "../../unit/test_heart_rate_processor.cpp"
#undef main

int main() { return test_heart_rate_processor_main(); }
