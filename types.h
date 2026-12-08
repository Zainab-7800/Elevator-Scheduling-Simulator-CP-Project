
#ifndef TYPES_H
#define TYPES_H

const int MAX_REQUESTS = 100;   
const int MAX_FLOORS = 50;    
const int START_FLOOR = 1;     
const int MOVE_TIME = 1;     
const int STOP_TIME = 1;     
const int CAPACITY = 8;     

enum RequestState { WAITING = 0, ONBOARD = 1, DONE = 2 };

struct Request {
    int id;
    int arrivalTime;   
    int fromFloor;     
    int toFloor;       
    int pickupTime;    
    int dropTime;      
    int state;        
};

struct Elevator {
    int currentFloor;
    int direction;      
    int time;           
    int totalDistance;  
    int load;           
};


struct Result {
    char   name[30];
    int    totalDistance;
    int    totalTime;
    double avgWait;
    int    maxWait;
    double avgTrip;
    int    served;
};

#endif
