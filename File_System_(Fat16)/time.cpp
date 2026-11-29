 #include <ctime>
 #include "time.h"
 
 unsigned short GetCurrentTime(){
    
    time_t now = time(nullptr);
    tm* current = localtime(&now);

    return (current->tm_hour << 11) | (current -> tm_min << 5) | (current-> tm_sec / 2);
    // Hour 5 bits, Minutes 6 bits, seconds 5 bits
    
 }

 unsigned short GetCurrentData(){
    
     // Year 7 bits, Month 4 bits, Day 5 bits

     time_t now = time(nullptr);
     tm* current = localtime(&now);

     return ((current->tm_year - 1980) << 9) | (current->tm_mon << 5) | current->tm_mday;
 }
