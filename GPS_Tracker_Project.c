#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371000.0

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
double degreesToRadians(double degrees);
double calculateDistance(struct Location *start, struct Location *end );

int main(void){
struct Navigation nav = {0};
    // Declare a Navigation structure
    
    printf("Enter current location:\n");
    getLocation(&nav.current_location);

    printf("Enter destination:\n");
    getLocation(&nav.destination);

    nav.distance = calculateDistance(&nav.current_location, &nav.destination);

    printf("Distance: %.2f meters\n", nav.distance);

    
    
    
    return 0;
}

//Receives and stores coordinates.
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

//Converts degrees into radians.
double degreesToRadians(double degrees){
return (degrees * PI) / 180;
}


//Calculates the distance between two locations.
double calculateDistance(struct Location *start, struct Location *end){
      // Convert coordinates to radians
    double lat1 = degreesToRadians(start->latitude);
    double long1 = degreesToRadians(start->longitude);

    double lat2 = degreesToRadians(end->latitude);
    double long2 = degreesToRadians(end->longitude);
    
    // Calculate coordinate differences
    double deltalat = lat2 - lat1;
    double deltalong = long2 - long1;


    //equation for a
   double a = pow(sin(deltalat/2),2) + (cos(lat1) * cos(lat2) * pow(sin(deltalong/2), 2));

    //equation for c
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    //distance 
    return EARTH_RADIUS * c;
}