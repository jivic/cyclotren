#ifdef NDEBUG
#undef NDEBUG
#endif

#include "ProtocolCodec.h"

#define main test_protocol_codec_main
#include "../../unit/test_protocol_codec.cpp"
#undef main

int main() { return test_protocol_codec_main(); }
