#ifdef NDEBUG
#undef NDEBUG
#endif

#include "SessionManager.h"

#define main test_session_manager_main
#include "../../unit/test_session_manager.cpp"
#undef main

int main() { return test_session_manager_main(); }
