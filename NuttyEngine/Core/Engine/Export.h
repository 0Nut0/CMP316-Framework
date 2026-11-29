

//used to export templated functions to the linking dll file from the engines core. Since templated functions 
#ifdef COMPILING
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __declspec(dllimport)
#endif