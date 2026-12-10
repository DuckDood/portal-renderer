#pragma once
typedef float vec2 __attribute__ ((vector_size (sizeof(float)*2)));
#define VEC2(x,y) ((vec2){x,y})
#define VEC2ZERO ((vec2){0})
