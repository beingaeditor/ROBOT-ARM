#include "robot_kinematics.h"
#include <math.h>

#define PI 3.14159265359f

#define BASE_HEIGHT 50.0f

#define L1 140.0f
#define L2 140.0f
#define L3 140.0f

#define DEG2RAD(x) ((x) * PI / 180.0f)

RobotPosition FK(RobotAngles angles)
{
    RobotPosition p;

    float b = DEG2RAD(angles.base);
    float s = DEG2RAD(angles.shoulder);
    float e = DEG2RAD(angles.elbow);

    float r =
        L1 * cosf(s) +
        L2 * cosf(s + e) +
        L3 * cosf(s + e);

    p.x = r * cosf(b);
    p.y = r * sinf(b);

    p.z =
        BASE_HEIGHT +
        L1 * sinf(s) +
        L2 * sinf(s + e) +
        L3 * sinf(s + e);

    return p;
}

RobotAngles IK(float x, float y, float z)
{
    RobotAngles angles;

    float r = sqrtf(x*x + y*y);
    float h = z - BASE_HEIGHT;

    float D = sqrtf(r*r + h*h);

    float L23 = L2 + L3;

    float base = atan2f(y,x);

    float c =
    (L1*L1 + L23*L23 - D*D) /
    (2.0f*L1*L23);

    if(c > 1.0f) c = 1.0f;
    if(c < -1.0f) c = -1.0f;

    float elbow = acosf(c);

    float alpha = atan2f(h,r);

    float beta =
    acosf(
    (L1*L1 + D*D - L23*L23)
    /(2.0f*L1*D)
    );

    angles.base = base * 180.0f / PI;
    angles.shoulder = (alpha + beta) * 180.0f / PI;
    angles.elbow = elbow * 180.0f / PI;

    return angles;
}
