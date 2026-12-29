#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371000.0

struct Location {
    // Your members
   double latitude; //y
   double longitude; //x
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
double RadiansTodegrees(double radians);
double calculateDistance(struct Location *start, struct Location *end );
double calculateBearing(struct Location *start, struct Location *end);
double calculateArrowAngle(double bearing, double heading);
double getHeading(void);

int main(void){
    struct Navigation nav = {0};
    
    printf("Enter current location:\n");
    getLocation(&nav.current_location);

    printf("Enter destination:\n");
    getLocation(&nav.destination);

    // Calculate distance
    nav.distance = calculateDistance(&nav.current_location, &nav.destination);

    // Calculate bearing
    nav.bearing = calculateBearing(&nav.current_location, &nav.destination);
    
    nav.heading = getHeading();

    nav.arrow_angle = calculateArrowAngle(nav.bearing, nav.heading);

    // Display results
    printf("\n===== GPS WAYFINDER =====\n");

    printf("Current location: %.6f, %.6f\n", nav.current_location.latitude, nav.current_location.longitude);

    printf("Destination: %.6f, %.6f\n", nav.destination.latitude, nav.destination.longitude);

    printf("Distance: %.2f meters\n", nav.distance);
    printf("Bearing: %.2f degrees\n", nav.bearing);
    
    printf("Heading: %.2f degrees\n", nav.heading);
    printf("Arrow angle: %.2f degrees\n", nav.arrow_angle);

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
double RadiansTodegrees(double radians){
return (radians * 180) / PI;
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

double calculateBearing(struct Location *start, struct Location *end){
    double long1 = degreesToRadians(start->longitude);
    double lat1 = degreesToRadians(start->latitude);
    double long2 = degreesToRadians(end->longitude);
    double lat2 = degreesToRadians(end->latitude);
    double deltaLong = long2 - long1;

    //calculate y 
    double y = sin(deltaLong)*cos(lat2);
    //calculate X
    double x = cos(lat1)*sin(lat2) - sin(lat1)*cos(lat2)*cos(deltaLong);
    double bearing = atan2(y,x);
    bearing = RadiansTodegrees(bearing);

    if (bearing < 0){
    bearing += 360.0;
    }

    return bearing; 
}

double calculateArrowAngle(double bearing, double heading){
double ArrowAngle = bearing - heading; 
  
if (ArrowAngle < 0){
    ArrowAngle += 360.0;
    }

return ArrowAngle;
}

double getHeading(void){
    char input [100];
    printf("enter you heading\n");
    if (fgets(input,sizeof(input), stdin) == NULL){
    return NAN;
    }
    double Heading = strtod(input,NULL);
return Heading;
}
