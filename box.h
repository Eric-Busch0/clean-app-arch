#if BOX == 1
#include "box_1.h"
#elif BOX == 2
#include "box_2.h"
#elif 
...
#else 
#error "No valid BOX defined"
#endif