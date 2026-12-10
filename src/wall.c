#include <wall.h>



// https://en.wikipedia.org/wiki/Line%E2%80%93line_intersection
vec2 line_intersection(vec2 a1, vec2 a2, vec2 b1, vec2 b2) {
	
	//float denom = 1/((a1[0] - a2[0]) * (b1[1] - b2[1]) - (a1[1] - a2[1]) * (b1[0] - b2[0]));
	float denominator = 1. /
		(
		 ((a1[0] - a2[0])*(b1[1] - b2[1])) - ((a1[1] - a2[1])*(b1[0]-b2[0]))
		 )
		;
	float t = 
				//((a1[0] - b1[0]) * (b1[0] - b2[0]) - (a1[1] - b1[1]) * (b1[0] - b2[0])) *
				//denom
				(((a1[0]-b1[0])*(b1[1]-b2[1])) - ((a1[1]-b1[1])*(b1[0]-b2[0]))) * denominator
		;
	float u = 
				-(((a1[0]-a2[0])*(a1[1]-b1[1])) - ((a1[1]-a2[1])*(a1[0]-b1[0]))) * denominator
		;

	return VEC2(t, u);
}

vec2 wall_intersection(vec2 pos, vec2 view, wall line) {
	return line_intersection(pos, pos + view, line.begin, line.end);
}
