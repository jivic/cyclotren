#ifdef NDEBUG
#undef NDEBUG
#endif

#include "ProtocolCodec.h"
#include "SensorProcessor.h"
#include "SessionManager.h"

#define main test_end_to_end_session_main
#include "../../integration/test_end_to_end_session.cpp"
#undef main

int main() { return test_end_to_end_session_main(); }
