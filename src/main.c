#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_surface.h>


#include <vector.h>

struct prog_state {
	SDL_Window *window;

	vec2 position;
	float orientation;

	float deltatime;
};

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
	*appstate = calloc(1, sizeof(struct prog_state));
	struct prog_state *state = *appstate;
	if(state == NULL) {
		fprintf(stderr, "Error allocating memory for program state\n");
		goto EXIT;
	}

	state->window = SDL_CreateWindow("renderer", 800, 600, 0);
	if(state->window == NULL) {
		goto EXIT;
	}

	state->position = VEC2ZERO;
	state->orientation = 0;
	state->deltatime = 0;


	return SDL_APP_CONTINUE;

EXIT:
	return SDL_APP_FAILURE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
	struct prog_state *state = appstate;
	if(state == NULL) {
		return;
	}

	SDL_DestroyWindow(state->window);

	free(appstate);
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
	struct prog_state *state = appstate;
	switch(event->type) {
		case SDL_EVENT_QUIT:
			return SDL_APP_SUCCESS;
			break;
	}

	return SDL_APP_CONTINUE;
}


typedef struct {
	vec2 begin;
	vec2 end;
	int connection; // -1 for none (regular wall)
} wall;

typedef struct {
	int start; // index in walls array
	int size;
} sector;

wall walls[0];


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

SDL_AppResult SDL_AppIterate(void *appstate) {
	uint64_t framestart_ns = SDL_GetTicksNS();
	struct prog_state *state = appstate;

	const _Bool *kbd_state = SDL_GetKeyboardState(NULL);

	if(kbd_state[SDL_SCANCODE_LEFT]) {
		state->orientation += 5 * state->deltatime;
	}
	if(kbd_state[SDL_SCANCODE_RIGHT]) {
		state->orientation -= 5 * state->deltatime;
	}
	if(kbd_state[SDL_SCANCODE_UP]) {
		state->position += VEC2(cos(state->orientation), sin(state->orientation)) * state->deltatime * 5;
	}
	if(kbd_state[SDL_SCANCODE_DOWN]) {
		state->position -= VEC2(cos(state->orientation), sin(state->orientation)) * state->deltatime * 5;
	}
	
	SDL_Surface *window_surface = SDL_GetWindowSurface(state->window);
	SDL_ClearSurface(window_surface, 0, 0, 0, 255);

	const int pitch = window_surface->pitch;
	const int pitch32 = window_surface->pitch / sizeof(uint32_t);
	

	for(int x = 0; x < window_surface->w; ++x) {
		int center_pixel = (int)(window_surface->h / 2 * pitch32) + window_surface->w / 2;

		//float pixel_orientation = (float)x / window_surface->w;
		float slice_orientation = atan2(((float)x / window_surface->w * 2 - 1), 1);
		float pixel_orientation = slice_orientation + state->orientation;
		vec2 pixel_direction = VEC2(cos(pixel_orientation), sin(pixel_orientation));

		((uint32_t*)window_surface->pixels)[center_pixel + (int)(pixel_direction[1] * 200) * pitch32 + (int)(pixel_direction[0] * 200)] = SDL_MapSurfaceRGB(window_surface, 255, 0, 255);

		vec2 tu = line_intersection(state->position, state->position + pixel_direction, VEC2(-2, 2), VEC2(2, 2));
		
		float u = tu[1];

		float t = tu[0];

		if(t < 0) continue;
		vec2 hitpos = t * pixel_direction;
		if(u < 0 || u > 1) continue;
		int height = 600 / t / cos(slice_orientation);
		if(height > window_surface->h) height = window_surface->h;
		for(int y = 0; y < height; ++y) {
			int screen_y = y - height/2 + window_surface->h/2;
			if(screen_y > window_surface->h-1) screen_y = window_surface->h-1;
			if(screen_y < 0) screen_y = 0;
			((uint32_t*)window_surface->pixels)[x + (screen_y * pitch32)] = SDL_MapSurfaceRGB(window_surface, 255, 0, 0);
		}
	}

	SDL_UpdateWindowSurface(state->window);
	state->deltatime = (SDL_GetTicksNS() - framestart_ns) * (double)1e-9;
	printf("\rframe budget left: %f", 16 - state->deltatime * 1000);
	return SDL_APP_CONTINUE;
}
