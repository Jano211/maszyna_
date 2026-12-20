#pragma once
#include <string>
void ErrorLog( std::string const &Message );
void WriteLog( const char *Message );
// as the exe's Logs.h has it: the std::string lines go to the const char * one of the test
inline void WriteLog( std::string const &Message ) { WriteLog( Message.c_str() ); }
