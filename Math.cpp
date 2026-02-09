#include "Math.h"
#include <math.h>

float GetDistance(Vector2 a, Vector2 b) {
	return sqrtf(powf(b.x - a.x, 2) + powf(b.y - a.y, 2));
}