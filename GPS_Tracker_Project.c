#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Location {
    // Your members
   double latitude; 
   double longitude; 
};

struct Navigation {
    // Your members
    struct Location current_location;
    struct Location destination;
    double heading;
    double bearing;
    double distance;
    double arrow_angle;
};

void getLocation(struct Location *location);

int main(void){
struct Navigation nav = {0};
    // Declare a Navigation structure
    
    printf("Enter current location:\n");
    getLocation(&nav.current_location);

    printf("Enter destination:\n");
    getLocation(&nav.destination);

    
    
    
    return 0;
}

void getLocation(struct Location *location){
    char input[100];
    
    printf("Enter a latitude:\n");
    if (fgets(input, sizeof(input), stdin) == NULL){
        return;
    }
    
    location->latitude = strtod(input,NULL);
    
    printf("Enter a longitude:\n");
      if (fgets(input, sizeof(input), stdin) == NULL){
        return;
    }
    location->longitude = strtod(input,NULL);
}